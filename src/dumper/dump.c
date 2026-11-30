/* MC02 rootfs dumper: connect Wi-Fi (RMDump) and stream RMD1 to the PC,
 * fall back to /dev/ttyGS0.  Restores /usr/bin/wifiapp from the backup the
 * update.sh saved before installing this binary.
 *
 * Wire: "RMD1" + records (u16 pathlen, u16 mode, u32 size, path, data) + "END".
 * For S_IFCHR/S_IFBLK the data is one u32 rdev in new_encode_dev layout.
 * Only the standard C library is used; build statically.
 */
#define _GNU_SOURCE
#include <arpa/inet.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#define PORT 60010
static unsigned file_cap = 4u * 1024u * 1024u;
static unsigned total_cap = 128u * 1024u * 1024u;
#define MAX_WALK_DEPTH 32

static FILE *logf;
static void logmsg(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    if (logf) {
        va_start(ap, fmt);
        vfprintf(logf, fmt, ap);
        va_end(ap);
        fputc('\n', logf);
        fflush(logf);
    }
}

static unsigned enc_dev(unsigned maj, unsigned min)
{
    return (min & 0xff) | ((maj & 0xfff) << 8) | (((min >> 8) & 0xfff) << 20) |
           (((maj >> 12) & 0xfff) << 24);
}

static int run(const char *fmt, ...)
{
    char cmd[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(cmd, sizeof cmd, fmt, ap);
    va_end(ap);
    logmsg("$ %s", cmd);
    int rc = system(cmd);
    return WIFEXITED(rc) ? WEXITSTATUS(rc) : -1;
}

static int connect_pc(void)
{
    const char *hosts[4];
    const char *override = getenv("RMD_HOST");
    int n = 0;
    if (override && *override) {
        hosts[n++] = override;
        if (getenv("RMD_ONLY_HOST"))
            goto single;
    }
    hosts[n++] = "192.168.1.2";
    hosts[n++] = "192.168.1.4";
    hosts[n++] = "192.168.1.1";
single:
    for (int i = 0; i < n; i++) {
        int fd = socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0)
            continue;
        struct sockaddr_in sa;
        memset(&sa, 0, sizeof sa);
        sa.sin_family = AF_INET;
        sa.sin_port = htons(PORT);
        if (inet_pton(AF_INET, hosts[i], &sa.sin_addr) != 1) {
            close(fd);
            continue;
        }
        int rc = connect(fd, (struct sockaddr *)&sa, sizeof sa);
        if (rc == 0) {
            struct timeval tv = {10, 0};
            setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
            logmsg("connected %s:%d", hosts[i], PORT);
            return fd;
        }
        close(fd);
        logmsg("connect %s:%d failed: %s", hosts[i], PORT, strerror(errno));
    }
    return -1;
}

static const char *pc_ip(void)
{
    return getenv("RMD_HOST") ? getenv("RMD_HOST") : "192.168.1.2";
}

/* Coexist mode: the original wifiapp keeps running; only (re)connect Wi-Fi
 * when the current association already fails. */
static int net_ok(void)
{
    const char *pc = pc_ip();
    for (int i = 0; i < 15; i++) {
        if (run("ping -c1 -W1 %s >/dev/null 2>&1", pc) == 0)
            return 1;
        sleep(1);
    }
    return 0;
}

