/*
 * rm_supervisor.c - seccomp-unotify syscall supervisor for the RoboMaster MC02
 * qemu-user harness.
 *
 * Why not LD_PRELOAD alone: qemu-mips 8.2 executes guest syscalls through its
 * own raw `syscall` instruction stubs, so preloaded libc wrappers never see
 * them.  This supervisor forks the loader, installs a seccomp USER_NOTIF
 * filter in the child, and emulates the device operations itself:
 *
 *   openat /dev/rm_oled|rm_atsha204a|rm_gpio_ir  -> ADDFD a supervisor-held
 *       backing object (memfd / FIFO) into the child
 *   read/write/ioctl on those fds                -> device semantics
 *   openat /sys/kernel/debug/rm_debugfs/reg/*    -> ADDFD seeded memfd
 *   openat /sys/class/gpio/*                     -> ADDFD seeded memfd
 *   /dev/caldata, /dev/ttyATH0|ttyGS0            -> real open + ADDFD
 *   sendto/connect to 192.168.1.2                -> rewrite to 127.0.0.1
 *   SIOCGIFHWADDR/ADDR/FLAGS/INDEX               -> synthesized wlan0 answers
 *   fstat/newfstatat/statx on device paths       -> fake chrdev metadata
 *
 * Device semantics:
 *   rm_oled      128x64 page GRAM, 'U' init, full-frame upload, SSD1306
 *                init/LOGO/backlight ioctls, PPM dump on SIGUSR1 / every N
 *   rm_atsha204a stateful ATSHA204A: command CRC16 check, per-opcode response
 *                with response CRC16, config/data/OTP zones, locks,
 *                MAC/nonce/checkmac/verify success paths
 *   rm_gpio_ir   8-byte record FIFO (fed by scripts/feed_ir.py), START/STOP
 *   debugfs/gpio in-memory attribute map
 *
 * Usage:
 *   rm_supervisor [--log F] [--ppm F] [--ir-fifo F] [--oled-every N] --
 *                 <program> [args...]
 *
 * SIGUSR1 dumps the OLED PPM; SIGTERM/INT/QUIT are forwarded to the child and
 * the supervisor exits with the child's status when it exits.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/sysmacros.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <linux/stat.h>
#include <linux/audit.h>
#include <termios.h>
#include <net/if.h>
#include <linux/if_arp.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/* ------------------------------------------------------------------ */
static int logfd_ = -1;
static int listener_ = -1;
static pid_t child_;
static int ir_fd_ = -1;
static char ppm_path_[512];
static char ir_fifo_[512];
static unsigned char mac_bytes_[6] = {0x02, 0x00, 0x5A, 0x4D, 0x43, 0x02};
static uint32_t in_addr_ = 0xC0A80103u;
static unsigned dump_every_, oled_writes_, dump_seq_;
static int have_ppm_;


enum kind { K_OLED, K_ATSHA, K_IR, K_DEBUGFS, K_GPIO, K_TTY, K_CALDATA };

struct devfd {
    struct devfd *next;
    pid_t pid;
    int fd;
    enum kind kind;
    char name[96];
};

static struct devfd *devfds_;
#define DEVFD_BASE 900
#define DEVFD_TOP  1000
static unsigned devfd_cursor;

