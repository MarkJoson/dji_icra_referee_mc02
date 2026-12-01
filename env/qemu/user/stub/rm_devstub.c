/*
 * rm_devstub.c - LD_PRELOAD device shim for the RoboMaster MC02 qemu-user
 * harness.  Compile as a host (x86-64) shared object; it is preloaded into
 * qemu-mips, whose libc performs the guest syscalls, so every guest
 * open/ioctl/read/write to the emulated device paths arrives here with a
 * host path already rooted in the sandbox.
 *
 * Emulated:
 *   /dev/rm_oled         128x64 SSD1306 page framebuffer, init/LOGO/backlight
 *                        ioctls, PPM dump on SIGUSR1 or every N writes
 *   /dev/rm_atsha204a    stateful ATSHA204A: CryptoAuth command CRC check,
 *                        per-opcode responses with response CRC16, config/
 *                        data/OTP zones, locks, nonce/MAC/checkmac/verify
 *   /dev/rm_gpio_ir      FIFO of 8-byte IR records; START/STOP ioctls logged
 *   /sys/kernel/debug/rm_debugfs/reg/*  in-memory u32-style file map
 *   /sys/class/gpio/*    class files, writable direction/edge, value=1
 *   /dev/caldata         passthrough (regular file), logged
 *   /dev/ttyATH0,GS0     passthrough, tcsetattr failure swallowed
 *   SIOCGIFHWADDR/ADDR/FLAGS/INDEX for wlan0 (host has no wlan0)
 *   sendto/connect to 192.168.1.2 -> 127.0.0.1 (host loopback capture)
 *
 * Logging: RM_STUB_LOG=<file> logs every intercepted op.  Nothing is logged
 * unless that variable is set, except fatal constructor diagnostics.
 *
 * State lives in the qemu process, one instance per guest boot; the harness
 * starts a fresh qemu per run.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <net/if.h>
#include <linux/if_arp.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/* host TCGETS2/TCSETS2 shims: <asm/termbits.h> clashes with <termios.h>,
 * so define just what we need locally. */
struct termios2 {
    tcflag_t c_iflag, c_oflag, c_cflag, c_lflag;
    cc_t c_line;
    cc_t c_cc[19];
    speed_t c_ispeed, c_ospeed;
};
#ifndef BOTHER
#define TCGETS2 0x802C542A
#define BOTHER 0x1000
#define TCSETS2 0x402C542B
#endif

/* ------------------------------------------------------------------ */
/* real libc entry points                                             */
/* ------------------------------------------------------------------ */
static int (*r_open)(const char *, int, ...);
static int (*r_open64)(const char *, int, ...);
static int (*r_openat)(int, const char *, int, ...);
static int (*r_openat64)(int, const char *, int, ...);
static int (*r_close)(int);
static ssize_t (*r_read)(int, void *, size_t);
static ssize_t (*r_write)(int, const void *, size_t);
static ssize_t (*r_pread)(int, void *, size_t, off_t);
static int (*r_ioctl)(int, unsigned long, ...);
static int (*r_fstat)(int, struct stat *);
static int (*r_fstat64)(int, struct stat64 *);
static int (*r_stat)(const char *, struct stat *);
static int (*r_lstat)(const char *, struct stat *);
static int (*r_fstatat64)(int, const char *, struct stat64 *, int);
static int (*r_access)(const char *, int);
static ssize_t (*r_sendto)(int, const void *, size_t, int, const struct sockaddr *, socklen_t);
static int (*r_connect)(int, const struct sockaddr *, socklen_t);
static mode_t (*r_umask)(mode_t);
static int (*r_mkfifo)(const char *, mode_t);
static int (*r_unlink)(const char *);

#define R(f) do { *(void **)&(f) = dlsym(RTLD_NEXT, (#f) + 2); } while (0)

/* ------------------------------------------------------------------ */
/* bookkeeping                                                        */
/* ------------------------------------------------------------------ */
enum kind {
    K_NONE = 0, K_OLED, K_ATSHA, K_IR, K_DEBUGFS, K_GPIO, K_GPIO_CTL,
    K_CALDATA, K_TTY
};

#define MAXFD 65536
struct fdent {
    enum kind kind;
    int realfd;                 /* backing memfd / fifo, or -1      */
    char name[96];              /* debugfs/gpio leaf, path suffix  */
    unsigned char gram[1024];   /* OLED GRAM                       */
    int backlight;
    unsigned char resp[300];    /* ATSHA queued response           */
    int resp_len;
    int resp_off;
    int ir_started;
};

static struct fdent *tab_[MAXFD];
static pthread_mutex_t tab_lock = PTHREAD_MUTEX_INITIALIZER;
static int logfd_ = -1;
static int anchor_ = -1;
static char ppm_path_[512];
static char ir_fifo_[512];
static char mac_bytes_[6] = {0x02, 0x00, 0x5A, 0x4D, 0x43, 0x02};
static uint32_t in_addr_ = 0xC0A80103u;   /* 192.168.1.3 */
static unsigned dump_every_;
static unsigned oled_writes_;
static unsigned dump_seq_;