static int wifi_up(void)
{
    const char *ssid = getenv("RMD_SSID") ? getenv("RMD_SSID") : "RMDump";
    const char *psk = getenv("RMD_PSK") ? getenv("RMD_PSK") : "rmdump12345678";
    const char *pc = pc_ip();
    run("killall -q wpa_supplicant; killall -q udhcpc; ifconfig wlan0 down");
    run("rmmod ath9k; rmmod ath9k_common; rmmod ath9k_hw; rmmod ath; "
        "rmmod mac80211; rmmod cfg80211");
    run("insmod /lib/modules/3.10.49/cfg80211; insmod /lib/modules/3.10.49/mac80211; "
        "insmod /lib/modules/3.10.49/ath.ko default_country=1; "
        "insmod /lib/modules/3.10.49/ath9k_hw.ko; "
        "insmod /lib/modules/3.10.49/ath9k_common.ko; insmod /lib/modules/3.10.49/ath9k.ko");
    run("ifconfig wlan0 up");
    FILE *f = fopen("/tmp/RM-wpa.conf", "w");
    if (!f) {
        logmsg("open RM-wpa.conf: %s", strerror(errno));
        return -1;
    }
    fprintf(f, "network={\n scan_ssid=1\n key_mgmt=WPA-PSK\n proto=RSN WPA\n"
               " pairwise=CCMP TKIP\n ssid=\"%s\"\n psk=\"%s\"\n}\n", ssid, psk);
    fclose(f);
    run("wpa_supplicant -B -D nl80211 -i wlan0 -c /tmp/RM-wpa.conf");
    /* Link-layer association needs a moment; the station address is static,
       so configure it before probing the PC (ping without an IP cannot work). */
    sleep(1);
    run("ifconfig wlan0 192.168.1.50 netmask 255.255.255.0");
    int ok = 0;
    for (int i = 0; i < 30; i++) {
        if (run("ping -c1 -W1 %s >/dev/null 2>&1", pc) == 0) {
            ok = 1;
            break;
        }
        sleep(1);
    }
    if (!ok) {
        logmsg("ping %s failed", pc);
        return -1;
    }
    return 0;
}

struct sink {
    int fd;
    unsigned total;
    int stopped;
};

static int write_full(int fd, const void *buf, size_t n)
{
    const char *p = buf;
    while (n) {
        ssize_t w = write(fd, p, n);
        if (w < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        p += w;
        n -= (size_t)w;
    }
    return 0;
}

static int send_record(struct sink *s, const char *rel, unsigned mode,
                       const void *data, unsigned size)
{
    unsigned char h[8];
    unsigned pl = (unsigned)strlen(rel);
    h[0] = pl >> 8; h[1] = pl;
    h[2] = mode >> 8; h[3] = mode;
    h[4] = size >> 24; h[5] = size >> 16; h[6] = size >> 8; h[7] = size;
    if (write_full(s->fd, h, 8) || write_full(s->fd, rel, pl))
        return -1;
    if (size && write_full(s->fd, data, size))
        return -1;
    return 0;
}

static int send_file(struct sink *s, const char *rel, const char *full,
                     const struct stat *st)
{
    unsigned size = st->st_size > (off_t)file_cap ? file_cap : (unsigned)st->st_size;
    if (s->total + size > total_cap) {
        logmsg("total cap reached, stopping");
        s->stopped = 1;
        return 0;
    }
    int fd = open(full, O_RDONLY);
    if (fd < 0) {
        logmsg("skip %s: %s", rel, strerror(errno));
        return 0;
    }
    unsigned char h[8];
    unsigned pl = (unsigned)strlen(rel);
    h[0] = pl >> 8; h[1] = pl;
    h[2] = (st->st_mode & 0xffff) >> 8; h[3] = st->st_mode & 0xff;
    h[4] = size >> 24; h[5] = size >> 16; h[6] = size >> 8; h[7] = size;
    if (write_full(s->fd, h, 8) || write_full(s->fd, rel, pl)) {
        close(fd);
        return -1;
    }
    unsigned left = size;
    char buf[8192];
    while (left) {
        size_t want = left > sizeof buf ? sizeof buf : left;
        ssize_t r = read(fd, buf, want);
        if (r < 0) {
            if (errno == EINTR)
                continue;
            r = 0;
        }
        if (r == 0)
            break;
        if (write_full(s->fd, buf, (size_t)r)) {
            close(fd);
            return -1;
        }
        left -= (unsigned)r;
    }
    close(fd);
    s->total += size - left;
    if (left)
        logmsg("short read %s (%u left)", rel, left);
    return 0;
}

static int walk(struct sink *s, const char *full, const char *rel, int depth)
{
    if (s->stopped || depth > MAX_WALK_DEPTH)
        return 0;
    DIR *d = opendir(full);
    if (!d) {
        logmsg("opendir %s: %s", full, strerror(errno));
        return 0;
    }
    struct dirent *de;
    while (!s->stopped && (de = readdir(d))) {
        if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, ".."))
            continue;
        char cfull[1024], crel[1024];
        snprintf(cfull, sizeof cfull, "%s/%s", full, de->d_name);
        snprintf(crel, sizeof crel, "%s/%s", rel, de->d_name);
        if (!strcmp(crel, "proc") || !strcmp(crel, "sys") || !strcmp(crel, "tmp"))
            continue;
        struct stat st;
        if (lstat(cfull, &st))
            continue;
        if (S_ISDIR(st.st_mode)) {
            if (send_record(s, crel, (unsigned)st.st_mode, NULL, 0))
                return -1;
            walk(s, cfull, crel, depth + 1);
        } else if (S_ISLNK(st.st_mode)) {
            char tgt[1024];
            ssize_t n = readlink(cfull, tgt, sizeof tgt - 1);
            if (n < 0)
                continue;
            tgt[n] = 0;
            if (send_record(s, crel, (unsigned)st.st_mode, tgt, (unsigned)n))
                return -1;
        } else if (S_ISREG(st.st_mode)) {
            if (send_file(s, crel, cfull, &st))
                return -1;
        } else if (S_ISFIFO(st.st_mode)) {
            if (send_record(s, crel, (unsigned)st.st_mode, NULL, 0))
                return -1;
        } else if (S_ISCHR(st.st_mode) || S_ISBLK(st.st_mode)) {
            unsigned rdev = enc_dev(major(st.st_rdev), minor(st.st_rdev));
            if (send_record(s, crel, (unsigned)st.st_mode, &rdev, 4))
                return -1;
        }
    }
    closedir(d);
    return 0;
}

