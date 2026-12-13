/*
 * RM MC02 v2 - thread-safe referee game/robot state.
 *
 * Golden references: cluster_09_game_state.c (GameState_* / RobotState_*),
 * cluster_20_misc_0.c (enterDeadState / enterLiveState / login status /
 * lurk state), cluster_22_misc_2.c (prepare_work_mode / enter_offline_mode /
 * enter_kick_out_mode / leave_kick_out_mode).
 *
 * Work mode values (RobotState_SetWorkMode):
 *   0 none, 1 offline/live, 2 game, 3 dead, 4..6 match areas,
 *   7 offline area, 8 kick-out.  Setting mode 1 while the current mode is 2
 *   transitions to 3 (dead), exactly like the golden setter.
 */
#ifndef RM_DOMAIN_GAME_STATE_H
#define RM_DOMAIN_GAME_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_MODULE_COUNT 0x21u
#define RM_MODULE_SERVER_ID 0x20u
#define RM_GAME_SHOOTER_COUNT 3u

/* Game progress (official referee enum, game status wire command). */
#define RM_GAME_PROGRESS_NOT_STARTED 0u
#define RM_GAME_PROGRESS_PREPARE 1u
#define RM_GAME_PROGRESS_SELF_CHECK 2u
#define RM_GAME_PROGRESS_COUNTDOWN 3u
#define RM_GAME_PROGRESS_FIGHTING 4u
#define RM_GAME_PROGRESS_CALCULATING 5u
#define RM_GAME_PROGRESS_FINISHED 6u

/* Light-effect bits from game_control_robot_handle / armor hits. */
#define RM_LIGHT_BIT_ARMOR_17MM 0x00100000u
#define RM_LIGHT_BIT_ARMOR_42MM 0x00200000u
#define RM_LIGHT_BIT_FIND_ROBOT 0x00400000u
#define RM_LIGHT_BIT_REVIVE 0x01000000u
#define RM_LIGHT_BIT_KICK_OUT 0x02000000u

/*
 * Server light-effect bits (game status wire command, word at +0x10).
 * The two low-order bits select one of five server-driven fx states
 * (0..4, indexed by the golden g_light_fx_state_param[5] table); the
 * remaining bits are independent toggles consumed by the light manager.
 */
#define RM_SERVER_LIGHT_STATE_MASK 0x00000003u /* fx state 0..4                 */
#define RM_SERVER_LIGHT_BIT_0      0x00000001u /* fx state odd                  */
#define RM_SERVER_LIGHT_BIT_1      0x00000002u /* fx state 1 or 2               */
#define RM_SERVER_LIGHT_BIT_2      0x00000004u /* fx state bit 2                */
#define RM_SERVER_LIGHT_BIT_3      0x00000008u
#define RM_SERVER_LIGHT_BIT_5      0x00000020u
#define RM_SERVER_LIGHT_BIT_6      0x00000040u
#define RM_SERVER_LIGHT_BIT_7      0x00000080u
#define RM_SERVER_LIGHT_BIT_8      0x00000100u
#define RM_SERVER_LIGHT_BIT_10     0x00000400u
#define RM_SERVER_LIGHT_BIT_11     0x00000800u

typedef struct rm_game_state rm_game_state_t;

rm_game_state_t *rm_game_state_create(void);
void rm_game_state_destroy(rm_game_state_t *gs);

/* ---- work mode / area ---- */
void rm_game_state_set_work_mode(rm_game_state_t *gs, int work_mode);
void rm_game_state_set_work_mode_direct(rm_game_state_t *gs, uint8_t work_mode,
                                         const uint8_t *area);
uint8_t rm_game_state_get_work_mode(rm_game_state_t *gs);
void rm_game_state_set_area(rm_game_state_t *gs, uint8_t area);
uint8_t rm_game_state_get_area(rm_game_state_t *gs);

/* ---- game data ---- */
void rm_game_state_set_progress(rm_game_state_t *gs, uint8_t progress);
uint8_t rm_game_state_get_progress(rm_game_state_t *gs);
void rm_game_state_set_remain_time(rm_game_state_t *gs, uint16_t remain_time);
uint16_t rm_game_state_get_remain_time(rm_game_state_t *gs);
void rm_game_state_set_utc_time(rm_game_state_t *gs, uint32_t utc_time);
uint32_t rm_game_state_get_utc_time(rm_game_state_t *gs);
void rm_game_state_set_level(rm_game_state_t *gs, uint8_t level);
uint8_t rm_game_state_get_level(rm_game_state_t *gs);
void rm_game_state_get_hp(rm_game_state_t *gs, int32_t *current, int32_t *max);
int rm_game_state_update_hp(rm_game_state_t *gs, const int32_t *current,
                            const int32_t *max);