static void logmsg(const char *fmt, ...)
{
    if (logfd_ < 0)
        return;
    char b[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    if (n > 0) {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        char pre[48];
        int p = snprintf(pre, sizeof pre, "[%lld.%03ld] ", (long long)ts.tv_sec,
                         ts.tv_nsec / 1000000);
        ssize_t r = write(logfd_, pre, p);
        r = write(logfd_, b, (size_t)n < sizeof b ? (size_t)n : sizeof b - 1);
        (void)r;
    }
}

static struct devfd *dev_find(pid_t pid, int fd)
{
    for (struct devfd *d = devfds_; d; d = d->next)
        if (d->pid == pid && d->fd == fd)
            return d;
    return NULL;
}

static struct devfd *dev_add(pid_t pid, int fd, enum kind k, const char *name)
{
    struct devfd *d = calloc(1, sizeof *d);
    if (!d)
        return NULL;
    d->pid = pid;
    d->fd = fd;
    d->kind = k;
    if (name)
        snprintf(d->name, sizeof d->name, "%s", name);
    d->next = devfds_;
    devfds_ = d;
    return d;
}

static struct devfd *dev_find(pid_t pid, int fd);

static int fd_slot_free(pid_t pid, int fd)
{
    return dev_find(pid, fd) == NULL;
}

static void dev_del(pid_t pid, int fd)
{
    for (struct devfd **pp = &devfds_; *pp; pp = &(*pp)->next)
        if ((*pp)->pid == pid && (*pp)->fd == fd) {
            struct devfd *d = *pp;
            *pp = d->next;
            free(d);
            return;
        }
}

static int ends(const char *p, const char *suf)
{
    size_t a = strlen(p), b = strlen(suf);
    return a >= b && !memcmp(p + a - b, suf, b);
}

static enum kind kind_of(const char *path)
{
    if (ends(path, "/dev/rm_oled"))      return K_OLED;
    if (ends(path, "/dev/rm_atsha204a")) return K_ATSHA;
    if (ends(path, "/dev/rm_gpio_ir"))   return K_IR;
    if (ends(path, "/dev/caldata"))      return K_CALDATA;
    if (ends(path, "/dev/ttyATH0") || ends(path, "/dev/ttyGS0")) return K_TTY;
    if (strstr(path, "/sys/kernel/debug/rm_debugfs/")) return K_DEBUGFS;
    if (strstr(path, "/sys/class/gpio/")) return K_GPIO;
    return (enum kind)-1;
}

/* ------------------------------------------------------------------ */
/* child memory                                                       */
/* ------------------------------------------------------------------ */
static ssize_t mem_read(pid_t pid, void *dst, uint64_t src, size_t n)
{
    struct iovec l = {dst, n}, r = {(void *)(uintptr_t)src, n};
    return process_vm_readv(pid, &l, 1, &r, 1, 0);
}
static ssize_t mem_write(pid_t pid, uint64_t dst, const void *src, size_t n)
{
    struct iovec l = {(void *)src, n}, r = {(void *)(uintptr_t)dst, n};
    return process_vm_writev(pid, &l, 1, &r, 1, 0);
}
static int read_str(pid_t pid, uint64_t addr, char *out, size_t cap)
{
    size_t i = 0;
    while (i + 1 < cap) {
        char c;
        if (mem_read(pid, &c, addr + i, 1) != 1)
            return -1;
        out[i++] = c;
        if (!c)
            return 0;
    }
    out[cap - 1] = 0;
    return 0;
}

/* ------------------------------------------------------------------ */
/* seccomp responses                                                  */
/* ------------------------------------------------------------------ */
static void resp_val(uint64_t id, long val)
{
    struct seccomp_notif_resp r = {0};
    r.id = id;
    r.val = val;
    if (ioctl(listener_, SECCOMP_IOCTL_NOTIF_SEND, &r) < 0)
        logmsg("notif send val: %s\n", strerror(errno));
}
static void resp_err(uint64_t id, int e)
{
    struct seccomp_notif_resp r = {0};
    r.id = id;
    r.error = -e;
    if (ioctl(listener_, SECCOMP_IOCTL_NOTIF_SEND, &r) < 0)
        logmsg("notif send err: %s\n", strerror(errno));
}
static void resp_cont(uint64_t id)
{
    struct seccomp_notif_resp r = {0};
    r.id = id;
    r.flags = SECCOMP_USER_NOTIF_FLAG_CONTINUE;
    if (ioctl(listener_, SECCOMP_IOCTL_NOTIF_SEND, &r) < 0)
        logmsg("notif send cont: %s\n", strerror(errno));
}

/* ------------------------------------------------------------------ */
/* OLED                                                               */
/* ------------------------------------------------------------------ */
static unsigned char gram_[1024];

static void ppm_dump(const char *why)
{
    if (!have_ppm_)
        return;
    const char *path = ppm_path_;
    dump_seq_++;
    int out = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0)
        return;
    char hdr[32];
    int hl = snprintf(hdr, sizeof hdr, "P6\n128 64\n255\n");
    ssize_t w = write(out, hdr, hl);
    unsigned char row[128 * 3];
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 128; x++) {
            int on = (gram_[x * 8 + (y >> 3)] >> (y & 7)) & 1;
            row[x * 3 + 0] = on ? 255 : 0;
            row[x * 3 + 1] = on ? 255 : 0;
            row[x * 3 + 2] = on ? 255 : 0;
        }
        w = write(out, row, sizeof row);
    }
    close(out);
    logmsg("oled ppm %s -> %s\n", why, path);
}

static void on_usr1(int sig)
{
    (void)sig;
    ppm_dump("SIGUSR1");
}

static int oled_logo(void)
{
    int fd = open("/lib/modules/3.10.49/rm_oled_driver.ko", O_RDONLY);
    if (fd < 0)
        return -1;
    ssize_t n = pread(fd, gram_, sizeof gram_, 0xbe0);
    close(fd);
    return n == (ssize_t)sizeof gram_ ? 0 : -1;
}

/* ------------------------------------------------------------------ */
/* ATSHA204A (same semantics as scripts/rm_devstub.c)                 */
/* ------------------------------------------------------------------ */
static unsigned char cfg_[128];
static unsigned char data_[2048];
static unsigned char otp_[64];
static unsigned char nonce_[32];
static unsigned char resp_[300];
static int resp_len;

static uint16_t crc16_atca(const unsigned char *p, int n)
{
    unsigned crc = 0;
    for (int i = 0; i < n; i++) {
        unsigned mask = 1;
        for (int k = 0; k < 8; k++) {
            unsigned cbit = crc >> 15;
            crc = (crc & 0x7fff) << 1;
            if (((mask & p[i]) != 0) != (cbit != 0))
                crc ^= 0x8005;
            mask <<= 1;
        }
    }
    return (uint16_t)crc;
}
static void fill_rand(unsigned char *p, int n)
{
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd >= 0) {
        ssize_t r = read(fd, p, (size_t)n);
        (void)r;
        close(fd);
    }
}
static void push_resp(const unsigned char *d, int n)
{
    resp_[0] = (unsigned char)(n + 3);
    if (n)
        memcpy(resp_ + 1, d, (size_t)n);
    uint16_t c = crc16_atca(resp_, n + 1);
    resp_[n + 1] = (unsigned char)c;
    resp_[n + 2] = (unsigned char)(c >> 8);
    resp_len = n + 3;
}
static void push_status(unsigned char st) { push_resp(&st, 1); }

