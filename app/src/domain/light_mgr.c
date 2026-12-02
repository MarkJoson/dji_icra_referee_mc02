/*
 * RM MC02 v2 - five-channel light manager (table-driven).
 */
#include "rm/domain/light_mgr.h"

#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/domain/module_mon.h"
#include "rm/osal/osal.h"

#define LIGHT_TICK_MAX 0xffffffffu

typedef struct rm_light_desc {
    uint32_t priority; /* compared as unsigned, exactly like the golden */
    rm_light_effect_t effect;
    uint8_t color;
} rm_light_desc_t;

enum {
    LCOL_ACTIVE = 0,
    LCOL_DARK = 1,
    LCOL_YELLOW = 2,
    LCOL_GREEN = 3,
    LCOL_WHITE = 4,
    LCOL_PURPLE = 5
};

#define FX_RM_LIGHT_NONE RM_LIGHT_FX_NONE

/*
 * 5 x 29 descriptor table extracted from the golden .data image at
 * 0x004893e0 (entry stride 0x28, priority field at +4).
 */
static const rm_light_desc_t k_light_table[RM_LIGHT_CHANNELS]
                                          [RM_LIGHT_EFFECT_BITS] = {
    { /* ch0: main board */
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x6u, RM_LIGHT_FX_IDLE_LEVEL, 0},
      {0xcu, RM_LIGHT_FX_HP_BAR_CHARGE, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x2u, RM_LIGHT_FX_FLASH_YELLOW, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0xdu, RM_LIGHT_FX_GREEN_HP_BAR, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x12u, RM_LIGHT_FX_SET_GREEN, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x10u, RM_LIGHT_FX_FLASH_HIT_WHITE, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0x13u, RM_LIGHT_FX_FLASH_TIMED_WHITE, 0},
      {0x16u, RM_LIGHT_FX_REVIVE_CH0, 0},
      {0x15u, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x17u, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x14u, RM_LIGHT_FX_FLASH_YELLOW, 0},
      {0xfffffffeu, RM_LIGHT_FX_NONE, 0},
      {0xfffffffdu, RM_LIGHT_FX_BLINK_FIND_ROBOT, 0},
      {0xffffffffu, RM_LIGHT_FX_FLASH_DARK, 0},
      {0xfffffffcu, RM_LIGHT_FX_BLINK_IR_CH0, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {0xfffffffau, RM_LIGHT_FX_BLINK_KICK_OUT, 0},
      {0x12u, RM_LIGHT_FX_SET_WHITE, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
    },
    { /* ch1: revive / auxiliary */
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x6u, RM_LIGHT_FX_SHOW_STEADY_CH1, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x2u, RM_LIGHT_FX_BLINK_YELLOW_CH1, 0},
      {0x1u, RM_LIGHT_FX_FLASH_YELLOW, 0},
      {0x9u, RM_LIGHT_FX_FLASH_YELLOW, 0},
      {0xau, RM_LIGHT_FX_BLINK_YELLOW_CH1, 0},
      {0xcu, RM_LIGHT_FX_BLINK_WHITE_CH1, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x12u, RM_LIGHT_FX_FLASH_SOLID, LCOL_GREEN},
      {0xdu, RM_LIGHT_FX_BLINK_WHITE_CH1, 0},
      {0x10u, RM_LIGHT_FX_FLASH_HIT_WHITE, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x13u, RM_LIGHT_FX_FLASH_TIMED_WHITE, 0},
      {0x16u, RM_LIGHT_FX_FLASH_SOLID, LCOL_ACTIVE},
      {0x15u, RM_LIGHT_FX_FLASH_SOLID, LCOL_ACTIVE},
      {0x17u, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x14u, RM_LIGHT_FX_FLASH_SOLID, LCOL_ACTIVE},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0xfffffffdu, RM_LIGHT_FX_BLINK_FIND_ROBOT, 0},
      {0xffffffffu, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
      {0x12u, RM_LIGHT_FX_FLASH_SOLID, LCOL_WHITE},
      {0x0u, RM_LIGHT_FX_REVIVE_CH1, 0},
    },
    { /* ch2: team ring */
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0xcu, RM_LIGHT_FX_BLINK_TEAM_CH2, 0},
      {0xbu, RM_LIGHT_FX_BLINK_TEAM_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0xdu, RM_LIGHT_FX_BLINK_TEAM_CH2, 0},
      {0x10u, RM_LIGHT_FX_FLASH_DARK_CH2, 0},
      {0xfu, RM_LIGHT_FX_FLASH_DARK_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x16u, RM_LIGHT_FX_FLASH_SOLID, LCOL_ACTIVE},
      {0x15u, RM_LIGHT_FX_FLASH_SOLID, LCOL_ACTIVE},
      {0x17u, RM_LIGHT_FX_FLASH_WHITE_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0xffffffffu, RM_LIGHT_FX_FLASH_DARK_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH2, 0},
    },
    { /* ch3: top LEDs */
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x1u, RM_LIGHT_FX_PULSE_PURPLE_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x16u, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x15u, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x17u, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0xffffffffu, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x0u, RM_LIGHT_FX_LURK_CH3, 0},
      {0x2u, RM_LIGHT_FX_BLINK_PURPLE_CH3, 0},
      {0x3u, RM_LIGHT_FX_BLINK_TEAM_WHITE_CH3, 0},
    },
    { /* ch4: shooter LEDs */
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x8u, RM_LIGHT_FX_PULSE_HEAT_CH4, 0},
      {0x7u, RM_LIGHT_FX_DECAY_HEAT_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x16u, RM_LIGHT_FX_FLASH_DIM_TEAM_CH4, 0},
      {0x15u, RM_LIGHT_FX_FLASH_DIM_TEAM_CH4, 0},
      {0x17u, RM_LIGHT_FX_FLASH_DARK, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0xffffffffu, RM_LIGHT_FX_FLASH_DARK, 0},
      {0xfffffffcu, RM_LIGHT_FX_BLINK_IR_CH4, 0},
      {0xfffffffbu, RM_LIGHT_FX_BLINK_BULLET_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
      {0x0u, RM_LIGHT_FX_STEADY_CH4, 0},
    },
};

typedef struct rm_light_chan {
    rm_light_effect_t effect;
    uint32_t priority;
    uint32_t tick;
    uint8_t enabled;
    uint8_t changed;
} rm_light_chan_t;

struct rm_light_mgr {
    rm_light_mgr_cfg_t cfg;
    rm_mutex_t lock;
    rm_event_inbox_t *inbox;
    rm_thread_t thread;
    int running;
    int stopping;

    uint64_t now_ms;
    uint32_t phase;

    uint8_t pending[10];
    rm_light_chan_t chan[RM_LIGHT_CHANNELS];

    uint32_t effect_mask;
    uint32_t shooter_fx_mask;
    uint32_t active_color;
    uint32_t team_color;
    uint32_t enemy_color;
    uint8_t robot_color;

    uint16_t revive_progress;
    uint16_t hp_percent_last;
    uint8_t hp_update_debounce;
    uint32_t hp_flash_deadline;
    uint32_t shoot_flash_deadline;
    uint32_t shoot_flash_timestamp;
    uint16_t revive_progress_last;
    uint8_t revive_anim_state;
    uint32_t game_level_cache;
    uint32_t game_progress_cache;
    int8_t module_color_variant;
    uint8_t color_blink_toggle;

    rm_stimer_t *shooter_timer[3];
    uint64_t shooter_glow_until[3];
    uint8_t last_1502;
};

/* ------------------------------------------------------------------ */
/* Wire emitters                                                       */
/* ------------------------------------------------------------------ */

