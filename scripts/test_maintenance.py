#!/usr/bin/env python3
"""Isolated tests: no device access and no host Wi-Fi commands.

Run after build_maintenance.sh. test_maintenance_network.py separately checks
real OpenSSH and QEMU-MIPS socat in a private namespace (no host listeners).
"""
import hashlib
import io
import os
from pathlib import Path
import select
import shutil
import signal
import socket
import struct
import subprocess
import sys
import tarfile
import tempfile
import time
import unittest
import warnings

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SRC = ROOT / "src/maintenance"
BUILD = ROOT / "build/maintenance"
sys.path.insert(0, str(HERE))
from decrypt_encx import decrypt

HOOK = '#!/bin/sh\nsleep 30\n/etc/ssh/sshd_init.sh &\n'
OLD_HOOK = ('# RMD Wi-Fi autoconnect: allow vendor initialization to finish first.\n'
            '( sleep 30; sh /etc/robomaster/bin/rmd-autowifi.sh ) </dev/null >/tmp/rmd-autowifi.log 2>&1 &\n')


def write(path, text, mode=0o600):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    path.chmod(mode)


def executable(path, text):
    write(path, '#!/bin/sh\n' + text, 0o700)


def stop_group(proc):
    try:
        os.killpg(proc.pid, signal.SIGTERM)
    except ProcessLookupError:
        pass
    proc.wait(timeout=5)


class MaintenanceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.shared = tempfile.TemporaryDirectory(prefix='rm-maint-tests-')
        cls.native_launcher = Path(cls.shared.name) / 'launch'
        subprocess.run(['gcc', '-std=gnu99', '-Wall', '-Wextra', '-Werror',
                        str(SRC / 'launch.c'), '-o', str(cls.native_launcher)], check=True)
        with warnings.catch_warnings():
            warnings.simplefilter('ignore', ResourceWarning)  # Existing shared decryptor's open().read().
            cls.decoded, _ = decrypt(str(BUILD / 'FQ1702_MC02_v07.00.00.18_Maintenance.encx'))

    @classmethod
    def tearDownClass(cls):
        cls.shared.cleanup()

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='rm-maint-case-')
        self.root = Path(self.temp.name)
        self.state = self.root / 'tmp/rm-maint'
        self.base = self.root / 'etc/rm-maint'
        self.stubs = self.root / 'stubs'
        self.stubs.mkdir()
        self.env = os.environ.copy()
        self.env['RM_MAINT_ROOT'] = str(self.root)
        self.env['PATH'] = str(self.stubs) + ':/usr/bin:/bin'
        self.env.pop('RMD_WIFI_UP', None)
        self.processes = []

    def tearDown(self):
        for proc in self.processes:
            stop_group(proc)
        self.temp.cleanup()

    def run_script(self, script, timeout=8):
        proc = subprocess.Popen(['/bin/sh', str(script)], env=self.env,
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                start_new_session=True)
        self.processes.append(proc)
        out, err = proc.communicate(timeout=timeout)
        return proc.returncode, out.decode(), err.decode()

    def install_fixture(self):
        for path in ('root/.ssh', 'etc/robomaster/bin', 'etc/ssh', 'usr/sbin', 'tmp'):
            (self.root / path).mkdir(parents=True, exist_ok=True)
        write(self.root / 'root/.ssh/authorized_keys', '# existing entry without newline')
        write(self.root / 'root/.ssh/keep', 'do not change')
        write(self.root / 'etc/passwd', 'root:x:0:0:root:/root:/bin/ash\nother:x:99:99::/:/bin/false\n')
        write(self.root / 'etc/shadow', 'root:OLD_HASH:0:0:99999:7:::\nother:KEEP:19000:0:99999:7:::\n')
        write(self.root / 'etc/robomaster/bin/rm_delay_init.sh', HOOK + OLD_HOOK, 0o775)
        write(self.root / 'usr/bin/wifiapp', 'original application')
        write(self.root / 'etc/robomaster/config/appmd5', 'original checksum')
        write(self.root / 'etc/robomaster/config/param.dat', 'original params')
        executable(self.root / 'usr/sbin/sshd', 'exit 0\n')
        executable(self.stubs / 'sync', 'exit 0\n')
        # Replace only the launcher with a test recorder, then update its digest.
        launcher = b'#!/bin/sh\nprintf "%s\\n" "$*" >> "$RM_MAINT_ROOT/tmp/launch.calls"\n'
        (self.root / 'tmp/file2.bin').write_bytes(launcher)
        (self.root / 'tmp/file2.bin').chmod(0o700)
        shutil.copyfile(BUILD / 'payload.tar.gz', self.root / 'tmp/file3.bin')
        script = (BUILD / 'update.sh').read_text().replace(
            hashlib.md5((BUILD / 'bin/launch').read_bytes()).hexdigest(), hashlib.md5(launcher).hexdigest())
        write(self.root / 'tmp/file1.bin', script)
        return self.root / 'tmp/file1.bin'

    def test_package_layout_and_roundtrip(self):
        payload = self.decoded[84:]
        magic, version, size, a, b, c, z1, z2 = struct.unpack_from('>8I', payload)
        self.assertEqual((magic, version, z1, z2), (0x899A1BCD, 1, 0, 0))
        self.assertEqual(size, a + b + c)
        self.assertEqual(len(payload), 32 + size)
        self.assertEqual(payload[32:32+a], (BUILD / 'update.sh').read_bytes())
        self.assertEqual(payload[32+a:32+a+b], (BUILD / 'bin/launch').read_bytes())
        self.assertEqual(payload[32+a+b:], (BUILD / 'payload.tar.gz').read_bytes())
        with tarfile.open(fileobj=io.BytesIO(payload[32+a+b:]), mode='r:gz') as tf:
            self.assertEqual(set(tf.getnames()), {'bin', 'bin/socat', 'SOCAT-COPYING', 'public_key',
                                                 'wpa.conf', 'runtime.sh', 'common.sh', 'wifi.sh', 'boot-wifi.sh', 'root-password.hash'})
            self.assertNotIn(b'12345678', tf.extractfile('wpa.conf').read())

    def test_install_idempotence_permissions_and_vendor_preservation(self):
        script = self.install_fixture()
        before = {str(p): p.read_bytes() for p in (self.root / 'usr/bin/wifiapp',
                  self.root / 'etc/robomaster/config/appmd5', self.root / 'etc/robomaster/config/param.dat')}
        rc, _, err = self.run_script(script)
        self.assertEqual(rc, 0, err)
        keys = (self.root / 'root/.ssh/authorized_keys').read_bytes()
        self.assertTrue(keys.startswith(b'# existing entry without newline\n'))
        self.assertEqual((self.root / 'root/.ssh').stat().st_mode & 0o777, 0o700)
        self.assertEqual((self.root / 'root/.ssh/authorized_keys').stat().st_mode & 0o777, 0o600)
        self.assertEqual((self.base / 'wpa.conf').stat().st_mode & 0o777, 0o600)
        new_shadow = (self.root / 'etc/shadow').read_text()
        self.assertIn('other:KEEP:19000:0:99999:7:::', new_shadow)
        self.assertTrue(new_shadow.startswith('root:$1$'))
        self.assertGreater(int(new_shadow.splitlines()[0].split(':')[2]), 0)
        self.assertEqual((self.root / 'etc/shadow').stat().st_mode & 0o777, 0o600)
        hook = (self.root / 'etc/robomaster/bin/rm_delay_init.sh').read_bytes()
        self.assertNotIn(b'rmd-autowifi.sh', hook)
        self.assertEqual(hook.count(b'/etc/rm-maint/bin/launch --wifi'), 1)
        self.assertIn(b'/etc/ssh/sshd_init.sh &', hook)
        rc, _, err = self.run_script(script)
        self.assertEqual(rc, 0, err)
        self.assertEqual((self.root / 'root/.ssh/authorized_keys').read_bytes(), keys)
        self.assertEqual((self.root / 'etc/robomaster/bin/rm_delay_init.sh').read_bytes(), hook)
        for name, content in before.items(): self.assertEqual(Path(name).read_bytes(), content)

    def test_password_rollback_when_launcher_fails(self):
        script = self.install_fixture()
        original = (self.root / 'etc/shadow').read_bytes()
        old_launcher = (self.root / 'tmp/file2.bin').read_bytes()
        bad_launcher = b'#!/bin/sh\nexit 1\n'
        (self.root / 'tmp/file2.bin').write_bytes(bad_launcher)
        script.write_text(script.read_text().replace(hashlib.md5(old_launcher).hexdigest(), hashlib.md5(bad_launcher).hexdigest()))
        self.assertNotEqual(self.run_script(script)[0], 0)
        self.assertEqual((self.root / 'etc/shadow').read_bytes(), original)
        self.assertEqual((self.state / 'install.status').read_text().strip(), 'failed_rolled_back')

    def test_password_without_shadow(self):
        script = self.install_fixture()
        write(self.root / 'etc/passwd', 'root:OLD_HASH:0:0:root:/root:/bin/ash\nother:x:99:99::/:/bin/false\n')
        (self.root / 'etc/shadow').unlink()
        self.assertEqual(self.run_script(script)[0], 0)
        passwd = (self.root / 'etc/passwd').read_text()
        self.assertTrue(passwd.startswith('root:$1$'))
        self.assertIn('other:x:99:99::/:/bin/false', passwd)

    def test_existing_key_with_options_is_not_duplicated(self):
        script = self.install_fixture()
        with tarfile.open(BUILD / 'payload.tar.gz') as tf:
            key = tf.extractfile('public_key').read().decode().strip()
        existing = 'no-port-forwarding ' + key + ' keep-comment\n'
        write(self.root / 'root/.ssh/authorized_keys', existing)
        self.assertEqual(self.run_script(script)[0], 0)
        self.assertEqual((self.root / 'root/.ssh/authorized_keys').read_text(), existing)

    def test_unknown_hook_block_preserved(self):
        script = self.install_fixture()
        original = HOOK + OLD_HOOK.replace('sleep 30;', 'sleep 90;')
        write(self.root / 'etc/robomaster/bin/rm_delay_init.sh', original)
        self.assertEqual(self.run_script(script)[0], 0)
        self.assertTrue((self.root / 'etc/robomaster/bin/rm_delay_init.sh').read_text().startswith(original))

    def test_checksum_failure_changes_nothing(self):
        script = self.install_fixture()
        original = (self.root / 'root/.ssh/authorized_keys').read_bytes()
        (self.root / 'tmp/file3.bin').write_bytes(b'bad')
        self.assertNotEqual(self.run_script(script)[0], 0)
        self.assertEqual((self.root / 'root/.ssh/authorized_keys').read_bytes(), original)
        self.assertFalse(self.base.exists())
        self.assertFalse((self.root / 'tmp/launch.calls').exists())

    def test_mid_install_failure_restores_all_targets(self):
        script = self.install_fixture()
        write(self.base / 'old', 'previous release')
        original_hook = (self.root / 'etc/robomaster/bin/rm_delay_init.sh').read_bytes()
        original_keys = (self.root / 'root/.ssh/authorized_keys').read_bytes()
        # Fail exactly the final hook rename, after bundle and keys were replaced.
        executable(self.stubs / 'mv', 'case "$1" in */.rm-maint-stage.*/hook) exit 1;; esac\nexec /bin/mv "$@"\n')
        self.assertNotEqual(self.run_script(script)[0], 0)
        self.assertEqual((self.base / 'old').read_text(), 'previous release')
        self.assertEqual((self.root / 'root/.ssh/authorized_keys').read_bytes(), original_keys)
        self.assertEqual((self.root / 'etc/robomaster/bin/rm_delay_init.sh').read_bytes(), original_hook)
        self.assertEqual((self.state / 'install.status').read_text().strip(), 'failed_rolled_back')

    def fake_process(self, pid, name, args=None):
        directory = self.root / 'proc' / str(pid)
        write(directory / 'comm', name + '\n')
        write(directory / 'stat', f'{pid} ({name}) S ' + '0 ' * 18 + '12345 0\n')
        (directory / 'cmdline').write_bytes((args or name).replace(' ', '\0').encode())

    def wifi_fixture(self, app=True):
        self.base.mkdir(parents=True)
        for name in ('common.sh', 'wifi.sh', 'boot-wifi.sh'):
            shutil.copyfile(SRC / name, self.base / name)
        write(self.base / 'wpa.conf', 'network={\n ssid="test"\n}\n')
        (self.root / 'sys/class/net/wlan0').mkdir(parents=True)
        (self.root / 'proc').mkdir()
        if app: self.fake_process(100, 'wifiapp')
        executable(self.stubs / 'sleep', 'exit 0\n')
        executable(self.stubs / 'iw', 'echo "Not connected."\n')
        executable(self.stubs / 'ip', 'echo "wlan0: UP"\n')
        executable(self.stubs / 'ifconfig', 'echo "ifconfig $*" >> "$RM_MAINT_ROOT/actions"\n')
        # Synthetic daemon process records make PID tracking exercise the real code.
        for name in ('wpa_supplicant', 'udhcpc'):
            executable(self.stubs / name, f'''
echo '{name}' >> "$RM_MAINT_ROOT/actions"
mkdir -p "$RM_MAINT_ROOT/proc/$$"
echo '{name}' > "$RM_MAINT_ROOT/proc/$$/comm"
cat /proc/$$/stat > "$RM_MAINT_ROOT/proc/$$/stat"
exec /bin/sleep 60
''')
        # Let newly forked synthetic daemons publish their /proc fixture.
        executable(self.stubs / 'sleep', 'exec /bin/sleep 0.005\n')
        executable(self.stubs / 'sed', '''
case "$2" in "$RM_MAINT_ROOT"/proc/*/stat)
    if [ ! -r "$2" ]; then exec /bin/sed "$1" "${2#"$RM_MAINT_ROOT"}"; fi ;;
esac
exec /bin/sed "$@"
''')

    def wifi_state(self):
        rc, _, err = self.run_script(self.base / 'wifi.sh')
        self.assertEqual(rc, 0, err)
        return (self.state / 'wifi.status').read_text().strip()

    def test_connected_wifi_untouched(self):
        self.wifi_fixture()
        executable(self.stubs / 'iw', 'echo "Connected to aa:bb:cc:dd:ee:ff"\n')
        self.assertEqual(self.wifi_state(), 'skipped_already_connected')
        self.assertFalse((self.root / 'actions').exists())

    def test_real_placeholder_and_ambiguous_managers_untouched(self):
        for name, args in [('wpa_supplicant', 'wpa_supplicant -i wlan0 -c real.conf'),
                           ('wpa_supplicant', 'wpa_supplicant -i wlan0 -c uNkNoWn1297nxiFwp2Lk'),
                           ('hostapd', 'hostapd config'), ('udhcpc', 'udhcpc -i wlan0'),
                           ('busybox', 'busybox udhcpc -i wlan0')]:
            with self.subTest(name=name, args=args):
                if not self.base.exists(): self.wifi_fixture()
                self.fake_process(101, name, args)
                self.assertEqual(self.wifi_state(), 'skipped_manager_present')
                self.assertFalse((self.root / 'actions').exists())

    def test_idle_radio_starts_once_without_waiting_for_ap(self):
        self.wifi_fixture()
        rc, _, err = self.run_script(self.base / 'boot-wifi.sh')
        self.assertEqual(rc, 0, err)
        self.assertEqual((self.state / 'wifi.status').read_text().strip(), 'connection_requested')
        time.sleep(.03)
        actions = (self.root / 'actions').read_text()
        self.assertEqual(actions.splitlines(), ['ifconfig wlan0 up', 'wpa_supplicant', 'udhcpc'])
        self.assertEqual(self.run_script(self.base / 'boot-wifi.sh')[0], 0)
        self.assertEqual((self.root / 'actions').read_text(), actions)
        self.assertFalse((self.state / 'tcp.pid').exists())

    def test_missing_app_times_out_without_network_changes(self):
        self.wifi_fixture(app=False)
        self.assertEqual(self.wifi_state(), 'app_timeout')
        self.assertFalse((self.root / 'actions').exists())

    def test_static_address_and_unknown_link_are_preserved(self):
        self.wifi_fixture()
        executable(self.stubs / 'ip', 'echo "inet 192.168.1.9/24"\n')
        self.assertEqual(self.wifi_state(), 'skipped_existing_address')
        executable(self.stubs / 'iw', 'exit 1\n')
        self.assertEqual(self.wifi_state(), 'skipped_unknown_link')
        self.assertFalse((self.root / 'actions').exists())

    def test_manager_appearing_during_final_check_wins(self):
        self.wifi_fixture()
        executable(self.stubs / 'iw', '''
count=$(cat "$RM_MAINT_ROOT/iw.count" 2>/dev/null || echo 0)
count=$((count + 1))
echo "$count" > "$RM_MAINT_ROOT/iw.count"
if [ "$count" -eq 2 ]; then
    mkdir -p "$RM_MAINT_ROOT/proc/101"
    echo hostapd > "$RM_MAINT_ROOT/proc/101/comm"
fi
echo 'Not connected.'
''')
        self.assertEqual(self.wifi_state(), 'skipped_manager_present')
        self.assertFalse((self.root / 'actions').exists())

    def test_launcher_releases_fds_and_waits_for_installer(self):
        self.state.mkdir(parents=True)
        # Probe runs after exec and cannot accidentally count Python's own fd scans.
        executable(self.base / 'runtime.sh', '''
echo $$ > "$RM_MAINT_ROOT/child.pid"
ls -l /proc/$$/fd > "$RM_MAINT_ROOT/child.fds"
echo runtime > "$RM_MAINT_ROOT/mode"
echo done > "$RM_MAINT_ROOT/started"
''')
        (self.base / 'boot-wifi.sh').write_text((self.base / 'runtime.sh').read_text().replace('echo runtime', 'echo wifi'))
        r, w = os.pipe()
        tty_master, tty_slave = os.openpty()
        first, second = socket.socketpair()
        installer = self.root / 'installer.py'
        write(installer, '''import os,subprocess,sys,time
subprocess.run([sys.argv[1],str(os.getpid()),sys.argv[2]],check=True,close_fds=False)
open(sys.argv[2]+"/launcher.returned","w").write("ok")
time.sleep(.3)
assert not os.path.exists(sys.argv[2]+"/started")
''')
        # For both native and actual target launcher, check the same resource handoff.
        for command in ([str(self.native_launcher)], ['qemu-mips', str(BUILD / 'bin/launch')],
                        [str(self.native_launcher), '--wifi'], ['qemu-mips', str(BUILD / 'bin/launch'), '--wifi']):
            with self.subTest(command=command):
                (self.root / 'started').unlink(missing_ok=True)
                # Tiny wrapper lets the installer invoke the QEMU binary with argv.
                wrapper = self.root / 'invoke'
                import shlex
                executable(wrapper, 'exec ' + shlex.join(command) + ' "$@"\n')
                proc = subprocess.Popen([sys.executable, str(installer), str(wrapper), str(self.root)],
                                        pass_fds=(w, tty_slave, first.fileno()),
                                        stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                _, err = proc.communicate(timeout=4)
                self.assertEqual(proc.returncode, 0, err)
                for _ in range(150):
                    if (self.root / 'started').exists(): break
                    time.sleep(.02)
                self.assertTrue((self.root / 'started').exists())
                self.assertEqual((self.root / 'mode').read_text().strip(), 'wifi' if '--wifi' in command else 'runtime')
                fds = (self.root / 'child.fds').read_text()
                for fd in (w, tty_slave, first.fileno()):
                    target = os.readlink(f'/proc/self/fd/{fd}')
                    self.assertNotIn(target, fds)
        os.close(w)
        self.assertTrue(select.select([r], [], [], .5)[0])
        self.assertEqual(os.read(r, 1), b'')
        os.close(r); os.close(tty_master); os.close(tty_slave)
        first.close(); second.close()


if __name__ == '__main__':
    unittest.main(verbosity=2)
