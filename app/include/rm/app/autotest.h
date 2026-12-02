/*
 * RM MC02 v2 - production autotest service (L4).
 *
 * Golden reference: cluster_15_autotest.c plus add_test_table_info(),
 * set_module_obse_send_frequency() and set_case_data() in
 * cluster_25_misc_5.c.
 *
 * The service owns a module/group/case/observable registry and answers the
 * autotest queries 0x00E1..0x00EF.  Command 0x0030 switches the protocol
 * forward mode used while a production test runs.  Four built-in cases
 * exist: temp, link_test, attr_id_type and wifi_scan.
 *
 * Subscriptions: 0x00E1, 0x00E3, 0x00E5, 0x00E7, 0x00E9, 0x00EB, 0x00ED,
 * 0x00EF (0x75 bytes each) and 0x0030 (0x12 bytes).  start()/stop() run
 * the loop; step(now_ms) is deterministic for tests.
 */
#ifndef RM_APP_AUTOTEST_H
#define RM_APP_AUTOTEST_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_state.h"
#include "rm/domain/module_mon.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_AUTOTEST_MAX_MODULES 16u
#define RM_AUTOTEST_MAX_GROUPS 16u
#define RM_AUTOTEST_MAX_CASES 16u
#define RM_AUTOTEST_MAX_OBSERVABLES 24u
#define RM_AUTOTEST_NAME_MAX 40u

typedef struct rm_autotest rm_autotest_t;

/* Registry record, also exposed for the unit tests. */
typedef struct rm_at_entry {
    uint8_t id;
    uint8_t parent;
    char name[RM_AUTOTEST_NAME_MAX];
    char unit[12];
} rm_at_entry_t;

typedef struct rm_autotest_cfg {
    rm_event_bus_t *bus;       /* required */
    rm_proto_engine_t *engine; /* optional wire sink */
    rm_hal_t *hal;
    rm_game_state_t *game_state;
    rm_power_shooter_t *power;
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_module_mon_t *module_mon;
    rm_armor_ir_t *armor;
    rm_camera_vtm_t *camera;
    /* Live Wi-Fi providers used by the autotest_wifi case/observable. */
    void (*wifi_scan_start)(void *user);
    int (*wifi_scan_status)(void *user);
    uint32_t (*wifi_scan_count)(void *user);
    const char *(*wifi_scan_ssid)(void *user, uint32_t index);
    int (*wifi_rssi)(void *user);
    void (*camera_update)(void *user);
    void *user;
    uint32_t tick_ms; /* 0 => 10 ms */
} rm_autotest_cfg_t;

rm_autotest_t *rm_autotest_create(const rm_autotest_cfg_t *cfg);
void rm_autotest_destroy(rm_autotest_t *at);

rm_err_t rm_autotest_start(rm_autotest_t *at);
void rm_autotest_stop(rm_autotest_t *at);
int rm_autotest_is_running(const rm_autotest_t *at);

size_t rm_autotest_step(rm_autotest_t *at, uint64_t now_ms);

/* Golden request entry points (also callable directly by tests). */
rm_err_t rm_autotest_req_enter_exit_mode(rm_autotest_t *at, int enter);
size_t rm_autotest_req_modules_num(rm_autotest_t *at, uint8_t *out,
                                   size_t cap);
size_t rm_autotest_req_module_info(rm_autotest_t *at, uint8_t index,
                                   uint8_t *out, size_t cap);
size_t rm_autotest_req_group_info(rm_autotest_t *at, uint8_t module,
                                  uint8_t index, uint8_t *out, size_t cap);
size_t rm_autotest_req_case_item_info(rm_autotest_t *at, uint8_t module,
                                      uint8_t group, uint8_t index,
                                      uint8_t *out, size_t cap);
size_t rm_autotest_req_obse_item_info(rm_autotest_t *at, uint8_t module,
                                      uint8_t group, uint8_t index,
                                      uint8_t *out, size_t cap);
size_t rm_autotest_send_observables(rm_autotest_t *at, uint8_t *out,
                                    size_t cap);
/* rm_autotest_set_forword_cb(): 0x0030 forward-mode switch. */
rm_err_t rm_autotest_set_forward_cb(rm_autotest_t *at, int enable);
/* set_module_obse_send_frequency(): golden frequency is packets/second
 * (clamped to 50), not a millisecond period. */
void rm_autotest_set_obse_frequency(rm_autotest_t *at, uint8_t module,
                                    uint16_t frequency_hz);
uint32_t rm_autotest_obse_frequency(const rm_autotest_t *at,
                                    uint8_t module);
void rm_autotest_set_case_data(rm_autotest_t *at, uint8_t module,
                               uint8_t group, uint8_t case_id,
                               const uint8_t *data, size_t len);

/* Registry diagnostics. */
uint32_t rm_autotest_module_count(const rm_autotest_t *at);
uint32_t rm_autotest_group_count(const rm_autotest_t *at, uint8_t module);
uint32_t rm_autotest_case_count(const rm_autotest_t *at, uint8_t module,
                                uint8_t group);
uint32_t rm_autotest_obse_count(const rm_autotest_t *at, uint8_t module,
                                uint8_t group);
const rm_at_entry_t *rm_autotest_module_at(const rm_autotest_t *at,
                                           uint32_t index);
const rm_at_entry_t *rm_autotest_group_at(const rm_autotest_t *at,
                                          uint8_t module, uint32_t index);
int rm_autotest_mode_active(const rm_autotest_t *at);
unsigned rm_autotest_query_count(const rm_autotest_t *at);
unsigned rm_autotest_forward_switch_count(const rm_autotest_t *at);

/* Real case-execution diagnostics (0x00EF dispatch). */
uint32_t rm_autotest_case_exec_count(const rm_autotest_t *at);
uint8_t rm_autotest_last_case_status(const rm_autotest_t *at);
uint8_t rm_autotest_last_case_module(const rm_autotest_t *at);
uint8_t rm_autotest_last_case_index(const rm_autotest_t *at);
int rm_autotest_link_active(const rm_autotest_t *at);
uint32_t rm_autotest_link_sent(const rm_autotest_t *at);
uint32_t rm_autotest_link_recv(const rm_autotest_t *at);
uint32_t rm_autotest_link_lost(const rm_autotest_t *at);
uint32_t rm_autotest_wifi_scan_count(const rm_autotest_t *at);
int rm_autotest_wifi_scan_status(const rm_autotest_t *at);
int rm_autotest_wifi_rssi(const rm_autotest_t *at);

#ifdef __cplusplus
}
#endif

#endif /* RM_APP_AUTOTEST_H */