static void logmsg(const char *fmt, ...)
{
    if (logfd_ < 0)
        return;
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n > 0) {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        char pre[64];
        int p = snprintf(pre, sizeof pre, "[%lld.%03ld] ", (long long)ts.tv_sec,
                         ts.tv_nsec / 1000000);
        ssize_t r = r_write(logfd_, pre, p);
        r = r_write(logfd_, buf, (size_t)n < sizeof buf ? (size_t)n : sizeof buf - 1);
        (void)r;
    }
}

static struct fdent *fd_get(int fd)
{
    if (fd < 0 || fd >= MAXFD)
        return NULL;
    return tab_[fd];
}

static int fd_put(struct fdent *e)
{
    /* memfd_create gives the lowest free fd; claim it atomically. */
    int fd = e->realfd >= 0 ? e->realfd : r_open("/dev/null", O_RDWR);
    if (fd < 0)
        return -1;
    if (fd >= MAXFD) {
        r_close(fd);
        errno = EMFILE;
        return -1;
    }
    pthread_mutex_lock(&tab_lock);
    if (tab_[fd]) {                 /* very unlikely: realfd collided */
        pthread_mutex_unlock(&tab_lock);
        r_close(fd);
        return -1;
    }
    tab_[fd] = e;
    pthread_mutex_unlock(&tab_lock);
    return fd;
}

static int ends(const char *p, const char *suf)
{
    size_t a = strlen(p), b = strlen(suf);
    return a >= b && !memcmp(p + a - b, suf, b);
}

static enum kind kind_of(const char *path)
{
    if (!path)
        return K_NONE;
    if (ends(path, "/dev/rm_oled"))       return K_OLED;
    if (ends(path, "/dev/rm_atsha204a"))  return K_ATSHA;
    if (ends(path, "/dev/rm_gpio_ir"))    return K_IR;
    if (ends(path, "/dev/caldata"))       return K_CALDATA;
    if (ends(path, "/dev/ttyATH0") || ends(path, "/dev/ttyGS0")) return K_TTY;
    if (strstr(path, "/sys/kernel/debug/rm_debugfs/")) return K_DEBUGFS;
    if (strstr(path, "/sys/class/gpio/")) {
        if (ends(path, "/export") || ends(path, "/unexport")) return K_GPIO_CTL;
        return K_GPIO;
    }
    return K_NONE;
}

/* ------------------------------------------------------------------ */
/* OLED                                                               */
/* ------------------------------------------------------------------ */
static void oled_render_ppm(int fd, const char *why)
{
    struct fdent *e = fd_get(fd);
    if (!e || e->kind != K_OLED || anchor_ < 0)
        return;
    if (!ppm_path_[0])
        return;
    const char *path = ppm_path_;
    dump_seq_++;
    int out = openat(anchor_, path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0)
        return;
    char hdr[32];
    int hl = snprintf(hdr, sizeof hdr, "P6\n128 64\n255\n");
    ssize_t w = r_write(out, hdr, hl);
    (void)w;
    /* OLED page format: byte x*8 + page, bit y&7. */
    unsigned char row[128 * 3];
    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 128; x++) {
            unsigned char b = e->gram[x * 8 + (y >> 3)];
            int on = (b >> (y & 7)) & 1;
            row[x * 3 + 0] = on ? 255 : 0;
            row[x * 3 + 1] = on ? 255 : 0;
            row[x * 3 + 2] = on ? 255 : 0;
        }
        w = r_write(out, row, sizeof row);
    }
    r_close(out);
    logmsg("oled ppm %s (%s) -> %s\n", ppm_path_, why, path);
}

static void sigusr1(int sig)
{
    (void)sig;
    for (int fd = 0; fd < MAXFD; fd++)
        if (tab_[fd] && tab_[fd]->kind == K_OLED)
            oled_render_ppm(fd, "SIGUSR1");
}

static int oled_logo(struct fdent *e)
{
    /* LOGO_BMP lives at .rodata+0 of rm_oled_driver.ko (symbol 1024 B). */
    const char *ko = "/lib/modules/3.10.49/rm_oled_driver.ko";
    int fd = r_open(ko, O_RDONLY);
    if (fd < 0)
        return -1;
    unsigned char buf[1024];
    ssize_t n = r_pread(fd, buf, sizeof buf, 0xbe0);
    r_close(fd);
    if (n != (ssize_t)sizeof buf)
        return -1;
    memcpy(e->gram, buf, sizeof buf);
    return 0;
}

/* ------------------------------------------------------------------ */
/* ATSHA204A                                                          */
/* ------------------------------------------------------------------ */
static unsigned char cfg_[128];   /* 88 real bytes + slack for 32-B reads */
static unsigned char data_[2048];
static unsigned char otp_[64];
static unsigned char nonce_[32];
static unsigned char resp_global_[300];
static int resp_global_len;

static uint16_t crc16_atca(const unsigned char *p, int n)
{
    unsigned crc = 0;
    for (int i = 0; i < n; i++) {
        unsigned mask = 1, b = p[i];
        for (int k = 0; k < 8; k++) {
            unsigned cbit = crc >> 15;
            crc = (crc & 0x7fff) << 1;
            if (((mask & b) != 0) != (cbit != 0))
                crc ^= 0x8005;
            mask <<= 1;
        }
    }
    return (uint16_t)crc;
}

