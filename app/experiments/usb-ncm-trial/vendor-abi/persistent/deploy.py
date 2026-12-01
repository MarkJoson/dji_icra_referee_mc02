"""Try the default MC02 NCM boot, then commit the verified startup files."""
import hashlib
import io
from pathlib import Path
import subprocess
import sys
import tarfile

action, host = sys.argv[1:]
if action not in {"trial", "commit"}:
    raise SystemExit("Usage: deploy.py {trial|commit} MC02_IP")

work = Path(__file__).resolve().parent
ssh = [
    "ssh", "-o", "BatchMode=yes", "-o", "ConnectTimeout=5",
    "-o", "HostKeyAlias=192.168.1.3", "-o", "HostKeyAlgorithms=+ssh-rsa",
    "-o", "PubkeyAcceptedAlgorithms=+ssh-rsa", f"root@{host}",
]
init = "/etc/robomaster/bin/rm_init.sh"
tab = "/etc/inittab"
install = "/etc/robomaster/bin/mc02-usb-ncm"
backup = "/etc/robomaster/backup/mc02-usb-dual-acm-20261201"
init_md5 = "c19916aff8f944b31a8afd5ac2bd4886"
tab_md5 = "2e2632d977297b3e4ac73147ca8db1f0"
dual_md5 = "b0744895018149da312828e57ecd3dd2"


def check(path, md5):
    return f"""test "$(md5sum {path} | cut -d ' ' -f 1)" = {md5}"""


def deploy(init_candidate, preflight):
    # Prepare both files before changing either pathname. Keep vendor modes.
    script = f"""set -eu
{preflight}
{check(init, init_md5)}
{check(tab, tab_md5)}
{check(backup + '/rm_init.sh', init_md5)}
{check(backup + '/inittab', tab_md5)}
cp -p {init} {init}.ncm-new
cat {backup}/{init_candidate} > {init}.ncm-new
sh -n {init}.ncm-new
cp -p {tab} {tab}.ncm-new
cat {backup}/ncm-inittab > {tab}.ncm-new
sync
mv -f {init}.ncm-new {init}
if ! mv -f {tab}.ncm-new {tab}; then
    cp -p {backup}/rm_init.sh {init}.ncm-restore
    mv -f {init}.ncm-restore {init}
    sync
    exit 1
fi
sync
cmp {backup}/{init_candidate} {init}
cmp {backup}/ncm-inittab {tab}
md5sum {init} {tab}
"""
    subprocess.run(ssh + ["sh -s"], input=script.encode(), check=True)


if action == "commit":
    deploy("ncm-rm_init.sh", f"""test -f /tmp/mc02-usb-ncm-first-boot
pidof wifiapp >/dev/null
test "$(cat /sys/class/net/usb0/carrier)" = 1
test -c /dev/ttyGS0
test ! -e /dev/ttyGS1
kill -0 "$(cat /tmp/mc02-usb-ncm-udhcpd.pid)"
(cd {install} && md5sum -c {backup}/module-files.md5)
(cd {backup} && md5sum -c startup-files.md5)""")
    raise SystemExit(0)

original_init = subprocess.check_output(ssh + [f"cat {init}"])
original_tab = subprocess.check_output(ssh + [f"cat {tab}"])
assert hashlib.md5(original_init).hexdigest() == init_md5
assert hashlib.md5(original_tab).hexdigest() == tab_md5
line = b"    if ! sh /etc/robomaster/bin/mc02-usb-gadget.sh > /tmp/mc02-usb-gadget.log 2>&1; then\n"
assert original_init.count(line) == 1
default_init = original_init.replace(line, f"""    if ! sh {install}/gadget.sh > /tmp/mc02-usb-ncm-gadget.log 2>&1 &&
       ! sh /etc/robomaster/bin/mc02-usb-gadget.sh > /tmp/mc02-usb-gadget.log 2>&1; then
""".encode())
entry = b"ttyGS1::askfirst:/bin/ash -i\n"
assert original_tab.count(entry) == 1
default_tab = original_tab.replace(entry, f"::once:/bin/sh {install}/console-if-dual.sh\n".encode())
boot_guard = f"""# First boot only: put both known-good files back before loading NCM.
if ! (
    {check(backup + '/rm_init.sh', init_md5)} &&
    {check(backup + '/inittab', tab_md5)} &&
    cp -p {backup}/rm_init.sh {init}.ncm-restore &&
    cp -p {backup}/inittab {tab}.ncm-restore &&
    mv -f {tab}.ncm-restore {tab} &&
    mv -f {init}.ncm-restore {init} &&
    sync
); then
    exec sh {backup}/rm_init.sh
fi
touch /tmp/mc02-usb-ncm-first-boot
""".encode()
shebang = b"#!/bin/sh\n"
assert default_init.startswith(shebang)
trial_init = shebang + boot_guard + default_init[len(shebang):]
files = {name: (work / name).read_bytes() for name in (
    "gadget.sh", "network.sh", "console-if-dual.sh", "udhcpd.conf",
)}
files["u_ether.ko"] = (work.parent / "u_ether.ko").read_bytes()
files["usb_f_ncm.ko"] = (work.parent / "windows-compat/usb_f_ncm.ko").read_bytes()
files["usb-console.sh"] = (work.parents[3] / "src/maintenance/usb-console.sh").read_bytes()
startup = {
    "ncm-rm_init.sh": default_init,
    "ncm-inittab": default_tab,
    "trial-rm_init.sh": trial_init,
}


def manifest(payload):
    return "".join(f"{hashlib.md5(data).hexdigest()}  {name}\n"
                   for name, data in payload.items()).encode()


archive = io.BytesIO()
with tarfile.open(fileobj=archive, mode="w") as tar:
    payload = {f"bundle/{n}": data for n, data in files.items()}
    payload.update(startup)
    payload["startup-files.md5"] = manifest(startup)
    payload["module-files.md5"] = manifest(files)
    for name, data in payload.items():
        item = tarfile.TarInfo(name)
        item.size = len(data)
        item.mode = 0o600
        tar.addfile(item, io.BytesIO(data))

upload = f"""set -eu
umask 077
{check(init, init_md5)}
{check(tab, tab_md5)}
{check('/etc/robomaster/bin/mc02-usb-gadget.sh', dual_md5)}
test ! -e {install}
mkdir {backup}
tar -xf - -C {backup}
cd {backup}
md5sum -c startup-files.md5
(cd bundle && md5sum -c ../module-files.md5)
for s in bundle/*.sh; do sh -n "$s"; done
sh -n ncm-rm_init.sh
sh -n trial-rm_init.sh
cp -p {init} rm_init.sh
cp -p {tab} inittab
mv bundle {install}
sync
"""
subprocess.run(ssh + [upload], input=archive.getvalue(), check=True)
deploy("trial-rm_init.sh", "true")