static int atsha_cmd(const unsigned char *cmd, int len)
{
    if (len == 1 && (cmd[0] == 0x02 || cmd[0] == 0x01)) {   /* Idle / Sleep */
        logmsg("atsha op=%02x idle", cmd[0]);
        push_status(0);
        return 0;
    }
    if (len < 7) { logmsg("atsha short len=%d", len); push_status(0x01); return 0; }
    unsigned count = cmd[1];
    if (count < 7 || count + 1 > (unsigned)len) { logmsg("atsha bad count=%u len=%d", count, len); push_status(0x03); return 0; }
    uint16_t got = (uint16_t)(cmd[count - 1] | (cmd[count] << 8));
    uint16_t want = crc16_atca(cmd + 1, (int)count - 2);
    if (got != want) { logmsg("atsha bad crc got=%04x want=%04x count=%u len=%d", got, want, count, len); push_status(0x0F); return 0; }
    unsigned char op = cmd[2], p1 = cmd[3];
    uint16_t addr = (uint16_t)((cmd[4] << 8) | cmd[5]);
    const unsigned char *d = cmd + 6;
    int dlen = (int)count - 7;
    unsigned char out[128];
    logmsg("atsha op=%02x p1=%02x addr=%04x dlen=%d\n", op, p1, addr, dlen);
    switch (op) {
    case 0x02: {
        const unsigned char *zone = data_;
        int zn = (int)sizeof data_;
        if (p1 & 0x80) { zone = cfg_; zn = (int)sizeof cfg_; }
        else if (addr & 0x100) { zone = otp_; zn = (int)sizeof otp_; }
        unsigned off = (p1 & 0x80) ? addr
                     : (addr & 0x100) ? (addr & 0xff)
                     : (unsigned)((addr >> 3) * 32);
        if (off >= (unsigned)zn) { push_status(0x03); break; }
        unsigned n = (p1 & 0x80) || (addr & 0x100) ? 32u : 4u;
        if (off + n > (unsigned)zn) n = (unsigned)zn - off;
        memcpy(out, zone + off, n);
        push_resp(out, (int)n);
        break;
    }
    case 0x12:
        if (dlen >= 32 || (p1 & 0x80)) {
            if (addr < sizeof cfg_ && dlen >= 32) memcpy(cfg_ + addr, d, 32);
        } else if (addr < sizeof data_) {
            memcpy(data_ + addr, d, (size_t)(dlen < 4 ? dlen : 4));
        }
        push_status(0);
        break;
    case 0x17:
        if (p1 == 0x80) cfg_[0x16] = 0;
        else if (p1 == 0x81) cfg_[0x15] = 0;
        push_status(0);
        break;
    case 0x30: {
        static const unsigned char rev[4] = {0, 2, 3, 5};
        push_resp(rev, 4);
        break;
    }
    case 0x1b: fill_rand(out, 32); push_resp(out, 32); break;
    case 0x16:
        if ((p1 & 3) == 3) { push_status(0); break; }
        fill_rand(nonce_, sizeof nonce_);
        push_resp(nonce_, 32);
        break;
    case 0x08:
        for (int i = 0; i < 32; i++)
            out[i] = (unsigned char)((nonce_[i] * 31u + (unsigned)i * 17u) & 0xff);
        push_resp(out, 32);
        break;
    case 0x47: {
        unsigned char acc = 0;
        for (int i = 0; i < dlen; i++) acc = (unsigned char)(acc * 33 + d[i]);
        for (int i = 0; i < 32; i++) out[i] = (unsigned char)(acc + i * 7);
        push_resp(out, 32);
        break;
    }
    case 0x28: case 0x45: case 0x20: case 0x24: case 0x1c:
    case 0x40: case 0x41: case 0x43: case 0x46: case 0x01:
        push_status(0);
        break;
    default:
        logmsg("atsha unknown op %02x\n", op);
        push_status(0);
        break;
    }
    return len;
}

/* ------------------------------------------------------------------ */
/* debugfs / gpio attribute map                                       */
/* ------------------------------------------------------------------ */
struct mapent { char name[96]; char val[64]; };
static struct mapent maps_[64];
static int nmaps_;

static const char *map_get(const char *name)
{
    for (int i = 0; i < nmaps_; i++)
        if (!strcmp(maps_[i].name, name)) return maps_[i].val;
    return NULL;
}
static void map_set(const char *name, const char *val)
{
    for (int i = 0; i < nmaps_; i++)
        if (!strcmp(maps_[i].name, name)) {
            snprintf(maps_[i].val, sizeof maps_[i].val, "%s", val);
            return;
        }
    if (nmaps_ >= (int)(sizeof maps_ / sizeof maps_[0])) return;
    snprintf(maps_[nmaps_].name, sizeof maps_[0].name, "%s", name);
    snprintf(maps_[nmaps_].val, sizeof maps_[0].val, "%s", val);
    nmaps_++;
}
static const char *leaf_of(const char *path)
{
    const char *p = strstr(path, "/rm_debugfs/reg/");
    if (p) return p + strlen("/rm_debugfs/reg/");
    p = strstr(path, "/sys/class/gpio/");
    if (p) return p + strlen("/sys/class/gpio/");
    return "";
}

/* ------------------------------------------------------------------ */
/* fake stat                                                          */
/* ------------------------------------------------------------------ */
static void fake_rdev(enum kind k, dev_t *rdev, mode_t *mode)
{
    switch (k) {
    case K_OLED:  *rdev = makedev(260, 1); *mode = S_IFCHR | 0666; break;
    case K_ATSHA: *rdev = makedev(261, 1); *mode = S_IFCHR | 0666; break;
    case K_IR:    *rdev = makedev(98, 0);  *mode = S_IFCHR | 0666; break;
    case K_CALDATA: *rdev = makedev(31, 4); *mode = S_IFBLK | 0444; break;
    default: *rdev = 0; *mode = S_IFREG | 0644; break;
    }
}

/* ------------------------------------------------------------------ */
/* IR pending reads                                                   */
/* ------------------------------------------------------------------ */
struct pending {
    struct pending *next;
    uint64_t id;
    pid_t pid;
    uint64_t addr;
    size_t len;
};
static struct pending *pend_;

