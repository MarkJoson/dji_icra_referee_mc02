/*
 * RM MC02 v2 - abstract hardware abstraction layer.
 *
 * One vtable covers every device surface the wifiapp replacement needs:
 * serial ports, UDP sockets, UNIX IPC, OLED, ATSHA204A, IR receiver,
 * sysfs GPIO keys, Wi-Fi control, NTP supervision and system environment
 * services.  Two backends are provided:
 *
 *   src/hal/linux  - real Linux/OpenWrt implementation (device ABI exact)
 *   src/hal/mock   - in-memory implementation for host tests
 */
#ifndef RM_HAL_HAL_H
#define RM_HAL_HAL_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include "rm/config.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_hal rm_hal_t;
typedef struct rm_hal_serial rm_hal_serial_t;
typedef struct rm_hal_udp rm_hal_udp_t;
typedef struct rm_hal_ipc rm_hal_ipc_t;
typedef struct rm_hal_oled rm_hal_oled_t;
typedef struct rm_hal_atsha rm_hal_atsha_t;
typedef struct rm_hal_ir rm_hal_ir_t;

typedef enum rm_serial_id {
    RM_SERIAL_UART1 = 0,
    RM_SERIAL_USB = 1
} rm_serial_id_t;

typedef enum rm_udp_role {
    RM_UDP_ROLE_SERVER = 0,     /* :60000  -> 192.168.1.2:62101 */
    RM_UDP_ROLE_RMTOOL = 1,     /* :60001  -> 192.168.1.2:62222 */
    RM_UDP_ROLE_LOG_TEXT = 2,   /*          -> 192.168.1.2:62102 */
    RM_UDP_ROLE_LOG_BINARY = 3  /*          -> 192.168.1.4:62103 */
} rm_udp_role_t;

/* Raw 8-byte IR record: {u8 type; u8 pad[3]; u32 be code}. */
typedef struct rm_hal_ir_record {
    uint8_t type;
    uint8_t pad[3];
    uint32_t code; /* stored big-endian on the wire; use rm_get_be32 */
} rm_hal_ir_record_t;

/* Per-key debounce state for the golden key_scan() state machine. */
typedef struct rm_hal_key_state {
    uint8_t debounce[RM_CFG_GPIO_KEY_COUNT];
    uint8_t counter[RM_CFG_GPIO_KEY_COUNT];
    uint8_t pressed[RM_CFG_GPIO_KEY_COUNT];
} rm_hal_key_state_t;

