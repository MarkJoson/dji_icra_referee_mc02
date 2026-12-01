"""Stage one boot with the ABI-corrected ACM/NCM gadget, keeping usb0 down."""
import hashlib
import io
from pathlib import Path
import subprocess
import sys
import tarfile

work = Path(__file__).resolve().parent
ssh = [
    "ssh", "-o", "BatchMode=yes", "-o", "ConnectTimeout=5",
    "-o", "HostKeyAlias=192.168.1.3", "-o", "HostKeyAlgorithms=+ssh-rsa",
    "-o", "PubkeyAcceptedAlgorithms=+ssh-rsa", f"root@{sys.argv[1]}",
]
stage = "/etc/robomaster/backup/mc02-usb-ncm-vendor-abi-20261201-linux"
init = "/etc/robomaster/bin/rm_init.sh"
tab = "/etc/inittab"
init_md5 = "c19916aff8f944b31a8afd5ac2bd4886"
tab_md5 = "2e2632d977297b3e4ac73147ca8db1f0"

original_init = subprocess.check_output(ssh + [f"cat {init}"])
original_tab = subprocess.check_output(ssh + [f"cat {tab}"])
assert hashlib.md5(original_init).hexdigest() == init_md5
assert hashlib.md5(original_tab).hexdigest() == tab_md5

usb_cmd = b"    if ! sh /etc/robomaster/bin/mc02-usb-gadget.sh > /tmp/mc02-usb-gadget.log 2>&1; then\n"
assert original_init.count(usb_cmd) == 1
patch = f"""    ncm_trial_ok=0
    if (
        test "$(md5sum {stage}/rm_init.sh | cut -d ' ' -f 1)" = {init_md5} &&
        test "$(md5sum {stage}/inittab | cut -d ' ' -f 1)" = {tab_md5} &&
        cp -p {stage}/inittab {tab}.ncm-restore &&
        cp -p {stage}/rm_init.sh {init}.ncm-restore &&
        mv -f {tab}.ncm-restore {tab} &&
        mv -f {init}.ncm-restore {init} &&
        sync
    ); then
        echo boot_files_restored >> {stage}/trace.log
        if sh {stage}/usb-gadget-ncm.sh >> {stage}/trace.log 2>&1; then
            ncm_trial_ok=1
        fi
    fi
    if [ "$ncm_trial_ok" != 1 ] &&
       ! sh /etc/robomaster/bin/mc02-usb-gadget.sh > /tmp/mc02-usb-gadget.log 2>&1; then
""".encode()
trial_init = original_init.replace(usb_cmd, patch)
serial_entry = b"ttyGS1::askfirst:/bin/ash -i\n"
assert original_tab.count(serial_entry) == 1
trial_tab = original_tab.replace(serial_entry, b"")

payload = {
    "trial-rm_init.sh": trial_init,
    "trial-inittab": trial_tab,
    "usb-gadget-ncm.sh": (work / "usb-gadget-ncm.sh").read_bytes(),
    "u_ether.ko": (work / "u_ether.ko").read_bytes(),
    "usb_f_ncm.ko": (work / "usb_f_ncm.ko").read_bytes(),
}
archive = io.BytesIO()
with tarfile.open(fileobj=archive, mode="w") as tar:
    for name, data in payload.items():
        entry = tarfile.TarInfo(name)
        entry.size = len(data)
        entry.mode = 0o600
        tar.addfile(entry, io.BytesIO(data))

upload = f"set -eu; umask 077; mkdir {stage}; tar -xf - -C {stage}"
subprocess.run(ssh + [upload], input=archive.getvalue(), check=True)
manifest = "\n".join(f"{hashlib.md5(data).hexdigest()}  {name}" for name, data in payload.items())
activate = f"""set -eu
cd {stage}
md5sum -c - <<'CHECKSUMS'
{manifest}
CHECKSUMS
test "$(md5sum {init} | cut -d ' ' -f 1)" = {init_md5}
test "$(md5sum {tab} | cut -d ' ' -f 1)" = {tab_md5}
cp -p {init} rm_init.sh
cp -p {tab} inittab
sh -n trial-rm_init.sh
sh -n usb-gadget-ncm.sh
cp -p {init} {init}.ncm-stage
cat trial-rm_init.sh > {init}.ncm-stage
cp -p {tab} {tab}.ncm-stage
cat trial-inittab > {tab}.ncm-stage
sync
mv -f {init}.ncm-stage {init}
if ! mv -f {tab}.ncm-stage {tab}; then
    cp -p rm_init.sh {init}.ncm-restore
    mv -f {init}.ncm-restore {init}
    sync
    exit 1
fi
sync
md5sum {init} {tab} rm_init.sh inittab
"""
subprocess.run(ssh + ["sh -s"], input=activate.encode(), check=True)
assert subprocess.check_output(ssh + [f"cat {init}"]) == trial_init
assert subprocess.check_output(ssh + [f"cat {tab}"]) == trial_tab
print("One-boot trial staged. Trial restores both boot files before loading NCM.")