static int serve_pending_ir(void)
{
    int served = 0;
    while (pend_) {
        unsigned char buf[8];
        ssize_t r = read(ir_fd_, buf, sizeof buf);
        if (r <= 0)
            break;
        struct pending *p = pend_;
        pend_ = p->next;
        if (mem_write(p->pid, p->addr, buf, (size_t)r) == r)
            resp_val(p->id, r);
        else
            resp_err(p->id, EFAULT);
        logmsg("ir read %zd: %02x ...\n", r, buf[0]);
        free(p);
        served++;
    }
    return served;
}

/* ------------------------------------------------------------------ */
/* notification handling                                              */
/* ------------------------------------------------------------------ */
struct notif {
    uint64_t id;
    pid_t pid;
    int nr;
    uint64_t args[6];
};

static void handle_openat(struct notif *n)
{
    char path[512];
    char head[8] = {0};
    if (mem_read(n->pid, head, n->args[1], sizeof head) != (ssize_t)sizeof head) {
        resp_err(n->id, EFAULT);
        return;
    }
    /* cheap rejection: everything not one of our trees is continued below */
    if (memcmp(head, "/dev/rm_", 8) && memcmp(head, "/dev/tty", 8) &&
        memcmp(head, "/dev/cal", 8) && memcmp(head, "/sys/ker", 8) &&
        memcmp(head, "/sys/cla", 8)) {
        resp_cont(n->id);
        return;
    }
    if (read_str(n->pid, n->args[1], path, sizeof path) < 0) {
        resp_err(n->id, EFAULT);
        return;
    }
    int flags = (int)n->args[2];
    mode_t mode = (mode_t)n->args[3];
    enum kind k = kind_of(path);
    if ((int)k < 0) {
        resp_cont(n->id);
        return;
    }
    logmsg("open path=%s flags=%#x kind=%d\n", path, flags, (int)k);

    int src = -1;
    enum kind mk = k;
    switch (k) {
    case K_OLED:
    case K_ATSHA:
        src = memfd_create(k == K_OLED ? "oled" : "atsha", 0);
        break;
    case K_IR:
        src = dup(ir_fd_);
        break;
    case K_TTY:
        src = open(path, O_RDWR | O_NOCTTY);
        logmsg("tty open src=%d errno=%s\n", src, strerror(errno));
        break;
    case K_CALDATA:
        src = open(path, O_RDONLY);
        break;
    case K_DEBUGFS:
    case K_GPIO: {
        const char *leaf = leaf_of(path);
        const char *val = map_get(leaf);
        char dflt[64];
        if (!val) {
            if (!strcmp(leaf, "host_mode")) snprintf(dflt, sizeof dflt, "0\n");
            else if (ends(leaf, "/value")) snprintf(dflt, sizeof dflt, "1\n");
            else if (ends(leaf, "/direction")) snprintf(dflt, sizeof dflt, "in\n");
            else if (ends(leaf, "/edge")) snprintf(dflt, sizeof dflt, "none\n");
            else snprintf(dflt, sizeof dflt, "0\n");
            map_set(leaf, dflt);
            val = dflt;
        }
        src = memfd_create("map", 0);
        if (src >= 0) {
            ssize_t w = write(src, val, strlen(val));
            (void)w;
            lseek(src, 0, SEEK_SET);
        }
        break;
    }
    default:
        break;
    }
    if (src < 0) {
        resp_err(n->id, errno);
        return;
    }
    int gfd = -1;
    logmsg("addfd start pid=%d kind=%d cursor=%u\n", n->pid, (int)k, devfd_cursor);
    for (int tries = 0; tries < DEVFD_TOP - DEVFD_BASE; tries++) {
        int cand = DEVFD_BASE + (int)((devfd_cursor + (unsigned)tries) %
                                      (DEVFD_TOP - DEVFD_BASE));
        if (!fd_slot_free(n->pid, cand)) {
            logmsg("cand %d busy pid=%d\n", cand, n->pid);
            continue;
        }
        struct seccomp_notif_addfd a = {0};
        a.id = n->id;
        a.srcfd = (uint32_t)src;
        a.flags = SECCOMP_ADDFD_FLAG_SEND | SECCOMP_ADDFD_FLAG_SETFD;   /* install + reply atomically */
        a.newfd = (uint32_t)cand;
        a.newfd_flags = 0;
        int rc = ioctl(listener_, SECCOMP_IOCTL_NOTIF_ADDFD, &a);
        if (rc >= 0) {
            /* With SETFD the ioctl returns 0 and the fd is `cand`; the SEND
             * flag has already set the guest syscall return to that fd. */
            gfd = cand;
            logmsg("addfd ok pid=%d cand=%d rc=%d\n", n->pid, cand, rc);
            devfd_cursor = (unsigned)(cand - DEVFD_BASE + 1);
            break;
        }
        logmsg("addfd cand=%d failed: %s\n", cand, strerror(errno));
        if (errno != EEXIST)
            break;
    }
    close(src);
    if (gfd < 0) {
        logmsg("addfd final failed\n");
        resp_err(n->id, errno ? errno : ENOMEM);
        return;
    }
    dev_add(n->pid, gfd, mk, path);
    /* SECCOMP_ADDFD_FLAG_SEND already returned gfd to the guest */
}

