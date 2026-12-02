/*
 * RM MC02 v2 - Linux HAL system services: Wi-Fi, NTP, U-Boot env,
 * urandom and coredump management.
 */
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/wait.h>
#include <unistd.h>

#include "hal_linux_internal.h"
#include "../hal_sysparse.h"
#include "rm/osal/osal.h"
#include "rm/osal/proc_exec.h"

#define RM_SYS_PATH_MAX 256u
#define RM_WIFI_SCAN_MAX 32u
#define RM_WIFI_SSID_MAX 33u
#define RM_WIFI_SCAN_CAP 8192u

/* Implemented later in this file. */
rm_err_t rm_linux_env_get(rm_hal_t *hal, const char *key, char *buf,
                          size_t cap);
rm_err_t rm_linux_env_set(rm_hal_t *hal, const char *key, const char *value);
rm_err_t rm_linux_coredump_info(rm_hal_t *hal, uint32_t *count,
                                uint32_t *size_mb);
rm_err_t rm_linux_wifi_event_stop(rm_hal_t *hal);

static void format_ip(uint32_t ip, char out[16])
{
    (void)snprintf(out, 16u, "%u.%u.%u.%u",
                   (unsigned)((ip >> 24) & 0xffu),
                   (unsigned)((ip >> 16) & 0xffu),
                   (unsigned)((ip >> 8) & 0xffu),
                   (unsigned)(ip & 0xffu));
}

/* ------------------------------------------------------------------ */
/* Wi-Fi                                                               */
/* ------------------------------------------------------------------ */

static rm_err_t wifi_ifreq(int cmd, struct ifreq *ifr)
{
    int fd;
    int rc;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        return RM_ERR_IO;
    }
    memset(ifr, 0, sizeof(*ifr));
    (void)snprintf(ifr->ifr_name, sizeof(ifr->ifr_name), "%s",
                   RM_CFG_WIFI_IFACE);
    rc = ioctl(fd, (unsigned long)cmd, ifr);
    close(fd);
    return rc < 0 ? RM_ERR_IO : RM_OK;
}

rm_err_t rm_linux_wifi_get_ip(rm_hal_t *hal, uint8_t ip[4])
{
    struct ifreq ifr;
    struct sockaddr_in *sin;
    rm_err_t rc;

    RM_UNUSED(hal);
    if (ip == NULL) {
        return RM_ERR_PARAM;
    }
    rc = wifi_ifreq(RM_CFG_SIOCGIFADDR, &ifr);
    if (rc != RM_OK) {
        return rc;
    }
    sin = (struct sockaddr_in *)(void *)&ifr.ifr_addr;
    memcpy(ip, &sin->sin_addr.s_addr, 4u);
    return RM_OK;
}

rm_err_t rm_linux_wifi_get_mac(rm_hal_t *hal, uint8_t mac[6])
{
    struct ifreq ifr;
    rm_err_t rc;

    RM_UNUSED(hal);
    if (mac == NULL) {
        return RM_ERR_PARAM;
    }
    rc = wifi_ifreq(RM_CFG_SIOCGIFHWADDR, &ifr);
    if (rc != RM_OK) {
        return rc;
    }
    memcpy(mac, ifr.ifr_hwaddr.sa_data, 6u);
    return RM_OK;
}

static void run_command_ignored(const char *const argv[])
{
    (void)rm_proc_run(argv, 0u, NULL);
}

rm_err_t rm_linux_wifi_set_ip(rm_hal_t *hal, const char *ip_or_null)
{
    RM_UNUSED(hal);
    if (ip_or_null == NULL) {
        const char *argv[] = {"udhcpc", "-b", "-i", "wlan0",
                              "-t", "1", "-T", "1", "-A", "1", "-R", NULL};

        run_command_ignored(argv);
    } else {
        const char *argv[] = {"ifconfig", "wlan0", ip_or_null, NULL};

        run_command_ignored(argv);
    }
    return RM_OK;
}

rm_err_t rm_linux_wifi_set_ip_dhcp(rm_hal_t *hal,
                                   const char *hostname_or_null)
{
    RM_UNUSED(hal);
    if (hostname_or_null == NULL) {
        const char *argv[] = {"udhcpc", "-b", "-i", "wlan0",
                              "-t", "1", "-T", "1", "-A", "1", "-R", NULL};

        run_command_ignored(argv);
    } else {
        const char *argv[] = {"udhcpc", "-b", "-i", "wlan0",
                              "-t", "1", "-T", "1", "-A", "1", "-R",
                              "-H", hostname_or_null, NULL};

        run_command_ignored(argv);
    }
    return RM_OK;
}