typedef struct rm_hal_ops {
    const char *name;

    void (*destroy)(rm_hal_t *hal);

    /* ---- serial ---- */
    rm_err_t (*serial_open)(rm_hal_t *hal, rm_serial_id_t id, uint32_t baud,
                            uint8_t data_bits, char parity,
                            uint8_t stop_bits, rm_hal_serial_t **out);
    ssize_t (*serial_read)(rm_hal_serial_t *serial, void *buf, size_t len);
    ssize_t (*serial_write)(rm_hal_serial_t *serial, const void *buf,
                            size_t len);
    rm_err_t (*serial_close)(rm_hal_serial_t *serial);
    /* Pollable descriptor, or -1 when the backend has none (mock). */
    int (*serial_fd)(rm_hal_serial_t *serial);
    rm_err_t (*usb_pool_count)(rm_hal_t *hal, int *count);
    rm_err_t (*usb_reset)(rm_hal_t *hal);

    /* ---- UDP ---- */
    rm_err_t (*udp_open)(rm_hal_t *hal, rm_udp_role_t role,
                         rm_hal_udp_t **out);
    ssize_t (*udp_send)(rm_hal_udp_t *sock, const void *buf, size_t len);
    ssize_t (*udp_recv)(rm_hal_udp_t *sock, void *buf, size_t len);
    rm_err_t (*udp_close)(rm_hal_udp_t *sock);
    int (*udp_fd)(rm_hal_udp_t *sock);
    rm_err_t (*net_tune)(rm_hal_t *hal);
    rm_err_t (*log_remote_send)(rm_hal_t *hal, int binary, const void *data,
                                size_t len);

    /* ---- UNIX IPC ---- */
    rm_err_t (*ipc_open)(rm_hal_t *hal, rm_hal_ipc_t **out);
    ssize_t (*ipc_send)(rm_hal_ipc_t *ipc, const void *buf, size_t len);
    ssize_t (*ipc_recv)(rm_hal_ipc_t *ipc, void *buf, size_t len);
    rm_err_t (*ipc_close)(rm_hal_ipc_t *ipc);
    int (*ipc_fd)(rm_hal_ipc_t *ipc);

    /* ---- OLED ---- */
    rm_err_t (*oled_open)(rm_hal_t *hal, rm_hal_oled_t **out);
    rm_err_t (*oled_write_frame)(rm_hal_oled_t *oled,
                                 const uint8_t frame[RM_CFG_OLED_FRAME_SIZE]);
    rm_err_t (*oled_read_frame)(rm_hal_oled_t *oled,
                                uint8_t frame[RM_CFG_OLED_FRAME_SIZE]);
    rm_err_t (*oled_ioctl)(rm_hal_oled_t *oled, uint32_t cmd);
    rm_err_t (*oled_close)(rm_hal_oled_t *oled);
    /*
     * Golden oled_enable()/oled_disable(): open /dev/rm_oled, issue the
     * panel chip-select ioctl and close.  Optional; NULL is a no-op.
     */
    rm_err_t (*oled_enable)(rm_hal_t *hal);
    rm_err_t (*oled_disable)(rm_hal_t *hal);

    /* ---- ATSHA204A ---- */
    rm_err_t (*atsha_open)(rm_hal_t *hal, rm_hal_atsha_t **out);
    rm_err_t (*atsha_wake)(rm_hal_atsha_t *atsha);
    ssize_t (*atsha_read)(rm_hal_atsha_t *atsha, void *buf, size_t len);
    ssize_t (*atsha_write)(rm_hal_atsha_t *atsha, const void *buf, size_t len);
    rm_err_t (*atsha_close)(rm_hal_atsha_t *atsha);

    /* ---- IR ---- */
    rm_err_t (*ir_open)(rm_hal_t *hal, rm_hal_ir_t **out);
    rm_err_t (*ir_start)(rm_hal_ir_t *ir);
    rm_err_t (*ir_stop)(rm_hal_ir_t *ir);
    ssize_t (*ir_read)(rm_hal_ir_t *ir, void *record, size_t len);
    rm_err_t (*ir_close)(rm_hal_ir_t *ir);

    /* ---- GPIO ---- */
    rm_err_t (*gpio_export)(rm_hal_t *hal, unsigned pin);
    rm_err_t (*gpio_unexport)(rm_hal_t *hal, unsigned pin);
    rm_err_t (*gpio_direction)(rm_hal_t *hal, unsigned pin, int out);
    rm_err_t (*gpio_write)(rm_hal_t *hal, unsigned pin, int value);
    int (*gpio_read)(rm_hal_t *hal, unsigned pin); /* level or negative */
    rm_err_t (*gpio_edge)(rm_hal_t *hal, unsigned pin, int mode);

    /* ---- Wi-Fi ---- */
    rm_err_t (*wifi_get_ip)(rm_hal_t *hal, uint8_t ip[4]);
    rm_err_t (*wifi_set_ip)(rm_hal_t *hal, const char *ip_or_null);
    rm_err_t (*wifi_set_ip_dhcp)(rm_hal_t *hal,
                                 const char *hostname_or_null);
    rm_err_t (*wifi_get_mac)(rm_hal_t *hal, uint8_t mac[6]);
    rm_err_t (*wifi_set_mac)(rm_hal_t *hal, const char *mac, int persist);
    rm_err_t (*wifi_scan)(rm_hal_t *hal, char *out, size_t cap,
                          size_t *out_len);
    rm_err_t (*wifi_connect)(rm_hal_t *hal, const char *ssid, const char *psk,
                             int scan_ssid);
    rm_err_t (*wifi_event_start)(rm_hal_t *hal);
    int (*wifi_event_read)(rm_hal_t *hal, char *line, size_t cap);
    rm_err_t (*wifi_event_stop)(rm_hal_t *hal);

    /* ---- NTP (IPs are host-order RM_IP4 values) ---- */
    rm_err_t (*ntp_start)(rm_hal_t *hal, uint32_t main_ip,
                          uint32_t backup_ip);
    rm_err_t (*ntp_stop)(rm_hal_t *hal);
    rm_err_t (*ntp_is_running)(rm_hal_t *hal, uint32_t main_ip,
                               uint32_t backup_ip, int *running);

    /* ---- system environment ---- */
    rm_err_t (*env_get)(rm_hal_t *hal, const char *key, char *buf,
                        size_t cap);
    rm_err_t (*env_set)(rm_hal_t *hal, const char *key, const char *value);
    rm_err_t (*random_bytes)(rm_hal_t *hal, void *buf, size_t len);
    /*
     * get_rootfs_version(): copy the 16-byte v0 rootfs version string
     * (u-boot firmware_version).  Returns >= 0 (0) on success and -1 when
     * the variable is unavailable, matching the golden popen result check.
     */
    int (*sys_get_rootfs_version)(rm_hal_t *hal, char *out, size_t cap);
    /*
     * Country-code providers (golden get_country_code()/set_country_code()/
     * switch_to_country_code()).  set_country_code() returns the value
     * actually applied: the read-back U-Boot environment value when
     * persist != 0, otherwise the requested code.  A failed read-back
     * yields 0 so callers can detect the mismatch.
     */
    uint32_t (*sys_get_country_code)(rm_hal_t *hal);
    uint32_t (*sys_set_country_code)(rm_hal_t *hal, uint32_t code,
                                     int persist);
    rm_err_t (*sys_switch_country_code)(rm_hal_t *hal, uint32_t code);
    rm_err_t (*coredump_enable)(rm_hal_t *hal, int enable, int persist);
    rm_err_t (*coredump_clear)(rm_hal_t *hal);
    rm_err_t (*coredump_info)(rm_hal_t *hal, uint32_t *count,
                              uint32_t *size_mb);
    rm_err_t (*coredump_free_space)(rm_hal_t *hal, uint64_t *bytes);
    /*
     * coredump_test(): controlled dump-producing diagnostic (the golden
     * implementation performs a deliberate invalid access).  The mock
     * backend only records the invocation so unit tests can verify it
     * without terminating the process.
     */
    rm_err_t (*coredump_test)(rm_hal_t *hal);
} rm_hal_ops_t;