/* keep config/libs/modules ahead of bulky /usr */

static int read_full(int fd, void *buf, size_t n)
{
    char *p = buf;
    while (n) {
        ssize_t r = read(fd, p, n);
        if (r < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (r == 0)
            return -1;
        p += r;
        n -= (size_t)r;
    }
    return 0;
}

static int line_out(int fd, const char *fmt, ...)
{
    char b[1200];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    if (n < 0)
        return -1;
    if (n > (int)sizeof b - 1)
        n = sizeof b - 1;
    return write_full(fd, b, (size_t)n);
}

static int restore_done;
static int coexist;
static void restore(void);

/* One command channel (TCP 60011 or the serial fallback).  Line protocol:
 *   TOKEN <tok>                      (TCP only, first line)
 *   sh <command>                     run via popen, output + "DONE <rc>"
 *   put <abs-path> <size>            then raw bytes, answer OK/ERR
 *   get <abs-path>                   answer "OK <size>" + raw or ERR
 *   restore [noreboot]               put the original wifiapp back
 *   reboot
 *   quit
 * Idle timeout (TCP) and EOF trigger the same safety restore.
 */
static int shell_run(int fd, int serial, int idle_sec)
{
    char line[1024];
    const char *tok = getenv("RMD_TOKEN") ? getenv("RMD_TOKEN") : "rmdump-shell";
    if (!serial) {
        line_out(fd, "AUTH\n");
        int n = 0;
        while (n < (int)sizeof line - 1) {
            char c;
            if (read(fd, &c, 1) != 1 || c == '\n')
                break;
            line[n++] = c;
        }
        line[n] = 0;
        if (strncmp(line, "TOKEN ", 6) || strcmp(line + 6, tok)) {
            line_out(fd, "ERR bad token\n");
            return 0;
        }
        line_out(fd, "OK\n");
    }
    for (;;) {
        int got = 0, n = 0;
        for (;;) {
            if (!serial && idle_sec > 0) {
                fd_set r;
                FD_ZERO(&r);
                FD_SET(fd, &r);
                struct timeval tv = {idle_sec, 0};
                int sr = select(fd + 1, &r, NULL, NULL, &tv);
                if (sr == 0) {
                    line_out(fd, "IDLE\n");
                    return 1;
                }
                if (sr < 0 && errno == EINTR)
                    continue;
            }
            char c;
            ssize_t r = read(fd, &c, 1);
            if (r <= 0)
                return 1;
            got = 1;
            if (c == '\n')
                break;
            if (n < (int)sizeof line - 1)
                line[n++] = c;
        }
        line[n] = 0;
        if (!got || !strcmp(line, "quit"))
            return 0;
        if (!strncmp(line, "sh ", 3)) {
            FILE *pp = popen(line + 3, "r");
            if (!pp) {
                line_out(fd, "ERR popen: %s\n", strerror(errno));
                continue;
            }
            char b[512];
            size_t r;
            while ((r = fread(b, 1, sizeof b, pp)) > 0)
                write_full(fd, b, r);
            int rc = pclose(pp);
            line_out(fd, "\nDONE %d\n", WIFEXITED(rc) ? WEXITSTATUS(rc) : -1);
        } else if (!strncmp(line, "put ", 4)) {
            char path[1024];
            unsigned size;
            if (sscanf(line + 4, "%1023s %u", path, &size) != 2) {
                line_out(fd, "ERR usage: put path size\n");
                continue;
            }
            int out = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (out < 0) {
                line_out(fd, "ERR open: %s\n", strerror(errno));
                continue;
            }
            unsigned left = size;
            char b[8192];
            int ok = 1;
            while (left) {
                size_t want = left > sizeof b ? sizeof b : left;
                if (read_full(fd, b, want)) { ok = 0; break; }
                if (write_full(out, b, want)) { ok = 0; break; }
                left -= want;
            }
            close(out);
            line_out(fd, ok ? "OK\n" : "ERR short data\n");
        } else if (!strncmp(line, "get ", 4)) {
            char path[1024];
            if (sscanf(line + 4, "%1023s", path) != 1) {
                line_out(fd, "ERR usage: get path\n");
                continue;
            }
            struct stat st;
            int in = open(path, O_RDONLY);
            if (in < 0 || fstat(in, &st) || !S_ISREG(st.st_mode)) {
                if (in >= 0)
                    close(in);
                line_out(fd, "ERR open\n");
                continue;
            }
            line_out(fd, "OK %u\n", (unsigned)st.st_size);
            char b[8192];
            ssize_t r;
            while ((r = read(in, b, sizeof b)) > 0)
                write_full(fd, b, (size_t)r);
            close(in);
        } else if (!strcmp(line, "restore") || !strncmp(line, "restore ", 8)) {
            restore();
            restore_done = 1;
            line_out(fd, "OK restored\n");
            run("sync");
            if (strncmp(line, "restore n", 9) && !getenv("RMD_NO_REBOOT"))
                run("reboot");
        } else if (!strcmp(line, "uninstall")) {
            run("rm -f /usr/bin/rmdump");
            run("if [ -f /etc/init.d/S99rmdump ]; then rm -f /etc/init.d/S99rmdump; fi");
            run("if [ -f /etc/rc.local ]; then sed -i '/rmdump/d' /etc/rc.local; fi");
            restore_done = 1;
            line_out(fd, "OK uninstalled\n");
        } else if (!strcmp(line, "reboot")) {
            line_out(fd, "OK rebooting\n");
            run("sync");
            run("reboot");
        } else if (!strcmp(line, "help")) {
            line_out(fd, "sh|put|get|restore [noreboot]|uninstall|reboot|quit\n");
        } else {
            line_out(fd, "ERR unknown\n");
        }
    }
}


static int shell_server(int port)
{
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0)
        return -1;
    int one = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);
    if (bind(s, (struct sockaddr *)&sa, sizeof sa) || listen(s, 1)) {
        close(s);
        return -1;
    }
    logmsg("shell listening on :%d", port);
    for (;;) {
        fd_set r;
        FD_ZERO(&r);
        FD_SET(s, &r);
        struct timeval tv = {coexist ? 300 : 120, 0};
        int sr = select(s + 1, &r, NULL, NULL, &tv);
        if (sr == 0) {
            logmsg("no shell client, restoring");
            close(s);
            return 0;
        }
        if (sr < 0 && errno == EINTR)
            continue;
        int c = accept(s, NULL, NULL);
        if (c < 0)
            continue;
        logmsg("shell client connected");
        int idle = shell_run(c, 0, coexist ? 300 : 600);
        close(c);
        logmsg("shell client gone");
        if (idle) {
            close(s);
            return 0;
        }
    }
}