rm_err_t rm_linux_wifi_set_mac(rm_hal_t *hal, const char *mac, int persist)
{
    char current[64];

    RM_UNUSED(hal);
    if (mac == NULL) {
        return RM_ERR_PARAM;
    }
    if (!persist) {
        const char *down[] = {"ifconfig", "wlan0", "down", NULL};
        const char *set[] = {"ifconfig", "wlan0", "hw", "ether", mac, NULL};
        const char *up[] = {"ifconfig", "wlan0", "up", NULL};

        run_command_ignored(down);
        run_command_ignored(set);
        run_command_ignored(up);
        return RM_OK;
    } else {
        if (rm_linux_env_set(hal, "macaddr", mac) != RM_OK) {
            return RM_ERR_IO;
        }
        memset(current, 0, sizeof(current));
        if (rm_linux_env_get(hal, "macaddr", current,
                             sizeof(current)) != RM_OK) {
            return RM_ERR_IO;
        }
        return strcmp(current, mac) == 0 ? RM_OK : RM_ERR;
    }
}

static int ssid_is_filtered(const char *ssid)
{
    const char *p;
    int digits = 0;

    if (strstr(ssid, "unknown") != NULL) {
        return 1;
    }
    if (strncmp(ssid, "RM-", 3u) != 0) {
        return 0;
    }
    p = ssid + 3;
    while (isdigit((unsigned char)*p)) {
        digits++;
        p++;
    }
    return (digits == 4 || digits == 5) && strcmp(p, "-AREA") == 0;
}

static void scan_insert(char ssids[RM_WIFI_SCAN_MAX][RM_WIFI_SSID_MAX],
                        int qualities[RM_WIFI_SCAN_MAX], size_t *count,
                        const char *ssid, int quality)
{
    size_t pos;

    if (*count >= RM_WIFI_SCAN_MAX || ssid_is_filtered(ssid)) {
        return;
    }
    pos = *count;
    while (pos > 0u && qualities[pos - 1u] < quality) {
        qualities[pos] = qualities[pos - 1u];
        memcpy(ssids[pos], ssids[pos - 1u], RM_WIFI_SSID_MAX);
        pos--;
    }
    qualities[pos] = quality;
    (void)snprintf(ssids[pos], RM_WIFI_SSID_MAX, "%s", ssid);
    (*count)++;
}

static void wifi_scan_parse(char *text, char *out, size_t cap,
                            size_t *out_len)
{
    char ssids[RM_WIFI_SCAN_MAX][RM_WIFI_SSID_MAX];
    int qualities[RM_WIFI_SCAN_MAX];
    size_t count = 0;
    char last_essid[RM_WIFI_SSID_MAX];
    int have_essid = 0;
    char *line = text;
    size_t used = 0;
    size_t i;

    memset(last_essid, 0, sizeof(last_essid));
    while (line != NULL && *line != '\0') {
        char *next = strchr(line, '\n');
        const char *essid_field;
        const char *quality_field;

        if (next != NULL) {
            *next = '\0';
            next++;
        }

        essid_field = strstr(line, "ESSID:");
        if (essid_field != NULL) {
            const char *start = strchr(essid_field, '"');

            if (start != NULL) {
                const char *end = strchr(start + 1, '"');

                if (end != NULL) {
                    size_t length = (size_t)(end - (start + 1));

                    if (length >= sizeof(last_essid)) {
                        length = sizeof(last_essid) - 1u;
                    }
                    memcpy(last_essid, start + 1, length);
                    last_essid[length] = '\0';
                    have_essid = 1;
                }
            }
        }

        quality_field = strstr(line, "Quality:");
        if (quality_field != NULL && have_essid) {
            const char *q = quality_field + strlen("Quality:");

            while (*q == ' ' || *q == '\t') {
                q++;
            }
            scan_insert(ssids, qualities, &count, last_essid, atoi(q));
            have_essid = 0;
        }
        line = next;
    }

    for (i = 0; i < count; i++) {
        size_t length = strlen(ssids[i]);

        if (used + length + 1u >= cap) {
            break;
        }
        memcpy(out + used, ssids[i], length);
        used += length;
        out[used] = '\n';
        used++;
    }
    if (cap > 0u) {
        out[used] = '\0';
    }
    *out_len = used;
}

