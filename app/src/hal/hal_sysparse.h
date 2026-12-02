/*
 * RM MC02 v2 - pure parsers shared by the Linux HAL and host unit tests.
 */
#ifndef RM_HAL_SYSPARSE_H
#define RM_HAL_SYSPARSE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * get_rootfs_version() golden emulation.
 *
 * `capture` is the raw "fw_printenv" output.  The golden pipeline
 * "grep firmware_version | awk -F = '{print $2}'" emits the value plus a
 * trailing newline (ORS); fread() caps the result at 32 bytes and
 * strncpy() copies up to `cap` bytes into a zero-filled destination.
 *
 *   - a short value keeps the trailing '\n';
 *   - a value containing '=' is truncated at the next '=' (awk field 2);
 *   - a missing key produces no bytes and success (all-zero reply).
 *
 * Returns 0 on success, -1 for invalid arguments.
 */
int rm_hal_parse_rootfs_capture(const char *capture, char *out, size_t cap);

/*
 * Format one already-isolated firmware_version value exactly like the
 * golden "awk -F= '{print $2}'" pipeline followed by fread()/strncpy():
 *   - a second '=' truncates the value (awk field 2);
 *   - at most 32 value bytes survive the golden fread() buffer;
 *   - awk's ORS '\n' is appended when both the 32-byte fread buffer and
 *     the destination still have room;
 *   - `out` is zero filled first (strncpy padding semantics).
 * value_len bounds the value and need not be NUL terminated.
 * Returns 0 on success, -1 for invalid arguments.
 */
int rm_hal_format_rootfs_value(const char *value, size_t value_len,
                               char *out, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* RM_HAL_SYSPARSE_H */
