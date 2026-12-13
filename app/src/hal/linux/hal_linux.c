/*
 * RM MC02 v2 - Linux HAL front-end: serial, UDP, UNIX IPC, remote log.
 */
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <termios.h>
#include <unistd.h>

#include "hal_linux_internal.h"
#include "rm/osal/osal.h"
#include "rm/osal/proc_exec.h"

/* Definitions implemented in hal_linux_devs.c / hal_linux_sys.c. */
rm_err_t rm_linux_oled_open(rm_hal_t *hal, rm_hal_oled_t **out);
rm_err_t rm_linux_oled_write_frame(rm_hal_oled_t *oled,
                                   const uint8_t frame[RM_CFG_OLED_FRAME_SIZE]);
rm_err_t rm_linux_oled_read_frame(rm_hal_oled_t *oled,
                                  uint8_t frame[RM_CFG_OLED_FRAME_SIZE]);
rm_err_t rm_linux_oled_ioctl(rm_hal_oled_t *oled, uint32_t cmd);
rm_err_t rm_linux_oled_close(rm_hal_oled_t *oled);
rm_err_t rm_linux_oled_enable(rm_hal_t *hal);
rm_err_t rm_linux_oled_disable(rm_hal_t *hal);

rm_err_t rm_linux_atsha_open(rm_hal_t *hal, rm_hal_atsha_t **out);
rm_err_t rm_linux_atsha_wake(rm_hal_atsha_t *atsha);
ssize_t rm_linux_atsha_read(rm_hal_atsha_t *atsha, void *buf, size_t len);
ssize_t rm_linux_atsha_write(rm_hal_atsha_t *atsha, const void *buf,
                             size_t len);
rm_err_t rm_linux_atsha_close(rm_hal_atsha_t *atsha);

rm_err_t rm_linux_ir_open(rm_hal_t *hal, rm_hal_ir_t **out);
rm_err_t rm_linux_ir_start(rm_hal_ir_t *ir);
rm_err_t rm_linux_ir_stop(rm_hal_ir_t *ir);
ssize_t rm_linux_ir_read(rm_hal_ir_t *ir, void *record, size_t len);
rm_err_t rm_linux_ir_close(rm_hal_ir_t *ir);

rm_err_t rm_linux_gpio_export(rm_hal_t *hal, unsigned pin);
rm_err_t rm_linux_gpio_unexport(rm_hal_t *hal, unsigned pin);
rm_err_t rm_linux_gpio_direction(rm_hal_t *hal, unsigned pin, int out);
rm_err_t rm_linux_gpio_write(rm_hal_t *hal, unsigned pin, int value);
int rm_linux_gpio_read(rm_hal_t *hal, unsigned pin);
rm_err_t rm_linux_gpio_edge(rm_hal_t *hal, unsigned pin, int mode);

rm_err_t rm_linux_wifi_get_ip(rm_hal_t *hal, uint8_t ip[4]);
rm_err_t rm_linux_wifi_set_ip(rm_hal_t *hal, const char *ip_or_null);
rm_err_t rm_linux_wifi_set_ip_dhcp(rm_hal_t *hal,
                                   const char *hostname_or_null);
rm_err_t rm_linux_wifi_get_mac(rm_hal_t *hal, uint8_t mac[6]);
rm_err_t rm_linux_wifi_set_mac(rm_hal_t *hal, const char *mac, int persist);
rm_err_t rm_linux_wifi_scan(rm_hal_t *hal, char *out, size_t cap,
                            size_t *out_len);
rm_err_t rm_linux_wifi_connect(rm_hal_t *hal, const char *ssid,
                               const char *psk, int scan_ssid);
rm_err_t rm_linux_wifi_event_start(rm_hal_t *hal);
int rm_linux_wifi_event_read(rm_hal_t *hal, char *line, size_t cap);
rm_err_t rm_linux_wifi_event_stop(rm_hal_t *hal);

rm_err_t rm_linux_ntp_start(rm_hal_t *hal, uint32_t main_ip,
                            uint32_t backup_ip);
rm_err_t rm_linux_ntp_stop(rm_hal_t *hal);
rm_err_t rm_linux_ntp_is_running(rm_hal_t *hal, uint32_t main_ip,
                                 uint32_t backup_ip, int *running);

