/*
 * RM MC02 v2 - game monitor service.
 *
 * Golden reference: cluster_09_game_state.c game_mon_loop (0x00413c08) plus
 * game_state_update_handle / robot_cfg_tab_update_handle /
 * game_control_robot_handle, cluster_08_sysparam.c
 * server_heartbeat_update_handle, cluster_20_misc_0.c forwarding handlers,
 * cluster_22_misc_2.c work-mode helpers.
 *
 * The service owns:
 *   - one rm_event_inbox_t subscribed to the game topics,
 *   - seven one-shot software timers (find-robot, three rail power-off,
 *     attacked 17mm/42mm, kick-out),
 *   - the 0x71-byte server telemetry buffer (100 ms period),
 *   - the 500 ms cfg/app-info/NTP queries and 1 s language query.
 *
 * start()/stop() run the loop on a thread; step(now_ms) is fully
 * deterministic for unit tests.
 */
#ifndef RM_DOMAIN_GAME_MON_H
#define RM_DOMAIN_GAME_MON_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_GAME_MON_TELEMETRY_SIZE 0x71u
#define RM_GAME_MON_TELEMETRY_PERIOD_MS 100u
#define RM_GAME_MON_CFG_QUERY_PERIOD_MS 500u
#define RM_GAME_MON_HEARTBEAT_TIMEOUT_MS 5000u
#define RM_GAME_MON_LANG_QUERY_PERIOD_MS 1000u

typedef struct rm_game_mon rm_game_mon_t;

typedef struct rm_game_mon_cfg {
    rm_event_bus_t *bus;       /* required */
    rm_proto_engine_t *engine; /* optional; NULL suppresses wire output */
    rm_hal_t *hal;             /* optional (Wi-Fi MAC / RSSI) */
    rm_game_state_t *state;    /* required */
    rm_robot_cfg_t *robot_cfg; /* required */
    rm_sysparam_t *sysparam;   /* required */
    rm_power_shooter_t *power; /* required */
    rm_game_ctx_t hooks;       /* optional external effects */
    uint32_t tick_ms;          /* 0 => 1 ms */
    /*
     * Optional Wi-Fi link hints.  The golden 0x0020 login predicate is
     * (WIFI_GetCurConnSsidType() != 0 && WIFI_GetSetupSsidType() != 0) ||
     * heartbeat fresh; wifi_connected is retained for diagnostics only.
     */
    int (*wifi_connected)(void *user);
    uint8_t (*wifi_rssi)(void *user);
    int (*wifi_cur_type)(void *user);
    int (*wifi_setup_type)(void *user);
} rm_game_mon_cfg_t;

rm_game_mon_t *rm_game_mon_create(const rm_game_mon_cfg_t *cfg);
void rm_game_mon_destroy(rm_game_mon_t *mon);

rm_err_t rm_game_mon_start(rm_game_mon_t *mon);
rm_err_t rm_game_mon_stop(rm_game_mon_t *mon);
int rm_game_mon_is_running(rm_game_mon_t *mon);

/*
 * Deterministic loop iteration.  Drains the inbox, expires timers and runs
 * every periodic query/telemetry check against now_ms.  Returns the number
 * of events drained.
 */
void rm_game_mon_enable_api(rm_game_mon_t *mon);
size_t rm_game_mon_step(rm_game_mon_t *mon, uint64_t now_ms);

/* Diagnostics: last assembled 0x71-byte telemetry payload. */
const uint8_t *rm_game_mon_telemetry(const rm_game_mon_t *mon);
uint64_t rm_game_mon_last_heartbeat(const rm_game_mon_t *mon);
int rm_game_mon_ntp_configured(const rm_game_mon_t *mon);
int rm_game_mon_ui_lang_loaded(const rm_game_mon_t *mon);
int rm_game_mon_kick_out_active(const rm_game_mon_t *mon);
unsigned rm_game_mon_cfg_query_count(const rm_game_mon_t *mon);
uint8_t rm_game_mon_kick_out_stash(const rm_game_mon_t *mon);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_GAME_MON_H */
