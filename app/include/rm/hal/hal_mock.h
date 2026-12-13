/*
 * RM MC02 v2 - mock HAL inspection / injection API (host tests only).
 *
 * All functions are no-ops (or return RM_ERR_NOTSUP) when the Linux HAL is
 * selected, so including this header never changes the production ABI.
 */
#ifndef RM_HAL_HAL_MOCK_H
#define RM_HAL_HAL_MOCK_H

#include <stddef.h>
#include <stdint.h>

#include "rm/hal/hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Reset every mock queue/state back to its initial value. */
void rm_hal_mock_reset(rm_hal_t *hal);

/* Serial: host->device injection and device->host capture. */
rm_err_t rm_hal_mock_serial_inject(rm_hal_t *hal, rm_serial_id_t id,
                                   const void *data, size_t len);
size_t rm_hal_mock_serial_take(rm_hal_t *hal, rm_serial_id_t id, void *out,
                               size_t cap);
size_t rm_hal_mock_serial_pending(rm_hal_t *hal, rm_serial_id_t id);

/* UDP: inject into a role's receive queue / read what the role last sent. */
rm_err_t rm_hal_mock_udp_inject(rm_hal_t *hal, rm_udp_role_t role,
                                const void *data, size_t len);
size_t rm_hal_mock_udp_take_sent(rm_hal_t *hal, rm_udp_role_t role, void *out,
                                 size_t cap);
size_t rm_hal_mock_udp_pending(rm_hal_t *hal, rm_udp_role_t role);

/* IPC: client->server capture and server->client injection. */
size_t rm_hal_mock_ipc_take_server(rm_hal_t *hal, void *out, size_t cap);
rm_err_t rm_hal_mock_ipc_inject(rm_hal_t *hal, const void *data, size_t len);

/* OLED virtual framebuffer and state. */
void rm_hal_mock_oled_get_fb(rm_hal_t *hal,
                             uint8_t fb[RM_CFG_OLED_FRAME_SIZE]);
uint32_t rm_hal_mock_oled_ioctl_count(rm_hal_t *hal);
int rm_hal_mock_oled_cs(rm_hal_t *hal);
int rm_hal_mock_oled_open_count(rm_hal_t *hal);

/* ATSHA mock responder controls. */
void rm_hal_mock_atsha_set_serial(rm_hal_t *hal, const uint8_t *serial,
                                  size_t len);
/* Force every ATSHA command to report failure (watchdog fault tests). */
void rm_hal_mock_atsha_set_fail(rm_hal_t *hal, int fail);
int rm_hal_mock_atsha_last_opcode(rm_hal_t *hal);
size_t rm_hal_mock_atsha_last_command(rm_hal_t *hal, uint8_t *out,
                                      size_t cap);
uint32_t rm_hal_mock_atsha_wake_count(rm_hal_t *hal);

/* IR injected records. */
rm_err_t rm_hal_mock_ir_inject(rm_hal_t *hal, uint8_t type, uint32_t code);
int rm_hal_mock_ir_running(rm_hal_t *hal);

/* GPIO pin values. */
void rm_hal_mock_gpio_set(rm_hal_t *hal, unsigned pin, int value);
int rm_hal_mock_gpio_get(rm_hal_t *hal, unsigned pin);

/* Wi-Fi scripted state. */
void rm_hal_mock_wifi_set_ip(rm_hal_t *hal, const uint8_t ip[4]);
void rm_hal_mock_wifi_set_mac(rm_hal_t *hal, const uint8_t mac[6]);
/* Make subsequent wifi_get_mac() calls fail without touching the buffer. */
void rm_hal_mock_wifi_set_mac_fail(rm_hal_t *hal, int fail);
void rm_hal_mock_wifi_set_scan(rm_hal_t *hal, const char *ssids_newline);
int rm_hal_mock_wifi_last_connect(rm_hal_t *hal, char *ssid, size_t ssid_cap,
                                  char *psk, size_t psk_cap,
                                  int *scan_ssid);
void rm_hal_mock_wifi_event_inject(rm_hal_t *hal, const char *line);

/* USB TD pool emulation. */
void rm_hal_mock_usb_set_pool_count(rm_hal_t *hal, int count);
uint32_t rm_hal_mock_usb_reset_count(rm_hal_t *hal);
/* Force the next RM_SERIAL_USB open to fail (failed-reopen test hook). */
void rm_hal_mock_usb_set_open_fail(rm_hal_t *hal, int fail);
void rm_hal_mock_usb_set_open_error(rm_hal_t *hal, rm_err_t error);

/* Country-code emulation (env store backed). */
void rm_hal_mock_country_set_fail(rm_hal_t *hal, int fail);
uint32_t rm_hal_mock_country_switch_count(rm_hal_t *hal);

/* Environment store. */
void rm_hal_mock_env_inject(rm_hal_t *hal, const char *key,
                            const char *value);

/* Rootfs version returned by sys_get_rootfs_version (default "V2.0.0"). */
void rm_hal_mock_set_rootfs_version(rm_hal_t *hal, const char *version);

/* NTP observed state. */
void rm_hal_mock_ntp_set_running(rm_hal_t *hal, int running);
/* Force ntp_start() to fail until cleared. */
void rm_hal_mock_ntp_set_start_fail(rm_hal_t *hal, int fail);
int rm_hal_mock_ntp_running(rm_hal_t *hal);
uint32_t rm_hal_mock_ntp_main_ip(rm_hal_t *hal);
uint32_t rm_hal_mock_ntp_backup_ip(rm_hal_t *hal);

/* Coredump emulation. */
void rm_hal_mock_coredump_set(rm_hal_t *hal, int enabled, uint32_t count,
                              uint32_t size_mb);
/* coredump_test() invocations recorded without producing a real dump. */
uint32_t rm_hal_mock_coredump_test_count(rm_hal_t *hal);

#ifdef __cplusplus
}
#endif

#endif /* RM_HAL_HAL_MOCK_H */