static void lm_send(rm_light_mgr_t *light, uint8_t recv_type, uint8_t recv_mod,
                    uint8_t recv_attr, uint8_t version, int v0,
                    uint16_t cmd, const void *payload, size_t len,
                    uint8_t retry, uint16_t period, uint8_t band,
                    uint8_t crypto)
{
    rm_proto_sendcfg_t cfg;

    if (light->cfg.engine == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = recv_type;
    cfg.receiver_module_type = recv_mod;
    cfg.receiver_module_attr = recv_attr;
    cfg.version = version;
    cfg.retry = retry;
    cfg.period_ms = period;
    cfg.band = band;
    cfg.crypto = crypto;
    if (v0) {
        (void)rm_proto_send_v0(light->cfg.engine, &cfg, cmd, payload, len);
    } else {
        (void)rm_proto_send(light->cfg.engine, &cfg, cmd, payload, len);
    }
}

/* 0x002b: {channel, R, G, B} */
static void lm_color_2b(rm_light_mgr_t *light, uint8_t rt, uint8_t mt,
                        uint8_t attr, uint32_t color, uint8_t channel)
{
    uint8_t p[4];

    p[0] = channel;
    p[1] = (uint8_t)(color >> 24);
    p[2] = (uint8_t)(color >> 16);
    p[3] = (uint8_t)(color >> 8);
    lm_send(light, rt, mt, attr, RM_PROTO_VERSION_V1, 0, 0x002bu, p,
            sizeof(p), 1u, 0u, 0u, 0u);
}

/* command 5 / 6: {R, G, B, 0} */
static void lm_color_56(rm_light_mgr_t *light, uint16_t cmd, uint8_t rt,
                        uint8_t mt, uint8_t attr, uint32_t color)
{
    uint8_t p[4];

    p[0] = (uint8_t)(color >> 24);
    p[1] = (uint8_t)(color >> 16);
    p[2] = (uint8_t)(color >> 8);
    p[3] = 0u;
    lm_send(light, rt, mt, attr, RM_PROTO_VERSION_V1, 0, cmd, p, sizeof(p),
            1u, 0u, 0u, 0u);
}

/* 0x1162 reset */
static void lm_reset(rm_light_mgr_t *light, uint8_t channel)
{
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, 0x1162u, &channel,
            sizeof(channel), 1u, 0u, 0u, 0u);
}

/* 0x1154 solid */
static void lm_solid(rm_light_mgr_t *light, uint8_t channel, uint32_t color)
{
    uint8_t p[7];

    p[0] = 0xfeu;
    p[1] = channel;
    p[2] = 1u;
    p[3] = (uint8_t)(color >> 8);
    p[4] = (uint8_t)(color >> 24);
    p[5] = (uint8_t)(color >> 16);
    p[6] = 0u;
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, 0x1154u, p,
            sizeof(p), 1u, 0u, 0u, 0u);
}

/* 0x1158 blink */
static void lm_blink(rm_light_mgr_t *light, uint8_t channel, uint32_t color_a,
                     uint32_t color_b, uint32_t period)
{
    uint8_t p[0x12];

    p[0] = 0xfeu;
    p[1] = channel;
    p[2] = 1u;
    p[3] = 1u;
    p[4] = 0x32u;
    p[5] = 0xffu;
    /* Golden stores bswap32(period) big-endian => little-endian wire bytes. */
    rm_put_le32(p + 6, period);
    p[10] = (uint8_t)(color_a >> 8);
    p[11] = (uint8_t)(color_a >> 24);
    p[12] = (uint8_t)(color_a >> 16);
    p[13] = 0u;
    p[14] = (uint8_t)(color_b >> 8);
    p[15] = (uint8_t)(color_b >> 24);
    p[16] = (uint8_t)(color_b >> 16);
    p[17] = 0u;
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, 0x1158u, p,
            sizeof(p), 1u, 0u, 0u, 0u);
}

/* 0x1156 bar level */
static void lm_bar(rm_light_mgr_t *light, uint32_t color, uint8_t level)
{
    uint8_t p[8];

    p[0] = 0xfeu;
    p[1] = 1u;
    p[2] = 1u;
    p[3] = level;
    p[4] = (uint8_t)(color >> 8);
    p[5] = (uint8_t)(color >> 24);
    p[6] = (uint8_t)(color >> 16);
    p[7] = 0u;
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, 0x1156u, p,
            sizeof(p), 1u, 0u, 0u, 0u);
}

/* 0x1157 charge */
static void lm_charge(rm_light_mgr_t *light, uint32_t color,
                      uint32_t hp_percent, uint32_t duration)
{
    uint8_t p[0x10];
    uint8_t level = (uint8_t)((float)hp_percent / 100.0f * 30.0f);

    p[0] = 0xfeu;
    p[1] = 1u;
    p[2] = 1u;
    p[3] = 0u;
    p[4] = level;
    p[5] = 2u;
    p[6] = 1u;
    p[7] = 0u;
    /* Golden bswaps the duration before the BE store => LE wire order. */
    rm_put_le32(p + 8, duration);
    p[12] = (uint8_t)(color >> 8);
    p[13] = (uint8_t)(color >> 24);
    p[14] = (uint8_t)(color >> 16);
    p[15] = 0u;
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, 0x1157u, p,
            sizeof(p), 1u, 0u, 0u, 0u);
}

/* 0x1160 revive progress (channel 2) */
static void lm_revive_ch1(rm_light_mgr_t *light, uint8_t level,
                          uint32_t color)
{
    uint8_t p[0x13];

    memset(p, 0, sizeof(p));
    p[0] = 2u;
    p[1] = level;
    p[2] = 1u;
    p[3] = 1u;
    p[4] = 0x4bu;
    p[5] = 0u;
    rm_put_be32(p + 6, 0xdc000000u);
    p[10] = (uint8_t)(color >> 8);
    p[11] = (uint8_t)(color >> 24);
    p[12] = (uint8_t)(color >> 16);
    p[13] = 0u;
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, 0x1160u, p,
            sizeof(p), 1u, 0u, 0u, 0u);
}

/* 0x1502 forward */
static void lm_forward_1502(rm_light_mgr_t *light, uint8_t value)
{
    lm_send(light, 5u, 7u, 0x1fu, RM_PROTO_VERSION_V1, 0, 0x1502u, &value,
            sizeof(value), 1u, 0u, 0u, 0u);
}

/* ------------------------------------------------------------------ */
/* Helpers                                                             */
/* ------------------------------------------------------------------ */

static uint32_t lm_color_value(rm_light_mgr_t *light, uint8_t selector)
{
    switch (selector) {
    case LCOL_DARK:
        return RM_LIGHT_DARK;
    case LCOL_YELLOW:
        return RM_LIGHT_YELLOW;
    case LCOL_GREEN:
        return RM_LIGHT_GREEN;
    case LCOL_WHITE:
        return RM_LIGHT_WHITE;
    case LCOL_PURPLE:
        return RM_LIGHT_PURPLE;
    case LCOL_ACTIVE:
    default:
        return light->active_color;
    }
}

static uint32_t lm_hp_percent(rm_light_mgr_t *light)
{
    int32_t max_hp;
    int32_t cur_hp;
    uint32_t percent = 100u;

    if (light->cfg.game_state == NULL) {
        return percent;
    }
    max_hp = rm_game_state_get_max_hp(light->cfg.game_state);
    if (max_hp > 0) {
        cur_hp = rm_game_state_get_cur_hp(light->cfg.game_state);
        percent = (uint32_t)((cur_hp * 100) / max_hp) & 0xffu;
        if (percent == 0u && cur_hp > 0) {
            percent = 1u;
        }
    }
    return percent;
}

