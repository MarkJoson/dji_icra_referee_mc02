/*
 * RM MC02 v2 - five-channel light manager.
 *
 * Golden reference: cluster_06_ui_render.c (all light_manager_* units and
 * light_manager_thread_main @0x00423d50, plus the static descriptor table
 * at .data 0x4893e0 extracted from the golden ELF).
 *
 * Five channels are driven independently:
 *   ch0  main board LEDs        (0x1154 solid / 0x1156 bar / 0x1157 charge)
 *   ch1  auxiliary revive LEDs  (0x1154 / 0x1158 blink / 0x1160 revive)
 *   ch2  team ring              (0x2b / 5 / 0x1158)
 *   ch3  top LEDs               (0x2b / 6)
 *   ch4  shooter LEDs           (0x2b, three sub-channels 0/1/2)
 *
 * Every 50 ms iteration recomputes the effect bitmask from
 * GameState_GetLightEffect() / GameState_GetServerLightEffect(), the three
 * shooter heat levels, the module offline/fault masks and lurk/work modes,
 * then every second iteration selects, for every enabled channel, the
 * highest-priority handler whose effect bit is set.  The descriptor table
 * below reproduces the golden 5 x 29 {priority, effect} pairs and the
 * unsigned priority comparison exactly (including the -1 "lights off"
 * handler winning over everything).
 *
 * Wire commands and their payload images (big-endian, verified):
 *   0x002b  [channel, R, G, B]                         (4 bytes)
 *   0x0005  [R, G, B, 0]                               (4 bytes)
 *   0x0006  [R, G, B, 0]                               (4 bytes)
 *   0x1154  FE channel 01 B R G 00                     (7 bytes)
 *   0x1156  FE 01 01 level B R G 00                    (8 bytes)
 *   0x1157  FE 01 01 00 level 02 01 00 dur_be color    (16 bytes)
 *   0x1158  FE channel 01 01 32 FF period_be B R G 00
 *           B R G 00                                   (18 bytes)
 *   0x1160  02 level 01 01 4B 00 DC 00 00 00 B R G 00
 *           00 00 00 00                                (19 bytes)
 *   0x1162  [channel]                                  (1 byte)
 *   0x1502  [payload byte]                             (1 byte)
 * Colour words are packed 0xRRGGBB00 (LIGHT_WHITE 0x80808000,
 * LIGHT_GREEN 0x00800000, LIGHT_YELLOW 0x80800000, LIGHT_PURPLE
 * 0x80008000, LIGHT_DARK 0x00000000).
 *
 * The three shooter heat timers (600 ms) are registered on rm_stimer_mgr_t
 * and clear the per-shooter glow bits, exactly like the golden callbacks.
 */
#ifndef RM_DOMAIN_LIGHT_MGR_H
#define RM_DOMAIN_LIGHT_MGR_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/core/stimer.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_LIGHT_CHANNELS 5u
#define RM_LIGHT_EFFECT_BITS 29u
#define RM_LIGHT_LOOP_PERIOD_MS 50u
#define RM_LIGHT_BLINK_INTERVAL 10u
#define RM_LIGHT_SHOOTER_TIMER_MS 600u

/* Colour words (golden rodata 0x004498bc..0x004498d4). */
#define RM_LIGHT_PURPLE 0x80008000u
#define RM_LIGHT_YELLOW 0x80800000u
#define RM_LIGHT_GREEN 0x00800000u
#define RM_LIGHT_WHITE 0x80808000u
#define RM_LIGHT_DARK 0x00000000u

/* Full-brightness RGB words packed 0xRRGGBB00 (module_mon uses these too). */
#define RM_LIGHT_RGB_RED 0xff000000u
#define RM_LIGHT_RGB_BLUE 0x0000ff00u
#define RM_LIGHT_RGB_GREEN RM_LIGHT_RGB_BLUE /* Legacy name for this word. */

