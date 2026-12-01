#!/bin/sh
# Generated checksums are replaced by make_maintenance_pkg.py.
set -eu
umask 077
ROOT=${RM_MAINT_ROOT:-}
STATE=$ROOT/tmp/rm-maint
BASE=$ROOT/etc/rm-maint
STAGE=$ROOT/etc/.rm-maint-stage.$$
BACKUP=$ROOT/etc/rm-maint-backups/6facd9cc707d8822.$$
SSH_DIR=$ROOT/root/.ssh
HOOK=$ROOT/etc/robomaster/bin/rm_delay_init.sh
mkdir -p "$STATE"
chmod 700 "$STATE"
mkdir "$STATE/install.lock" 2>/dev/null || { echo 'maintenance install already active'; exit 1; }
exec > "$STATE/install.log" 2>&1
committed=0
base_moved=0
base_installed=0
ssh_moved=0
ssh_installed=0
hook_installed=0
password_installed=0
PASSWORD_FILE=

result() { printf '%s\n' "$1" > "$STATE/install.status"; }
checksum() { md5sum "$1" | awk '{print $1}'; }
rollback() {
    failed=0
    if [ "$password_installed" = 1 ]; then
        cp -p "$BACKUP/password-file" "$PASSWORD_FILE.restore" && mv "$PASSWORD_FILE.restore" "$PASSWORD_FILE" || failed=1
    fi
    if [ "$hook_installed" = 1 ]; then
        cp -p "$BACKUP/rm_delay_init.sh" "$HOOK.restore" && mv "$HOOK.restore" "$HOOK" || failed=1
    fi
    if [ "$ssh_installed" = 1 ]; then rm -rf "$SSH_DIR" || failed=1; fi
    if [ "$ssh_moved" = 1 ]; then mv "$BACKUP/ssh" "$SSH_DIR" || failed=1; fi
    if [ "$base_installed" = 1 ]; then rm -rf "$BASE" || failed=1; fi
    if [ "$base_moved" = 1 ]; then mv "$BACKUP/maintenance" "$BASE" || failed=1; fi
    if [ "$failed" = 0 ]; then result failed_rolled_back; else result failed_rollback_incomplete; fi
}
finish() {
    rc=$?
    trap - EXIT HUP INT TERM
    if [ "$committed" != 1 ]; then rollback; fi
    rm -rf "$STAGE"
    rmdir "$STATE/install.lock"
    exit "$rc"
}
trap finish EXIT
trap 'exit 1' HUP INT TERM
result validating

# Reject ambiguous target types rather than following links into unrelated files.
for path in "$ROOT/etc" "$ROOT/root" "$ROOT/etc/robomaster/bin"; do
    [ -d "$path" ] && [ ! -L "$path" ] || { echo 'invalid target directory'; exit 1; }
done
for path in "$BASE" "$SSH_DIR" "$ROOT/etc/rm-maint-backups"; do
    [ ! -L "$path" ] || { echo 'symlink target rejected'; exit 1; }
    if [ -e "$path" ]; then [ -d "$path" ] || exit 1; fi
done
if [ -e "$SSH_DIR/authorized_keys" ] || [ -L "$SSH_DIR/authorized_keys" ]; then
    [ -f "$SSH_DIR/authorized_keys" ] && [ ! -L "$SSH_DIR/authorized_keys" ] || exit 1
fi
[ -f "$HOOK" ] && [ ! -L "$HOOK" ] || { echo 'unexpected vendor startup script'; exit 1; }
[ -x "$ROOT/usr/sbin/sshd" ] || { echo 'OpenSSH is required'; exit 1; }
[ -f "$ROOT/etc/passwd" ] && [ ! -L "$ROOT/etc/passwd" ] || exit 1
[ "$(awk -F: '$1=="root" && $3==0 {n++} END {print n+0}' "$ROOT/etc/passwd")" = 1 ] || exit 1
if [ "$(awk -F: '$1=="root" {print $2}' "$ROOT/etc/passwd")" = x ]; then
    PASSWORD_FILE=$ROOT/etc/shadow
else
    PASSWORD_FILE=$ROOT/etc/passwd
fi
[ -f "$PASSWORD_FILE" ] && [ ! -L "$PASSWORD_FILE" ] || { echo 'invalid password file'; exit 1; }
[ "$(awk -F: '$1=="root" {n++} END {print n+0}' "$PASSWORD_FILE")" = 1 ] || exit 1
[ "$(checksum "$ROOT/tmp/file2.bin")" = 'a148fb5238b3410d08066fec69b9e856' ] || { echo 'launcher checksum mismatch'; exit 1; }
[ "$(checksum "$ROOT/tmp/file3.bin")" = '6facd9cc707d8822c91af55a638afea7' ] || { echo 'archive checksum mismatch'; exit 1; }
available=$(df -Pk "$ROOT/etc" | awk 'END {print $4}')
case "$available" in ''|*[!0-9]*) exit 1 ;; esac
[ "$available" -ge 1592 ] || { echo 'insufficient storage'; exit 1; }