static int lm_robot_type(rm_light_mgr_t *light)
{
    return light->cfg.sysparam != NULL
               ? (int)rm_sysparam_get_robot_type(light->cfg.sysparam)
               : 0;
}

static int lm_robot_color(rm_light_mgr_t *light)
{
    return light->cfg.sysparam != NULL
               ? (int)rm_sysparam_get_robot_color(light->cfg.sysparam)
               : 0;
}

static int lm_ext_speed_mon_en(rm_light_mgr_t *light)
{
    uint32_t mask;
    uint8_t type;

    if (light->cfg.sysparam == NULL) {
        return 0;
    }
    mask = rm_sysparam_get_fun_mask(light->cfg.sysparam);
    type = rm_sysparam_get_robot_type(light->cfg.sysparam);
    if ((mask & 8u) == 0u) {
        return 0;
    }
    if ((uint8_t)(type - 1u) > 2u) {
        return type == 5u;
    }
    return 1;
}

static void lm_tick_advance(rm_light_mgr_t *light, uint32_t channel)
{
    light->chan[channel].tick++;
    if (light->chan[channel].tick == LIGHT_TICK_MAX) {
        light->chan[channel].tick = 1u;
    }
}

static void lm_stop_timer(rm_light_mgr_t *light, uint32_t index)
{
    light->shooter_glow_until[index] = 0u;
    if (light->shooter_timer[index] != NULL) {
        (void)rm_stimer_stop(light->shooter_timer[index]);
    }
}

/* ------------------------------------------------------------------ */
/* Effect execution                                                    */
/* ------------------------------------------------------------------ */

