/*
 * RM MC02 v2 - application context and supervisor.
 *
 * rm_app_t owns every subsystem in topological order:
 *
 *   HAL -> event bus/protocol engine -> parameter/robot config/game state
 *       -> power/shooter -> errno registry -> light -> armor/IR
 *       -> camera -> ATSHA -> module monitor -> game monitor -> HP engine
 *       -> student interface, autotest, linktest -> Wi-Fi/housekeeping
 *       -> HMI
 *
 * create() only allocates and wires; start() starts the engine first and
 * then every service in dependency order; stop() tears them down in
 * reverse order and joins every thread (zero leaks under ASan).
 *
 * rm_app_step_housekeep() runs one deterministic 100 ms housekeeping
 * iteration, which is what the end-to-end unit test uses instead of the
 * background thread.
 */
#ifndef RM_APP_CONTEXT_H
#define RM_APP_CONTEXT_H

#include <stddef.h>
#include <stdint.h>

#include "rm/app/autotest.h"
#include "rm/app/hmi.h"
#include "rm/app/housekeep.h"
#include "rm/app/linktest.h"
#include "rm/app/student_if.h"
#include "rm/core/event_bus.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_mon.h"
#include "rm/domain/game_state.h"
#include "rm/domain/hp_engine.h"
#include "rm/domain/light_mgr.h"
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

typedef struct rm_app rm_app_t;

enum {
    RM_APP_LIFECYCLE_EXIT = 0,
    RM_APP_LIFECYCLE_REBOOT = 1,
    RM_APP_LIFECYCLE_RESTART = 2,
};

typedef struct rm_app_cfg {
    /* HAL ownership: when hal is NULL the compile-time backend is created
     * and owned by the app; an injected HAL stays caller-owned. */
    rm_hal_t *hal;

    /* Configuration paths; NULL selects the golden defaults in rm/config.h. */
    const char *param_path;
    const char *loader_param_path;
    const char *errno_csv_path;
    const char *cpuid_path;

    uint8_t robot_type; /* initial identity, 0 => read from sysparam */
    uint8_t robot_id;
    uint8_t module_type; /* local Wi-Fi module address, 0 => 1 */
    uint8_t module_attr;

    int game_area;   /* golden UI_EnterGameArea()/UI_Init(1) */
    int skip_hmi;    /* do not create the HMI (headless protocol tests) */
    int skip_ntp;    /* do not spawn the real NTP helper */
    int skip_iwinfo; /* deterministic tests: synthesize /tmp/wifi.info */
    int no_threads;  /* create only; start() will not spawn L4 threads */
    uint32_t hmi_tick_ms;
    uint32_t student_tick_ms;
    uint32_t autotest_tick_ms;
    uint32_t linktest_tick_ms;
    uint32_t housekeep_tick_ms;

    /*
     * Clean process lifecycle hook. Action is one of RM_APP_LIFECYCLE_*.
     * NULL keeps the supervisor side-effect free so unit tests never
     * terminate the test process.
     */
    void (*lifecycle)(void *user, int action);
    void *lifecycle_user;
} rm_app_cfg_t;

/* Create with the golden default configuration. */
rm_app_t *rm_app_create(void);
rm_app_t *rm_app_create_with(const rm_app_cfg_t *cfg);

int rm_app_poll_api(rm_app_t *app);
rm_err_t rm_app_start(rm_app_t *app);
rm_err_t rm_app_stop(rm_app_t *app);
void rm_app_destroy(rm_app_t *app);

int rm_app_is_started(const rm_app_t *app);

/* One deterministic housekeeping iteration (Wi-Fi + 100 ms loop). */
size_t rm_app_step_housekeep(rm_app_t *app, uint64_t now_ms);

/* Accessors. */
rm_hal_t *rm_app_hal(const rm_app_t *app);
rm_proto_engine_t *rm_app_engine(const rm_app_t *app);
rm_event_bus_t *rm_app_bus(const rm_app_t *app);
rm_sysparam_t *rm_app_sysparam(const rm_app_t *app);
rm_robot_cfg_t *rm_app_robot_cfg(const rm_app_t *app);
rm_game_state_t *rm_app_game_state(const rm_app_t *app);
rm_game_ctx_t *rm_app_game_ctx(rm_app_t *app);
rm_power_shooter_t *rm_app_power(const rm_app_t *app);
rm_errno_db_t *rm_app_errno_db(const rm_app_t *app);
rm_light_mgr_t *rm_app_light(const rm_app_t *app);
rm_armor_ir_t *rm_app_armor(const rm_app_t *app);
rm_camera_vtm_t *rm_app_camera(const rm_app_t *app);
rm_module_mon_t *rm_app_module_mon(const rm_app_t *app);
rm_game_mon_t *rm_app_game_mon(const rm_app_t *app);
rm_hp_engine_t *rm_app_hp_engine(const rm_app_t *app);
rm_student_if_t *rm_app_student_if(const rm_app_t *app);
rm_autotest_t *rm_app_autotest(const rm_app_t *app);
rm_linktest_t *rm_app_linktest(const rm_app_t *app);
rm_housekeep_t *rm_app_housekeep(const rm_app_t *app);
rm_hmi_t *rm_app_hmi(const rm_app_t *app);

/* Protocol link policy shared with rm_proto_engine_cfg.link_policy. */
int rm_app_link_policy(void *user, uint8_t port);

/* Last requested lifecycle action (0 none, 1 restart, 2 reboot) + count. */
int rm_app_lifecycle_last(const rm_app_t *app);
unsigned rm_app_lifecycle_count(const rm_app_t *app);

#ifdef __cplusplus
}
#endif

#endif /* RM_APP_CONTEXT_H */