static void fill_rand(unsigned char *p, int n)
{
    int fd = r_open("/dev/urandom", O_RDONLY);
    if (fd >= 0) {
        ssize_t r = r_read(fd, p, (size_t)n);
        (void)r;
        r_close(fd);
    } else {
        for (int i = 0; i < n; i++)
            p[i] = (unsigned char)(rand() >> 8);
    }
}

/* Build [count][data][crc16] response; count = data_len + 4. */
static void push_response(const unsigned char *data, int n, int *out_len)
{
    unsigned char *b = resp_global_;
    b[0] = (unsigned char)(n + 3);
    if (n)
        memcpy(b + 1, data, (size_t)n);
    uint16_t c = crc16_atca(b, n + 1);
    b[n + 1] = (unsigned char)c;
    b[n + 2] = (unsigned char)(c >> 8);
    resp_global_len = n + 3;
    if (out_len)
        *out_len = resp_global_len;
}

static void push_status(unsigned char st)
{
    unsigned char d = st;
    push_response(&d, 1, NULL);
}

static int atsha_command(const unsigned char *cmd, int len)
{
    logmsg("atsha cmd len=%d %02x %02x %02x\n", len,
           len > 0 ? cmd[0] : 0, len > 1 ? cmd[1] : 0, len > 2 ? cmd[2] : 0);
    if (len == 1 && (cmd[0] == 0x02 || cmd[0] == 0x01)) {
        push_status(0);
        return 0;
    }
    if (len < 7) {
        push_status(0x01);      /* count/parse */
        return 0;
    }
    unsigned count = cmd[1];
    if (count < 7 || count + 1 > (unsigned)len) {
        push_status(0x03);      /* count */
        return 0;
    }
    /* command CRC covers [1 .. count-1), i.e. count-2 bytes, and is stored
     * at [count-1, count]; total wire length is count+1 bytes. */
    uint16_t got = (uint16_t)(cmd[count - 1] | (cmd[count] << 8));
    uint16_t want = crc16_atca(cmd + 1, (int)count - 2);
    if (got != want) {
        push_status(0x0F);      /* CRC error */
        return 0;
    }
    unsigned char op = cmd[2];
    unsigned char p1 = cmd[3];
    uint16_t addr = (uint16_t)((cmd[4] << 8) | cmd[5]);
    const unsigned char *data = cmd + 6;
    int dlen = (int)count - 7;  /* data bytes before CRC */
    unsigned char out[128];
    int n = 0;

    logmsg("atsha op=%02x p1=%02x addr=%04x dlen=%d\n", op, p1, addr, dlen);
    switch (op) {
    case 0x02: {                /* READ */
        const unsigned char *zone = data_;
        int zn = (int)sizeof data_;
        if (p1 & 0x80) { zone = cfg_; zn = (int)sizeof cfg_; }
        else if (addr & 0x100) { zone = otp_; zn = (int)sizeof otp_; }
        unsigned off;
        if (p1 & 0x80)
            off = addr;                          /* config zone: byte offset */
        else if (addr & 0x100)
            off = addr & 0xff;                   /* OTP: byte offset        */
        else
            off = (unsigned)((addr >> 3) * 32);  /* data zone: 32-B block   */
        if (off >= (unsigned)zn) {
            push_status(0x03);
            break;
        }
        unsigned want_n = (p1 & 0x80) || (addr & 0x100) ? 32u : 4u;
        if (off + want_n > (unsigned)zn)
            want_n = (unsigned)zn - off;
        memcpy(out, zone + off, want_n);
        push_response(out, (int)want_n, &n);
        break;
    }
    case 0x12: {                /* WRITE */
        int cfg_write = dlen >= 32 || (p1 & 0x80);
        if (cfg_write) {
            if (addr < sizeof cfg_ && dlen >= 32)
                memcpy(cfg_ + addr, data, 32);
        } else {
            if (addr < sizeof data_)
                memcpy(data_ + addr, data, (size_t)(dlen < 4 ? dlen : 4));
        }
        push_status(0);
        break;
    }
    case 0x17:                  /* LOCK */
        if (p1 == 0x80) cfg_[0x16] = 0x00;
        else if (p1 == 0x81) cfg_[0x15] = 0x00;
        else if ((p1 & 0x02) && ((p1 >> 2) & 0x3f) < 16) cfg_[0x15] = 0x00;
        push_status(0);
        break;
    case 0x30: {                /* INFO */
        static const unsigned char rev[4] = {0x00, 0x02, 0x03, 0x05};
        memcpy(out, rev, 4);
        push_response(out, 4, &n);
        break;
    }
    case 0x1b: {                /* RANDOM */
        fill_rand(out, 32);
        push_response(out, 32, &n);
        break;
    }
    case 0x16: {                /* NONCE */
        if ((p1 & 3) == 3) {
            push_status(0);
            break;
        }
        fill_rand(nonce_, sizeof nonce_);
        if (dlen >= 20)
            memcpy(out, nonce_, 32);
        else
            memcpy(out, nonce_, 32);
        push_response(out, 32, &n);
        break;
    }
    case 0x08: {                /* MAC: pseudo-MAC over nonce+challenge */
        for (int i = 0; i < 32; i++) {
            unsigned t = nonce_[i];
            if (i < dlen)
                t ^= data[i];
            out[i] = (unsigned char)((t * 31u + (unsigned)i * 17u) & 0xff);
        }
        push_response(out, 32, &n);
        break;
    }
    case 0x47: {                /* SHA: pseudo digest over input */
        unsigned char acc = 0;
        for (int i = 0; i < dlen; i++)
            acc = (unsigned char)(acc * 33 + data[i]);
        for (int i = 0; i < 32; i++)
            out[i] = (unsigned char)(acc + i * 7);
        push_response(out, 32, &n);
        break;
    }
    case 0x28:                  /* CHECKMAC */
    case 0x45:                  /* VERIFY (extern/MAC/validate) */
    case 0x20:                  /* UpdateExtra */
    case 0x24:                  /* Counter */
    case 0x1c:                  /* DeriveKey */
    case 0x40:                  /* GenKey */
    case 0x41:                  /* Sign */
    case 0x43:                  /* ECDH */
    case 0x46:                  /* PrivWrite */
    case 0x01:                  /* Pause */
        push_status(0);
        break;
    default:
        logmsg("atsha unknown op %02x\n", op);
        push_status(0);
        break;
    }
    return n;
}