int32_t rm_game_state_deduct_hp(rm_game_state_t *gs, int32_t damage,
                                int32_t *before);
void rm_game_state_set_cur_hp(rm_game_state_t *gs, int32_t cur_hp);
int32_t rm_game_state_get_cur_hp(rm_game_state_t *gs);
void rm_game_state_set_max_hp(rm_game_state_t *gs, int32_t max_hp);
int32_t rm_game_state_get_max_hp(rm_game_state_t *gs);
void rm_game_state_set_alive_state(rm_game_state_t *gs, uint16_t alive);
uint16_t rm_game_state_get_alive_state(rm_game_state_t *gs);
void rm_game_state_set_base_inverted_shield(rm_game_state_t *gs,
                                            uint16_t shield);
uint16_t rm_game_state_get_base_inverted_shield(rm_game_state_t *gs);

void rm_game_state_set_light_effect_bits(rm_game_state_t *gs,
                                         uint32_t bits);
void rm_game_state_clear_light_effect_bits(rm_game_state_t *gs,
                                           uint32_t bits);
void rm_game_state_set_light_effect(rm_game_state_t *gs, uint32_t value);
uint32_t rm_game_state_get_light_effect(rm_game_state_t *gs);
void rm_game_state_set_server_light_effect(rm_game_state_t *gs,
                                           uint32_t value);
uint32_t rm_game_state_get_server_light_effect(rm_game_state_t *gs);

void rm_game_state_set_shoot_heat(rm_game_state_t *gs, uint32_t idx,
                                  float heat);
float rm_game_state_get_shoot_heat(rm_game_state_t *gs, uint32_t idx);
void rm_game_state_set_shoot_heat_threshold(rm_game_state_t *gs,
                                            uint32_t idx, float threshold);
float rm_game_state_get_shoot_heat_threshold(rm_game_state_t *gs,
                                             uint32_t idx);
void rm_game_state_set_shoot_heat_cd(rm_game_state_t *gs, uint32_t idx,
                                     float cd);
float rm_game_state_get_shoot_heat_cd(rm_game_state_t *gs, uint32_t idx);

/* ---- module tracking ---- */
void rm_game_state_module_state_update(rm_game_state_t *gs, uint32_t idx,
                                       uint8_t state);
uint8_t rm_game_state_module_state_get(rm_game_state_t *gs, uint32_t idx);
void rm_game_state_module_errno_set(rm_game_state_t *gs, uint32_t idx,
                                    uint8_t code);
uint8_t rm_game_state_module_errno_get(rm_game_state_t *gs, uint32_t idx);
void rm_game_state_module_cnt_set(rm_game_state_t *gs, uint32_t idx,
                                  uint16_t cnt);
uint16_t rm_game_state_module_offline_cnt_get(rm_game_state_t *gs,
                                              uint32_t idx);
int rm_game_state_module_is_online(rm_game_state_t *gs, uint8_t idx);
void rm_game_state_module_online_add(rm_game_state_t *gs, uint8_t idx);
void rm_game_state_module_forget(rm_game_state_t *gs, uint8_t idx);
void rm_game_state_module_online_dec(rm_game_state_t *gs, uint8_t idx);
typedef void (*rm_module_offline_cb_t)(void *user, uint8_t module_idx);
void rm_game_state_module_offline_cnt_dec(rm_game_state_t *gs,
                                          rm_module_offline_cb_t cb,
                                          void *user);
/* cfg_bytes are the six module descriptor bytes at RobotCfgTab +2. */
void rm_game_state_module_in_use_update(rm_game_state_t *gs,
                                        const uint8_t cfg_bytes[6]);
void rm_game_state_set_module_in_use(rm_game_state_t *gs, uint8_t count,
                                     uint64_t mask);