static void handle_read(struct notif *n)
{
    int fd = (int)n->args[0];
    size_t len = (size_t)n->args[2];
    struct devfd *d = dev_find(n->pid, fd);
    if (!d) {
        resp_cont(n->id);
        return;
    }
    switch (d->kind) {
    case K_OLED: {
        size_t k = len > sizeof gram_ ? sizeof gram_ : len;
        if (!k) { resp_val(n->id, 0); return; }
        if (mem_write(n->pid, n->args[1], gram_, k) != (ssize_t)k)
            resp_err(n->id, EFAULT);
        else
            resp_val(n->id, (long)k);
        return;
    }
    case K_ATSHA: {
        if (!resp_len) {
            resp_err(n->id, EAGAIN);
            return;
        }
        size_t k = len > (size_t)resp_len ? (size_t)resp_len : len;
        if (mem_write(n->pid, n->args[1], resp_, k) != (ssize_t)k)
            resp_err(n->id, EFAULT);
        else {
            memmove(resp_, resp_ + k, (size_t)(resp_len - (int)k));
            resp_len -= (int)k;
            logmsg("atsha read %zu: %02x ...\n", k, resp_[0]);
            resp_val(n->id, (long)k);
        }
        return;
    }
    case K_IR: {
        unsigned char buf[8];
        ssize_t r = read(ir_fd_, buf, len > sizeof buf ? sizeof buf : len);
        if (r > 0) {
            if (mem_write(n->pid, n->args[1], buf, (size_t)r) == r) {
                logmsg("ir read %zd: %02x ...\n", r, buf[0]);
                resp_val(n->id, r);
            } else {
                resp_err(n->id, EFAULT);
            }
        } else {
            struct pending *p = calloc(1, sizeof *p);
            if (!p) { resp_err(n->id, ENOMEM); return; }
            p->id = n->id; p->pid = n->pid; p->addr = n->args[1]; p->len = len;
            p->next = pend_;
            pend_ = p;
        }
        return;
    }
    case K_DEBUGFS:
    case K_GPIO:
        resp_cont(n->id);
        return;
    default:
        resp_cont(n->id);
        return;
    }
}

static void handle_write(struct notif *n)
{
    int fd = (int)n->args[0];
    size_t len = (size_t)n->args[2];
    struct devfd *d = dev_find(n->pid, fd);
    if (!d) {
        resp_cont(n->id);
        return;
    }
    unsigned char buf[1024];
    size_t k = len > sizeof buf ? sizeof buf : len;
    if (k && mem_read(n->pid, buf, n->args[1], k) != (ssize_t)k) {
        resp_err(n->id, EFAULT);
        return;
    }
    switch (d->kind) {
    case K_OLED:
        if (len == 1 && buf[0] == 'U') {
            memset(gram_, 0xff, sizeof gram_);
            logmsg("oled init 'U'\n");
        } else {
            size_t c = k > sizeof gram_ ? sizeof gram_ : k;
            memset(gram_, 0, sizeof gram_);
            memcpy(gram_, buf, c);
            if (c >= sizeof gram_)
                logmsg("oled frame %zu B\n", c);
        }
        if (dump_every_ && ++oled_writes_ % dump_every_ == 0)
            ppm_dump("periodic");
        resp_val(n->id, (long)len);
        return;
    case K_ATSHA:
        logmsg("atsha write len=%zu head=%02x %02x %02x %02x", k, k > 0 ? buf[0] : 0,
               k > 1 ? buf[1] : 0, k > 2 ? buf[2] : 0, k > 3 ? buf[3] : 0);
        atsha_cmd(buf, (int)k);
        resp_val(n->id, (long)len);
        return;
    case K_DEBUGFS:
    case K_GPIO: {
        char val[64];
        size_t c = k > sizeof val - 1 ? sizeof val - 1 : k;
        memcpy(val, buf, c);
        val[c] = 0;
        for (size_t i = 0; i < c; i++) if (val[i] == '\n') val[i] = 0;
        map_set(d->name, val);
        logmsg("map write %s='%s'\n", d->name, val);
        resp_cont(n->id);
        return;
    }
    default:
        resp_cont(n->id);
        return;
    }
}