/* ------------------------------------------------------------------ */
/* debugfs / gpio maps                                                */
/* ------------------------------------------------------------------ */
struct mapent { char name[96]; char val[64]; };
static struct mapent maps_[64];
static int nmaps_;
static pthread_mutex_t map_lock = PTHREAD_MUTEX_INITIALIZER;

static const char *map_get(const char *name)
{
    pthread_mutex_lock(&map_lock);
    for (int i = 0; i < nmaps_; i++)
        if (!strcmp(maps_[i].name, name)) {
            pthread_mutex_unlock(&map_lock);
            return maps_[i].val;
        }
    pthread_mutex_unlock(&map_lock);
    return NULL;
}

static void map_set(const char *name, const char *val)
{
    pthread_mutex_lock(&map_lock);
    for (int i = 0; i < nmaps_; i++)
        if (!strcmp(maps_[i].name, name)) {
            snprintf(maps_[i].val, sizeof maps_[i].val, "%s", val);
            pthread_mutex_unlock(&map_lock);
            return;
        }
    if (nmaps_ >= (int)(sizeof maps_ / sizeof maps_[0])) {
        pthread_mutex_unlock(&map_lock);
        return;
    }
    snprintf(maps_[nmaps_].name, sizeof maps_[0].name, "%s", name);
    snprintf(maps_[nmaps_].val, sizeof maps_[0].val, "%s", val);
    nmaps_++;
    pthread_mutex_unlock(&map_lock);
}

/* leaf below /rm_debugfs/reg/ or /sys/class/gpio/gpioN/attr */
static const char *leaf_of(const char *path, enum kind k)
{
    if (k == K_DEBUGFS) {
        const char *p = strstr(path, "/rm_debugfs/reg/");
        return p ? p + strlen("/rm_debugfs/reg/") : "";
    }
    if (k == K_GPIO) {
        const char *p = strstr(path, "/sys/class/gpio/");
        return p ? p + strlen("/sys/class/gpio/") : "";
    }
    return "";
}

static int map_open(const char *path, enum kind k, int flags)
{
    (void)flags;
    const char *leaf = leaf_of(path, k);
    char nm[96];
    snprintf(nm, sizeof nm, "%s", leaf);
    const char *val = map_get(nm);
    char dflt[64];
    if (!val) {
        if (!strcmp(nm, "host_mode"))
            snprintf(dflt, sizeof dflt, "0\n");
        else if (ends(nm, "/value"))
            snprintf(dflt, sizeof dflt, "1\n");
        else if (ends(nm, "/direction"))
            snprintf(dflt, sizeof dflt, "in\n");
        else if (ends(nm, "/edge"))
            snprintf(dflt, sizeof dflt, "none\n");
        else
            snprintf(dflt, sizeof dflt, "0\n");
        val = dflt;
        map_set(nm, val);
    }
    int mfd = memfd_create(nm[0] ? nm : "stubmap", 0);
    if (mfd < 0)
        return -1;
    size_t vl = strlen(val);
    ssize_t w = r_write(mfd, val, vl);
    (void)w;
    lseek(mfd, 0, SEEK_SET);
    struct fdent *e = calloc(1, sizeof *e);
    if (!e) { r_close(mfd); errno = ENOMEM; return -1; }
    e->kind = k;
    e->realfd = mfd;
    snprintf(e->name, sizeof e->name, "%s", nm);
    return fd_put(e);
}