/* Effect ids: one per golden light_manager_* mode function. */
typedef enum rm_light_effect {
    RM_LIGHT_FX_NONE = 0,
    RM_LIGHT_FX_HP_BAR,             /* show_hp_bar_ch0                 */
    RM_LIGHT_FX_IDLE_LEVEL,         /* show_idle_level_ch0             */
    RM_LIGHT_FX_HP_BAR_CHARGE,      /* show_hp_bar_charge_ch0          */
    RM_LIGHT_FX_GREEN_HP_BAR,       /* show_green_hp_bar_ch0           */
    RM_LIGHT_FX_SET_GREEN,          /* set_green_ch0                   */
    RM_LIGHT_FX_FLASH_HIT_WHITE,    /* flash_hit_white_ch0/ch1         */
    RM_LIGHT_FX_FLASH_TIMED_WHITE,  /* flash_timed_white_ch0/ch1       */
    RM_LIGHT_FX_REVIVE_CH0,         /* show_revive_progress_ch0        */
    RM_LIGHT_FX_REVIVE_CH1,         /* show_revive_progress_ch1        */
    RM_LIGHT_FX_SHOW_STEADY_CH1,    /* 0x00424944 idle ch1             */
    RM_LIGHT_FX_FLASH_DARK,         /* flash_dark_*                    */
    RM_LIGHT_FX_FLASH_YELLOW,       /* flash_yellow_*                  */
    RM_LIGHT_FX_BLINK_YELLOW_CH1,   /* blink_yellow_ch1                */
    RM_LIGHT_FX_BLINK_WHITE_CH1,    /* blink_white_ch1                 */
    RM_LIGHT_FX_FLASH_SOLID,        /* flash_green/team/white          */
    RM_LIGHT_FX_BLINK_FIND_ROBOT,   /* blink_find_robot_ch0/ch1        */
    RM_LIGHT_FX_BLINK_KICK_OUT,     /* blink_kick_out_ch0              */
    RM_LIGHT_FX_BLINK_IR_CH0,       /* blink_ir_recv_ch0               */
    RM_LIGHT_FX_SET_WHITE,          /* set_white_ch0                   */
    RM_LIGHT_FX_STEADY_CH2,         /* show_steady_team_ch2            */
    RM_LIGHT_FX_BLINK_TEAM_CH2,     /* blink_team_ch2                  */
    RM_LIGHT_FX_FLASH_DARK_CH2,     /* flash_hit_dark/lights_off ch2   */
    RM_LIGHT_FX_FLASH_WHITE_CH2,    /* flash_white_ch2                 */
    RM_LIGHT_FX_LURK_CH3,           /* show_lurk_team_ch3              */
    RM_LIGHT_FX_PULSE_PURPLE_CH3,   /* pulse_purple_ch3                */
    RM_LIGHT_FX_BLINK_PURPLE_CH3,   /* blink_purple_robot_ch3          */
    RM_LIGHT_FX_BLINK_TEAM_WHITE_CH3, /* blink_team_white_ch3          */
    RM_LIGHT_FX_STEADY_CH4,         /* show_steady_team_ch4            */
    RM_LIGHT_FX_PULSE_HEAT_CH4,     /* pulse_heat_ch4                  */
    RM_LIGHT_FX_DECAY_HEAT_CH4,     /* decay_heat_glow_ch4             */
    RM_LIGHT_FX_FLASH_DIM_TEAM_CH4, /* flash_dim_team_ch4              */
    RM_LIGHT_FX_BLINK_IR_CH4,       /* blink_ir_recv_ch4               */
    RM_LIGHT_FX_BLINK_BULLET_CH4,   /* blink_bullet_test_ch4           */
    RM_LIGHT_FX_COUNT
} rm_light_effect_t;

typedef struct rm_light_mgr rm_light_mgr_t;
typedef struct rm_errno_db rm_errno_db_t;

