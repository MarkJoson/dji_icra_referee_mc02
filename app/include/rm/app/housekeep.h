/*
 * RM MC02 v2 - Wi-Fi and 100 ms housekeeping manager (L4).
 *
 * Reproduces the golden app_main_loop() (cluster_20_misc_0.c 0x00412200)
 * plus the Wi-Fi helpers in cluster_07_comm.c and the NTP supervision in
 * cluster_10_power_shooter.c:
 *
 *   WIFI_Init / wifi_info_init      initial /tmp/wifi.info and state
 *   wifi_get_link_info_pre          run "iwinfo wlan0 info", write its
 *                                   output to /tmp/wifi.info and parse it
 *   WIFI_UpdateConnStat             update connected/SSID-type/RSSI state
 *   WIFI_GetCurConnSsidType         current connected SSID class
 *   wifi_event_catch_deamon         consume "iw event" lines
 *
 * The 100 ms body performs:
 *   - Wi-Fi pre-update at counter 10 and status update at counter 0
 *     (2 s cycle; a -2 status result re-arms after 1.1 s);
 *   - USB TD pool monitor every 1 s;
 *   - game progress 0x002e v0 broadcast every 1 s;
 *   - IR update/decode every 200 ms;
 *   - NTP monitor and coredump initialization once at start.
 */
#ifndef RM_APP_HOUSEKEEP_H
#define RM_APP_HOUSEKEEP_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/game_state.h"
#include "rm/domain/module_mon.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Golden WIFI_GetCurConnSsidType() values. */
#define RM_WIFI_SSID_NONE 0
#define RM_WIFI_SSID_READYAP 2
#define RM_WIFI_SSID_GAMEAP 4
#define RM_WIFI_SSID_OTHER 5

/* Golden WIFI_UpdateConnStat() special return. */
#define RM_WIFI_CONN_AGAIN (-2)

typedef struct rm_housekeep rm_housekeep_t;

typedef struct rm_housekeep_cfg {
    rm_hal_t *hal;             /* required */
    rm_event_bus_t *bus;       /* optional */
    rm_proto_engine_t *engine; /* optional wire sink */
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_game_state_t *game_state;
    rm_armor_ir_t *armor;
    rm_errno_db_t *errno_db;
    rm_module_mon_t *module_mon;
    rm_game_ctx_t *game_ctx; /* work-mode transitions in the 10 s trigger */
    int game_area;
    uint32_t tick_ms; /* 0 => 100 ms */
    int skip_ntp;     /* host tests may disable the real NTP helper */
    /*
     * Skip the iwinfo process spawn.  No synthetic association is ever
     * produced: the link stays explicitly disconnected unless a mock/test
     * hook sets it (rm_housekeep_wifi_set_state).
     */
    int skip_iwinfo;
} rm_housekeep_cfg_t;

rm_housekeep_t *rm_housekeep_create(const rm_housekeep_cfg_t *cfg);
void rm_housekeep_destroy(rm_housekeep_t *hk);

rm_err_t rm_housekeep_start(rm_housekeep_t *hk);
void rm_housekeep_stop(rm_housekeep_t *hk);
int rm_housekeep_is_running(const rm_housekeep_t *hk);

/* Deterministic 100 ms body.  Returns the number of asynchronous events
 * consumed (Wi-Fi event lines + IR records). */
size_t rm_housekeep_step(rm_housekeep_t *hk, uint64_t now_ms);

/* WIFI_Init()/wifi_info_init(): initial state and /tmp/wifi.info. */
void rm_housekeep_wifi_init(rm_housekeep_t *hk);
/* WIFI_ConnToSsidType()/WIFI_ConnToCostomerSsid(). */
void rm_housekeep_connect_type(rm_housekeep_t *hk, uint8_t ssid_type);
void rm_housekeep_connect_ssid(rm_housekeep_t *hk, const char *ssid);
/*
 * Deterministic test hook: set the link state that the next
 * WIFI_UpdateConnStat() would have produced.  Pass connected=0 to force
 * the disconnected/unknown state.
 */
void rm_housekeep_wifi_set_state(rm_housekeep_t *hk, int connected,
                                 uint8_t setup_type, uint8_t cur_type,
                                 uint8_t rssi, const char *ssid);