/* ------------------------------------------------------------------ */
/* open wrappers                                                      */
/* ------------------------------------------------------------------ */
static int stub_open_common(int dirfd, const char *path, int flags, mode_t mode,
                            int is_at, int is64)
{
    enum kind k = kind_of(path);
    if (k == K_NONE) {
        if (is_at)
            return is64 ? r_openat64(dirfd, path, flags, mode)
                        : r_openat(dirfd, path, flags, mode);
        return is64 ? r_open64(path, flags, mode) : r_open(path, flags, mode);
    }
    logmsg("open%s path=%s flags=%#x kind=%d\n", is_at ? "at" : "", path, flags, k);

    switch (k) {
    case K_OLED: {
        int mfd = memfd_create("oled", 0);
        if (mfd < 0) return -1;
        struct fdent *e = calloc(1, sizeof *e);
        if (!e) { r_close(mfd); errno = ENOMEM; return -1; }
        e->kind = K_OLED; e->realfd = mfd; e->backlight = 1;
        memset(e->gram, 0, sizeof e->gram);
        return fd_put(e);
    }
    case K_ATSHA: {
        int mfd = memfd_create("atsha", 0);
        if (mfd < 0) return -1;
        struct fdent *e = calloc(1, sizeof *e);
        if (!e) { r_close(mfd); errno = ENOMEM; return -1; }
        e->kind = K_ATSHA; e->realfd = mfd;
        return fd_put(e);
    }
    case K_IR: {
        int rfd = r_open(ir_fifo_[0] ? ir_fifo_ : "/out/rm_ir_fifo", O_RDWR);
        if (rfd < 0) return -1;
        struct fdent *e = calloc(1, sizeof *e);
        if (!e) { r_close(rfd); errno = ENOMEM; return -1; }
        e->kind = K_IR; e->realfd = rfd;
        return fd_put(e);
    }
    case K_DEBUGFS:
    case K_GPIO:
        return map_open(path, k, flags);
    case K_GPIO_CTL: {
        int mfd = memfd_create("gpioctl", 0);
        if (mfd < 0) return -1;
        struct fdent *e = calloc(1, sizeof *e);
        if (!e) { r_close(mfd); errno = ENOMEM; return -1; }
        e->kind = K_GPIO_CTL; e->realfd = mfd;
        return fd_put(e);
    }
    case K_CALDATA:
    case K_TTY: {
        int rfd = is_at ? r_openat(dirfd, path, flags, mode) : r_open(path, flags, mode);
        if (rfd < 0) return rfd;
        struct fdent *e = calloc(1, sizeof *e);
        if (!e) { r_close(rfd); errno = ENOMEM; return -1; }
        e->kind = k; e->realfd = rfd;
        snprintf(e->name, sizeof e->name, "%s", path);
        return fd_put(e);
    }
    default:
        return r_open(path, flags, mode);
    }
}

int open(const char *path, int flags, ...)
{
    mode_t mode = 0;
    if (flags & O_CREAT) { va_list ap; va_start(ap, flags); mode = va_arg(ap, mode_t); va_end(ap); }
    return stub_open_common(AT_FDCWD, path, flags, mode, 0, 0);
}
int open64(const char *path, int flags, ...)
{
    mode_t mode = 0;
    if (flags & O_CREAT) { va_list ap; va_start(ap, flags); mode = va_arg(ap, mode_t); va_end(ap); }
    return stub_open_common(AT_FDCWD, path, flags, mode, 0, 1);
}
int openat(int dirfd, const char *path, int flags, ...)
{
    mode_t mode = 0;
    if (flags & O_CREAT) { va_list ap; va_start(ap, flags); mode = va_arg(ap, mode_t); va_end(ap); }
    return stub_open_common(dirfd, path, flags, mode, 1, 0);
}
int openat64(int dirfd, const char *path, int flags, ...)
{
    mode_t mode = 0;
    if (flags & O_CREAT) { va_list ap; va_start(ap, flags); mode = va_arg(ap, mode_t); va_end(ap); }
    return stub_open_common(dirfd, path, flags, mode, 1, 1);
}

int close(int fd)
{
    struct fdent *e = fd_get(fd);
    if (!e) return r_close(fd);
    logmsg("close %d kind=%d\n", fd, e->kind);
    pthread_mutex_lock(&tab_lock);
    tab_[fd] = NULL;
    pthread_mutex_unlock(&tab_lock);
    if (e->realfd >= 0 && e->realfd != fd)
        r_close(e->realfd);
    int r = r_close(fd);
    free(e);
    return r;
}

/* ------------------------------------------------------------------ */
/* read/write                                                         */
/* ------------------------------------------------------------------ */
static ssize_t stub_read(struct fdent *e, void *buf, size_t n)
{
    switch (e->kind) {
    case K_OLED: {
        size_t k = n > sizeof e->gram ? sizeof e->gram : n;
        memcpy(buf, e->gram, k);
        return (ssize_t)k;
    }
    case K_ATSHA: {
        if (!resp_global_len) {
            for (int i = 0; i < 50 && !resp_global_len; i++)
                usleep(1000);
            if (!resp_global_len) { errno = EAGAIN; return -1; }
        }
        size_t k = n > (size_t)resp_global_len ? (size_t)resp_global_len : n;
        memcpy(buf, resp_global_, k);
        memmove(resp_global_, resp_global_ + k, (size_t)(resp_global_len - (int)k));
        resp_global_len -= (int)k;
        logmsg("atsha read %zu: %02x %02x\n", k,
               k ? ((unsigned char *)buf)[0] : 0, k > 1 ? ((unsigned char *)buf)[1] : 0);
        return (ssize_t)k;
    }
    case K_IR: {
        ssize_t r = r_read(e->realfd, buf, n);
        if (r > 0) {
            char hx[3 * 16 + 1]; int o = 0;
            for (ssize_t i = 0; i < r && i < 16; i++)
                o += snprintf(hx + o, sizeof hx - (size_t)o, "%02x", ((unsigned char *)buf)[i]);
            logmsg("ir read %zd: %s\n", r, hx);
        }
        return r;
    }
    case K_DEBUGFS:
    case K_GPIO:
    case K_GPIO_CTL:
        return r_read(e->realfd, buf, n);
    default:
        return r_read(e->realfd >= 0 ? e->realfd : -1, buf, n);
    }
}