uint8_t rm_game_state_get_module_in_use_count(rm_game_state_t *gs);
uint64_t rm_game_state_get_module_in_use_mask(rm_game_state_t *gs);
uint64_t rm_game_state_get_module_online_mask(rm_game_state_t *gs);
uint8_t rm_game_state_get_module_online_count(rm_game_state_t *gs);
int rm_game_state_module_get_in_use_bit(rm_game_state_t *gs, uint32_t idx);
void rm_game_state_ignore_offline_module(rm_game_state_t *gs);
void rm_game_state_module_get_real_offline(rm_game_state_t *gs,
                                           uint8_t *count, uint64_t *mask);

/* ---- pose data (0x1204) ---- */
/*
 * The golden cache is g_game_chassis_pose_x[9] at 0x48ae50: three rows of
 * three raw 32-bit words, stride 12.  Row 0 (chassis) feeds the offline
 * telemetry path, row 1 (robot2) the module-0x0c online path.  The words
 * arrive little-endian on the wire, so the raw 12 bytes are kept verbatim.
 */
void rm_game_state_set_pose(rm_game_state_t *gs, uint32_t slot, float x,
                            float y, float theta);
void rm_game_state_set_pose_wire(rm_game_state_t *gs, uint32_t slot,
                                 const uint8_t wire[12]);
void rm_game_state_get_pose_wire(rm_game_state_t *gs, uint32_t slot,
                                 uint8_t out[12]);
void rm_game_state_get_chassis_pose(rm_game_state_t *gs, uint32_t slot,
                                    float *x, float *y, float *theta);
void rm_game_state_get_robot2_pose(rm_game_state_t *gs, float *x, float *y,
                                   float *theta);

/* ---- misc state owned by the game monitor ---- */
void rm_game_state_set_lurk_state(rm_game_state_t *gs, uint8_t lurk);
uint8_t rm_game_state_get_lurk_state(rm_game_state_t *gs);
void rm_game_state_set_last_login_status(rm_game_state_t *gs, uint8_t status);
uint8_t rm_game_state_get_last_login_status(rm_game_state_t *gs);

/* ------------------------------------------------------------------ */
/* Work-mode transitions and dependency-injected helpers               */
/* ------------------------------------------------------------------ */

typedef struct rm_game_ctx {
    rm_game_state_t *state;
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_power_shooter_t *power;

    void *user;
    /* Optional external effects; NULL callbacks are no-ops. */
    void (*wifi_connect_type)(void *user, uint8_t ssid_type);
    void (*wifi_connect_ssid)(void *user, const char *ssid);
    uint8_t (*wifi_get_setup_type)(void *user);
    void (*camera_update)(void *user);
    void (*ui_enter_game_area)(void *user);
    void (*send_kick_state)(void *user, uint8_t state);
    void (*send_robot_info)(void *user);
    /*
     * Kick-out entry/exit: golden enter_kick_out_mode() unsubscribes the
     * 0x1600 game-status and IR-command handlers (unless the stashed area
     * is 1) and leave_kick_out_mode() re-subscribes them.
     */
    void (*kick_out_active)(void *user, int active);
    /* 0x0002 revive: light_manager_set_revive_progress(progress). */
    void (*revive_progress)(void *user, uint16_t progress);
    /* Successful 0x0023 commit: armor_reset_cfg(). */
    void (*armor_reset_cfg)(void *user);
    /* 0x0085: freeze HMI refresh and paint the update screen. */
    void (*app_update_mode)(void *user);
    /* Optional SSID-type hints for the 0x0020 login predicate. */
    uint8_t (*wifi_get_cur_type)(void *user);
} rm_game_ctx_t;

void rm_game_prepare_work_mode(rm_game_ctx_t *ctx, uint8_t work_mode);
void rm_game_enter_offline_mode(rm_game_ctx_t *ctx);
void rm_game_enter_kick_out_mode(rm_game_ctx_t *ctx);
void rm_game_leave_kick_out_mode(rm_game_ctx_t *ctx);
void rm_game_cancel_kick_out_mode(rm_game_ctx_t *ctx);
void rm_game_apply_work_mode(rm_game_ctx_t *ctx, int work_mode);
uint8_t rm_game_get_kick_out_stash(rm_game_ctx_t *ctx);
int rm_game_get_kick_out_active(rm_game_ctx_t *ctx);

/* enterDeadState / enterLiveState (only effective in work mode 1). */
void rm_game_enter_dead_state(rm_game_ctx_t *ctx);
void rm_game_enter_live_state(rm_game_ctx_t *ctx);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_GAME_STATE_H */