/* wifi_get_link_info_pre(): iwinfo output capture -> /tmp/wifi.info. */
int rm_housekeep_wifi_pre(rm_housekeep_t *hk);
/* WIFI_UpdateConnStat(): RM_OK or RM_WIFI_CONN_AGAIN. */
int rm_housekeep_wifi_update(rm_housekeep_t *hk);
/* WIFI_GetCurConnSsidType()/WIFI_GetSetupSsidType()/WIFI_GetCurRssi(). */
int rm_housekeep_wifi_cur_ssid_type(const rm_housekeep_t *hk);
int rm_housekeep_wifi_setup_ssid_type(const rm_housekeep_t *hk);
int rm_housekeep_wifi_rssi(const rm_housekeep_t *hk);
int rm_housekeep_wifi_signal(const rm_housekeep_t *hk);
int rm_housekeep_wifi_rate(const rm_housekeep_t *hk);
int rm_housekeep_wifi_connected(const rm_housekeep_t *hk);
const char *rm_housekeep_wifi_ssid(const rm_housekeep_t *hk);

/*
 * WIFI_StartScanSsid()/WIFI_GetScanStatus()/WIFI_GetScanSsid(): run the
 * HAL scan (iwinfo on the target), cache the SSID list and report the
 * golden status 2 when the scan completed.  A failed/empty scan reports
 * status 1 and leaves the list empty.
 */
int rm_housekeep_wifi_scan_start(rm_housekeep_t *hk);
/*
 * wifi_scan_ssid_test_set(): when mode != 0 the next scan returns the
 * golden canned "Test1/Test2/Test3" list instead of touching the HAL.
 */
void rm_housekeep_wifi_scan_test_set(rm_housekeep_t *hk, uint8_t mode);
uint8_t rm_housekeep_wifi_scan_test_mode(const rm_housekeep_t *hk);
int rm_housekeep_wifi_scan_status(const rm_housekeep_t *hk);
uint32_t rm_housekeep_wifi_scan_count(const rm_housekeep_t *hk);
const char *rm_housekeep_wifi_scan_ssid(const rm_housekeep_t *hk,
                                       uint32_t index);

/*
 * rm_proto_engine link policy: server/rmtool/log ports require a
 * connected Wi-Fi link whose SSID class matches the configured one.
 */
int rm_housekeep_link_allowed(rm_housekeep_t *hk, uint8_t port);

/* ntp_init()/ntp_monitor_thread() state. */
void rm_housekeep_ntp_init(rm_housekeep_t *hk);
int rm_housekeep_ntp_running(const rm_housekeep_t *hk);
/* usb_loop_handler() / coredump_init() hooks. */
void rm_housekeep_usb_tick(rm_housekeep_t *hk);
/* High-water hysteresis latch state (diagnostics). */
int rm_housekeep_usb_latched(const rm_housekeep_t *hk);
void rm_housekeep_coredump_init(rm_housekeep_t *hk);

/* Diagnostics. */
uint32_t rm_housekeep_wifi_pre_count(const rm_housekeep_t *hk);
uint32_t rm_housekeep_wifi_stat_count(const rm_housekeep_t *hk);
uint32_t rm_housekeep_progress_count(const rm_housekeep_t *hk);
uint32_t rm_housekeep_usb_tick_count(const rm_housekeep_t *hk);
uint32_t rm_housekeep_ir_tick_count(const rm_housekeep_t *hk);
uint32_t rm_housekeep_wifi_info_writes(const rm_housekeep_t *hk);
uint32_t rm_housekeep_ntp_restarts(const rm_housekeep_t *hk);
/* Phase-preserving 1 s monitor deadline (diagnostics). */
uint64_t rm_housekeep_ntp_next_ms(const rm_housekeep_t *hk);
/* Retained "iw event" diagnostics: last reason/status and parse counts. */
uint32_t rm_housekeep_wifi_event_reason(const rm_housekeep_t *hk);
uint32_t rm_housekeep_wifi_event_status(const rm_housekeep_t *hk);
uint32_t rm_housekeep_wifi_event_reason_count(const rm_housekeep_t *hk);
uint32_t rm_housekeep_wifi_event_status_count(const rm_housekeep_t *hk);
/* 1 when the last iwinfo capture succeeded (Linux link is honest). */
int rm_housekeep_wifi_info_fresh(const rm_housekeep_t *hk);

#ifdef __cplusplus
}
#endif

#endif /* RM_APP_HOUSEKEEP_H */