static ssize_t stub_write(struct fdent *e, const void *buf, size_t n)
{
    switch (e->kind) {
    case K_OLED: {
        const unsigned char *b = buf;
        if (n == 1 && b[0] == 'U') {
            memset(e->gram, 0xff, sizeof e->gram);
            logmsg("oled init 'U'\n");
        } else {
            size_t k = n > sizeof e->gram ? sizeof e->gram : n;
            memset(e->gram, 0, sizeof e->gram);
            memcpy(e->gram, b, k);
            if (k >= sizeof e->gram)
                logmsg("oled frame %zu B\n", k);
        }
        if (dump_every_ && ++oled_writes_ % dump_every_ == 0)
            oled_render_ppm(e->realfd >= 0 ? e->realfd : -1, "periodic");
        return (ssize_t)n;
    }
    case K_ATSHA: {
        int r = atsha_command(buf, (int)n);
        (void)r;
        return (ssize_t)n;
    }
    case K_DEBUGFS:
    case K_GPIO:
    case K_GPIO_CTL: {
        ssize_t r = r_write(e->realfd, buf, n);
        if (r > 0) {
            char val[64];
            size_t k = n > sizeof val - 1 ? sizeof val - 1 : n;
            memcpy(val, buf, k); val[k] = 0;
            for (size_t i = 0; i < k; i++) if (val[i] == '\n') val[i] = 0;
            map_set(e->name, val);
            logmsg("map write %s='%s'\n", e->name, val);
        }
        return r;
    }
    default:
        return r_write(e->realfd >= 0 ? e->realfd : -1, buf, n);
    }
}

ssize_t read(int fd, void *buf, size_t n)
{
    struct fdent *e = fd_get(fd);
    return e ? stub_read(e, buf, n) : r_read(fd, buf, n);
}
ssize_t write(int fd, const void *buf, size_t n)
{
    struct fdent *e = fd_get(fd);
    return e ? stub_write(e, buf, n) : r_write(fd, buf, n);
}

/* ------------------------------------------------------------------ */
/* ioctl                                                              */
/* ------------------------------------------------------------------ */
static void fill_ifreq_mac(struct ifreq *ifr)
{
    memset(ifr, 0, sizeof *ifr);
    strncpy(ifr->ifr_name, "wlan0", IFNAMSIZ - 1);
    ifr->ifr_hwaddr.sa_family = ARPHRD_ETHER;
    memcpy(ifr->ifr_hwaddr.sa_data, mac_bytes_, 6);
}

int ioctl(int fd, unsigned long req, ...)
{
    va_list ap;
    va_start(ap, req);
    void *arg = va_arg(ap, void *);
    va_end(ap);
    struct fdent *e = fd_get(fd);

    if (logfd_ >= 0 && fd >= 900)
        logmsg("LIBC ioctl fd=%d req=%#lx\n", fd, req);
    if (req == SIOCGIFHWADDR && arg) {
        fill_ifreq_mac((struct ifreq *)arg);
        logmsg("ioctl SIOCGIFHWADDR fd=%d -> mac\n", fd);
        return 0;
    }
    if ((req == SIOCGIFADDR || req == SIOCGIFNETMASK || req == SIOCGIFBRDADDR ||
         req == SIOCGIFDSTADDR) && arg) {
        struct ifreq *ifr = arg;
        strncpy(ifr->ifr_name, "wlan0", IFNAMSIZ - 1);
        struct sockaddr_in *sin = (struct sockaddr_in *)&ifr->ifr_addr;
        memset(sin, 0, sizeof *sin);
        sin->sin_family = AF_INET;
        if (req == SIOCGIFADDR) sin->sin_addr.s_addr = in_addr_;
        logmsg("ioctl ifaddr req=%#lx -> 192.168.1.3\n", req);
        return 0;
    }
    if (req == SIOCGIFFLAGS && arg) {
        struct ifreq *ifr = arg;
        strncpy(ifr->ifr_name, "wlan0", IFNAMSIZ - 1);
        ifr->ifr_flags = IFF_UP | IFF_RUNNING | IFF_BROADCAST;
        return 0;
    }
    if (req == SIOCGIFINDEX && arg) {
        ((struct ifreq *)arg)->ifr_ifindex = 3;
        return 0;
    }

    if (!e)
        return r_ioctl(fd, req, arg);

    logmsg("ioctl fd=%d kind=%d req=%#lx arg=%p\n", fd, e->kind, req, arg);
    switch (e->kind) {
    case K_OLED:
        switch (req) {
        case 0x20006b00: memset(e->gram, 0, sizeof e->gram); return 0;
        case 0x20006b01: oled_logo(e); return 0;
        case 0x20006b02: e->backlight = 1; return 0;
        case 0x20006b03: e->backlight = 0; return 0;
        default: return 0;
        }
    case K_IR:
        if (req == 0x20005300) { e->ir_started = 1; return 0; }
        if (req == 0x20005301) { e->ir_started = 0; return 0; }
        return 0;
    case K_ATSHA:
        if (req == 0x80046b01) {           /* wake token */
            static const unsigned char tok[4] = {0x04, 0x11, 0x33, 0x43};
            memcpy(resp_global_, tok, 4);
            resp_global_len = 4;
            logmsg("atsha wake token queued\n");
            return 0;
        }
        return 0;
    case K_TTY: {
        struct termios tio;
        long r;
        switch (req) {
        case TCGETS:
            r = r_ioctl(fd, req, arg);
            if (r == 0) return 0;
            memset(&tio, 0, sizeof tio);
            tio.c_cflag = B38400 | CS8 | CREAD | CLOCAL;
            tio.c_cc[VMIN] = 1;
            memcpy(arg, &tio, sizeof tio);
            return 0;
        case TCGETS2: {
            struct termios2 t2;
            r = r_ioctl(fd, req, arg);
            if (r == 0) return 0;
            memset(&t2, 0, sizeof t2);
            t2.c_cflag = BOTHER | CS8 | CREAD | CLOCAL;
            t2.c_ospeed = 38400; t2.c_ispeed = 38400;
            t2.c_cc[VMIN] = 1;
            memcpy(arg, &t2, sizeof t2);
            return 0;
        }
        case TCSETS: case TCSETS2: case TCSETSW: case TCSETSF:
            r = r_ioctl(fd, req, arg);
            return r == 0 ? 0 : 0;      /* PTY speed quirks: always ok */
        case TCFLSH:
            r = r_ioctl(fd, req, arg);
            return 0;
        default:
            return r_ioctl(fd, req, arg);
        }
    }
    default:
        return r_ioctl(fd, req, arg);
    }
}

