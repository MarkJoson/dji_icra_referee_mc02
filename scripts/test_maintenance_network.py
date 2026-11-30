#!/usr/bin/env python3
"""Real SSH/TCP tests inside a disposable filesystem and network namespace.

Requires bwrap, native OpenSSH, BusyBox, Python 3 and qemu-mips. Never opens
ports on the host network or connects to the MC02. All keys are test-only.
"""
import hashlib
import io
import os
from pathlib import Path
import shutil
import signal
import socket
import subprocess
import sys
import tarfile
import tempfile
import time

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / 'build/maintenance'


def write(path, text, mode=0o600):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    path.chmod(mode)


def wait_for(predicate, description, seconds=12):
    until = time.monotonic() + seconds
    while time.monotonic() < until:
        if predicate(): return
        time.sleep(.05)
    raise AssertionError(description)


def inside():
    state = Path('/tmp/rm-maint')
    start = time.monotonic()
    with open('/tmp/install.trace', 'w') as trace:
        subprocess.run(['/bin/sh', '/tmp/file1.bin'], check=True, timeout=5, stderr=trace)
    assert time.monotonic() - start < 5
    wait_for(lambda: (state / 'runtime.status').exists(), 'runtime never finished')
    statuses = {p.stem: p.read_text().strip() for p in state.glob('*.status')}
    assert statuses['ssh'] == 'started', statuses
    assert statuses['tcp'] == 'started', statuses
    assert statuses['wifi'] == 'app_timeout', statuses
    import ctypes
    libcrypt = ctypes.CDLL('libcrypt.so.1')
    libcrypt.crypt.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
    libcrypt.crypt.restype = ctypes.c_char_p
    root_hash = Path('/etc/shadow').read_text().splitlines()[0].split(':')[1]
    assert libcrypt.crypt(b'123', root_hash.encode()).decode() == root_hash
    ssh = ['ssh', '-i', '/tmp/test_id', '-o', 'BatchMode=yes',
           '-o', 'StrictHostKeyChecking=no', '-o', 'UserKnownHostsFile=/dev/null',
           '-o', 'ConnectTimeout=3', '-p', '22222', 'maint@127.0.0.1']
    answer = subprocess.check_output(ssh + ['printf SSH_OK'], stderr=subprocess.DEVNULL, timeout=5)
    assert answer == b'SSH_OK', answer
    print('PASS: offline install returns; SSH key login and remote command work')

    clients = [socket.create_connection(('127.0.0.1', 60012), timeout=3) for _ in range(4)]
    try:
        for i, client in enumerate(clients):
            client.sendall(f'printf "CLIENT_{i}\\n"\n'.encode())
            data = client.recv(256)
            assert f'CLIENT_{i}\n'.encode() in data, data
        # A fifth TCP handshake may queue, but it must not receive a shell yet.
        fifth = socket.create_connection(('127.0.0.1', 60012), timeout=3)
        fifth.sendall(b'printf FIFTH\n')
        fifth.settimeout(.25)
        try:
            data = fifth.recv(64)
            raise AssertionError(f'fifth command executed before capacity freed: {data!r}')
        except socket.timeout:
            pass
        clients[0].sendall(b'exit\n')
        clients[0].close()
        fifth.settimeout(3)
        assert fifth.recv(64) == b'FIFTH'
        fifth.sendall(b'exit\n')
        fifth.close()
    finally:
        for client in clients:
            try: client.sendall(b'exit\n')
            except OSError: pass
            client.close()
    print('PASS: actual MIPS socat serves shell commands; four-session limit holds')

    tcp_before = (state / 'tcp.pid').read_text()
    ssh_before = (state / 'ssh.pid').read_text()
    keys_before = Path('/root/.ssh/authorized_keys').read_bytes()
    subprocess.run(['/bin/sh', '/tmp/file1.bin'], check=True, timeout=5)
    wait_for(lambda: (state / 'tcp.status').read_text().strip() == 'already_running', 'duplicate install not recognised')
    assert (state / 'tcp.pid').read_text() == tcp_before
    assert (state / 'ssh.pid').read_text() == ssh_before
    assert Path('/root/.ssh/authorized_keys').read_bytes() == keys_before
    print('PASS: repeated install preserves keys and reuses live services')

    pid = int(tcp_before.split()[0])
    os.kill(pid, signal.SIGTERM)
    time.sleep(.3)
    with socket.socket() as occupied:
        occupied.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        occupied.bind(('0.0.0.0', 60012))
        occupied.listen()
        subprocess.run(['/bin/sh', '/etc/rm-maint/runtime.sh'], check=True, timeout=5)
        assert (state / 'tcp.status').read_text().strip() == 'port_in_use'
        assert occupied.getsockname()[1] == 60012
    print('PASS: unrelated port owner is preserved; no automatic service restart')

    # Simulate a new boot's volatile state. Keep the native SSH service as stock
    # startup would; the maintenance Wi-Fi entry must start no command service.
    shutil.rmtree(state)
    subprocess.run(['/bin/sh', '/etc/rm-maint/boot-wifi.sh'], check=True, timeout=5)
    assert (state / 'wifi.status').read_text().strip() == 'app_timeout'
    assert not (state / 'ssh.status').exists()
    assert not (state / 'tcp.status').exists()
    with socket.socket() as probe:
        assert probe.connect_ex(('127.0.0.1', 60012)) != 0
    print('PASS: boot entry runs Wi-Fi only; TCP maintenance listener stays off')
    print('NETWORK TESTS PASSED (isolated namespace, no real device)')