rm_err_t rm_linux_wifi_scan(rm_hal_t *hal, char *out, size_t cap,
                            size_t *out_len)
{
    char *capture;
    size_t captured = 0;
    const char *argv[] = {"iwinfo", "wlan0", "scan", NULL};
    rm_err_t rc;

    RM_UNUSED(hal);
    if (out == NULL || out_len == NULL || cap == 0u) {
        return RM_ERR_PARAM;
    }
    out[0] = '\0';
    *out_len = 0u;
    capture = (char *)malloc(RM_WIFI_SCAN_CAP);
    if (capture == NULL) {
        return RM_ERR_NOMEM;
    }
    memset(capture, 0, RM_WIFI_SCAN_CAP);
    rc = rm_proc_capture(argv, capture, RM_WIFI_SCAN_CAP - 1u, &captured,
                         0, 15000u, NULL);
    if (rc != RM_OK) {
        free(capture);
        return rc;
    }
    wifi_scan_parse(capture, out, cap, out_len);
    free(capture);
    return RM_OK;
}

static int append_text(char *buf, size_t cap, size_t *pos, const char *text)
{
    size_t length = strlen(text);

    if (*pos + length >= cap) {
        return -1;
    }
    memcpy(buf + *pos, text, length);
    *pos += length;
    buf[*pos] = '\0';
    return 0;
}

rm_err_t rm_linux_wifi_connect(rm_hal_t *hal, const char *ssid,
                               const char *psk, int scan_ssid)
{
    char content[1024];
    char number[16];
    size_t pos = 0;
    const char *kill[] = {"killall", "-q", "wpa_supplicant", NULL};
    const char *kill_dhcp[] = {"killall", "-q", "udhcpc", NULL};
    const char *start[] = {"wpa_supplicant", "-B", "-D", "nl80211",
                           "-i", "wlan0", "-c", RM_CFG_PATH_WPA_CONF, NULL};

    RM_UNUSED(hal);
    if (ssid == NULL || psk == NULL ||
        strlen(ssid) > 120u || strlen(psk) > 120u) {
        return RM_ERR_PARAM;
    }
    (void)snprintf(number, sizeof(number), "%d", scan_ssid != 0 ? 1 : 0);
    content[0] = '\0';
    if (append_text(content, sizeof(content), &pos, "network={\n") != 0 ||
        append_text(content, sizeof(content), &pos,
                    "                     scan_ssid=") != 0 ||
        append_text(content, sizeof(content), &pos, number) != 0 ||
        append_text(content, sizeof(content), &pos,
                    "\n                     key_mgmt=WPA-PSK") != 0 ||
        append_text(content, sizeof(content), &pos,
                    "\n                     proto=RSN WPA") != 0 ||
        append_text(content, sizeof(content), &pos,
                    "\n                     pairwise=CCMP TKIP") != 0 ||
        append_text(content, sizeof(content), &pos,
                    "\n                     ssid=\"") != 0 ||
        append_text(content, sizeof(content), &pos, ssid) != 0 ||
        append_text(content, sizeof(content), &pos,
                    "\"\n                     psk=\"") != 0 ||
        append_text(content, sizeof(content), &pos, psk) != 0 ||
        append_text(content, sizeof(content), &pos,
                    "\"\n                     }\n") != 0) {
        return RM_ERR_NOSPC;
    }

    run_command_ignored(kill);
    run_command_ignored(kill_dhcp);
    (void)unlink(RM_CFG_PATH_WPA_CONF);
    if (rm_file_write_str(RM_CFG_PATH_WPA_CONF, content) != RM_OK) {
        return RM_ERR_IO;
    }
    run_command_ignored(start);
    return RM_OK;
}