static const char *roots[] = { "etc", "lib", "bin", "sbin", "usr",
                               "root", "var", "dev", "boot", NULL };

static int dump_all(int fd)
{
    struct sink s = { fd, 0, 0 };
    const char *pfx = getenv("RMD_ROOT") ? getenv("RMD_ROOT") : "";
    if (write_full(fd, "RMD1", 4))
        return -1;
    for (int i = 0; roots[i] && !s.stopped; i++) {
        char full[1024];
        snprintf(full, sizeof full, "%s/%s", pfx, roots[i]);
        struct stat st;
        snprintf(full, sizeof full, "%s/%s", pfx, roots[i]);
        if (lstat(full, &st) || !S_ISDIR(st.st_mode))
            continue;
        if (send_record(&s, roots[i], (unsigned)st.st_mode, NULL, 0))
            return -1;
        if (walk(&s, full, roots[i], 0))
            return -1;
    }
    if (write_full(fd, "END", 3))
        return -1;
    logmsg("dump done: %u bytes in dump", s.total);
    return 0;
}

static void restore(void)
{
    if (getenv("RMD_SKIP_RESTORE"))
        return;
    if (access("/tmp/wifiapp.orig", R_OK)) {
        logmsg("no /tmp/wifiapp.orig backup, leaving current app");
        return;
    }
    run("cp /tmp/wifiapp.orig /usr/bin/wifiapp && chmod +x /usr/bin/wifiapp");
    if (!access("/tmp/wifiapp.orig.md5", R_OK))
        run("cp /tmp/wifiapp.orig.md5 /etc/robomaster/config/appmd5");
    else
        run("md5sum /usr/bin/wifiapp | awk '{print $1}' > /etc/robomaster/config/appmd5");
    run("sync");
    logmsg("original wifiapp restored");
    if (!getenv("RMD_NO_REBOOT")) {
        logmsg("rebooting");
        run("reboot");
    }
}

