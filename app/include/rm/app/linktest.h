/*
 * RM MC02 v2 - data-link test service (L4).
 *
 * Golden reference: cluster_08_sysparam.c server_test_* handlers,
 * cluster_22_misc_2.c test_thread / ServerTestDownlinkRetry* /
 * print_data_link_bw, cluster_25_misc_5.c helpers.
 *
 * Subscriptions (exact golden list, canonical frame payload):
 *   0x0091 0x200 q32  server_test_rx_stats_cb
 *   0x0092 0x200 q16  server_test_lost_report_cb
 *   0x0099 0x200 q16  server_test_config_cb
 *   0x0100 0x200 q512 server_test_stats_record_cb
 *   0x0101 0x01f q32  server_test_cmd_0x101_cb
 *   0x0102 0x015 q16  server_test_cmd_0x102_cb
 *   0x1414 0x03d q16  server_test_cmd_0x1414_cb
 *
 * The service keeps one linked module record per (robot type, robot id),
 * tracks the expected sequence gaps, computes delay/interval min/max/avg
 * and emits the periodic 0x0100 report packet (0x1c byte header plus the
 * configured payload).
 */
#ifndef RM_APP_LINKTEST_H
#define RM_APP_LINKTEST_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_state.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_LINKTEST_MAX_MODULES 32u
#define RM_LINKTEST_REPORT_MAX 0x400u

typedef struct rm_linktest rm_linktest_t;
typedef struct rm_hmi rm_hmi_t;

typedef struct rm_linktest_cfg {
    rm_event_bus_t *bus;       /* required */
    rm_proto_engine_t *engine; /* optional wire sink */
    rm_hal_t *hal;
    rm_sysparam_t *sysparam;   /* 0x1414 robot identity commands */
    rm_game_ctx_t *game_ctx;   /* 0x1414 work-mode side effects */
    rm_camera_vtm_t *camera;
    rm_armor_ir_t *armor;
    /*
     * 0x1414 production providers.  When set they replace the linktest
     * service's local counters with real housekeeping / supervisor
     * effects (live Wi-Fi status, real scan trigger, protocol identity
     * sync and process lifecycle).
     */
    void (*wifi_scan_start)(void *user);
    /*
     * 0x1414[7] wifi_scan_ssid_test_set(): forwards the enable/disable
     * byte exactly like the golden global store.
     */
    void (*wifi_scan_ssid_test_set)(void *user, uint8_t mode);
    int (*wifi_scan_status)(void *user);
    int (*wifi_signal)(void *user);
    int (*wifi_rssi)(void *user);
    int (*wifi_rate)(void *user);
    int (*wifi_ssid_type)(void *user);
    const char *(*wifi_ssid)(void *user);
    void (*sync_identity)(void *user);
    void (*reboot)(void *user);
    void (*exit_app)(void *user);
    /*
     * 0x1414[13] language_update(): live HMI language relabel after the
     * fun_en(2) flag changes (golden language_update(fun_en_ret)).
     */
    void (*language_update)(void *user, int lang_index);
    void *user;
    uint32_t tick_ms; /* 0 => 1 ms */
} rm_linktest_cfg_t;

/* One module statistic record (golden link_test module node). */
typedef struct rm_linktest_module {
    uint8_t robot_type;
    uint8_t robot_id;
    uint8_t module_attr;
    uint32_t recv_count;
    uint32_t lost_count;
    uint32_t delay_sum;
    uint32_t delay_min;
    uint32_t delay_max;
    uint32_t interval_sum;
    uint32_t interval_min;
    uint32_t interval_max;
    uint16_t last_seq;
    uint16_t payload_len;
    int in_use;
} rm_linktest_module_t;

rm_linktest_t *rm_linktest_create(const rm_linktest_cfg_t *cfg);
void rm_linktest_destroy(rm_linktest_t *lt);
/*
 * Late-bind the HMI so 0x1414[11] OLED writes use the shared OLED bus
 * guard (rm_hmi_oled_lock/unlock) instead of racing the HMI renderer and
 * the ATSHA pause hook.  NULL keeps the writes unguarded (headless tests).
 */
void rm_linktest_set_hmi(rm_linktest_t *lt, rm_hmi_t *hmi);

rm_err_t rm_linktest_start(rm_linktest_t *lt);
void rm_linktest_stop(rm_linktest_t *lt);
int rm_linktest_is_running(const rm_linktest_t *lt);

size_t rm_linktest_step(rm_linktest_t *lt, uint64_t now_ms);

/* Golden handler entry points (also callable directly by tests). */
void rm_linktest_config_cb(rm_linktest_t *lt, const uint8_t *frame,
                           size_t len);
void rm_linktest_rx_stats_cb(rm_linktest_t *lt, const uint8_t *frame,
                             size_t len);
void rm_linktest_lost_report_cb(rm_linktest_t *lt, const uint8_t *frame,
                                size_t len);
void rm_linktest_stats_record_cb(rm_linktest_t *lt, const uint8_t *frame,
                                 size_t len);
void rm_linktest_cmd_0x101_cb(rm_linktest_t *lt, const uint8_t *frame,
                              size_t len);
void rm_linktest_cmd_0x102_cb(rm_linktest_t *lt, const uint8_t *frame,
                              size_t len);
void rm_linktest_cmd_0x1414_cb(rm_linktest_t *lt, const uint8_t *frame,
                               size_t len);

/* ServerTestDownlinkRetryHook(): bump the 0x0102 downlink retry counter
 * (little-endian at wire offset 0x1b) in place and refresh the header CRC8
 * and frame CRC16 before each retransmission.  `frame` is mutable. */
void rm_linktest_downlink_retry_hook(rm_linktest_t *lt, uint8_t *frame,
                                     size_t frame_len);
void rm_linktest_downlink_retry_ack(rm_linktest_t *lt);

/* print_data_link_bw(): returns the last computed bandwidth in
 * bytes/second (0 until a report was produced). */
uint32_t rm_linktest_bandwidth(const rm_linktest_t *lt);

/* Configuration / diagnostics. */
void rm_linktest_set_interval(rm_linktest_t *lt, uint16_t interval_ms);
void rm_linktest_set_payload_len(rm_linktest_t *lt, uint16_t len);
void rm_linktest_set_countdown(rm_linktest_t *lt, int32_t countdown);
int32_t rm_linktest_countdown(const rm_linktest_t *lt);
int rm_linktest_report_active(const rm_linktest_t *lt);
uint32_t rm_linktest_report_count(const rm_linktest_t *lt);
uint32_t rm_linktest_module_count(const rm_linktest_t *lt);
const rm_linktest_module_t *rm_linktest_module_at(const rm_linktest_t *lt,
                                                  uint32_t index);
uint8_t rm_linktest_robot_type(const rm_linktest_t *lt);
uint8_t rm_linktest_robot_id(const rm_linktest_t *lt);
uint32_t rm_linktest_fun_en(const rm_linktest_t *lt);
/* Last 0x1414[7] wifi_scan_ssid_test_set() argument. */
uint8_t rm_linktest_scan_test_mode(const rm_linktest_t *lt);
unsigned rm_linktest_lost_ranges(const rm_linktest_t *lt);
unsigned rm_linktest_stats_records(const rm_linktest_t *lt);

#ifdef __cplusplus
}
#endif

#endif /* RM_APP_LINKTEST_H */