static void handle_ioctl(struct notif *n)
{
    int fd = (int)n->args[0];
    unsigned long req = n->args[1];
    uint64_t arg = n->args[2];
    struct devfd *d = dev_find(n->pid, fd);
    if (!d) {
        if (fd >= DEVFD_BASE)
            logmsg("ioctl unmapped pid=%d fd=%d req=%#lx\n", n->pid, fd, req);
        if (req == SIOCGIFHWADDR && arg) {
            struct ifreq ifr;
            memset(&ifr, 0, sizeof ifr);
            strncpy(ifr.ifr_name, "wlan0", IFNAMSIZ - 1);
            ifr.ifr_hwaddr.sa_family = ARPHRD_ETHER;
            memcpy(ifr.ifr_hwaddr.sa_data, mac_bytes_, 6);
            mem_write(n->pid, arg, &ifr, sizeof ifr);
            logmsg("ioctl SIOCGIFHWADDR -> %02x:%02x:%02x\n",
                   mac_bytes_[0], mac_bytes_[1], mac_bytes_[2]);
            resp_val(n->id, 0);
            return;
        }
        if (req == SIOCGIFADDR || req == SIOCGIFNETMASK || req == SIOCGIFBRDADDR) {
            struct ifreq ifr;
            memset(&ifr, 0, sizeof ifr);
            strncpy(ifr.ifr_name, "wlan0", IFNAMSIZ - 1);
            struct sockaddr_in *sin = (struct sockaddr_in *)&ifr.ifr_addr;
            sin->sin_family = AF_INET;
            if (req == SIOCGIFADDR) sin->sin_addr.s_addr = in_addr_;
            mem_write(n->pid, arg, &ifr, sizeof ifr);
            resp_val(n->id, 0);
            return;
        }
        if (req == SIOCGIFFLAGS) {
            struct ifreq ifr;
            memset(&ifr, 0, sizeof ifr);
            ifr.ifr_flags = IFF_UP | IFF_RUNNING | IFF_BROADCAST;
            mem_write(n->pid, arg, &ifr, sizeof ifr);
            resp_val(n->id, 0);
            return;
        }
        resp_cont(n->id);
        return;
    }
    logmsg("ioctl fd=%d kind=%d req=%#lx arg=%llx\n", fd, d->kind, req,
           (unsigned long long)arg);
    switch (d->kind) {
    case K_OLED:
        switch (req) {
        case 0x20006b00: memset(gram_, 0, sizeof gram_); resp_val(n->id, 0); break;
        case 0x20006b01: oled_logo(); resp_val(n->id, 0); break;
        default: resp_val(n->id, 0); break;
        }
        return;
    case K_IR:
        resp_val(n->id, 0);
        return;
    case K_ATSHA:
        if (req == 0x80046b01UL) {          /* CryptoAuth wake token */
            static const unsigned char wake[4] = {0x04, 0x11, 0x33, 0x43};
            memcpy(resp_, wake, 4);
            resp_len = 4;
        }
        resp_val(n->id, 0);
        return;
    case K_TTY: {
        char p[64];
        snprintf(p, sizeof p, "/proc/%d/fd/%d", n->pid, fd);
        int h = open(p, O_RDWR);
        struct termios tio;
        long r = -1;
        if (h >= 0)
            r = ioctl(h, req, arg ? (void *)(uintptr_t)arg : NULL);
        switch (req) {
        case 0x5402: case 0x5403: case 0x5404:      /* TCSETS* */
            if (h >= 0) close(h);
            resp_val(n->id, 0);                     /* PTY speed quirks */
            return;
        case 0x5401:                                 /* TCGETS */
            if (r != 0) {
                memset(&tio, 0, sizeof tio);
                tio.c_cflag = B38400 | CS8 | CREAD | CLOCAL;
                tio.c_cc[VMIN] = 1;
                mem_write(n->pid, arg, &tio, sizeof tio);
                if (h >= 0) close(h);
                resp_val(n->id, 0);
                return;
            }
            if (h >= 0) close(h);
            resp_val(n->id, 0);
            return;
        default:
            if (h >= 0) close(h);
            if (r < 0) resp_err(n->id, errno);
            else resp_val(n->id, r);
            return;
        }
    }
    default:
        resp_cont(n->id);
        return;
    }
}

static void handle_sendto(struct notif *n, int is_connect)
{
    uint64_t sa = is_connect ? n->args[1] : n->args[4];
    socklen_t len = (socklen_t)(is_connect ? n->args[2] : n->args[5]);
    if (!sa || len < sizeof(struct sockaddr_in)) { resp_cont(n->id); return; }
    struct sockaddr_in sin;
    if (mem_read(n->pid, &sin, sa, sizeof sin) != (ssize_t)sizeof sin) {
        resp_cont(n->id);
        return;
    }
    if (sin.sin_family != AF_INET || sin.sin_addr.s_addr != inet_addr("192.168.1.2")) {
        resp_cont(n->id);
        return;
    }
    sin.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    mem_write(n->pid, sa, &sin, sizeof sin);
    logmsg("%s -> 127.0.0.1:%u\n", is_connect ? "connect" : "sendto",
           ntohs(sin.sin_port));
    resp_cont(n->id);
}

static void handle_stat(struct notif *n, int nr)
{
    uint64_t pathaddr = 0;
    enum kind k = (enum kind)-1;
    char path[512];
    if (nr == 262) {            /* newfstatat */
        pathaddr = n->args[1];
        if (read_str(n->pid, pathaddr, path, sizeof path) == 0)
            k = kind_of(path);
    } else if (nr == 332) {     /* statx */
        pathaddr = n->args[1];
        if (read_str(n->pid, pathaddr, path, sizeof path) == 0)
            k = kind_of(path);
    } else if (nr == 5) {       /* fstat: only mapped fds */
        struct devfd *d = dev_find(n->pid, (int)n->args[0]);
        if (d) k = d->kind;
    }
    if ((int)k < 0) { resp_cont(n->id); return; }
    dev_t rdev;
    mode_t mode;
    fake_rdev(k, &rdev, &mode);
    if (nr == 332) {
        struct statx sx;
        memset(&sx, 0, sizeof sx);
        sx.stx_mask = STATX_BASIC_STATS;
        sx.stx_blksize = 4096;
        sx.stx_mode = (uint16_t)mode;
        sx.stx_rdev_major = major(rdev);
        sx.stx_rdev_minor = minor(rdev);
        sx.stx_uid = getuid();
        sx.stx_gid = getgid();
        mem_write(n->pid, n->args[4], &sx, sizeof sx);
    } else {
        struct stat st;
        memset(&st, 0, sizeof st);
        st.st_mode = mode;
        st.st_rdev = rdev;
        st.st_uid = getuid();
        st.st_gid = getgid();
        st.st_size = (k == K_CALDATA) ? 65536 : 0;
        mem_write(n->pid, n->args[2], &st, sizeof st);
    }
    logmsg("stat %s -> rdev %u:%u\n", n->nr == 5 ? "(fd)" : path,
           major(rdev), minor(rdev));
    resp_val(n->id, 0);
}

struct tidtg { pid_t tid, tgid; };
static struct tidtg tidmap_[256];
static int ntidmap_;