int main(void)
{
    logf = fopen("/tmp/rmd.log", "w");
    coexist = getenv("RMD_COEXIST") != NULL;
    logmsg("RMDump dumper start%s", coexist ? " (coexist)" : "");
    if (getenv("RMD_MAX_FILE"))
        file_cap = (unsigned)strtoul(getenv("RMD_MAX_FILE"), NULL, 0);
    if (getenv("RMD_MAX_TOTAL"))
        total_cap = (unsigned)strtoul(getenv("RMD_MAX_TOTAL"), NULL, 0);
    if (!getenv("RMD_NOWIFI")) {
        if (!(coexist && net_ok())) {
            if (wifi_up())
                logmsg("wifi setup not ready, will still try direct connect");
        } else {
            logmsg("existing wifi link OK, keep wpa/app untouched");
        }
    }
    int fd = -1, serial = 0;
    int attempts = coexist ? 30 : 3;
    for (int attempt = 0; attempt < attempts && fd < 0; attempt++) {
        fd = connect_pc();
        if (fd < 0)
            sleep(2);
    }
    int app_stopped = 0;
    if (fd < 0) {
        logmsg("TCP failed, falling back to serial");
        if (coexist) {
            /* wifiapp keeps ttyGS0 open for its USB protocol and would eat our
               bytes; freeze it (no unbind, fd stays open) and resume after. */
            run("killall -STOP wifiapp");
            app_stopped = 1;
            sleep(1);
        }
        const char *ser = getenv("RMD_SERIAL") ? getenv("RMD_SERIAL") : "/dev/ttyGS0";
        fd = open(ser, O_RDWR | O_NOCTTY);
        if (fd >= 0) {
            struct termios tio;
            if (tcgetattr(fd, &tio) == 0) {
                cfmakeraw(&tio);
                tcsetattr(fd, TCSANOW, &tio);
            }
        }
        if (fd < 0)
            fd = open("/dev/console", O_RDWR | O_NOCTTY);
        serial = fd >= 0;
        if (fd < 0) {
            logmsg("no serial sink: %s", strerror(errno));
            if (app_stopped)
                run("killall -CONT wifiapp");
            restore();
            return 1;
        }
    }
    dump_all(fd);
    if (!serial) {
        close(fd);
        fd = -1;
    }
    sleep(1);
    if (!getenv("RMD_NO_SHELL")) {
        if (serial) {
            logmsg("serial shell; idle/EOF restores");
            shell_run(fd, 1, 0);
        } else if (shell_server(60011) == 0) {
            /* idle timeout */
        } else {
            logmsg("shell server failed, restoring immediately");
        }
    }
    if (fd >= 0)
        close(fd);
    if (app_stopped) {
        run("killall -CONT wifiapp");
        logmsg("wifiapp resumed");
    }
    if (!coexist) {
        restore();
    } else {
        logmsg("coexist: leaving original wifiapp untouched");
    }
    logmsg("RMDump dumper done");
    return 0;
}