/* ------------------------------------------------------------------ */
/* stat / access                                                      */
/* ------------------------------------------------------------------ */
static void fake_stat(struct stat *st, enum kind k)
{
    memset(st, 0, sizeof *st);
    st->st_uid = getuid();
    st->st_gid = getgid();
    switch (k) {
    case K_OLED:  st->st_mode = S_IFCHR | 0666; st->st_rdev = makedev(260, 1); break;
    case K_ATSHA: st->st_mode = S_IFCHR | 0666; st->st_rdev = makedev(261, 1); break;
    case K_IR:    st->st_mode = S_IFCHR | 0666; st->st_rdev = makedev(98, 0);  break;
    case K_CALDATA: st->st_mode = S_IFBLK | 0444; st->st_rdev = makedev(31, 4);
                    st->st_size = 65536; break;
    default: st->st_mode = S_IFREG | 0644; st->st_size = 32; break;
    }
}

static void fake_stat64(struct stat64 *st, enum kind k)
{
    struct stat s;
    fake_stat(&s, k);
    memset(st, 0, sizeof *st);
    st->st_mode = s.st_mode; st->st_rdev = s.st_rdev; st->st_size = s.st_size;
    st->st_uid = s.st_uid; st->st_gid = s.st_gid;
}

int fstat(int fd, struct stat *st)
{
    struct fdent *e = fd_get(fd);
    if (!e) return r_fstat(fd, st);
    fake_stat(st, e->kind);
    return 0;
}
int fstat64(int fd, struct stat64 *st)
{
    struct fdent *e = fd_get(fd);
    if (!e) return r_fstat64(fd, st);
    fake_stat64(st, e->kind);
    return 0;
}
int stat(const char *path, struct stat *st)
{
    enum kind k = kind_of(path);
    if (k == K_NONE) return r_stat(path, st);
    fake_stat(st, k);
    return 0;
}
int lstat(const char *path, struct stat *st)
{
    enum kind k = kind_of(path);
    if (k == K_NONE) return r_lstat(path, st);
    fake_stat(st, k);
    return 0;
}
int fstatat64(int dirfd, const char *path, struct stat64 *st, int flags)
{
    enum kind k = kind_of(path);
    if (k == K_NONE) return r_fstatat64(dirfd, path, st, flags);
    fake_stat64(st, k);
    return 0;
}
int stat64(const char *path, struct stat64 *st)
{
    enum kind k = kind_of(path);
    if (k == K_NONE) {
        /* fall back through the unversioned call with a temp struct */
        static int (*r_stat64)(const char *, struct stat64 *);
        if (!r_stat64) r_stat64 = dlsym(RTLD_NEXT, "stat64");
        return r_stat64 ? r_stat64(path, st) : -1;
    }
    fake_stat64(st, k);
    return 0;
}
int lstat64(const char *path, struct stat64 *st)
{
    enum kind k = kind_of(path);
    if (k == K_NONE) {
        static int (*r_lstat64)(const char *, struct stat64 *);
        if (!r_lstat64) r_lstat64 = dlsym(RTLD_NEXT, "lstat64");
        return r_lstat64 ? r_lstat64(path, st) : -1;
    }
    fake_stat64(st, k);
    return 0;
}
int access(const char *path, int mode)
{
    (void)mode;
    if (kind_of(path) != K_NONE) return 0;
    return r_access(path, mode);
}

