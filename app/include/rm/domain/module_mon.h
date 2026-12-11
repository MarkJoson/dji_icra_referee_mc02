/*
 * RM MC02 v2 - module monitor service and module error-code registry.
 *
 * Golden references:
 *   cluster_08_sysparam.c module_state_poll_thread, module_state_errno_*,
 *      module_status_code_str_get, mon_* / module_mon_* handlers,
 *      server_if_init / server_if_tmp / server_if_timer_cb / server_if_get,
 *      module_mon_thread (complete subscription list at 0x00427188)
 *   cluster_20_misc_0.c   read_version_module_info_handle
 *
 * module_state_errno.csv schema (verified against the read-only rootfs
 * dump): one entry per line, "<decimal code>,<text>\n", codes 0..255.
 * Entry 0 is "running well.", 255 is "offline".  The per-module code table
 * has 0x21 entries initialised to 0xff (offline); a module state packet
 * (0x1500) stores its error byte there.  The fault bitmap is a 64-bit mask
 * with a set-bit counter and is intersected with the robot-config in-use
 * mask by fault_inuse_get().
 *
 * Subscription list (exact golden set from module_mon_thread):
 *   0x1500 0x12 q40  module state    0x0080 0x29 q16  version info
 *   0x1000 0x1a q16  robot type      0x1600 0x19 q8   game status
 *   0x1700 0x25 q3   game start      0x0024 0x55 q16  game state
 *   0x1200 0x26 q16  shooter detect  0x1805 0x41 q64  power data
 *   0x1803 0x14 q8   switch current 0x1303 0x12 q8   camera country
 *   0x1301 0x14 q8   camera 2018     0x1305 0x12 q8   camera 2019
 *   0x1807 0x22 q64  armor cpuid     0x1010 0x1d q64  cpuid report
 *   0x20000003 q1    IR command      0x1401 0x17 q2   set Wi-Fi MAC
 *   0x1404 0x17 q2   get Wi-Fi MAC   0x1406 0x15 q2   set country
 *   0x1407 0x15 q2   get country     0x140e 0x21 q2   rootfs version
 *   0x002f 0x111 q32 forward 0x2f    0x1018 0x1d q16  armor get cfg
 *   0x1019 0x12 q16  armor req cfg   0x0032 0x12 q8   get mark timestamp
 *   0x0031 0x26 q8   set mark timestamp 0x1419 0x50 q2 update VTM table
 * The ATSHA commands 0x1408..0x140F are registered by the ATSHA service
 * (cluster_05_ui_pages.c), not by module_mon_thread; when an
 * rm_atsha_svc_t is supplied here the same topics are additionally routed
 * to it for deterministic single-inbox tests.
 */
#ifndef RM_DOMAIN_MODULE_MON_H
#define RM_DOMAIN_MODULE_MON_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_state.h"
#include "rm/domain/light_mgr.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/security/atsha_service.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_ERRNO_MODULES 0x21u
#define RM_ERRNO_ENTRIES 256u
#define RM_ERRNO_NAME_MAX 64u
#define RM_ERRNO_ENTRY_STRIDE 0x41u /* code byte + 64-byte name */
#define RM_ERRNO_OFFLINE 0xffu
#define RM_ERRNO_FAULT_BITS 64u
#define RM_ERRNO_SELF_LOOP_PERIOD 10u
#define RM_MODULE_POLL_PERIOD_MS 300u
#define RM_MODULE_TICK_MS 100u
#define RM_MODULE_OFFLINE_CNT 0x32u
#define RM_MODULE_KICK_OUT_COUNT 0x32u
#define RM_SERVER_IF_PERIOD_MS 1500u

/* ------------------------------------------------------------------ */
/* Module error-code registry (rm_errno_db_t)                          */
/* ------------------------------------------------------------------ */

typedef struct rm_errno_db rm_errno_db_t;

typedef struct rm_errno_db_cfg {
    rm_game_state_t *game_state; /* optional mirror of the code table */
} rm_errno_db_cfg_t;

typedef struct rm_errno_fault {
    uint8_t count; /* number of set fault bits */
    uint8_t flags;
    uint8_t pad[6];
    uint32_t mask_hi;
    uint32_t mask_lo;
} rm_errno_fault_t;

rm_errno_db_t *rm_errno_db_create(const rm_errno_db_cfg_t *cfg);
void rm_errno_db_destroy(rm_errno_db_t *db);

/* module_state_errno_init(): parse "<code>,<text>\n" lines. */
rm_err_t rm_errno_db_load_file(rm_errno_db_t *db, const char *path);
rm_err_t rm_errno_db_load_text(rm_errno_db_t *db, const char *csv,
                               size_t len);
int rm_errno_db_loaded(const rm_errno_db_t *db);

/* module_state_errno_get_str(): 64-byte name record for a code. */
const char *rm_errno_db_get_str(rm_errno_db_t *db, uint8_t code);

/* module_state_errno_set/get(): per-module error byte (0x21 entries). */
void rm_errno_db_set(rm_errno_db_t *db, uint32_t module_idx, uint8_t code);
uint8_t rm_errno_db_get(rm_errno_db_t *db, uint32_t module_idx);

/* module_state_errno_fault_add/del/get/inuse_get(). */
void rm_errno_db_fault_add(rm_errno_db_t *db, uint8_t fault_bit);
void rm_errno_db_fault_del(rm_errno_db_t *db, uint8_t fault_bit);
void rm_errno_db_fault_get(rm_errno_db_t *db, rm_errno_fault_t *out);
/*
 * Intersect the fault mask with the module in-use mask and return
 * {count, mask} in out_count / out_hi / out_lo (golden 16-byte layout).
 */