static void lm_run_effect(rm_light_mgr_t *light, uint32_t channel,
                          rm_light_effect_t effect, uint8_t color_sel)
{
    rm_light_chan_t *ch = &light->chan[channel];
    uint32_t tick = ch->tick;
    uint64_t now = light->now_ms;
    int robot_color = lm_robot_color(light);
    int robot_type = lm_robot_type(light);
    uint32_t color;

    switch (effect) {
    case RM_LIGHT_FX_HP_BAR:
        if (tick == 0u) {
            lm_reset(light, 1u);
        }
        lm_bar(light, light->active_color, (uint8_t)lm_hp_percent(light));
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_IDLE_LEVEL:
        if (light->cfg.game_state != NULL &&
            rm_game_state_get_work_mode(light->cfg.game_state) == 0u) {
            if (tick == 0u) {
                lm_reset(light, 1u);
            } else if (tick < 0x1eu) {
                lm_bar(light, light->active_color,
                       (uint8_t)((tick & 0x7fu) << 1));
            }
            ch->tick = tick + 1u;
            if (ch->tick == LIGHT_TICK_MAX) {
                ch->tick = 0x1eu;
            }
        }
        break;

    case RM_LIGHT_FX_HP_BAR_CHARGE: {
        uint32_t hp = lm_hp_percent(light);
        uint32_t deadline = light->hp_flash_deadline;
        float span;
        int done = 0;

        if (tick == 0u) {
            lm_reset(light, 1u);
            done = 1;
        } else if (tick < 0x15u) {
            done = 1;
        }
        if (done == 0) {
            if (hp <= light->hp_percent_last ||
                light->hp_flash_deadline != LIGHT_TICK_MAX) {
                if (hp < light->hp_percent_last &&
                    light->hp_flash_deadline == LIGHT_TICK_MAX) {
                    lm_charge(light, RM_LIGHT_GREEN, hp, 0x1eu);
                    light->hp_percent_last = (uint16_t)hp;
                    span = (float)light->hp_percent_last / 100.0f * 30.0f *
                           30.0f;
                    light->hp_flash_deadline =
                        (uint32_t)((float)now + span);
                } else if ((hp <= light->hp_percent_last ||
                            deadline <= (uint32_t)now) &&
                           hp < light->hp_percent_last &&
                           (uint32_t)now < deadline) {
                    lm_charge(light, RM_LIGHT_GREEN, hp, 0x1eu);
                    light->hp_percent_last = (uint16_t)hp;
                    span = (float)light->hp_percent_last / 100.0f * 30.0f *
                           30.0f;
                    light->hp_flash_deadline =
                        (uint32_t)((float)now + span);
                    lm_bar(light, light->active_color, (uint8_t)hp);
                }
            } else {
                lm_charge(light, RM_LIGHT_GREEN, hp, 0x1eu);
                light->hp_percent_last = (uint16_t)hp;
                span = (float)light->hp_percent_last / 100.0f * 30.0f *
                       30.0f;
                light->hp_flash_deadline = (uint32_t)((float)now + span);
            }
            deadline = light->hp_flash_deadline;
            if (deadline < (uint32_t)now - 100u) {
                lm_bar(light, light->active_color, (uint8_t)hp);
                light->hp_flash_deadline = LIGHT_TICK_MAX;
            } else if (light->hp_percent_last != (uint16_t)hp ||
                       light->hp_flash_deadline != LIGHT_TICK_MAX) {
                light->hp_update_debounce = 0u;
            } else {
                light->hp_update_debounce++;
                if (light->hp_update_debounce >= 10u) {
                    lm_bar(light, light->active_color, (uint8_t)hp);
                }
            }
        }
        lm_tick_advance(light, channel);
        break;
    }

    case RM_LIGHT_FX_GREEN_HP_BAR:
        if (tick == 0u) {
            lm_reset(light, 1u);
        }
        lm_bar(light, RM_LIGHT_GREEN, (uint8_t)lm_hp_percent(light));
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_SET_GREEN:
        if (tick == 0u) {
            lm_reset(light, 1u);
            lm_solid(light, 1u, RM_LIGHT_GREEN);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_HIT_WHITE:
        if (channel == 0u) {
            if (tick == 0u) {
                lm_reset(light, 1u);
                lm_solid(light, 1u, RM_LIGHT_WHITE);
            } else if (tick < 3u) {
                lm_solid(light, 1u, RM_LIGHT_WHITE);
            }
        } else {
            if (tick == 0u) {
                lm_reset(light, 2u);
            } else if (tick < 3u) {
                lm_solid(light, 2u, RM_LIGHT_WHITE);
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_TIMED_WHITE:
        if (channel == 0u) {
            if (tick == 0u) {
                lm_reset(light, 1u);
                lm_solid(light, 1u, RM_LIGHT_WHITE);
            } else if (tick > 7u) {
                light->effect_mask &= ~0x10000u;
            }
        } else {
            if (tick == 0u) {
                lm_reset(light, 2u);
                lm_solid(light, 2u, RM_LIGHT_WHITE);
            } else if (tick > 7u) {
                lm_reset(light, 2u);
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_REVIVE_CH0: {
        uint16_t progress = light->revive_progress;
        uint32_t deadline;
        uint8_t pct;

        if (light->revive_progress_last != light->revive_progress) {
            light->shoot_flash_timestamp = (uint32_t)now;
            light->revive_progress_last = light->revive_progress;
        }
        deadline = light->shoot_flash_timestamp + 1000u;
        if (deadline < (uint32_t)now) {
            if (light->revive_anim_state == 0u) {
                light->revive_anim_state = 2u;
            }
        } else {
            int was_other = light->revive_anim_state != 3u;
            light->revive_anim_state = 1u;
            if (was_other) {
                light->revive_anim_state = 0u;
            }
        }
        if (light->revive_anim_state == 1u) {
            lm_reset(light, 1u);
            lm_solid(light, 1u, RM_LIGHT_DARK);
            light->revive_anim_state = 0u;
        } else {
            pct = (uint8_t)(progress & 0xffu);
            if (light->revive_anim_state == 2u) {
                lm_reset(light, 1u);
                if (pct > 0x5fu) {
                    pct = 0x5fu;
                }
                lm_bar(light, RM_LIGHT_GREEN, pct);
                light->revive_anim_state = 3u;
            }
        }
        if (tick == 0u) {
            lm_reset(light, 1u);
            lm_solid(light, 1u, RM_LIGHT_DARK);
        } else if (light->revive_anim_state != 2u) {
            if (light->shoot_flash_deadline == LIGHT_TICK_MAX) {
                float span = (float)progress / 100.0f * 30.0f;
                light->shoot_flash_deadline =
                    (uint32_t)((float)now + span);
                lm_charge(light, RM_LIGHT_GREEN, progress & 0xffu, 1u);
            }
            if (light->shoot_flash_deadline < (uint32_t)now - 100u) {
                light->shoot_flash_deadline = LIGHT_TICK_MAX;
            }
        }
        lm_tick_advance(light, channel);
        break;
    }

    case RM_LIGHT_FX_REVIVE_CH1:
        if (tick < 3u ||
            light->game_level_cache !=
                (light->cfg.game_state != NULL
                     ? rm_game_state_get_level(light->cfg.game_state)
                     : 0u) ||
            light->game_progress_cache !=
                (light->cfg.game_state != NULL
                     ? rm_game_state_get_progress(light->cfg.game_state)
                     : 0u)) {
            uint8_t level = light->cfg.game_state != NULL
                                ? rm_game_state_get_level(light->cfg.game_state)
                                : 0u;
            uint8_t progress =
                light->cfg.game_state != NULL
                    ? rm_game_state_get_progress(light->cfg.game_state)
                    : 0u;

            light->game_level_cache = level;
            light->game_progress_cache = progress;
            if (level == 0u || progress != 5u) {
                lm_reset(light, 2u);
                lm_solid(light, 2u, light->active_color);
            } else {
                lm_reset(light, 2u);
                lm_solid(light, 2u, RM_LIGHT_DARK);
                lm_revive_ch1(light, level, light->active_color);
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_SHOW_STEADY_CH1:
        if (tick == 0u) {
            lm_reset(light, 2u);
            lm_solid(light, 2u, light->active_color);
        } else if (tick < 0x1fu) {
            lm_solid(light, 2u, light->active_color);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_DARK:
        if (channel == 0u) {
            if (tick == 0u) {
                lm_reset(light, 1u);
            } else if (tick < 3u) {
                lm_solid(light, 1u, RM_LIGHT_DARK);
            }
        } else if (channel == 1u) {
            if (tick == 0u) {
                lm_reset(light, 2u);
            } else if (tick < 3u) {
                lm_solid(light, 2u, RM_LIGHT_DARK);
            }
        } else if (channel == 2u) {
            if (tick < 3u) {
                lm_color_56(light, 5u, 4u, 0u, 0u, RM_LIGHT_DARK);
            }
        } else if (channel == 3u) {
            if (tick < 3u) {
                lm_color_2b(light, 2u, 7u, 0x1fu, RM_LIGHT_DARK, 1u);
            }
        } else {
            if (tick == 0u) {
                lm_color_2b(light, 3u, 0u, 0u, RM_LIGHT_DARK, 1u);
                lm_color_2b(light, 3u, 1u, 1u, RM_LIGHT_DARK, 1u);
                lm_color_2b(light, 3u, 0u, 2u, RM_LIGHT_DARK, 1u);
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_YELLOW:
        if (channel == 0u) {
            if (tick == 0u) {
                lm_reset(light, 1u);
            } else if (tick < 3u) {
                lm_solid(light, 1u, RM_LIGHT_YELLOW);
            }
        } else {
            if (tick == 0u) {
                lm_reset(light, 2u);
            } else if (tick < 3u) {
                lm_solid(light, 2u, RM_LIGHT_YELLOW);
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_YELLOW_CH1:
        if (tick == 0u) {
            lm_reset(light, 2u);
            lm_solid(light, 2u, RM_LIGHT_DARK);
        } else if (tick < 3u) {
            lm_blink(light, 2u, RM_LIGHT_YELLOW, RM_LIGHT_DARK, 500u);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_WHITE_CH1:
        if (tick == 0u) {
            lm_reset(light, 2u);
            lm_solid(light, 2u, RM_LIGHT_DARK);
        } else if (tick < 3u) {
            lm_blink(light, 2u, RM_LIGHT_WHITE, RM_LIGHT_DARK, 200u);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_SOLID:
        color = lm_color_value(light, color_sel);
        if (channel == 1u) {
            if (tick == 0u) {
                lm_reset(light, 2u);
            } else if (tick < 3u) {
                lm_solid(light, 2u, color);
            }
        } else {
            if (tick < 3u) {
                lm_color_56(light, 5u, 4u, 0u, 0u, color);
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_FIND_ROBOT:
        if (channel == 0u) {
            if (tick == 0u) {
                lm_reset(light, 1u);
            } else if (tick > 2u) {
                break;
            }
            lm_blink(light, 1u, RM_LIGHT_GREEN, RM_LIGHT_DARK, 500u);
        } else {
            if (tick == 0u) {
                lm_reset(light, 2u);
            } else if (tick > 2u) {
                break;
            }
            lm_blink(light, 2u, RM_LIGHT_GREEN, RM_LIGHT_DARK, 500u);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_KICK_OUT:
        if (tick == 0u) {
            lm_reset(light, 1u);
        } else if (tick > 2u) {
            break;
        }
        lm_blink(light, 1u, RM_LIGHT_WHITE, RM_LIGHT_DARK, 500u);
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_IR_CH0:
        if ((tick & 1u) == 0u) {
            lm_reset(light, 1u);
            color = light->active_color;
        } else {
            color = RM_LIGHT_DARK;
        }
        lm_solid(light, 1u, color);
        if (tick > 1u) {
            light->effect_mask &= ~0x1000000u;
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_SET_WHITE:
        if (tick == 0u) {
            lm_reset(light, 1u);
            lm_solid(light, 1u, RM_LIGHT_WHITE);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_STEADY_CH2:
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            lm_color_2b(light, 4u, 0u, 0u, light->active_color, 0u);
            lm_color_56(light, 5u, 4u, 0u, 0u, light->active_color);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_TEAM_CH2:
        if (tick < 2u) {
            lm_color_56(light, 5u, 4u, 0u, 0u, RM_LIGHT_DARK);
        } else if (tick == 2u) {
            lm_color_56(light, 5u, 4u, 0u, 0u, light->active_color);
            if (tick > 1u) {
                ch->tick = 0u;
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_DARK_CH2:
        if (tick < 3u) {
            lm_color_56(light, 5u, 4u, 0u, 0u, RM_LIGHT_DARK);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_WHITE_CH2:
        if (tick < 3u) {
            lm_color_2b(light, 4u, 0u, 0u, RM_LIGHT_WHITE, 1u);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_LURK_CH3:
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            uint8_t lurk = light->cfg.game_state != NULL
                               ? rm_game_state_get_lurk_state(
                                     light->cfg.game_state)
                               : 0u;

            lm_color_2b(light, 2u, 7u, 0x1fu, light->active_color, 0u);
            color = 0u;
            if (lurk == 2u) {
                color = robot_color == 2 ? 0x0000ff00u : 0xff000000u;
            } else if (lurk == 0u) {
                color = robot_color == 2 ? 0xff000000u : 0x0000ff00u;
            }
            lm_color_56(light, 6u, 2u, 7u, 0x1fu, color);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_PULSE_PURPLE_CH3:
        if (tick == 0u) {
            lm_color_2b(light, 2u, 7u, 0x1fu, light->active_color, 0u);
            lm_color_56(light, 6u, 2u, 7u, 0x1fu, light->active_color);
        }
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            lm_color_56(light, 6u, 2u, 7u, 0x1fu, RM_LIGHT_PURPLE);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_PURPLE_CH3:
        if (robot_type == 0x80) {
            if (tick < 3u) {
                lm_color_2b(light, 2u, 7u, 0x1fu, RM_LIGHT_PURPLE, 1u);
            }
            lm_tick_advance(light, channel);
        } else {
            lm_run_effect(light, channel, RM_LIGHT_FX_LURK_CH3, 0u);
        }
        break;

    case RM_LIGHT_FX_BLINK_TEAM_WHITE_CH3:
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            lm_color_2b(light, 2u, 7u, 0x1fu, light->active_color, 0u);
            if (light->color_blink_toggle == 0u) {
                light->color_blink_toggle = 1u;
                color = 0u;
            } else {
                light->color_blink_toggle = 0u;
                if (robot_color == 2) {
                    color = 0x0000ff00u;
                } else {
                    color = 0xff000000u;
                }
            }
            lm_color_56(light, 6u, 2u, 7u, 0x1fu, color);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_STEADY_CH4:
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            int variant;

            if (robot_type == 5) {
                if (light->cfg.game_state != NULL &&
                    rm_game_state_get_work_mode(light->cfg.game_state) ==
                        2u) {
                    light->module_color_variant = 2;
                } else if (light->module_color_variant != 2) {
                    light->module_color_variant = 2;
                } else {
                    light->module_color_variant = 0;
                }
                variant = light->module_color_variant;
            } else if (lm_ext_speed_mon_en(light) != 0) {
                light->module_color_variant = 2;
                variant = 2;
            } else {
                light->module_color_variant = 0;
                variant = 0;
            }
            lm_color_2b(light, 3u, 0u, 0u, light->active_color,
                        (uint8_t)variant);
            lm_color_2b(light, 3u, 1u, 1u, light->active_color,
                        (uint8_t)variant);
            lm_color_2b(light, 3u, 0u, 2u, light->active_color,
                        (uint8_t)variant);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_PULSE_HEAT_CH4: {
        uint32_t offset = tick % RM_LIGHT_BLINK_INTERVAL;
        int32_t delta = (int32_t)offset - 5;
        uint32_t magnitude = (uint32_t)(delta < 0 ? -delta : delta);
        uint8_t brightness =
            (uint8_t)((float)(magnitude * 0x80u) / 10.0f);

        color = ((uint32_t)brightness << 24) | ((uint32_t)brightness << 8);
        if ((light->shooter_fx_mask & 1u) != 0u) {
            lm_color_2b(light, 3u, 0u, 0u, color, 1u);
        }
        if ((light->shooter_fx_mask & 4u) != 0u) {
            lm_color_2b(light, 3u, 1u, 1u, color, 1u);
        }
        if ((light->shooter_fx_mask & 0x10u) != 0u) {
            lm_color_2b(light, 3u, 0u, 2u, color, 1u);
        }
        lm_tick_advance(light, channel);
        break;
    }

    case RM_LIGHT_FX_DECAY_HEAT_CH4: {
        uint32_t variant = robot_type == 5 ? 2u : 0u;

        if (tick < 2u) {
            if ((light->shooter_fx_mask & 2u) != 0u) {
                lm_color_2b(light, 3u, 0u, 0u, light->team_color, 1u);
            }
            if ((light->shooter_fx_mask & 8u) != 0u) {
                lm_color_2b(light, 3u, 1u, 1u, light->team_color, 1u);
            }
        } else if (tick > 3u) {
            if (tick < 6u) {
                if ((light->shooter_fx_mask & 2u) != 0u) {
                    lm_color_2b(light, 3u, 0u, 0u, light->active_color,
                                (uint8_t)variant);
                    light->shooter_fx_mask &= ~2u;
                    lm_stop_timer(light, 0u);
                }
                if ((light->shooter_fx_mask & 8u) != 0u) {
                    lm_color_2b(light, 3u, 1u, 1u, light->active_color,
                                (uint8_t)variant);
                    light->shooter_fx_mask &= ~8u;
                    lm_stop_timer(light, 1u);
                }
                if ((light->shooter_fx_mask & 0x20u) != 0u) {
                    lm_color_2b(light, 3u, 0u, 2u, light->active_color,
                                (uint8_t)variant);
                    light->shooter_fx_mask &= ~0x20u;
                    lm_stop_timer(light, 2u);
                }
            }
            lm_tick_advance(light, channel);
            break;
        } else {
            if ((light->shooter_fx_mask & 2u) != 0u) {
                lm_color_2b(light, 3u, 0u, 0u, light->active_color, 1u);
            }
            if ((light->shooter_fx_mask & 8u) != 0u) {
                lm_color_2b(light, 3u, 1u, 1u, light->active_color, 1u);
            }
        }
        if ((light->shooter_fx_mask & 0x20u) != 0u) {
            lm_color_2b(light, 3u, 0u, 2u, light->team_color, 1u);
        }
        lm_tick_advance(light, channel);
        break;
    }

    case RM_LIGHT_FX_FLASH_DIM_TEAM_CH4:
        if (tick < 3u) {
            uint32_t dim = (((light->active_color >> 24) & 0xffu) >> 4)
                               << 24 |
                           (((light->active_color >> 16) & 0xffu) >> 4)
                               << 16 |
                           (((light->active_color >> 8) & 0xffu) >> 4)
                               << 8;

            lm_color_2b(light, 3u, 0u, 0u, dim, 1u);
            lm_color_2b(light, 3u, 1u, 1u, dim, 1u);
            lm_color_2b(light, 3u, 0u, 2u, RM_LIGHT_DARK, 1u);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_IR_CH4:
        if ((tick & 1u) == 0u) {
            lm_color_2b(light, 3u, 0u, 0u, light->active_color, 2u);
            lm_color_2b(light, 3u, 1u, 1u, light->active_color, 2u);
            lm_color_2b(light, 3u, 0u, 2u, light->active_color, 2u);
            lm_color_2b(light, 3u, 0u, 2u, light->active_color, 2u);
        } else {
            lm_color_2b(light, 3u, 0u, 0u, RM_LIGHT_DARK, 2u);
            lm_color_2b(light, 3u, 1u, 1u, RM_LIGHT_DARK, 2u);
            lm_color_2b(light, 3u, 0u, 2u, RM_LIGHT_DARK, 2u);
        }
        if (tick > 1u) {
            light->effect_mask &= ~0x1000000u;
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_BULLET_CH4:
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            color = 0x00010000u;
            lm_color_2b(light, 3u, 0u, 0u, color, 1u);
            lm_color_2b(light, 3u, 1u, 1u, color, 1u);
            lm_color_2b(light, 3u, 0u, 2u, color, 1u);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_NONE:
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Effect mask computation                                             */
/* ------------------------------------------------------------------ */

static void lm_update_colors(rm_light_mgr_t *light)
{
    light->robot_color = (uint8_t)lm_robot_color(light);
    if (light->robot_color == 2u) {
        light->active_color = 0x00006400u;
        light->enemy_color = 0x00006400u;
        light->team_color = 0x64000000u;
    } else {
        light->active_color = 0x64000000u;
        light->enemy_color = 0x64000000u;
        light->team_color = 0x00006400u;
    }
}

static void lm_process_pending(rm_light_mgr_t *light)
{
    uint32_t i;

    for (i = 0u; i < RM_LIGHT_CHANNELS; i++) {
        uint8_t event = light->pending[i * 2u];
        uint8_t param = light->pending[i * 2u + 1u];

        if (event == 0u) {
            continue;
        }
        light->chan[i].enabled = param;
        light->pending[i * 2u] = 0u;
        switch (i) {
        case 0u:
            if (light->pending[1] != 0u) {
                light->chan[0].tick = 0u;
                lm_reset(light, 1u);
                lm_solid(light, 1u, light->active_color);
            }
            break;
        case 1u:
            if (light->pending[3] != 0u) {
                light->chan[1].tick = 0u;
                lm_reset(light, 2u);
                lm_solid(light, 2u, light->active_color);
            }
            break;
        case 2u:
            if (light->pending[5] != 0u) {
                light->chan[2].tick = 0u;
            }
            break;
        case 3u:
            /* Golden compares the low byte of the word2 aliases here. */
            if (light->pending[4] != 0u) {
                light->chan[3].tick = 0u;
            }
            break;
        default:
            if (light->pending[8] != 0u) {
                light->chan[4].tick = 0u;
            }
            break;
        }
    }
}

static void lm_update_effect_mask(rm_light_mgr_t *light)
{
    uint32_t light_bits = 0u;
    uint32_t server_bits = 0u;
    uint32_t effect;
    uint32_t mask_work;
    uint32_t offline_lo;
    uint32_t fault_hi;
    uint32_t fault_lo;
    uint8_t fault_info[16];
    uint8_t real_offline[16];
    uint8_t real_count = 0u;
    uint8_t offline_count;
    uint64_t vital;
    uint32_t module_work;
    uint32_t i;
    int work_mode = light->cfg.game_state != NULL
                        ? rm_game_state_get_work_mode(light->cfg.game_state)
                        : 0;
    int progress = light->cfg.game_state != NULL
                       ? rm_game_state_get_progress(light->cfg.game_state)
                       : 0;

    if (light->cfg.game_state != NULL) {
        light_bits = rm_game_state_get_light_effect(light->cfg.game_state);
        server_bits =
            rm_game_state_get_server_light_effect(light->cfg.game_state);
    }
    for (i = 0u; i < 3u; i++) {
        float heat = light->cfg.game_state != NULL
                         ? rm_game_state_get_shoot_heat(light->cfg.game_state,
                                                        i)
                         : 0.0f;
        float threshold =
            light->cfg.game_state != NULL
                ? rm_game_state_get_shoot_heat_threshold(light->cfg.game_state,
                                                         i)
                : 0.0f;
        uint32_t bit = 1u << (i * 2u);

        if (heat > threshold && threshold > 0.0f) {
            light->shooter_fx_mask |= bit;
        } else {
            light->shooter_fx_mask &= ~bit;
        }
    }

    memset(real_offline, 0, sizeof(real_offline));
    if (light->cfg.game_state != NULL && light->cfg.robot_cfg != NULL) {
        uint8_t count = 0u;
        uint64_t mask = 0u;

        rm_game_state_module_get_real_offline(light->cfg.game_state, &count,
                                              &mask);
        real_count = count;
        rm_put_be32(real_offline + 8u, (uint32_t)(mask >> 32));
        rm_put_be32(real_offline + 12u, (uint32_t)mask);
    }
    memset(fault_info, 0, sizeof(fault_info));
    if (light->cfg.errno_db != NULL) {
        rm_errno_db_fault_inuse_get(light->cfg.errno_db, fault_info);
    }
    offline_count = fault_info[0];
    fault_hi = rm_get_be32(fault_info + 8u);
    fault_lo = rm_get_be32(fault_info + 12u);

    module_work = 1u;
    offline_lo = rm_get_be32(real_offline + 12u);
    mask_work = rm_get_be32(real_offline + 8u);
    if ((mask_work & 0x7feu) != 0u) {
        do {
            uint32_t module_index = module_work;
            uint32_t code = light->cfg.errno_db != NULL
                                ? (uint32_t)rm_errno_db_get(
                                      light->cfg.errno_db, module_index)
                                : 0xffu;

            if (code > 0x52u && code != 0xffu) {
                uint32_t clear_bit =
                    ~(1u << (module_index & 0x1fu));
                offline_count--;
                offline_lo &= (uint32_t)((int32_t)clear_bit >> 31);
                mask_work &= clear_bit;
            }
            module_work = module_index + 1u;
        } while (module_work != 0x0bu);
    }
    offline_lo |= fault_lo;
    mask_work |= fault_hi;
    vital = light->cfg.robot_cfg != NULL
                ? rm_robot_cfg_get_vital_module_mask(light->cfg.robot_cfg)
                : 0u;
    mask_work &= (uint32_t)(vital >> 32);
    offline_lo &= (uint32_t)vital;

    {
        uint32_t module_lo = offline_lo;
        uint32_t hi = mask_work;

        effect = work_mode == 0 ? light->effect_mask | 2u
                                : light->effect_mask & ~2u;
        effect = (server_bits & 8u) != 0u ? effect | 4u : effect & ~4u;
        effect = (server_bits & 0x400u) != 0u ? effect | 8u
                                              : effect & ~8u;
        effect = (light->shooter_fx_mask & 0x15u) != 0u ? effect | 0x10u
                                                        : effect & ~0x10u;
        effect = (light->shooter_fx_mask & 0x2au) != 0u ? effect | 0x20u
                                                        : effect & ~0x20u;
        {
            int offline_any = (module_lo != 0u || hi != 0u);
            int count_none = (offline_count == 0u && real_count == 0u);

            if (!offline_any || progress == 5) {
                effect &= ~0x40u;
                if (!offline_any && !count_none && progress != 5) {
                    effect |= 0x80u;
                } else {
                    goto lbl_46c;
                }
            } else {
                effect |= 0x40u;
                goto lbl_46c;
            }
        lbl_480:
            if (count_none || progress != 5) {
                goto lbl_4bc;
            }
            effect |= 0x100u;
            goto lbl_4f0;
        lbl_46c:
            effect &= ~0x80u;
            if (!offline_any) {
                goto lbl_480;
            }
        lbl_4bc:
            effect &= ~0x100u;
            if (!offline_any || progress != 5) {
                goto lbl_4f0;
            }
            mask_work = effect | 0x200u;
            goto lbl_after;
        lbl_4f0:
            mask_work = effect & ~0x200u;
        lbl_after:
            ;
        }
    }

    if ((server_bits & 6u) == 0u) {
        mask_work &= ~0x400u;
    } else {
        mask_work |= 0x400u;
    }
    if ((server_bits & 1u) == 0u) {
        mask_work &= ~0x800u;
    } else {
        mask_work |= 0x800u;
    }
    if ((server_bits & 0x80u) == 0u) {
        mask_work &= ~0x1000u;
    } else {
        mask_work |= 0x1000u;
    }
    if ((server_bits & 3u) == 3u) {
        effect = mask_work | 0x2000u;
    } else {
        effect = mask_work & ~0x2000u;
    }
    if (work_mode != 0) {
        if ((light_bits & 0x200000u) == 0u) {
            effect &= ~0x4000u;
        } else {
            effect |= 0x4000u;
        }
        if ((light_bits & 0x100000u) == 0u) {
            effect &= ~0x8000u;
        } else {
            effect |= 0x8000u;
        }
    }
    if ((server_bits & 0x40u) != 0u) {
        effect |= 0x10000u;
    }
    if (progress == 6 || light->revive_progress > 99u ||
        lm_hp_percent(light) > 0x13u) {
        if (light->cfg.game_state != NULL) {
            rm_game_state_clear_light_effect_bits(light->cfg.game_state,
                                                  0x1000000u);
        }
    }
    if ((light_bits & 0x1000000u) == 0u) {
        effect &= ~0x20000u;
    } else {
        effect |= 0x20000u;
    }
    if (light->cfg.game_state != NULL &&
        rm_game_state_get_cur_hp(light->cfg.game_state) == 0) {
        mask_work = effect | 0x40000u;
    } else {
        mask_work = effect & ~0x40000u;
    }
    if ((server_bits & 0x20u) == 0u) {
        mask_work &= ~0x80000u;
    } else {
        mask_work |= 0x80000u;
    }
    if ((server_bits & 0x100u) == 0u) {
        mask_work &= ~0x100000u;
    } else {
        mask_work |= 0x100000u;
    }
    if ((light_bits & 0x400000u) == 0u) {
        mask_work &= ~0x400000u;
    } else {
        mask_work |= 0x400000u;
    }
    if ((light_bits & 0x2000000u) == 0u) {
        effect = mask_work & ~0x4000000u;
    } else {
        effect = mask_work | 0x4000000u;
    }
    if ((server_bits & 0x800u) == 0u ||
        (lm_robot_type(light) != 0x80 && lm_robot_type(light) != 4)) {
        light_bits = effect & ~0x8000000u;
    } else {
        light_bits = effect | 0x8000000u;
    }
    if (light->cfg.game_state != NULL &&
        rm_game_state_get_lurk_state(light->cfg.game_state) == 1u) {
        light->effect_mask = light_bits | 0x10000000u;
    } else {
        light->effect_mask = light_bits & ~0x10000000u;
    }
}

static void lm_select_and_run(rm_light_mgr_t *light)
{
    uint32_t channel;

    for (channel = 0u; channel < RM_LIGHT_CHANNELS; channel++) {
        rm_light_chan_t *ch = &light->chan[channel];
        const rm_light_desc_t *row = k_light_table[channel];
        rm_light_effect_t best_fx = row[0].effect;
        uint8_t best_color = row[0].color;
        uint32_t best_prio = row[0].priority;
        uint32_t bit;

        if (ch->enabled == 0u) {
            continue;
        }
        for (bit = 0u; bit < RM_LIGHT_EFFECT_BITS; bit++) {
            if ((light->effect_mask & (1u << bit)) == 0u) {
                continue;
            }
            if (row[bit].priority > best_prio) {
                best_prio = row[bit].priority;
                best_fx = row[bit].effect;
                best_color = row[bit].color;
            }
        }
        if (best_prio != ch->priority) {
            if (best_fx != ch->effect) {
                /*
                 * Golden light_manager_thread_main(): when the selected
                 * handler changes it zeroes entry[2] (the animation tick)
                 * as well, so the new effect emits its first frame on this
                 * very iteration instead of waiting for the next wrap.
                 */
                ch->changed = 0u;
                ch->tick = 0u;
            }
            ch->effect = best_fx;
            ch->priority = best_prio;
        }
        lm_run_effect(light, channel, ch->effect, best_color);
    }
}

/* ------------------------------------------------------------------ */
/* Event callbacks                                                     */
/* ------------------------------------------------------------------ */

static void lm_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                        const void *payload, size_t len, void *user)
{
    rm_light_mgr_t *light = (rm_light_mgr_t *)user;
    const uint8_t *frame = (const uint8_t *)payload;
    uint32_t idx;

    (void)inbox;
    if (light == NULL || frame == NULL ||
        len < RM_PROTO_V1_HEADER_LEN) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    if (topic == RM_CMD_1200) {
        float speed;
        float threshold;

        idx = frame[9] & 0x1fu;
        if (idx >= 3u || len < RM_PROTO_V1_HEADER_LEN + 5u) {
            (void)rm_mutex_unlock(&light->lock);
            return;
        }
        speed = rm_get_le_f32(frame + RM_PROTO_V1_HEADER_LEN + 1u);
        threshold = light->cfg.power != NULL
                        ? rm_shooter_get_speed_threshold(light->cfg.power, idx)
                        : 0.0f;
        if (speed > threshold && threshold > 0.0f) {
            if (light->shooter_timer[idx] != NULL) {
                (void)rm_stimer_set_period(
                    light->shooter_timer[idx], RM_LIGHT_SHOOTER_TIMER_MS);
                (void)rm_stimer_reset(light->shooter_timer[idx],
                                      RM_LIGHT_SHOOTER_TIMER_MS);
            }
            light->shooter_glow_until[idx] =
                light->now_ms + RM_LIGHT_SHOOTER_TIMER_MS;
            if (idx == 1u) {
                light->shooter_fx_mask |= 8u;
            } else if (idx == 2u) {
                light->shooter_fx_mask |= 0x20u;
            } else {
                light->shooter_fx_mask |= 2u;
            }
        }
    } else if (topic == RM_CMD_1502) {
        light->last_1502 = frame[RM_PROTO_V1_HEADER_LEN];
        lm_forward_1502(light, light->last_1502);
    }
    (void)rm_mutex_unlock(&light->lock);
}

static void lm_shooter_timer_cb(rm_stimer_t *timer, void *user)
{
    rm_light_mgr_t *light = (rm_light_mgr_t *)user;
    uint32_t i;

    (void)timer;
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    for (i = 0u; i < 3u; i++) {
        if (light->shooter_timer[i] == timer) {
            light->shooter_fx_mask &= ~(1u << (i * 2u + 1u));
            light->shooter_glow_until[i] = 0u;
        }
    }
    (void)rm_mutex_unlock(&light->lock);
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_light_mgr_t *rm_light_mgr_create(const rm_light_mgr_cfg_t *cfg)
{
    rm_light_mgr_t *light;
    uint32_t i;

    if (cfg == NULL || cfg->bus == NULL || cfg->game_state == NULL) {
        return NULL;
    }
    light = (rm_light_mgr_t *)calloc(1u, sizeof(*light));
    if (light == NULL) {
        return NULL;
    }
    light->cfg = *cfg;
    if (rm_mutex_init(&light->lock) != RM_OK) {
        free(light);
        return NULL;
    }
    light->inbox = rm_event_inbox_create(cfg->bus, 16u, 0x55u);
    if (light->inbox == NULL) {
        (void)rm_mutex_destroy(&light->lock);
        free(light);
        return NULL;
    }
    if (rm_event_inbox_attach(light->inbox, RM_CMD_1200, 0x26u, lm_event_cb,
                              light) != RM_OK ||
        rm_event_inbox_attach(light->inbox, RM_CMD_1502, 0x12u, lm_event_cb,
                              light) != RM_OK) {
        rm_event_inbox_destroy(light->inbox);
        (void)rm_mutex_destroy(&light->lock);
        free(light);
        return NULL;
    }
    for (i = 0u; i < RM_LIGHT_CHANNELS; i++) {
        light->chan[i].effect = k_light_table[i][0].effect;
        light->chan[i].priority = k_light_table[i][0].priority;
        light->chan[i].tick = 0u;
        light->chan[i].enabled = 0u;
    }
    light->hp_flash_deadline = LIGHT_TICK_MAX;
    light->shoot_flash_deadline = LIGHT_TICK_MAX;
    light->module_color_variant = 0;
    lm_update_colors(light);
    /* Golden thread startup marks modules 0..12 and 14 offline. */
    for (i = 0u; i <= 12u; i++) {
        rm_game_state_module_online_dec(light->cfg.game_state, (uint8_t)i);
    }
    rm_game_state_module_online_dec(light->cfg.game_state, 14u);

    if (light->cfg.stimer != NULL) {
        for (i = 0u; i < 3u; i++) {
            light->shooter_timer[i] =
                rm_stimer_create(light->cfg.stimer, lm_shooter_timer_cb,
                                 light);
            if (light->shooter_timer[i] != NULL) {
                (void)rm_stimer_set_period(light->shooter_timer[i],
                                           RM_LIGHT_SHOOTER_TIMER_MS);
            }
        }
    }
    return light;
}

void rm_light_mgr_destroy(rm_light_mgr_t *light)
{
    uint32_t i;

    if (light == NULL) {
        return;
    }
    rm_light_mgr_stop(light);
    for (i = 0u; i < 3u; i++) {
        if (light->shooter_timer[i] != NULL) {
            (void)rm_stimer_delete(light->shooter_timer[i]);
            light->shooter_timer[i] = NULL;
        }
    }
    if (light->inbox != NULL) {
        rm_event_inbox_destroy(light->inbox);
        light->inbox = NULL;
    }
    (void)rm_mutex_destroy(&light->lock);
    free(light);
}

void rm_light_mgr_step(rm_light_mgr_t *light, uint64_t now_ms)
{
    uint32_t i;

    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->now_ms = now_ms;
    (void)rm_mutex_unlock(&light->lock);

    /* Callbacks take the manager lock themselves. */
    (void)rm_event_inbox_drain(light->inbox, 32u, 0u);

    (void)rm_mutex_lock(&light->lock);
    for (i = 0u; i < 3u; i++) {
        if (light->shooter_glow_until[i] != 0u &&
            now_ms >= light->shooter_glow_until[i]) {
            light->shooter_fx_mask &= ~(1u << (i * 2u + 1u));
            light->shooter_glow_until[i] = 0u;
        }
    }
    lm_process_pending(light);
    lm_update_effect_mask(light);
    if ((light->phase & 1u) == 1u) {
        lm_select_and_run(light);
    }
    light->phase++;
    (void)rm_mutex_unlock(&light->lock);
}

static void *lm_thread_main(void *arg)
{
    rm_light_mgr_t *light = (rm_light_mgr_t *)arg;
    uint64_t next = rm_now_ms();

    while (!light->stopping) {
        rm_light_mgr_step(light, rm_now_ms());
        next += RM_LIGHT_LOOP_PERIOD_MS;
        rm_sleep_until_ms(next);
    }
    return NULL;
}

rm_err_t rm_light_mgr_start(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return RM_ERR_PARAM;
    }
    if (light->running) {
        return RM_ERR_STATE;
    }
    light->stopping = 0;
    if (rm_thread_start(&light->thread, lm_thread_main, light,
                        "light_mgr") != RM_OK) {
        return RM_ERR;
    }
    light->running = 1;
    return RM_OK;
}

void rm_light_mgr_stop(rm_light_mgr_t *light)
{
    if (light == NULL || !light->running) {
        return;
    }
    light->stopping = 1;
    (void)rm_thread_join(&light->thread, NULL);
    light->running = 0;
}

int rm_light_mgr_is_running(rm_light_mgr_t *light)
{
    return light == NULL ? 0 : light->running;
}

/* ------------------------------------------------------------------ */
/* Control API                                                         */
/* ------------------------------------------------------------------ */

void rm_light_manager_off(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask |= 0x800000u;
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_manager_on(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask &= ~0x800000u;
    (void)rm_mutex_unlock(&light->lock);
}

uint32_t rm_light_manager_is_off(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->effect_mask & 0x800000u;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

void rm_light_manager_bullet_test_on(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask |= 0x2000000u;
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_manager_bullet_test_off(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask &= ~0x2000000u;
    (void)rm_mutex_unlock(&light->lock);
}

uint32_t rm_light_manager_bullet_test_is_off(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 1u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = (light->effect_mask >> 25) ^ 1u;
    value &= 1u;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

void rm_light_manager_online(rm_light_mgr_t *light, uint8_t module_type)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    switch (module_type) {
    case 0u:
    case 1u:
        light->pending[1] = 1u;
        light->pending[3] = 1u;
        light->pending[0] = 1u;
        light->pending[2] = 1u;
        break;
    case 2u:
        light->pending[5] = 1u;
        light->pending[4] = 1u;
        break;
    case 3u:
        light->pending[7] = 1u;
        light->pending[6] = 1u;
        break;
    case 4u:
        light->pending[9] = 1u;
        light->pending[8] = 1u;
        break;
    default:
        break;
    }
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_manager_offline(rm_light_mgr_t *light, uint8_t module_type)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    if (module_type < 2u) {
        light->pending[1] = 0u;
        light->pending[3] = 0u;
        light->pending[0] = 1u;
        light->pending[2] = 1u;
    } else if (module_type == 2u) {
        light->pending[5] = 0u;
        light->pending[4] = 1u;
    }
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_manager_set_revive_progress(rm_light_mgr_t *light,
                                          uint16_t progress)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->revive_progress = progress;
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_manager_ir_recv_handler(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask |= 0x1000000u;
    (void)rm_mutex_unlock(&light->lock);
}

/* ------------------------------------------------------------------ */
/* Diagnostics                                                         */
/* ------------------------------------------------------------------ */

uint32_t rm_light_mgr_effect_mask(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->effect_mask;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

uint32_t rm_light_mgr_shooter_fx_mask(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->shooter_fx_mask;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

uint32_t rm_light_mgr_channel_tick(rm_light_mgr_t *light, uint32_t channel)
{
    uint32_t value;

    if (light == NULL || channel >= RM_LIGHT_CHANNELS) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->chan[channel].tick;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

int rm_light_mgr_channel_enabled(rm_light_mgr_t *light, uint32_t channel)
{
    int value;

    if (light == NULL || channel >= RM_LIGHT_CHANNELS) {
        return 0;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->chan[channel].enabled;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

rm_light_effect_t rm_light_mgr_channel_effect(rm_light_mgr_t *light,
                                              uint32_t channel)
{
    rm_light_effect_t value;

    if (light == NULL || channel >= RM_LIGHT_CHANNELS) {
        return RM_LIGHT_FX_NONE;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->chan[channel].effect;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

uint32_t rm_light_mgr_channel_priority(rm_light_mgr_t *light,
                                       uint32_t channel)
{
    uint32_t value;

    if (light == NULL || channel >= RM_LIGHT_CHANNELS) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->chan[channel].priority;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

uint32_t rm_light_mgr_active_color(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->active_color;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

uint32_t rm_light_mgr_team_color(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->team_color;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

void rm_light_mgr_colors(rm_light_mgr_t *light, uint32_t *active,
                         uint32_t *team, uint8_t *robot_color)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    if (active != NULL) {
        *active = light->active_color;
    }
    if (team != NULL) {
        *team = light->team_color;
    }
    if (robot_color != NULL) {
        *robot_color = light->robot_color;
    }
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_mgr_set_effect_bits(rm_light_mgr_t *light, uint32_t bits)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask |= bits;
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_mgr_clear_effect_bits(rm_light_mgr_t *light, uint32_t bits)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask &= ~bits;
    (void)rm_mutex_unlock(&light->lock);
}