/* ------------------------------------------------------------------ */
/* network address rewrite to host loopback                           */
/* ------------------------------------------------------------------ */
static int rewrite_dst(const struct sockaddr *sa, socklen_t len,
                       struct sockaddr_storage *ss)
{
    if (!sa || len < sizeof(struct sockaddr_in) || sa->sa_family != AF_INET)
        return 0;
    const struct sockaddr_in *in = (const struct sockaddr_in *)sa;
    if (in->sin_addr.s_addr != inet_addr("192.168.1.2"))
        return 0;
    memcpy(ss, sa, len < sizeof *ss ? len : sizeof *ss);
    ((struct sockaddr_in *)ss)->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    return 1;
}

ssize_t sendto(int fd, const void *buf, size_t n, int flags,
               const struct sockaddr *sa, socklen_t len)
{
    struct sockaddr_storage ss;
    if (rewrite_dst(sa, len, &ss)) {
        logmsg("sendto fd=%d ->127.0.0.1:%u len=%zu\n", fd,
               ntohs(((struct sockaddr_in *)&ss)->sin_port), n);
        return r_sendto(fd, buf, n, flags, (struct sockaddr *)&ss, len);
    }
    return r_sendto(fd, buf, n, flags, sa, len);
}

int connect(int fd, const struct sockaddr *sa, socklen_t len)
{
    struct sockaddr_storage ss;
    if (rewrite_dst(sa, len, &ss)) {
        logmsg("connect fd=%d ->127.0.0.1:%u\n", fd,
               ntohs(((struct sockaddr_in *)&ss)->sin_port));
        return r_connect(fd, (struct sockaddr *)&ss, len);
    }
    return r_connect(fd, sa, len);
}

/* ------------------------------------------------------------------ */
/* constructor                                                        */
/* ------------------------------------------------------------------ */
static void mark(const char *m) {
    long n = (long)strlen(m);
    register long rax __asm__("rax") = 1, rdi __asm__("rdi") = 2, rsi __asm__("rsi") = (long)m, rdx __asm__("rdx") = n;
    __asm__ volatile("syscall" : "+r"(rax) : "r"(rdi), "r"(rsi), "r"(rdx) : "rcx", "r11", "memory");
}

__attribute__((constructor)) static void stub_init(void)
{
    mark("stub:c0\n");
    R(r_open); R(r_open64); R(r_openat); R(r_openat64); R(r_close);
    R(r_read); R(r_write); R(r_pread); R(r_ioctl); R(r_fstat); R(r_fstat64);
    R(r_stat); R(r_lstat); R(r_fstatat64); R(r_access); R(r_sendto);
    R(r_connect); R(r_umask); R(r_mkfifo); R(r_unlink);
    mark("stub:c1\n");

    mark("stub:c2\n");
    mark("stub:c2a\n");
    const char *logp = getenv("RM_STUB_LOG");
    mark("stub:c2b\n");
    if (logp && *logp)
        logfd_ = (int)syscall(SYS_openat, AT_FDCWD, logp, O_WRONLY | O_CREAT | O_APPEND, 0644);
    mark("stub:c2c\n");
    mark(r_open ? "stub:ropen-nonnull\n" : "stub:ropen-NULL\n");
    mark((void*)r_open == (void*)&open ? "stub:ropen-self\n" : "stub:ropen-other\n");
    mark("stub:c3\n");

    const char *ppm = getenv("RM_OLED_PPM");
    snprintf(ppm_path_, sizeof ppm_path_, "%s", ppm && *ppm ? ppm : "/out/oled.ppm");
    const char *e = getenv("RM_OLED_DUMP_EVERY");
    if (e && *e) dump_every_ = (unsigned)strtoul(e, NULL, 0);

    snprintf(ir_fifo_, sizeof ir_fifo_, "%s",
             getenv("RM_IR_FIFO") && *getenv("RM_IR_FIFO") ? getenv("RM_IR_FIFO")
                                                            : "/out/rm_ir_fifo");
    mark("stub:c4\n");
    if (ir_fifo_[0]) {
        r_unlink(ir_fifo_);
        if (r_mkfifo(ir_fifo_, 0666) < 0 && errno != EEXIST)
            logmsg("mkfifo %s: %s\n", ir_fifo_, strerror(errno));
    }

    const char *mac = getenv("RM_STUB_MAC");
    if (mac) {
        unsigned m[6];
        if (sscanf(mac, "%x:%x:%x:%x:%x:%x", &m[0], &m[1], &m[2], &m[3], &m[4], &m[5]) == 6)
            for (int i = 0; i < 6; i++) mac_bytes_[i] = (char)m[i];
    }
    const char *ip = getenv("RM_STUB_IP");
    if (ip) in_addr_ = inet_addr(ip);

    anchor_ = r_open(".", O_DIRECTORY | O_RDONLY);
    mark("stub:c5\n");

    /* ATSHA power-on state: real serial, config/data zones locked. */
    cfg_[0] = 0x01; cfg_[1] = 0x23; cfg_[2] = 0x45; cfg_[3] = 0x67;
    cfg_[4] = 0x89; cfg_[5] = 0xab; cfg_[6] = 0xcd; cfg_[7] = 0xef;
    cfg_[0x15] = 0x00; cfg_[0x16] = 0x00;

    struct sigaction sa = {0};
    sa.sa_handler = sigusr1;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL);

    logmsg("stub init pid=%d ppm=%s ir=%s\n", getpid(), ppm_path_, ir_fifo_);
    mark("stub:c6\n");
}