void rm_errno_db_fault_inuse_get(rm_errno_db_t *db, uint8_t out_info[16]);
uint64_t rm_errno_db_fault_mask(rm_errno_db_t *db);

/* module_state_errno_self_set/get/loop(). */
void rm_errno_db_self_set(rm_errno_db_t *db, uint8_t code);
uint8_t rm_errno_db_self_get(rm_errno_db_t *db);
void rm_errno_db_self_loop(rm_errno_db_t *db);

/* module_status_code_str_get(): name for the module current error byte. */
const char *rm_module_status_code_str_get(rm_errno_db_t *db,
                                          uint32_t module_idx);

/* ------------------------------------------------------------------ */
/* Module monitor service                                              */
/* ------------------------------------------------------------------ */

typedef struct rm_module_mon rm_module_mon_t;

typedef uint32_t (*rm_mon_get_country_cb)(void *user);
typedef uint32_t (*rm_mon_set_country_cb)(void *user, uint32_t code,
                                          int persist);
typedef int (*rm_mon_get_rootfs_cb)(void *user, char *out, size_t cap);
typedef int (*rm_mon_ext_speed_cb)(void *user);
typedef int (*rm_mon_fd_cb)(void *user);

typedef struct rm_module_mon_cfg {
    rm_event_bus_t *bus;       /* required */
    rm_proto_engine_t *engine; /* optional wire sink */
    rm_hal_t *hal;             /* optional Wi-Fi MAC source */
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_game_state_t *game_state;
    rm_power_shooter_t *power;
    rm_armor_ir_t *armor;
    rm_camera_vtm_t *camera;
    rm_light_mgr_t *light;
    rm_atsha_svc_t *atsha; /* optional 0x1408..0x140F routing */
    rm_errno_db_t *errno_db;
    rm_game_ctx_t game_ctx;

    const char *errno_csv_path; /* NULL => load nothing */

    /* Golden external commands; NULL hooks fall back to safe defaults. */
    rm_mon_get_country_cb get_country_code;
    rm_mon_set_country_cb set_country_code;
    rm_mon_get_rootfs_cb get_rootfs_version;
    rm_mon_ext_speed_cb get_ext_speed_mon_en;
    rm_mon_fd_cb server_sock_fd;
    rm_mon_fd_cb usb_fd;
    void (*developer_option_cmd)(void *user, int enable);
    void (*module_offline)(void *user, uint8_t module);
    void *user;

    uint32_t tick_ms; /* 0 => 100 */
} rm_module_mon_cfg_t;

rm_module_mon_t *rm_module_mon_create(const rm_module_mon_cfg_t *cfg);
void rm_module_mon_destroy(rm_module_mon_t *mon);

rm_err_t rm_module_mon_start(rm_module_mon_t *mon);
void rm_module_mon_stop(rm_module_mon_t *mon);
int rm_module_mon_is_running(rm_module_mon_t *mon);

/*
 * One deterministic loop iteration (golden 100 ms body): drain the inbox,
 * run the 300 ms 0x1500 poll, the power/heat loop, the base telemetry,
 * the armor/camera/power/module sub-cadences and the offline counter
 * decrement.  Returns the number of inbox events drained.
 */
size_t rm_module_mon_step(rm_module_mon_t *mon, uint64_t now_ms);

/* Golden helpers (also used directly by tests). */
void rm_module_mon_send_robot_info(rm_module_mon_t *mon, uint8_t recv_id,
                                   uint8_t recv_version, uint8_t recv_attr);
void rm_module_mon_send_kick_out_state(rm_module_mon_t *mon,
                                       uint8_t kick_state);
void rm_module_mon_apply_work_mode(rm_module_mon_t *mon, int work_mode);
void rm_module_mon_forward_cmd_0x2f(rm_module_mon_t *mon,
                                    const uint8_t *frame, size_t len);
/*
 * enter_kick_out_mode()/leave_kick_out_mode(): drop/restore the 0x1600 and
 * IR-command (0x20000003) subscriptions.  Wired to the game-state
 * kick_out_active hook by the supervisor.
 */
void rm_module_mon_set_kick_out(rm_module_mon_t *mon, int active);
/* Diagnostics: is a topic currently attached to the module inbox? */
int rm_module_mon_topic_attached(rm_module_mon_t *mon, uint32_t topic);
/* module_state_poll_thread(): send one 0x1500 request now. */
void rm_module_mon_poll_now(rm_module_mon_t *mon);

/* server_if service. */
void rm_module_mon_server_if_init(rm_module_mon_t *mon);
void rm_module_mon_server_if_tmp(rm_module_mon_t *mon);
/* server_if_timer_cb(): switch the active interface back to the server. */
void rm_module_mon_server_if_timer_cb(rm_module_mon_t *mon);
int rm_module_mon_server_if_get(rm_module_mon_t *mon);

/* Diagnostics. */
uint32_t rm_module_mon_poll_count(rm_module_mon_t *mon);
int rm_module_mon_kick_out_active(rm_module_mon_t *mon);
uint8_t rm_module_mon_kick_out_stash(rm_module_mon_t *mon);
uint32_t rm_module_mon_game_start_count(rm_module_mon_t *mon);
/* read_version_module_info_handle(): last serial number per module id. */
uint32_t rm_module_mon_version_sn(rm_module_mon_t *mon, uint32_t module_id);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_MODULE_MON_H */