rm_err_t rm_linux_wifi_event_start(rm_hal_t *hal)
{
    rm_linux_ctx_t *ctx;
    const char *argv[] = {"iw", "event", NULL};
    pid_t pid = -1;
    int write_fd = -1;
    int read_fd = -1;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    ctx = (rm_linux_ctx_t *)hal->ctx;
    if (ctx->wifi_event_pid > 0) {
        return RM_OK;
    }
    if (rm_proc_spawn(argv, &pid, &write_fd, &read_fd) != RM_OK) {
        return RM_ERR_IO;
    }
    if (write_fd >= 0) {
        close(write_fd);
    }
    if (read_fd >= 0) {
        int flags = fcntl(read_fd, F_GETFL);
        if (flags >= 0) {
            (void)fcntl(read_fd, F_SETFL, flags | O_NONBLOCK);
        }
    }
    ctx->wifi_event_pid = pid;
    ctx->wifi_event_fd = read_fd;
    ctx->wifi_event_len = 0u;
    return RM_OK;
}

/*
 * Reap the "iw event" child if it already exited.  The child is spawned
 * fire-and-forget (its stdout is the pipe we poll), so without this a
 * failed exec or an early "iw" exit would leave a permanent zombie for
 * the lifetime of the application.  WNOHANG keeps this non-blocking and
 * leaves the child running while it still produces events.
 */
static void wifi_event_reap(rm_linux_ctx_t *ctx)
{
    int wait_status;
    pid_t rc;

    if (ctx->wifi_event_pid <= 0) {
        return;
    }
    do {
        rc = waitpid(ctx->wifi_event_pid, &wait_status, WNOHANG);
    } while (rc < 0 && errno == EINTR);
    if (rc == ctx->wifi_event_pid || (rc < 0 && errno == ECHILD)) {
        if (ctx->wifi_event_fd >= 0) {
            close(ctx->wifi_event_fd);
            ctx->wifi_event_fd = -1;
        }
        ctx->wifi_event_pid = -1;
        ctx->wifi_event_len = 0u;
    }
}

int rm_linux_wifi_event_read(rm_hal_t *hal, char *line, size_t cap)
{
    rm_linux_ctx_t *ctx;

    if (hal == NULL || line == NULL || cap == 0u) {
        return RM_ERR_PARAM;
    }
    ctx = (rm_linux_ctx_t *)hal->ctx;
    wifi_event_reap(ctx);
    if (ctx->wifi_event_pid <= 0 || ctx->wifi_event_fd < 0) {
        return 0;
    }
    for (;;) {
        char *newline = (char *)memchr(ctx->wifi_event_buf, '\n',
                                       ctx->wifi_event_len);
        struct pollfd pfd;
        int poll_rc;
        ssize_t nread;

        if (newline != NULL) {
            size_t length = (size_t)(newline - ctx->wifi_event_buf);
            size_t copy = length < cap - 1u ? length : cap - 1u;
            size_t consumed = length + 1u;

            memcpy(line, ctx->wifi_event_buf, copy);
            line[copy] = '\0';
            memmove(ctx->wifi_event_buf, ctx->wifi_event_buf + consumed,
                    ctx->wifi_event_len - consumed);
            ctx->wifi_event_len -= consumed;
            return (int)copy;
        }
        if (ctx->wifi_event_len == sizeof(ctx->wifi_event_buf)) {
            size_t copy = cap - 1u < ctx->wifi_event_len
                              ? cap - 1u
                              : ctx->wifi_event_len;
            memcpy(line, ctx->wifi_event_buf, copy);
            line[copy] = '\0';
            ctx->wifi_event_len = 0u;
            return (int)copy;
        }

        pfd.fd = ctx->wifi_event_fd;
        pfd.events = POLLIN;
        pfd.revents = 0;
        /*
         * Non-blocking: the housekeeping loop must never spend 200 ms
         * waiting for an idle "iw event" pipe.  RM_ERR_AGAIN tells the
         * caller that no complete line is pending.
         */
        poll_rc = poll(&pfd, 1, 0);
        if (poll_rc < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (poll_rc == 0) {
            return RM_ERR_AGAIN;
        }
        nread = read(ctx->wifi_event_fd,
                     ctx->wifi_event_buf + ctx->wifi_event_len,
                     sizeof(ctx->wifi_event_buf) - ctx->wifi_event_len);
        if (nread > 0) {
            ctx->wifi_event_len += (size_t)nread;
            continue;
        }
        if (nread == 0) {
            /* EOF: the child is gone or closed stdout; reap it now. */
            wifi_event_reap(ctx);
            return RM_ERR_AGAIN;
        }
        if (errno == EINTR) {
            continue;
        }
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return RM_ERR_AGAIN;
        }
        return -1;
    }
}