rm_err_t rm_linux_env_get(rm_hal_t *hal, const char *key, char *buf,
                          size_t cap);
int rm_linux_sys_get_rootfs_version(rm_hal_t *hal, char *out, size_t cap);
uint32_t rm_linux_sys_get_country_code(rm_hal_t *hal);
uint32_t rm_linux_sys_set_country_code(rm_hal_t *hal, uint32_t code,
                                       int persist);
rm_err_t rm_linux_sys_switch_country_code(rm_hal_t *hal, uint32_t code);
rm_err_t rm_linux_env_set(rm_hal_t *hal, const char *key, const char *value);
rm_err_t rm_linux_random_bytes(rm_hal_t *hal, void *buf, size_t len);
rm_err_t rm_linux_coredump_enable(rm_hal_t *hal, int enable, int persist);
rm_err_t rm_linux_coredump_clear(rm_hal_t *hal);
rm_err_t rm_linux_coredump_test(rm_hal_t *hal);
rm_err_t rm_linux_coredump_info(rm_hal_t *hal, uint32_t *count,
                                uint32_t *size_mb);
rm_err_t rm_linux_coredump_free_space(rm_hal_t *hal, uint64_t *bytes);

static rm_linux_ctx_t *linux_ctx(rm_hal_t *hal)
{
    return (rm_linux_ctx_t *)hal->ctx;
}

static void rm_linux_destroy(rm_hal_t *hal);

/* ------------------------------------------------------------------ */
/* Serial                                                              */
/* ------------------------------------------------------------------ */

static int baud_to_speed(uint32_t baud, speed_t *out)
{
    switch (baud) {
    case 9600u:
        *out = B9600;
        return 0;
    case 19200u:
        *out = B19200;
        return 0;
    case 38400u:
        *out = B38400;
        return 0;
    case 57600u:
        *out = B57600;
        return 0;
    case 115200u:
        *out = B115200;
        return 0;
    case 230400u:
        *out = B230400;
        return 0;
    case 460800u:
        *out = B460800;
        return 0;
    case 921600u:
        *out = B921600;
        return 0;
    case 1000000u:
        *out = B1000000;
        return 0;
    case 1152000u:
        *out = B1152000;
        return 0;
#ifdef B1500000
    case 1500000u:
        *out = B1500000;
        return 0;
#endif
#ifdef B2000000
    case 2000000u:
        *out = B2000000;
        return 0;
#endif
    default:
        return -1;
    }
}

rm_err_t rm_linux_serial_setup(int fd, uint32_t baud, uint8_t data_bits,
                               char parity, uint8_t stop_bits)
{
    struct termios tio;
    speed_t speed;
    int lower;

    if (baud_to_speed(baud, &speed) != 0) {
        return RM_ERR_NOTSUP;
    }
    if (tcgetattr(fd, &tio) != 0) {
        return RM_ERR_IO;
    }

    tio.c_iflag &= (tcflag_t)~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR |
                               IGNCR | ICRNL | IXON | IXOFF | IXANY);
    tio.c_oflag &= (tcflag_t)~OPOST;
    tio.c_lflag &= (tcflag_t)~(ECHO | ECHONL | ICANON | ISIG | IEXTEN);
    tio.c_cflag &= (tcflag_t)~(CSIZE | PARENB | CSTOPB);
#ifdef CRTSCTS
    tio.c_cflag &= (tcflag_t)~CRTSCTS;
