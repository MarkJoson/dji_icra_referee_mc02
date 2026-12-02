/*
 * RM MC02 v2 - pure system-output parsers.
 */
#include "hal_sysparse.h"

#include <string.h>

int rm_hal_format_rootfs_value(const char *value, size_t value_len,
                               char *out, size_t cap)
{
    const char *eq;
    size_t copy;

    if (value == NULL || out == NULL || cap == 0u) {
        return -1;
    }
    memset(out, 0, cap);
    /* awk -F= prints field 2 only: a second '=' truncates the value. */
    eq = (const char *)memchr(value, '=', value_len);
    if (eq != NULL) {
        value_len = (size_t)(eq - value);
    }
    if (value_len > 32u) {
        value_len = 32u; /* golden version_buf/fread cap */
    }
    copy = value_len < cap ? value_len : cap;
    memcpy(out, value, copy);
    /*
     * awk ORS always terminates the printed field with '\n', even for a
     * final input line without its own newline.  It only lands in the
     * destination when the golden fread cap (32) and the destination cap
     * leave room.
     */
    if (value_len < 32u && value_len < cap) {
        out[value_len] = '\n';
    }
    return 0;
}

int rm_hal_parse_rootfs_capture(const char *capture, char *out, size_t cap)
{
    static const char k_key[] = "firmware_version";
    const size_t key_len = sizeof(k_key) - 1u;
    const char *line;

    if (capture == NULL || out == NULL || cap == 0u) {
        return -1;
    }
    memset(out, 0, cap);
    line = capture;
    while (*line != '\0') {
        const char *next = strchr(line, '\n');
        size_t line_len = next != NULL ? (size_t)(next - line)
                                       : strlen(line);

        if (line_len > key_len && line[key_len] == '=' &&
            strncmp(line, k_key, key_len) == 0) {
            const char *value = line + key_len + 1u;
            size_t value_len = line_len - (key_len + 1u);

            /*
             * awk -F= prints field 2 of the grep-selected line only, so a
             * second '=' truncates the value -- but the search must stop
             * at the end of that line.  Searching the rest of the capture
             * would turn "firmware_version=V1\nother=x\n" into
             * "V1\nother" instead of "V1".
             */
            return rm_hal_format_rootfs_value(value, value_len, out, cap);
        }
        if (next == NULL) {
            break;
        }
        line = next + 1;
    }
    /* Missing key: golden fread() returns 0 and the reply stays zeroed. */
    return 0;
}