rm_err_t rm_linux_wifi_event_stop(rm_hal_t *hal)
{
    rm_linux_ctx_t *ctx;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    ctx = (rm_linux_ctx_t *)hal->ctx;
    if (ctx->wifi_event_fd >= 0) {
        close(ctx->wifi_event_fd);
        ctx->wifi_event_fd = -1;
    }
    if (ctx->wifi_event_pid > 0) {
        (void)rm_proc_terminate(ctx->wifi_event_pid, SIGTERM);
        ctx->wifi_event_pid = -1;
    }
    ctx->wifi_event_len = 0u;
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* NTP                                                                 */
/* ------------------------------------------------------------------ */

rm_err_t rm_linux_ntp_start(rm_hal_t *hal, uint32_t main_ip,
                            uint32_t backup_ip)
{
    char main_text[16];
    char backup_text[16];

    RM_UNUSED(hal);
    format_ip(main_ip, main_text);
    format_ip(backup_ip, backup_text);
    if (main_ip == backup_ip) {
        const char *argv[] = {"ntpd", "-p", main_text, NULL};

        (void)rm_proc_run(argv, 0u, NULL);
    } else {
        const char *argv[] = {"ntpd", "-p", main_text,
                              "-p", backup_text, NULL};

        (void)rm_proc_run(argv, 0u, NULL);
    }
    return RM_OK;
}

rm_err_t rm_linux_ntp_stop(rm_hal_t *hal)
{
    const char *argv[] = {"killall", "ntpd", NULL};

    RM_UNUSED(hal);
    (void)rm_proc_run(argv, 5000u, NULL);
    return RM_OK;
}

rm_err_t rm_linux_ntp_is_running(rm_hal_t *hal, uint32_t main_ip,
                                 uint32_t backup_ip, int *running)
{
    char main_text[16];
    char backup_text[16];
    char expected[64];
    DIR *proc_dir;
    struct dirent *entry;

    RM_UNUSED(hal);
    if (running == NULL) {
        return RM_ERR_PARAM;
    }
    *running = 0;
    format_ip(main_ip, main_text);
    format_ip(backup_ip, backup_text);
    if (main_ip == backup_ip) {
        (void)snprintf(expected, sizeof(expected), "ntpd -p %s", main_text);
    } else {
        (void)snprintf(expected, sizeof(expected), "ntpd -p %s -p %s",
                       main_text, backup_text);
    }

    proc_dir = opendir("/proc");
    if (proc_dir == NULL) {
        return RM_ERR_IO;
    }
    while ((entry = readdir(proc_dir)) != NULL) {
        char path[RM_SYS_PATH_MAX];
        char cmdline[512];
        size_t length = 0;
        size_t i;
        int numeric = 1;
        const char *p = entry->d_name;

        while (*p != '\0') {
            if (!isdigit((unsigned char)*p)) {
                numeric = 0;
                break;
            }
            p++;
        }
        if (!numeric) {
            continue;
        }
        (void)snprintf(path, sizeof(path), "/proc/%s/cmdline", entry->d_name);
        if (rm_file_read(path, cmdline, sizeof(cmdline) - 1u, &length) !=
            RM_OK) {
            continue;
        }
        cmdline[length] = '\0';
        for (i = 0; i < length; i++) {
            if (cmdline[i] == '\0') {
                cmdline[i] = ' ';
            }
        }
        if (strstr(cmdline, expected) != NULL) {
            *running = 1;
            break;
        }
    }
    closedir(proc_dir);
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* U-Boot environment / urandom                                        */
/* ------------------------------------------------------------------ */

rm_err_t rm_linux_env_get(rm_hal_t *hal, const char *key, char *buf,
                          size_t cap)
{
    const char *argv[] = {"fw_printenv", NULL};
    char *separator;
    rm_err_t rc;

    RM_UNUSED(hal);
    if (key == NULL || buf == NULL || cap == 0u) {
        return RM_ERR_PARAM;
    }
    buf[0] = '\0';
    /*
     * P0-1: stream the whole fw_printenv output instead of capturing a
     * fixed 4 KiB prefix.  U-Boot environments in the field can carry
     * hundreds of variables ahead of country_code/macaddr, so a total
     * capture cap silently lost the key.
     */
    rc = rm_proc_capture_env_key(argv, key, buf, cap, NULL, 1, 5000u,
                                 NULL);
    if (rc == RM_ERR_NOENT) {
        return RM_ERR_NOENT;
    }
    if (rc != RM_OK) {
        buf[0] = '\0';
        return RM_ERR_IO;
    }
    /*
     * Golden get_country_code()/get_wifi_mac() read
     * "fw_printenv | grep KEY | awk -F = '{print $2}'": awk prints the
     * second '=' field only.
     */
    separator = strchr(buf, '=');
    if (separator != NULL) {
        *separator = '\0';
    }
    return RM_OK;
}

/*
 * get_rootfs_version(): the golden helper runs
 * "fw_printenv | grep firmware_version | awk -F = '{print $2}'" into a
 * 32-byte buffer with fread() and then strncpy()s up to `cap` bytes into
 * the caller's zero-filled reply buffer.
 *
 * Two details matter and are reproduced here:
 *   - awk prints the value followed by ORS "\n", so a short value keeps
 *     its trailing newline in the 16-byte reply (strncpy only pads with
 *     zeros after the copied bytes);
 *   - a missing key makes awk print nothing, fread() return 0 and the
 *     golden still replies success with the caller's 16 zero bytes.
 * A failure to run the capture helper is the golden popen error (-1) and
 * suppresses the reply.
 */
int rm_linux_sys_get_rootfs_version(rm_hal_t *hal, char *out, size_t cap)
{
    const char *argv[] = {"fw_printenv", NULL};
    char value[128];
    size_t value_len = 0u;
    rm_err_t rc;

    if (hal == NULL || out == NULL || cap == 0u) {
        return -1;
    }
    memset(out, 0, cap);
    /*
     * P0-1: parse the pipe incrementally rather than capping the whole
     * environment capture at 4 KiB.  The target key can sit behind
     * hundreds of preceding variables.
     */
    rc = rm_proc_capture_env_key(argv, "firmware_version", value,
                                 sizeof(value), &value_len, 0, 5000u,
                                 NULL);
    if (rc == RM_ERR_NOENT) {
        /*
         * Golden: awk printed nothing, fread() returned 0 and the
         * caller's 16 zero bytes are still replied successfully.
         */
        return 0;
    }
    if (rc != RM_OK) {
        return -1;
    }
    return rm_hal_format_rootfs_value(value, value_len, out, cap);
}

rm_err_t rm_linux_env_set(rm_hal_t *hal, const char *key, const char *value)
{
    const char *argv[] = {"fw_setenv", key, value, NULL};
    rm_proc_status_t status;
    rm_err_t rc;

    RM_UNUSED(hal);
    if (key == NULL || value == NULL) {
        return RM_ERR_PARAM;
    }
    memset(&status, 0, sizeof(status));
    rc = rm_proc_run(argv, 10000u, &status);
    if (rc != RM_OK) {
        return rc;
    }
    return status.exit_code == 0 ? RM_OK : RM_ERR_IO;
}

/* ------------------------------------------------------------------ */
/* Country code (golden get/set/switch_to_country_code)                */
/* ------------------------------------------------------------------ */

uint32_t rm_linux_sys_get_country_code(rm_hal_t *hal)
{
    char value[32];

    memset(value, 0, sizeof(value));
    if (rm_linux_env_get(hal, "country_code", value, sizeof(value)) !=
        RM_OK) {
        return 0u;
    }
    return (uint32_t)strtoul(value, NULL, 10);
}

uint32_t rm_linux_sys_set_country_code(rm_hal_t *hal, uint32_t code,
                                       int persist)
{
    char text[16];

    (void)snprintf(text, sizeof(text), "%u", (unsigned)code);
    if (persist == 0) {
        /* Golden persist==0 branch: write the runtime config file. */
        (void)rm_file_write_str(RM_CFG_PATH_COUNTRY_CODE, text);
        return code;
    }
    if (rm_linux_env_set(hal, "country_code", text) != RM_OK) {
        return 0u;
    }
    {
        char readback[32];

        memset(readback, 0, sizeof(readback));
        if (rm_linux_env_get(hal, "country_code", readback,
                             sizeof(readback)) != RM_OK) {
            return 0u;
        }
        return (uint32_t)strtoul(readback, NULL, 10);
    }
}

rm_err_t rm_linux_sys_switch_country_code(rm_hal_t *hal, uint32_t code)
{
    char command[256];
    const char *argv[] = {"/bin/sh", "-c", command, NULL};
    rm_proc_status_t status;
    rm_err_t rc;

    RM_UNUSED(hal);
    /*
     * Golden switch_to_country_code(): reload ath9k with
     * default_country=<code>.  The value is formatted numerically, so it
     * cannot inject shell syntax through the fixed command string.
     */
    (void)snprintf(command, sizeof(command),
                   "killall -q wpa_supplicant; killall -q udhcpc; "
                   "ifconfig wlan0 down; rmmod ath9k; rmmod ath9k_common; "
                   "rmmod ath9k_hw; rmmod ath; rmmod mac80211; "
                   "rmmod cfg80211; insmod /lib/modules/3.10.49/cfg80211; "
                   "insmod /lib/modules/3.10.49/mac80211; "
                   "insmod /lib/modules/3.10.49/ath.ko default_country=%u; "
                   "insmod /lib/modules/3.10.49/ath9k_hw.ko; "
                   "insmod /lib/modules/3.10.49/ath9k_common.ko; "
                   "insmod /lib/modules/3.10.49/ath9k.ko; "
                   "ifconfig wlan0 up",
                   (unsigned)(code & 0xffffu));
    memset(&status, 0, sizeof(status));
    rc = rm_proc_run(argv, 30000u, &status);
    if (rc != RM_OK) {
        return rc;
    }
    return status.exit_code == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_linux_random_bytes(rm_hal_t *hal, void *buf, size_t len)
{
    int fd;
    size_t done = 0;

    RM_UNUSED(hal);
    if (len > 0u && buf == NULL) {
        return RM_ERR_PARAM;
    }
    fd = open(RM_CFG_PATH_URANDOM, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        return RM_ERR_IO;
    }
    while (done < len) {
        ssize_t nread = read(fd, (uint8_t *)buf + done, len - done);

        if (nread > 0) {
            done += (size_t)nread;
            continue;
        }
        if (nread < 0 && errno == EINTR) {
            continue;
        }
        close(fd);
        return RM_ERR_IO;
    }
    close(fd);
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* Coredump management                                                 */
/* ------------------------------------------------------------------ */

static rm_err_t remove_tree(const char *path)
{
    struct stat st;

    if (lstat(path, &st) != 0) {
        return errno == ENOENT ? RM_OK : RM_ERR_IO;
    }
    if (S_ISDIR(st.st_mode)) {
        DIR *dir = opendir(path);
        struct dirent *entry;

        if (dir == NULL) {
            return RM_ERR_IO;
        }
        while ((entry = readdir(dir)) != NULL) {
            char child[RM_SYS_PATH_MAX];

            if (strcmp(entry->d_name, ".") == 0 ||
                strcmp(entry->d_name, "..") == 0) {
                continue;
            }
            if (snprintf(child, sizeof(child), "%s/%s", path,
                         entry->d_name) >= (int)sizeof(child)) {
                closedir(dir);
                return RM_ERR_NOSPC;
            }
            if (remove_tree(child) != RM_OK) {
                closedir(dir);
                return RM_ERR_IO;
            }
        }
        closedir(dir);
        return rmdir(path) == 0 ? RM_OK : RM_ERR_IO;
    }
    return unlink(path) == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_linux_coredump_clear(rm_hal_t *hal)
{
    DIR *dir;
    struct dirent *entry;
    rm_err_t rc = RM_OK;

    RM_UNUSED(hal);
    dir = opendir(RM_CFG_PATH_COREDUMP_DIR);
    if (dir == NULL) {
        return errno == ENOENT ? RM_OK : RM_ERR_IO;
    }
    while ((entry = readdir(dir)) != NULL) {
        char child[RM_SYS_PATH_MAX];

        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        if (snprintf(child, sizeof(child), "%s/%s",
                     RM_CFG_PATH_COREDUMP_DIR,
                     entry->d_name) >= (int)sizeof(child)) {
            rc = RM_ERR_NOSPC;
            break;
        }
        if (remove_tree(child) != RM_OK) {
            rc = RM_ERR_IO;
            break;
        }
    }
    closedir(dir);
    return rc;
}

rm_err_t rm_linux_coredump_info(rm_hal_t *hal, uint32_t *count,
                                uint32_t *size_mb)
{
    struct stat st;
    DIR *dir;
    struct dirent *entry;
    uint32_t files = 0u;
    uint64_t bytes = 0u;

    RM_UNUSED(hal);
    if (count == NULL || size_mb == NULL) {
        return RM_ERR_PARAM;
    }
    *count = 0u;
    *size_mb = 0u;
    if (stat(RM_CFG_PATH_COREDUMP_DIR, &st) != 0) {
        return errno == ENOENT ? RM_OK : RM_ERR_IO;
    }
    if (!S_ISDIR(st.st_mode)) {
        (void)remove_tree(RM_CFG_PATH_COREDUMP_DIR);
        return RM_OK;
    }
    dir = opendir(RM_CFG_PATH_COREDUMP_DIR);
    if (dir == NULL) {
        return RM_ERR_IO;
    }
    while ((entry = readdir(dir)) != NULL) {
        char child[RM_SYS_PATH_MAX];
        struct stat file_st;

        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0 ||
            strstr(entry->d_name, "core") == NULL) {
            continue;
        }
        if (snprintf(child, sizeof(child), "%s/%s",
                     RM_CFG_PATH_COREDUMP_DIR,
                     entry->d_name) >= (int)sizeof(child)) {
            continue;
        }
        if (stat(child, &file_st) != 0) {
            continue;
        }
        files++;
        if (file_st.st_blocks > 0) {
            bytes += (uint64_t)file_st.st_blocks * 512u;
        }
    }
    closedir(dir);
    *count = files;
    *size_mb = (uint32_t)(bytes / (1024u * 1024u));
    return RM_OK;
}

rm_err_t rm_linux_coredump_enable(rm_hal_t *hal, int enable, int persist)
{
    uint32_t count = 0u;
    uint32_t size_mb = 0u;

    /*
     * set_coredump_enable(enable, persist): when persist != 0 the golden
     * app first calls sysparam_set_coredump_enable() and then applies the
     * sysctl/script state.  The supervisor wires the sysparam half through
     * hal->coredump_persist.
     */
    if (persist != 0 && hal != NULL && hal->coredump_persist != NULL) {
        hal->coredump_persist(hal->coredump_persist_user, enable != 0);
    }
    if (!enable) {
        return rm_file_write_str(RM_CFG_PATH_CORE_PATTERN, " ");
    }

    (void)mkdir(RM_CFG_PATH_COREDUMP_DIR, 0755);
    if (rm_linux_coredump_info(hal, &count, &size_mb) != RM_OK) {
        return RM_ERR_IO;
    }
    if (count >= RM_CFG_COREDUMP_MAX_FILES) {
        return rm_file_write_str(RM_CFG_PATH_CORE_PATTERN, " ");
    }

    {
        char script[256];
        int length = snprintf(script, sizeof(script),
                              "#!/bin/sh\n"
                              "exec /bin/gzip -f - >\"%s/core%u-$1-$2.gz\"\n",
                              RM_CFG_PATH_COREDUMP_DIR,
                              (unsigned)count);

        if (length < 0 || (size_t)length >= sizeof(script)) {
            return RM_ERR_NOSPC;
        }
        if (rm_file_write_str(RM_CFG_PATH_COREDUMP_SCRIPT, script) !=
            RM_OK) {
            return RM_ERR_IO;
        }
    }
    (void)chmod(RM_CFG_PATH_COREDUMP_SCRIPT, 0755);
    return rm_file_write_str(RM_CFG_PATH_CORE_PATTERN,
                             "|/tmp/core_gz.sh %e %s");
}

rm_err_t rm_linux_coredump_free_space(rm_hal_t *hal, uint64_t *bytes)
{
    struct statfs fs;

    RM_UNUSED(hal);
    if (bytes == NULL) {
        return RM_ERR_PARAM;
    }
    if (statfs("/root", &fs) != 0) {
        return RM_ERR_IO;
    }
    *bytes = (uint64_t)fs.f_bsize * (uint64_t)fs.f_bavail;
    return RM_OK;
}

rm_err_t rm_linux_coredump_test(rm_hal_t *hal)
{
    RM_UNUSED(hal);
    /*
     * Golden coredump_test() deliberately dereferences an invalid
     * address so the kernel writes a core file.  Raising SIGSEGV keeps
     * the same controlled-dump semantics on the Linux target.
     */
    (void)raise(SIGSEGV);
    return RM_ERR;
}

void rm_linux_sys_shutdown(rm_hal_t *hal)
{
    (void)rm_linux_wifi_event_stop(hal);
}