#endif
    tio.c_cflag |= (tcflag_t)(CREAD | CLOCAL);

    if (data_bits == 7u) {
        tio.c_cflag |= CS7;
    } else if (data_bits == 8u) {
        tio.c_cflag |= CS8;
    } else {
        return RM_ERR_PARAM;
    }

    lower = (parity >= 'a' && parity <= 'z') ? parity - ('a' - 'A') : parity;
    if (lower == 'N') {
        tio.c_cflag &= (tcflag_t)~PARENB;
    } else if (lower == 'E' || lower == 'O') {
        tio.c_iflag |= (tcflag_t)(INPCK | ISTRIP);
        tio.c_cflag |= PARENB;
        if (lower == 'O') {
            tio.c_cflag |= PARODD;
        } else {
            tio.c_cflag &= (tcflag_t)~PARODD;
        }
    } else {
        return RM_ERR_PARAM;
    }

    if (stop_bits == 1u) {
        tio.c_cflag &= (tcflag_t)~CSTOPB;
    } else if (stop_bits == 2u) {
        tio.c_cflag |= CSTOPB;
    } else {
        return RM_ERR_PARAM;
    }

    tio.c_cc[VMIN] = 0;
    tio.c_cc[VTIME] = 0;
    if (cfsetispeed(&tio, speed) != 0 ||
        cfsetospeed(&tio, speed) != 0) {
        return RM_ERR_IO;
    }
    (void)tcflush(fd, TCIFLUSH);
    /* TCSETS is the Linux name for TCSANOW (0x540e on MIPS); uClibc only
     * exposes the POSIX spelling. */
    if (tcsetattr(fd, TCSANOW, &tio) != 0) {
        return RM_ERR_IO;
    }
    return RM_OK;
}