struct rm_hal {
    const rm_hal_ops_t *ops;
    void *ctx;
    rm_hal_key_state_t key_state;
    /*
     * Optional sysparam persistence hook: set_coredump_enable(enable,
     * persist != 0) must also update the persistent parameter block.  The
     * supervisor wires this to rm_sysparam_set_coredump_enable().
     */
    void (*coredump_persist)(void *user, int enable);
    void *coredump_persist_user;
};

/* Implemented by the backend selected at build time. */
rm_hal_t *rm_hal_create(void);
void rm_hal_destroy(rm_hal_t *hal);
const char *rm_hal_name(const rm_hal_t *hal);

/* ---- generic GPIO key helpers (implemented in src/hal/hal_key.c) ---- */
rm_err_t rm_hal_key_init(rm_hal_t *hal);
rm_err_t rm_hal_key_deinit(rm_hal_t *hal);
int rm_hal_key_read_raw(rm_hal_t *hal, unsigned pin);
uint32_t rm_hal_key_read(rm_hal_t *hal);

/* ------------------------------------------------------------------ */
/* Thin inline forwarders for whole-device operations                  */
/* ------------------------------------------------------------------ */

static inline rm_err_t rm_hal_usb_pool_count(rm_hal_t *h, int *count)
{
    return h->ops->usb_pool_count(h, count);
}

static inline rm_err_t rm_hal_usb_reset(rm_hal_t *h)
{
    return h->ops->usb_reset(h);
}

static inline rm_err_t rm_hal_net_tune(rm_hal_t *h)
{
    return h->ops->net_tune(h);
}

static inline rm_err_t rm_hal_log_remote_send(rm_hal_t *h, int binary,
                                              const void *data, size_t len)
{
    return h->ops->log_remote_send(h, binary, data, len);
}

static inline rm_err_t rm_hal_gpio_export(rm_hal_t *h, unsigned pin)
{
    return h->ops->gpio_export(h, pin);
}

static inline rm_err_t rm_hal_gpio_direction(rm_hal_t *h, unsigned pin,
                                             int out)
{
    return h->ops->gpio_direction(h, pin, out);
}

static inline int rm_hal_gpio_read(rm_hal_t *h, unsigned pin)
{
    return h->ops->gpio_read(h, pin);
}

static inline rm_err_t rm_hal_wifi_get_ip(rm_hal_t *h, uint8_t ip[4])
{
    return h->ops->wifi_get_ip(h, ip);
}

static inline rm_err_t rm_hal_env_get(rm_hal_t *h, const char *key,
                                      char *buf, size_t cap)
{
    return h->ops->env_get(h, key, buf, cap);
}

static inline rm_err_t rm_hal_random_bytes(rm_hal_t *h, void *buf, size_t len)
{
    return h->ops->random_bytes(h, buf, len);
}

static inline uint32_t rm_hal_sys_get_country_code(rm_hal_t *h)
{
    return h->ops->sys_get_country_code(h);
}

static inline uint32_t rm_hal_sys_set_country_code(rm_hal_t *h, uint32_t code,
                                                   int persist)
{
    return h->ops->sys_set_country_code(h, code, persist);
}

static inline rm_err_t rm_hal_sys_switch_country_code(rm_hal_t *h,
                                                      uint32_t code)
{
    return h->ops->sys_switch_country_code(h, code);
}

#ifdef __cplusplus
}
#endif

#endif /* RM_HAL_HAL_H */