static pid_t tgid_of(pid_t tid)
{
    for (int i = 0; i < ntidmap_; i++)
        if (tidmap_[i].tid == tid)
            return tidmap_[i].tgid;
    char p[64], buf[512];
    snprintf(p, sizeof p, "/proc/%d/status", tid);
    int fd = open(p, O_RDONLY);
    pid_t tg = tid;
    if (fd >= 0) {
        ssize_t r = read(fd, buf, sizeof buf - 1);
        close(fd);
        if (r > 0) {
            buf[r] = 0;
            char *q = strstr(buf, "Tgid:");
            if (q)
                tg = (pid_t)strtol(q + 5, NULL, 10);
        }
    }
    if (ntidmap_ < (int)(sizeof tidmap_ / sizeof tidmap_[0])) {
        tidmap_[ntidmap_].tid = tid;
        tidmap_[ntidmap_].tgid = tg;
        ntidmap_++;
    }
    return tg;
}

static void handle(struct notif *n)
{
    n->pid = tgid_of(n->pid);
    if (getenv("RM_TRACE_ALL"))
        logmsg("nr=%d pid=%d a0=%#llx a1=%#llx a2=%#llx\n", n->nr, n->pid,
               (unsigned long long)n->args[0], (unsigned long long)n->args[1],
               (unsigned long long)n->args[2]);
    switch (n->nr) {
    case 257: handle_openat(n); break;          /* openat */
    case 0: handle_read(n); break;
    case 1: handle_write(n); break;
    case 16: handle_ioctl(n); break;
    case 3: {                                    /* close */
        struct devfd *d = dev_find(n->pid, (int)n->args[0]);
        if (d) { dev_del(n->pid, (int)n->args[0]); }
        resp_cont(n->id);
        break;
    }
    case 44: handle_sendto(n, 0); break;
    case 42: handle_sendto(n, 1); break;
    case 5: case 262: case 332: handle_stat(n, n->nr); break;
    case 21: {                                   /* access */
        char path[512];
        if (read_str(n->pid, n->args[0], path, sizeof path) == 0 &&
            (int)kind_of(path) >= 0)
            resp_val(n->id, 0);
        else
            resp_cont(n->id);
        break;
    }
    default:
        resp_cont(n->id);
        break;
    }
}

/* ------------------------------------------------------------------ */
/* startup                                                            */
/* ------------------------------------------------------------------ */
static int send_fd(int sock, int fd)
{
    struct msghdr m = {0};
    char b = 1;
    struct iovec i = {&b, 1};
    char c[CMSG_SPACE(sizeof(int))];
    m.msg_iov = &i; m.msg_iovlen = 1;
    m.msg_control = c; m.msg_controllen = sizeof c;
    struct cmsghdr *h = CMSG_FIRSTHDR(&m);
    h->cmsg_level = SOL_SOCKET;
    h->cmsg_type = SCM_RIGHTS;
    h->cmsg_len = CMSG_LEN(sizeof(int));
    memcpy(CMSG_DATA(h), &fd, sizeof fd);
    return sendmsg(sock, &m, 0);
}
static int recv_fd(int sock)
{
    struct msghdr m = {0};
    char b;
    struct iovec i = {&b, 1};
    char c[CMSG_SPACE(sizeof(int))];
    m.msg_iov = &i; m.msg_iovlen = 1;
    m.msg_control = c; m.msg_controllen = sizeof c;
    if (recvmsg(sock, &m, 0) < 0)
        return -1;
    struct cmsghdr *h = CMSG_FIRSTHDR(&m);
    int fd = -1;
    if (h)
        memcpy(&fd, CMSG_DATA(h), sizeof fd);
    return fd;
}

static int install_filter(void)
{
    enum { N_ALWAYS = 7, N_RANGE = 4 };
    static const int always[N_ALWAYS] = {
        __NR_openat, __NR_ioctl, __NR_sendto, __NR_connect,
        __NR_newfstatat, __NR_statx, __NR_access,
    };
    static const int ranged[N_RANGE] = {
        __NR_read, __NR_write, __NR_close, __NR_fstat,
    };
    struct sock_filter *p = calloc(8 + 2 * N_ALWAYS + 6 * N_RANGE + 1, sizeof *p);
    int pc = 0;
    p[pc++] = (struct sock_filter)BPF_STMT(
        BPF_LD | BPF_W | BPF_ABS, offsetof(struct seccomp_data, arch));
    p[pc++] = (struct sock_filter)BPF_JUMP(
        BPF_JMP | BPF_JEQ | BPF_K, AUDIT_ARCH_X86_64, 1, 0);
    p[pc++] = (struct sock_filter)BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW);
    p[pc++] = (struct sock_filter)BPF_STMT(
        BPF_LD | BPF_W | BPF_ABS, offsetof(struct seccomp_data, nr));
    for (int i = 0; i < N_ALWAYS; i++) {
        p[pc++] = (struct sock_filter)BPF_JUMP(
            BPF_JMP | BPF_JEQ | BPF_K, (uint32_t)always[i], 0, 1);
        p[pc++] = (struct sock_filter)BPF_STMT(BPF_RET | BPF_K,
                                               SECCOMP_RET_USER_NOTIF);
    }
    for (int i = 0; i < N_RANGE; i++) {
        /* if nr matches: fd = args[0]; fd >= TOP -> allow; fd >= BASE ->
         * notify; else allow. */
        p[pc++] = (struct sock_filter)BPF_JUMP(
            BPF_JMP | BPF_JEQ | BPF_K, (uint32_t)ranged[i], 0, 5);
        p[pc++] = (struct sock_filter)BPF_STMT(
            BPF_LD | BPF_W | BPF_ABS,
            offsetof(struct seccomp_data, args[0]));
        p[pc++] = (struct sock_filter)BPF_JUMP(BPF_JMP | BPF_JGE | BPF_K,
                                               DEVFD_TOP, 1, 0);
        p[pc++] = (struct sock_filter)BPF_JUMP(BPF_JMP | BPF_JGE | BPF_K,
                                               DEVFD_BASE, 1, 0);
        p[pc++] = (struct sock_filter)BPF_STMT(BPF_RET | BPF_K,
                                               SECCOMP_RET_ALLOW);
        p[pc++] = (struct sock_filter)BPF_STMT(BPF_RET | BPF_K,
                                               SECCOMP_RET_USER_NOTIF);
    }
    p[pc++] = (struct sock_filter)BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW);
    struct sock_fprog fp = {(unsigned short)pc, p};
    int l = syscall(SYS_seccomp, SECCOMP_SET_MODE_FILTER,
                    SECCOMP_FILTER_FLAG_NEW_LISTENER, &fp);
    free(p);
    return l;
}