def outside():
    with tempfile.TemporaryDirectory(prefix='rm-maint-network-') as temp:
        root = Path(temp)
        for directory in ('bin', 'usr/bin', 'usr/sbin', 'usr/lib', 'etc/ssh',
                          'etc/robomaster/bin', 'root', 'tmp', 'proc', 'dev',
                          'run/sshd', 'var/empty', 'lib', 'lib64'):
            (root / directory).mkdir(parents=True, exist_ok=True)
        (root / 'run/sshd').chmod(0o755)
        (root / 'root').chmod(0o700)
        for name in ('sh', 'ash', 'cat', 'chmod', 'mkdir', 'mv', 'cp', 'rm', 'rmdir',
                     'awk', 'sed', 'grep', 'cmp', 'df', 'tar', 'md5sum', 'touch', 'tr'):
            (root / 'bin' / name).symlink_to('/usr/bin/busybox')
        (root / 'bin/sleep').symlink_to('/usr/bin/sleep')
        write(root / 'bin/sync', '#!/bin/sh\nexit 0\n', 0o755)
        shutil.copyfile('/usr/sbin/sshd', root / 'usr/sbin/sshd')
        (root / 'usr/sbin/sshd').chmod(0o755)
        write(root / 'etc/passwd', f'root:x:0:0:root:/root:/bin/ash\nmaint:x:{os.getuid()}:{os.getgid()}:test:/root:/bin/ash\n', 0o644)
        write(root / 'etc/shadow', 'root::19000:0:99999:7:::\nmaint::19000:0:99999:7:::\n', 0o600)
        write(root / 'etc/group', f'root:x:0:\nmaint:x:{os.getgid()}:\n', 0o644)
        write(root / 'etc/nsswitch.conf', 'passwd: files\ngroup: files\nshadow: files\nhosts: files\n', 0o644)
        write(root / 'etc/hosts', '127.0.0.1 localhost\n', 0o644)
        write(root / 'etc/ssh/sshd_config', '''Port 22222
ListenAddress 127.0.0.1
HostKey /etc/ssh/ssh_host_rsa_key
AuthorizedKeysFile /root/.ssh/authorized_keys
PasswordAuthentication no
UsePAM no
PermitRootLogin prohibit-password
StrictModes yes
PidFile /tmp/test-sshd.pid
LogLevel ERROR
''')
        write(root / 'etc/robomaster/bin/rm_delay_init.sh', '#!/bin/sh\nsleep 30\n/etc/ssh/sshd_init.sh &\n', 0o755)
        subprocess.run(['ssh-keygen', '-q', '-t', 'rsa', '-b', '2048', '-N', '',
                        '-f', str(root / 'tmp/test_id')], check=True)
        # Wrap only foreign-ELF exec for this x86 host. All target binaries are
        # the real built MIPS artifacts, including the FD-closing launcher.
        shutil.copyfile(BUILD / 'bin/launch', root / 'tmp/real-launch')
        (root / 'tmp/real-launch').chmod(0o700)
        write(root / 'tmp/file2.bin', '#!/bin/sh\nexec /usr/bin/qemu-mips /tmp/real-launch "$@"\n', 0o700)
        payload = io.BytesIO()
        with tarfile.open(BUILD / 'payload.tar.gz') as old, tarfile.open(fileobj=payload, mode='w:gz') as new:
            for member in old.getmembers():
                data = old.extractfile(member).read() if member.isfile() else None
                if member.name == 'public_key': data = (root / 'tmp/test_id.pub').read_bytes()
                if member.name == 'runtime.sh':
                    data = data.replace(b'listening 22', b'listening 22222').replace(b'wait_listener ssh 22', b'wait_listener ssh 22222')
                if member.name == 'wifi.sh':
                    # Shorten only the no-app test deadline; BusyBox ash may
                    # execute its built-in sleep applet instead of PATH stubs.
                    data = data.replace(b'"$elapsed" -lt 120', b'"$elapsed" -lt 3')
                if member.name == 'bin/socat':
                    target = tarfile.TarInfo('bin/socat.mips')
                    target.mode, target.size = 0o700, len(data)
                    new.addfile(target, io.BytesIO(data))
                    data = b'#!/bin/sh\nexec /usr/bin/qemu-mips /etc/rm-maint/bin/socat.mips "$@"\n'
                if data is not None: member.size = len(data)
                new.addfile(member, io.BytesIO(data) if data is not None else None)
        (root / 'tmp/file3.bin').write_bytes(payload.getvalue())
        script = (BUILD / 'update.sh').read_text()
        for old, new in ((BUILD / 'bin/launch', root / 'tmp/file2.bin'),
                         (BUILD / 'payload.tar.gz', root / 'tmp/file3.bin')):
            script = script.replace(hashlib.md5(old.read_bytes()).hexdigest(), hashlib.md5(new.read_bytes()).hexdigest())
        write(root / 'tmp/file1.bin', script)
        shutil.copyfile(__file__, root / 'tmp/test_inside.py')
        cmd = ['bwrap', '--unshare-user', '--unshare-pid',
               '--unshare-net', '--die-with-parent', '--bind', str(root), '/',
               '--ro-bind', '/usr/bin', '/usr/bin', '--ro-bind', '/usr/lib', '/usr/lib',
               '--ro-bind', '/lib', '/lib', '--ro-bind', '/lib64', '/lib64',
               '--proc', '/proc', '--dev', '/dev', '--setenv', 'PATH', '/bin:/usr/bin:/usr/sbin',
               '--unsetenv', 'RM_MAINT_ROOT', '--chdir', '/',
               '/usr/bin/python3', '/tmp/test_inside.py', '--inside']
        result = subprocess.run(cmd, timeout=60)
        if result.returncode:
            trace = root / 'tmp/install.trace'
            if trace.exists() and not (root / 'tmp/rm-maint/runtime.status').exists():
                print(trace.read_text()[-2000:], file=sys.stderr)
            for path in sorted((root / 'tmp/rm-maint').glob('*')):
                if path.suffix in ('.log', '.status'):
                    print(f'--- {path.name} ---\n{path.read_text()[-4000:]}', file=sys.stderr)
            raise SystemExit(result.returncode)


if __name__ == '__main__':
    if '--inside' in sys.argv: inside()
    else: outside()