mkdir "$STAGE"
mkdir "$STAGE/bundle" "$STAGE/ssh"
tar -xzf "$ROOT/tmp/file3.bin" -C "$STAGE/bundle"
cp "$ROOT/tmp/file2.bin" "$STAGE/bundle/bin/launch"
chmod 700 "$STAGE/bundle/bin/launch" "$STAGE/bundle/bin/socat"
chmod 600 "$STAGE/bundle/wpa.conf" "$STAGE/bundle/public_key"
read -r password_hash < "$STAGE/bundle/root-password.hash"
case "$password_hash" in '$1$'*) ;; *) echo 'unsupported password hash'; exit 1 ;; esac
cp -p "$PASSWORD_FILE" "$STAGE/password-file"
password_before=$(checksum "$PASSWORD_FILE")
password_day=$(date +%s)
case "$password_day" in ''|*[!0-9]*) password_day=1 ;; *) password_day=$((password_day / 86400));; esac
[ "$password_day" -gt 0 ] || password_day=1
is_shadow=0
[ "$PASSWORD_FILE" != "$ROOT/etc/shadow" ] || is_shadow=1
awk -F: -v OFS=: -v hash="$password_hash" -v day="$password_day" -v shadow="$is_shadow" \
    '$1=="root" {$2=hash; if (shadow) $3=day} {print}' "$PASSWORD_FILE" > "$STAGE/password.text"
cat "$STAGE/password.text" > "$STAGE/password-file"
if [ "$PASSWORD_FILE" = "$ROOT/etc/shadow" ]; then chmod 600 "$STAGE/password-file"; else chmod 644 "$STAGE/password-file"; fi
for script in common.sh runtime.sh ssh-host-keys.sh wifi.sh boot-wifi.sh usb-next-boot.sh usb-ncm-gadget.sh; do
    sh -n "$STAGE/bundle/$script"
done
if [ -d "$SSH_DIR" ]; then cp -pR "$SSH_DIR/." "$STAGE/ssh/"; fi
touch "$STAGE/ssh/authorized_keys"
# Compare key type and base64 blob, including entries with authorized_keys options.
read -r key_type key_blob key_comment < "$STAGE/bundle/public_key"
if ! awk -v type="$key_type" -v blob="$key_blob" '
    /^[[:space:]]*#/ {next}
    { for (i=1;i<NF;i++) if ($i==type && $(i+1)==blob) found=1 }
    END {exit !found}
' "$STAGE/ssh/authorized_keys"; then
    # A leading newline also handles an existing last line without a newline.
    printf '\n%s %s\n' "$key_type" "$key_blob" >> "$STAGE/ssh/authorized_keys"
fi
chmod 700 "$STAGE/ssh"
chmod 600 "$STAGE/ssh/authorized_keys"

# Replace only our exact blocks. Preserve all vendor/custom startup commands.
cp -p "$HOOK" "$STAGE/hook"
hook_before=$(checksum "$HOOK")
awk '
    $0 == "# RM maintenance: boot-time default Wi-Fi only." {
        marker=$0
        if (getline > 0) {
            if ($0 == "/etc/rm-maint/bin/launch --wifi \"$$\" \"\"") next
            print marker; print; next
        }
        print marker; next
    }
    $0 == "# RMD Wi-Fi autoconnect: allow vendor initialization to finish first." {
        marker=$0
        if (getline > 0) {
            if ($0 == "( sleep 30; sh /etc/robomaster/bin/rmd-autowifi.sh ) </dev/null >/tmp/rmd-autowifi.log 2>&1 &") next
            print marker; print; next
        }
        print marker; next
    }
    {print}
' "$HOOK" > "$STAGE/hook.text"
printf '%s\n' '# RM maintenance: boot-time default Wi-Fi only.' \
    '/etc/rm-maint/bin/launch --wifi "$$" ""' >> "$STAGE/hook.text"
if ! cmp -s "$STAGE/hook.text" "$HOOK"; then
    cat "$STAGE/hook.text" > "$STAGE/hook"
    sh -n "$STAGE/hook"
    hook_changed=1
else
    hook_changed=0
fi

mkdir -p "$ROOT/etc/rm-maint-backups"
chmod 700 "$ROOT/etc/rm-maint-backups"
mkdir "$BACKUP"
cp -p "$HOOK" "$BACKUP/rm_delay_init.sh"
cp -p "$PASSWORD_FILE" "$BACKUP/password-file"
printf '%s\n' "$PASSWORD_FILE" > "$BACKUP/password-path"
printf '%s\n' "$BACKUP" > "$STATE/backup.path"
[ "$(checksum "$HOOK")" = "$hook_before" ] || { echo 'startup script changed during staging'; exit 1; }
[ "$(checksum "$PASSWORD_FILE")" = "$password_before" ] || { echo 'password file changed during staging'; exit 1; }
result installing
if [ -d "$BASE" ]; then mv "$BASE" "$BACKUP/maintenance"; base_moved=1; fi
mv "$STAGE/bundle" "$BASE"
base_installed=1
if [ -d "$SSH_DIR" ]; then mv "$SSH_DIR" "$BACKUP/ssh"; ssh_moved=1; fi
mv "$STAGE/ssh" "$SSH_DIR"
ssh_installed=1
if [ "$hook_changed" = 1 ]; then
    mv "$STAGE/hook" "$HOOK"
    hook_installed=1
fi
mv "$STAGE/password-file" "$PASSWORD_FILE"
password_installed=1
sync
# The detached child waits for this installer PID to disappear before exec.
"$BASE/bin/launch" "$$" "$ROOT"
committed=1
result installed
echo 'maintenance installed; runtime results are in /tmp/rm-maint/'
