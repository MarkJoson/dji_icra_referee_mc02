"""Try the NDP signature fix for one boot, restoring normal startup first."""
import hashlib
from pathlib import Path
import subprocess
import sys

work = Path(__file__).resolve().parent
ssh = [
    "ssh", "-o", "BatchMode=yes", "-o", "ConnectTimeout=5",
    "-o", "HostKeyAlias=192.168.1.3", "-o", "HostKeyAlgorithms=+ssh-rsa",
    "-o", "PubkeyAcceptedAlgorithms=+ssh-rsa", f"root@{sys.argv[1]}",
]
init = "/etc/robomaster/bin/rm_init.sh"
install = "/etc/robomaster/bin/mc02-usb-ncm"
trial = "/etc/robomaster/backup/mc02-usb-ncm-windows-20261201"
expected_init = "27d8311f5fe5a7da3eed649bca0e4909"
module = (work / "usb_f_ncm.ko").read_bytes()
module_hash = hashlib.md5(module).hexdigest()

original = subprocess.check_output(ssh + [f"cat {init}"])
assert hashlib.md5(original).hexdigest() == expected_init
entry = f"sh {install}/gadget.sh".encode()
assert original.count(entry) == 1
script = original.replace(entry, f"sh {trial}/gadget.sh".encode())
guard = f"""# Verify and restore the known-good NCM startup before the one-boot driver trial.
if ! (
    test "$(md5sum {trial}/rm_init.sh | cut -d ' ' -f 1)" = {expected_init} &&
    cp -p {trial}/rm_init.sh {init}.win-restore &&
    mv -f {init}.win-restore {init} &&
    sync
); then
    exec sh {trial}/rm_init.sh
fi
touch /tmp/mc02-usb-ncm-windows-trial
""".encode()
shebang = b"#!/bin/sh\n"
assert script.startswith(shebang)
script = shebang + guard + script[len(shebang):]
gadget = subprocess.check_output(ssh + [f"cat {install}/gadget.sh"])
module_dir = b'module_dir=$(CDPATH= cd "$(dirname "$0")" && pwd)'
insmod = b'insmod "$module_dir/usb_f_ncm.ko"'
assert gadget.count(module_dir) == gadget.count(insmod) == 1
gadget = gadget.replace(module_dir, f"module_dir={install}".encode())
gadget = gadget.replace(insmod, f"insmod {trial}/usb_f_ncm.ko".encode())

subprocess.run(ssh + [f"set -eu; umask 077; mkdir -p {trial}; cat >{trial}/usb_f_ncm.ko"],
               input=module, check=True)
subprocess.run(ssh + [f"umask 077; cat >{trial}/gadget.sh"], input=gadget, check=True)
prepare = f"""set -eu
test "$(md5sum {init} | cut -d ' ' -f 1)" = {expected_init}
test "$(md5sum {trial}/usb_f_ncm.ko | cut -d ' ' -f 1)" = {module_hash}
test "$(md5sum {install}/usb_f_ncm.ko | cut -d ' ' -f 1)" = f35f51f4056e746652f6a2411ae6331f
test "$(md5sum /etc/inittab | cut -d ' ' -f 1)" = 7b911589e7480180efa1e0c8025c7bc4
test -e {trial}/rm_init.sh || cp -p {init} {trial}/rm_init.sh
test -e {trial}/usb_f_ncm.original.ko || cp -p {install}/usb_f_ncm.ko {trial}/usb_f_ncm.original.ko
cmp {init} {trial}/rm_init.sh
cmp {install}/usb_f_ncm.ko {trial}/usb_f_ncm.original.ko
sh -n {trial}/gadget.sh
cp -p {init} {init}.win-stage
cat >{init}.win-stage
"""
subprocess.run(ssh + [prepare], input=script, check=True)
activate = f"""set -eu
test "$(md5sum {init} | cut -d ' ' -f 1)" = {expected_init}
sh -n {init}.win-stage
test "$(md5sum {init}.win-stage | cut -d ' ' -f 1)" = {hashlib.md5(script).hexdigest()}
mv -f {init}.win-stage {init}
sync
md5sum {init} {trial}/rm_init.sh
"""
subprocess.run(ssh + [activate], check=True)
assert subprocess.check_output(ssh + [f"cat {init}"]) == script