static void forward(int sig)
{
    if (child_ > 0)
        kill(child_, sig);
}
static void usr1(int sig) { (void)sig; ppm_dump("SIGUSR1"); }

int main(int argc, char **argv)
{
    const char *logp = NULL;
    const char *prog = NULL;
    int i, pidx = -1;
    dump_every_ = 50;
    snprintf(ppm_path_, sizeof ppm_path_, "/out/oled.ppm");
    snprintf(ir_fifo_, sizeof ir_fifo_, "/out/rm_ir_fifo");

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--")) { prog = argv[i + 1]; pidx = i + 1; break; }
        if (!strcmp(argv[i], "--log") && i + 1 < argc) logp = argv[++i];
        else if (!strcmp(argv[i], "--ppm") && i + 1 < argc)
            snprintf(ppm_path_, sizeof ppm_path_, "%s", argv[++i]);
        else if (!strcmp(argv[i], "--ir-fifo") && i + 1 < argc)
            snprintf(ir_fifo_, sizeof ir_fifo_, "%s", argv[++i]);
        else if (!strcmp(argv[i], "--oled-every") && i + 1 < argc)
            dump_every_ = (unsigned)strtoul(argv[++i], NULL, 0);
        else { prog = argv[i]; pidx = i; break; }
    }
    if (!prog) {
        fprintf(stderr, "usage: %s [--log F] [--ppm F] [--ir-fifo F] "
                        "[--oled-every N] -- prog [args]\n", argv[0]);
        return 2;
    }
    if (logp) logfd_ = open(logp, O_WRONLY | O_CREAT | O_APPEND, 0644);
    have_ppm_ = ppm_path_[0] && ppm_path_[0] != '-';

    unlink(ir_fifo_);
    if (mkfifo(ir_fifo_, 0666) < 0)
        logmsg("mkfifo %s: %s\n", ir_fifo_, strerror(errno));
    ir_fd_ = open(ir_fifo_, O_RDWR | O_NONBLOCK);

    cfg_[0] = 1; cfg_[1] = 0x23; cfg_[2] = 0x45; cfg_[3] = 0x67;
    cfg_[4] = 0x89; cfg_[5] = 0xab; cfg_[6] = 0xcd; cfg_[7] = 0xef;
    cfg_[0x15] = 0; cfg_[0x16] = 0;

    struct sigaction sa = {0};
    sa.sa_handler = usr1;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL);
    sa.sa_handler = forward;
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);

    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) < 0) { perror("socketpair"); return 2; }
    child_ = fork();
    if (child_ == 0) {
        close(sv[0]);
        prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0);
        int l = install_filter();
        if (l < 0) { perror("seccomp"); _exit(9); }
        send_fd(sv[1], l);
        close(sv[1]);
        close(l);
        execv(prog, argv + pidx);
        perror("execv");
        _exit(10);
    }
    close(sv[1]);
    listener_ = recv_fd(sv[0]);
    close(sv[0]);
    if (listener_ < 0) { perror("recv_fd"); return 2; }
    logmsg("supervisor pid=%d child=%d listener=%d prog=%s\n",
           getpid(), child_, listener_, prog);

    if (dump_every_)
        logmsg("oled periodic dump every %u writes\n", dump_every_);

    for (;;) {
        int wst;
        pid_t wp = waitpid(child_, &wst, WNOHANG);
        if (wp == child_) {
            logmsg("child reaped by poll loop status=%d\n", wst);
            return WIFEXITED(wst) ? WEXITSTATUS(wst) : 128 + WTERMSIG(wst);
        }
        struct pollfd pfd[2] = {
            {listener_, POLLIN, 0},
            {pend_ ? ir_fd_ : -1, POLLIN, 0},
        };
        int pr = poll(pfd, 2, pend_ ? 50 : -1);
        if (pr < 0 && errno != EINTR) { logmsg("poll: %s\n", strerror(errno)); break; }
        if (pfd[1].revents & POLLIN)
            serve_pending_ir();
        if (!(pfd[0].revents & POLLIN))
            continue;
        struct seccomp_notif n = {0};
        if (ioctl(listener_, SECCOMP_IOCTL_NOTIF_RECV, &n) < 0) {
            if (errno == EINTR)
                continue;
            if (errno == ENOENT) {
                logmsg("notif recv ENOENT\n");
                int wst;
                if (waitpid(child_, &wst, WNOHANG) == child_) {
                    logmsg("child exited (queue drained)\n");
                    return WIFEXITED(wst) ? WEXITSTATUS(wst)
                                         : 128 + WTERMSIG(wst);
                }
                continue;
            }
            logmsg("notif recv: %s\n", strerror(errno));
            break;
        }
        struct notif nn = {n.id, n.pid, n.data.nr,
                           {n.data.args[0], n.data.args[1], n.data.args[2],
                            n.data.args[3], n.data.args[4], n.data.args[5]}};
        handle(&nn);
    }
    int st = 0;
    waitpid(child_, &st, 0);
    logmsg("child exited status=%d\n", st);
    return WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
}