static rm_err_t rm_linux_serial_open(rm_hal_t *hal, rm_serial_id_t id,
                                     uint32_t baud, uint8_t data_bits,
                                     char parity, uint8_t stop_bits,
                                     rm_hal_serial_t **out)
{
    rm_linux_ctx_t *ctx;
    rm_hal_serial_t *serial;
    const char *path;

    if (hal == NULL || out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    if (id == RM_SERIAL_UART1) {
        path = RM_CFG_PATH_UART1;
    } else if (id == RM_SERIAL_USB) {
        path = RM_CFG_PATH_USB_SERIAL;
    } else {
        return RM_ERR_PARAM;
    }
    serial = (rm_hal_serial_t *)calloc(1u, sizeof(*serial));
    if (serial == NULL) {
        return RM_ERR_NOMEM;
    }
    serial->fd = open(path, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (serial->fd < 0) {
        rm_err_t result = errno == ENOENT ? RM_ERR_NOENT : RM_ERR_IO;

        free(serial);
        return result;
    }
    if (rm_linux_serial_setup(serial->fd, baud, data_bits, parity,
                              stop_bits) != RM_OK) {
        close(serial->fd);
        free(serial);
        return RM_ERR_IO;
    }
    serial->hal = hal;
    serial->id = id;
    ctx = linux_ctx(hal);
    serial->next = ctx->serials;
    ctx->serials = serial;
    *out = serial;
    return RM_OK;
}

static ssize_t rm_linux_serial_read(rm_hal_serial_t *serial, void *buf,
                                    size_t len)
{
    if (serial == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return read(serial->fd, buf, len);
}

static ssize_t rm_linux_serial_write(rm_hal_serial_t *serial, const void *buf,
                                     size_t len)
{
    if (serial == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return write(serial->fd, buf, len);
}

static int rm_linux_serial_fd(rm_hal_serial_t *serial)
{
    return serial == NULL ? -1 : serial->fd;
}

static rm_err_t rm_linux_serial_close(rm_hal_serial_t *serial)
{
    rm_linux_ctx_t *ctx;
    rm_hal_serial_t **slot;

    if (serial == NULL) {
        return RM_ERR_PARAM;
    }
    ctx = linux_ctx(serial->hal);
    slot = &ctx->serials;
    while (*slot != NULL) {
        if (*slot == serial) {
            *slot = serial->next;
            break;
        }
        slot = &(*slot)->next;
    }
    if (close(serial->fd) != 0) {
        free(serial);
        return RM_ERR_IO;
    }
    free(serial);
    return RM_OK;
}

static rm_err_t rm_linux_usb_pool_count(rm_hal_t *hal, int *count)
{
    char buffer[256];
    size_t length = 0;
    const char *key;
    const char *p;
    long value;

    (void)hal;
    if (count == NULL) {
        return RM_ERR_PARAM;
    }
    if (rm_file_read(RM_CFG_PATH_USB_POOLS, buffer, sizeof(buffer) - 1u,
                     &length) != RM_OK) {
        return RM_ERR_IO;
    }
    buffer[length] = '\0';
    key = strstr(buffer, RM_CFG_USB_POOL_KEY);
    if (key == NULL) {
        return RM_ERR_NOENT;
    }
    p = key + strlen(RM_CFG_USB_POOL_KEY);
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    value = strtol(p, NULL, 10);
    if (value < 0 || value > 0x7fffffffL) {
        return RM_ERR_PROTOCOL;
    }
    *count = (int)value;
    return RM_OK;
}

static rm_err_t rm_linux_usb_reset(rm_hal_t *hal)
{
    rm_linux_ctx_t *ctx;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    ctx = linux_ctx(hal);
    ctx->usb_reset_count++;
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* UDP                                                                 */
/* ------------------------------------------------------------------ */

typedef struct udp_role_config {
    int bind_local;
    uint16_t local_port;
    uint32_t peer_ip;
    uint16_t peer_port;
} udp_role_config_t;

static const udp_role_config_t k_udp_roles[4] = {
    {1, (uint16_t)RM_CFG_UDP_SERVER_PORT, RM_CFG_PEER_IP,
     (uint16_t)RM_CFG_UDP_SERVER_PEER_PORT},
    {1, (uint16_t)RM_CFG_UDP_RMTOOL_PORT, RM_CFG_PEER_IP,
     (uint16_t)RM_CFG_UDP_RMTOOL_PEER_PORT},
    {0, 0u, RM_CFG_PEER_IP, (uint16_t)RM_CFG_UDP_LOG_TEXT_PORT},
    {0, 0u, RM_CFG_LOG_BINARY_IP, (uint16_t)RM_CFG_UDP_LOG_BINARY_PORT}
};

static void linux_net_tune(void)
{
    (void)rm_file_write_str(RM_CFG_PATH_SYSCTL_CORE_RMEM_DEFAULT,
                            RM_CFG_SYSCTL_SOCK_MEM_VALUE);
    (void)rm_file_write_str(RM_CFG_PATH_SYSCTL_CORE_WMEM_DEFAULT,
                            RM_CFG_SYSCTL_SOCK_MEM_VALUE);
    (void)rm_file_write_str(RM_CFG_PATH_SYSCTL_CORE_RMEM_MAX,
                            RM_CFG_SYSCTL_SOCK_MEM_VALUE);
    (void)rm_file_write_str(RM_CFG_PATH_SYSCTL_CORE_WMEM_MAX,
                            RM_CFG_SYSCTL_SOCK_MEM_VALUE);
    (void)rm_file_write_str(RM_CFG_PATH_SYSCTL_UDP_MEM,
                            RM_CFG_SYSCTL_UDP_MEM_VALUE);
}

static rm_err_t rm_linux_net_tune(rm_hal_t *hal)
{
    RM_UNUSED(hal);
    linux_net_tune();
    return RM_OK;
}

static rm_err_t rm_linux_udp_open(rm_hal_t *hal, rm_udp_role_t role,
                                  rm_hal_udp_t **out)
{
    const udp_role_config_t *cfg;
    rm_hal_udp_t *udp;
    int buffer_size = (int)RM_CFG_SOCKET_BUFFER_SIZE;
    int enable = 1;

    if (hal == NULL || out == NULL || (unsigned)role > 3u) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    cfg = &k_udp_roles[(unsigned)role];
    udp = (rm_hal_udp_t *)calloc(1u, sizeof(*udp));
    if (udp == NULL) {
        return RM_ERR_NOMEM;
    }
    udp->fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp->fd < 0) {
        free(udp);
        return RM_ERR_IO;
    }
    udp->hal = hal;
    udp->role = role;

    linux_net_tune();
    if (setsockopt(udp->fd, SOL_SOCKET, SO_SNDBUF, &buffer_size,
                   sizeof(buffer_size)) != 0 ||
        setsockopt(udp->fd, SOL_SOCKET, SO_RCVBUF, &buffer_size,
                   sizeof(buffer_size)) != 0 ||
        setsockopt(udp->fd, SOL_SOCKET, SO_REUSEADDR, &enable,
                   sizeof(enable)) != 0) {
        close(udp->fd);
        free(udp);
        return RM_ERR_IO;
    }
    (void)setsockopt(udp->fd, SOL_SOCKET, SO_BROADCAST, &enable,
                     sizeof(enable));

    if (cfg->bind_local) {
        struct sockaddr_in local;

        memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_port = htons(cfg->local_port);
        local.sin_addr.s_addr = htonl(INADDR_ANY);
        if (bind(udp->fd, (struct sockaddr *)&local, sizeof(local)) != 0) {
            close(udp->fd);
            free(udp);
            return RM_ERR_IO;
        }
    }

    memset(&udp->peer, 0, sizeof(udp->peer));
    udp->peer.sin_family = AF_INET;
    udp->peer.sin_port = htons(cfg->peer_port);
    udp->peer.sin_addr.s_addr = htonl(cfg->peer_ip);

    *out = udp;
    return RM_OK;
}

static ssize_t rm_linux_udp_send(rm_hal_udp_t *udp, const void *buf,
                                 size_t len)
{
    if (udp == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return sendto(udp->fd, buf, len, 0, (struct sockaddr *)&udp->peer,
                  sizeof(udp->peer));
}

static ssize_t rm_linux_udp_recv(rm_hal_udp_t *udp, void *buf, size_t len)
{
    struct sockaddr_in source;
    socklen_t source_len = sizeof(source);

    if (udp == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return recvfrom(udp->fd, buf, len, 0, (struct sockaddr *)&source,
                    &source_len);
}

static int rm_linux_udp_fd(rm_hal_udp_t *udp)
{
    return udp == NULL ? -1 : udp->fd;
}

static rm_err_t rm_linux_udp_close(rm_hal_udp_t *udp)
{
    if (udp == NULL) {
        return RM_ERR_PARAM;
    }
    if (close(udp->fd) != 0) {
        free(udp);
        return RM_ERR_IO;
    }
    free(udp);
    return RM_OK;
}

static rm_err_t rm_linux_log_remote_send(rm_hal_t *hal, int binary,
                                         const void *data, size_t len)
{
    rm_linux_ctx_t *ctx = linux_ctx(hal);
    rm_hal_udp_t **slot = binary ? &ctx->log_binary : &ctx->log_text;
    rm_err_t rc;

    if (*slot == NULL) {
        rc = rm_linux_udp_open(hal,
                               binary ? RM_UDP_ROLE_LOG_BINARY
                                      : RM_UDP_ROLE_LOG_TEXT,
                               slot);
        if (rc != RM_OK) {
            return rc;
        }
    }
    return rm_linux_udp_send(*slot, data, len) < 0 ? RM_ERR_IO : RM_OK;
}

/* ------------------------------------------------------------------ */
/* UNIX IPC                                                            */
/* ------------------------------------------------------------------ */

static int fill_unix_addr(struct sockaddr_un *addr, const char *path)
{
    size_t length = strlen(path);

    if (length + 1u > sizeof(addr->sun_path)) {
        return -1;
    }
    memset(addr, 0, sizeof(*addr));
    addr->sun_family = AF_UNIX;
    memcpy(addr->sun_path, path, length + 1u);
    return 0;
}

static rm_err_t rm_linux_ipc_open(rm_hal_t *hal, rm_hal_ipc_t **out)
{
    rm_hal_ipc_t *ipc;
    struct sockaddr_un client_addr;

    if (hal == NULL || out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    ipc = (rm_hal_ipc_t *)calloc(1u, sizeof(*ipc));
    if (ipc == NULL) {
        return RM_ERR_NOMEM;
    }
    ipc->srv_fd = -1;
    ipc->cli_fd = -1;
    /*
     * Golden ipc_init() creates both sockets with socket(1, 1, 0).  On MIPS
     * Linux (asm-mips/socket.h) AF_UNIX == 1 and SOCK_DGRAM == 1, so they
     * are UNIX datagram sockets, not streams.  A bound-but-unconnected
     * stream socket would report POLLHUP forever and make recvfrom() fail
     * with EINVAL in the rx loop.
     */
    ipc->srv_fd = socket(AF_UNIX, SOCK_DGRAM, 0);
    if (ipc->srv_fd < 0) {
        free(ipc);
        return RM_ERR_IO;
    }
    ipc->cli_fd = socket(AF_UNIX, SOCK_DGRAM, 0);
    if (ipc->cli_fd < 0) {
        close(ipc->srv_fd);
        free(ipc);
        return RM_ERR_IO;
    }
    if (fill_unix_addr(&ipc->srv_addr, RM_CFG_PATH_IPC_SERVER) != 0 ||
        fill_unix_addr(&client_addr, RM_CFG_PATH_IPC_CLIENT) != 0) {
        close(ipc->cli_fd);
        close(ipc->srv_fd);
        free(ipc);
        return RM_ERR_PARAM;
    }

    (void)unlink(RM_CFG_PATH_IPC_CLIENT);
    if (bind(ipc->cli_fd, (struct sockaddr *)&client_addr,
             sizeof(client_addr)) != 0) {
        close(ipc->cli_fd);
        close(ipc->srv_fd);
        (void)unlink(RM_CFG_PATH_IPC_SERVER);
        free(ipc);
        return RM_ERR_IO;
    }
    *out = ipc;
    return RM_OK;
}

static ssize_t rm_linux_ipc_send(rm_hal_ipc_t *ipc, const void *buf,
                                 size_t len)
{
    if (ipc == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return sendto(ipc->cli_fd, buf, len, MSG_NOSIGNAL,
                  (struct sockaddr *)&ipc->srv_addr,
                  sizeof(ipc->srv_addr));
}

static ssize_t rm_linux_ipc_recv(rm_hal_ipc_t *ipc, void *buf, size_t len)
{
    struct sockaddr_un source;
    socklen_t source_len = sizeof(source);

    if (ipc == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return recvfrom(ipc->cli_fd, buf, len, 0, (struct sockaddr *)&source,
                    &source_len);
}

static int rm_linux_ipc_fd(rm_hal_ipc_t *ipc)
{
    return ipc == NULL ? -1 : ipc->cli_fd;
}

static rm_err_t rm_linux_ipc_close(rm_hal_ipc_t *ipc)
{
    if (ipc == NULL) {
        return RM_ERR_PARAM;
    }
    if (ipc->srv_fd >= 0) {
        close(ipc->srv_fd);
    }
    if (ipc->cli_fd >= 0) {
        close(ipc->cli_fd);
    }
    (void)unlink(RM_CFG_PATH_IPC_CLIENT);
    (void)unlink(RM_CFG_PATH_IPC_SERVER);
    free(ipc);
    return RM_OK;
}

static const rm_hal_ops_t k_linux_ops = {
    .name = "linux",
    .destroy = rm_linux_destroy,
    .serial_open = rm_linux_serial_open,
    .serial_read = rm_linux_serial_read,
    .serial_write = rm_linux_serial_write,
    .serial_close = rm_linux_serial_close,
    .serial_fd = rm_linux_serial_fd,
    .usb_pool_count = rm_linux_usb_pool_count,
    .usb_reset = rm_linux_usb_reset,
    .udp_open = rm_linux_udp_open,
    .udp_send = rm_linux_udp_send,
    .udp_recv = rm_linux_udp_recv,
    .udp_close = rm_linux_udp_close,
    .udp_fd = rm_linux_udp_fd,
    .net_tune = rm_linux_net_tune,
    .log_remote_send = rm_linux_log_remote_send,
    .ipc_open = rm_linux_ipc_open,
    .ipc_send = rm_linux_ipc_send,
    .ipc_recv = rm_linux_ipc_recv,
    .ipc_close = rm_linux_ipc_close,
    .ipc_fd = rm_linux_ipc_fd,
    .oled_open = rm_linux_oled_open,
    .oled_write_frame = rm_linux_oled_write_frame,
    .oled_read_frame = rm_linux_oled_read_frame,
    .oled_ioctl = rm_linux_oled_ioctl,
    .oled_close = rm_linux_oled_close,
    .oled_enable = rm_linux_oled_enable,
    .oled_disable = rm_linux_oled_disable,
    .atsha_open = rm_linux_atsha_open,
    .atsha_wake = rm_linux_atsha_wake,
    .atsha_read = rm_linux_atsha_read,
    .atsha_write = rm_linux_atsha_write,
    .atsha_close = rm_linux_atsha_close,
    .ir_open = rm_linux_ir_open,
    .ir_start = rm_linux_ir_start,
    .ir_stop = rm_linux_ir_stop,
    .ir_read = rm_linux_ir_read,
    .ir_close = rm_linux_ir_close,
    .gpio_export = rm_linux_gpio_export,
    .gpio_unexport = rm_linux_gpio_unexport,
    .gpio_direction = rm_linux_gpio_direction,
    .gpio_write = rm_linux_gpio_write,
    .gpio_read = rm_linux_gpio_read,
    .gpio_edge = rm_linux_gpio_edge,
    .wifi_get_ip = rm_linux_wifi_get_ip,
    .wifi_set_ip = rm_linux_wifi_set_ip,
    .wifi_set_ip_dhcp = rm_linux_wifi_set_ip_dhcp,
    .wifi_get_mac = rm_linux_wifi_get_mac,
    .wifi_set_mac = rm_linux_wifi_set_mac,
    .wifi_scan = rm_linux_wifi_scan,
    .wifi_connect = rm_linux_wifi_connect,
    .wifi_event_start = rm_linux_wifi_event_start,
    .wifi_event_read = rm_linux_wifi_event_read,
    .wifi_event_stop = rm_linux_wifi_event_stop,
    .ntp_start = rm_linux_ntp_start,
    .ntp_stop = rm_linux_ntp_stop,
    .ntp_is_running = rm_linux_ntp_is_running,
    .env_get = rm_linux_env_get,
    .env_set = rm_linux_env_set,
    .sys_get_rootfs_version = rm_linux_sys_get_rootfs_version,
    .sys_get_country_code = rm_linux_sys_get_country_code,
    .sys_set_country_code = rm_linux_sys_set_country_code,
    .sys_switch_country_code = rm_linux_sys_switch_country_code,
    .random_bytes = rm_linux_random_bytes,
    .coredump_enable = rm_linux_coredump_enable,
    .coredump_clear = rm_linux_coredump_clear,
    .coredump_info = rm_linux_coredump_info,
    .coredump_free_space = rm_linux_coredump_free_space,
    .coredump_test = rm_linux_coredump_test
};

static void rm_linux_destroy(rm_hal_t *hal)
{
    rm_linux_ctx_t *ctx;
    rm_hal_serial_t *serial;

    if (hal == NULL) {
        return;
    }
    ctx = linux_ctx(hal);
    serial = ctx->serials;
    while (serial != NULL) {
        rm_hal_serial_t *next = serial->next;

        close(serial->fd);
        free(serial);
        serial = next;
    }
    ctx->serials = NULL;
    if (ctx->log_text != NULL) {
        (void)rm_linux_udp_close(ctx->log_text);
        ctx->log_text = NULL;
    }
    if (ctx->log_binary != NULL) {
        (void)rm_linux_udp_close(ctx->log_binary);
        ctx->log_binary = NULL;
    }
    rm_linux_sys_shutdown(hal);
    free(ctx);
    free(hal);
}

rm_hal_t *rm_hal_create(void)
{
    rm_hal_t *hal = (rm_hal_t *)calloc(1u, sizeof(*hal));
    rm_linux_ctx_t *ctx = (rm_linux_ctx_t *)calloc(1u, sizeof(*ctx));

    if (hal == NULL || ctx == NULL) {
        free(hal);
        free(ctx);
        return NULL;
    }
    ctx->wifi_event_pid = -1;
    ctx->wifi_event_fd = -1;
    hal->ops = &k_linux_ops;
    hal->ctx = ctx;
    memset(&hal->key_state, 0, sizeof(hal->key_state));
    return hal;
}

void rm_hal_destroy(rm_hal_t *hal)
{
    if (hal != NULL && hal->ops != NULL && hal->ops->destroy != NULL) {
        hal->ops->destroy(hal);
    }
}

const char *rm_hal_name(const rm_hal_t *hal)
{
    if (hal == NULL || hal->ops == NULL) {
        return "null";
    }
    return hal->ops->name;
}