typedef struct rm_light_mgr_cfg {
    rm_event_bus_t *bus;        /* required: 0x1200 and 0x1502 topics */
    rm_proto_engine_t *engine;  /* wire sink; NULL suppresses sends    */
    rm_stimer_mgr_t *stimer;    /* optional: shooter glow timers       */
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_game_state_t *game_state;
    rm_power_shooter_t *power;
    rm_errno_db_t *errno_db;
} rm_light_mgr_cfg_t;

rm_light_mgr_t *rm_light_mgr_create(const rm_light_mgr_cfg_t *cfg);
void rm_light_mgr_destroy(rm_light_mgr_t *light);

rm_err_t rm_light_mgr_start(rm_light_mgr_t *light); /* 50 ms loop thread */
void rm_light_mgr_stop(rm_light_mgr_t *light);
int rm_light_mgr_is_running(rm_light_mgr_t *light);

/*
 * One deterministic 50 ms iteration.  Drains the inbox, expires the
 * shooter timers (when no stimer manager is configured), recomputes the
 * effect mask and, on every second iteration, runs the selected effects.
 */
void rm_light_mgr_step(rm_light_mgr_t *light, uint64_t now_ms);

/* Golden control API. */
void rm_light_manager_off(rm_light_mgr_t *light);
void rm_light_manager_on(rm_light_mgr_t *light);
uint32_t rm_light_manager_is_off(rm_light_mgr_t *light);
void rm_light_manager_bullet_test_on(rm_light_mgr_t *light);
void rm_light_manager_bullet_test_off(rm_light_mgr_t *light);
uint32_t rm_light_manager_bullet_test_is_off(rm_light_mgr_t *light);
void rm_light_manager_online(rm_light_mgr_t *light, uint8_t module_type);
void rm_light_manager_offline(rm_light_mgr_t *light, uint8_t module_type);
void rm_light_manager_set_revive_progress(rm_light_mgr_t *light,
                                          uint16_t progress);
void rm_light_manager_ir_recv_handler(rm_light_mgr_t *light);

typedef struct rm_light_channel_status {
    int enabled;
    int manual_set;
    int manual_active;
    int manual_dispatched;
    uint32_t manual_color;
    rm_light_effect_t effect;
    uint32_t priority;
} rm_light_channel_status_t;

#define RM_LIGHT_API_MASK ((1u << RM_LIGHT_EFFECT_BITS) - 1u)
uint32_t rm_light_api_effect(rm_light_mgr_t *light, uint32_t mask, int set);
void rm_light_api_color(rm_light_mgr_t *light, unsigned channel,
                        uint32_t color, int set);
void rm_light_api_status(rm_light_mgr_t *light, rm_light_channel_status_t *out,
                         uint32_t *effect_mask);
void rm_light_api_reset(rm_light_mgr_t *light);

/* Diagnostics for tests. */
uint32_t rm_light_mgr_effect_mask(rm_light_mgr_t *light);
uint32_t rm_light_mgr_shooter_fx_mask(rm_light_mgr_t *light);
uint32_t rm_light_mgr_channel_tick(rm_light_mgr_t *light, uint32_t channel);
int rm_light_mgr_channel_enabled(rm_light_mgr_t *light, uint32_t channel);
rm_light_effect_t rm_light_mgr_channel_effect(rm_light_mgr_t *light,
                                              uint32_t channel);
uint32_t rm_light_mgr_channel_priority(rm_light_mgr_t *light,
                                       uint32_t channel);
uint32_t rm_light_mgr_active_color(rm_light_mgr_t *light);
uint32_t rm_light_mgr_team_color(rm_light_mgr_t *light);
void rm_light_mgr_colors(rm_light_mgr_t *light, uint32_t *active,
                         uint32_t *team, uint8_t *robot_color);
/* Force one effect bit without waiting for game state. */
void rm_light_mgr_set_effect_bits(rm_light_mgr_t *light, uint32_t bits);
void rm_light_mgr_clear_effect_bits(rm_light_mgr_t *light, uint32_t bits);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_LIGHT_MGR_H */
