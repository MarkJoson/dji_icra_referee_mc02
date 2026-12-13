/*
 * RM MC02 v2 - five-channel light manager (table-driven).
 */
#include "rm/domain/light_mgr.h"

#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/domain/module_bits.h"
#include "rm/domain/module_mon.h"
#include "rm/osal/osal.h"

/* "No deadline" sentinel for the animation timers (golden UINT32_MAX). */
#define RM_LIGHT_TICK_INFINITE UINT32_MAX

/*
 * Effect bit names: bit i of the effect mask enables descriptor-table
 * column i.  Golden light_manager_thread_main() computes one bit per
 * condition; the table below is the authoritative column semantics.
 *
 *   bit  source                                   column meaning
 *    0  (unused by the golden computation; API-only)
 *    1  work_mode == 0                            in-game
 *    2  server light bit 3
 *    3  server light bit 10
 *    4  any shooter heat over threshold (L1)
 *    5  any shooter speed overload glow (L2)
 *    6  any module offline
 *    7  all online, some in use, progress != 5
 *    8  nothing configured, progress == 5
 *    9  offline during progress == 5
 *   10  server fx state 1 or 2                    (server bits 0-1)
 *   11  server fx state odd                       (server bit 0)
 *   12  server light bit 7
 *   13  server fx state 3                         (server bits 0-1 == 3)
 *   14  42 mm armour hit (work mode only)
 *   15  17 mm armour hit (work mode only)
 *   16  server light bit 6; self-clears after the timed white flash
 *   17  revive progress active
 *   18  hp == 0 (dead)
 *   19  server light bit 5
 *   20  server light bit 8
 *   21  reserved (ch0 column is the "force everything off" alert)
 *   22  find robot
 *   23  light manager off (alert: flash dark wins)
 *   24  IR receive blink; self-clears after two ticks
 *   25  bullet test
 *   26  kick out
 *   27  server light bit 11 (sentry / standard-2 only: set white)
 *   28  lurk state 1
 */
#define RM_LIGHT_EFF_IN_GAME       (1u << 1)
#define RM_LIGHT_EFF_SRV_BIT3      (1u << 2)
#define RM_LIGHT_EFF_SRV_BIT10     (1u << 3)
#define RM_LIGHT_EFF_HEAT_L1       (1u << 4)
#define RM_LIGHT_EFF_HEAT_L2       (1u << 5)
#define RM_LIGHT_EFF_OFFLINE       (1u << 6)
#define RM_LIGHT_EFF_ALL_ONLINE    (1u << 7)
#define RM_LIGHT_EFF_NO_MODULES    (1u << 8)
#define RM_LIGHT_EFF_OFFLINE_P5    (1u << 9)
#define RM_LIGHT_EFF_SRV_STATE12   (1u << 10)
#define RM_LIGHT_EFF_SRV_STATE_ODD (1u << 11)
#define RM_LIGHT_EFF_SRV_BIT7      (1u << 12)
#define RM_LIGHT_EFF_SRV_STATE3    (1u << 13)
#define RM_LIGHT_EFF_HIT_42MM      (1u << 14)
#define RM_LIGHT_EFF_HIT_17MM      (1u << 15)
#define RM_LIGHT_EFF_SRV_BIT6      (1u << 16)
#define RM_LIGHT_EFF_REVIVE        (1u << 17)
#define RM_LIGHT_EFF_DEAD          (1u << 18)
#define RM_LIGHT_EFF_SRV_BIT5      (1u << 19)
#define RM_LIGHT_EFF_SRV_BIT8      (1u << 20)
#define RM_LIGHT_EFF_FIND_ROBOT    (1u << 22)
#define RM_LIGHT_EFF_OFF           (1u << 23)
#define RM_LIGHT_EFF_IR_RECV       (1u << 24)
#define RM_LIGHT_EFF_BULLET_TEST   (1u << 25)
#define RM_LIGHT_EFF_KICK_OUT      (1u << 26)
#define RM_LIGHT_EFF_SRV_BIT11     (1u << 27)
#define RM_LIGHT_EFF_LURK          (1u << 28)

/*
 * shooter_fx_mask bits: bit 2*i is shooter i heat over threshold (level 1,
 * recomputed every iteration from game state), bit 2*i+1 is the 600 ms
 * speed-overload glow (level 2, set by the 0x1200 event, cleared by the
 * per-shooter stimer).
 */
#define RM_SHOOTER_FX_L1(i) (1u << (2u * (i)))
#define RM_SHOOTER_FX_L2(i) (1u << (2u * (i) + 1u))
#define RM_SHOOTER_FX_L1_ANY 0x15u /* L1 of shooters 0, 1, 2 */
#define RM_SHOOTER_FX_L2_ANY 0x2au /* L2 of shooters 0, 1, 2 */

/*
 * Alert priorities from the golden descriptor table.  Compared unsigned,
 * so these two's-complement negatives win over every normal priority
 * (0x00..0x17).
 */
#define RM_LIGHT_PRIO_OFF         0xffffffffu /* -1: flash dark           */
#define RM_LIGHT_PRIO_FIND_ROBOT  0xfffffffdu /* -3: blink find robot     */
#define RM_LIGHT_PRIO_IR_RECV     0xfffffffcu /* -4: blink IR received    */
#define RM_LIGHT_PRIO_BULLET_TEST 0xfffffffbu /* -5: blink bullet test    */
#define RM_LIGHT_PRIO_KICK_OUT    0xfffffffau /* -6: blink kick out       */
#define RM_LIGHT_PRIO_FORCE_NONE  0xfffffffeu /* -2: force all off        */

/* RGB colour words packed 0xRRGGBB00: red/green also in light_mgr.h. */
#define RM_LIGHT_RGB_BLUE_DIM 0x00006400u /* B = 0x64 */
#define RM_LIGHT_RGB_RED_DIM   0x64000000u /* R = 0x64 */
#define RM_LIGHT_RGB_GREEN_TINY 0x00010000u /* G = 0x01, bullet test */

/* Fixed word of the 0x1160 revive payload (golden rodata constant). */
#define RM_LIGHT_REVIVE_FIXED_WORD 0xdc000000u

/* Above this HP percentage the revive light-effect bit is cleared. */
#define RM_LIGHT_HP_REVIVE_PCT 0x13u

/*
 * The light manager rescans modules 1..10 (Armor0-9) in the offline mask
 * and drops entries whose fault code is fatal.  Codes above this threshold
 * are "module unusable" faults; RM_ERRNO_OFFLINE (0xff) means no code set.
 */
#define RM_ERRNO_FATAL_FIRST 0x52u

#define FX_RM_LIGHT_NONE RM_LIGHT_FX_NONE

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
      {RM_LIGHT_PRIO_FORCE_NONE, RM_LIGHT_FX_NONE, 0},
      {RM_LIGHT_PRIO_FIND_ROBOT, RM_LIGHT_FX_BLINK_FIND_ROBOT, 0},
      {RM_LIGHT_PRIO_OFF, RM_LIGHT_FX_FLASH_DARK, 0},
      {RM_LIGHT_PRIO_IR_RECV, RM_LIGHT_FX_BLINK_IR_CH0, 0},
      {0x0u, RM_LIGHT_FX_HP_BAR, 0},
      {RM_LIGHT_PRIO_KICK_OUT, RM_LIGHT_FX_BLINK_KICK_OUT, 0},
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
      {RM_LIGHT_PRIO_FIND_ROBOT, RM_LIGHT_FX_BLINK_FIND_ROBOT, 0},
      {RM_LIGHT_PRIO_OFF, RM_LIGHT_FX_FLASH_DARK, 0},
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
      {RM_LIGHT_PRIO_OFF, RM_LIGHT_FX_FLASH_DARK_CH2, 0},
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
      {RM_LIGHT_PRIO_OFF, RM_LIGHT_FX_FLASH_DARK, 0},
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
      {RM_LIGHT_PRIO_OFF, RM_LIGHT_FX_FLASH_DARK, 0},
      {RM_LIGHT_PRIO_IR_RECV, RM_LIGHT_FX_BLINK_IR_CH4, 0},
      {RM_LIGHT_PRIO_BULLET_TEST, RM_LIGHT_FX_BLINK_BULLET_CH4, 0},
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
    uint8_t manual_set;
    uint8_t manual_active;
    uint8_t manual_dispatched;
    uint8_t manual_level;
    uint32_t manual_color;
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
    uint32_t api_effect;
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

static rm_err_t lm_send(rm_light_mgr_t *light, uint8_t recv_type, uint8_t recv_mod,
                    uint8_t recv_attr, uint8_t version, int v0,
                    uint16_t cmd, const void *payload, size_t len,
                    uint8_t retry, uint16_t period, uint8_t band,
                    uint8_t crypto)
{
    rm_proto_sendcfg_t cfg;

    if (light->cfg.engine == NULL) {
        return RM_ERR_STATE;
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
        return rm_proto_send_v0(light->cfg.engine, &cfg, cmd, payload, len);
    }
    return rm_proto_send(light->cfg.engine, &cfg, cmd, payload, len);
}

/* 0x002b: {channel, R, G, B} */
static rm_err_t lm_color_2b(rm_light_mgr_t *light, uint8_t rt, uint8_t mt,
                        uint8_t attr, uint32_t color, uint8_t channel)
{
    uint8_t p[4];

    p[0] = channel;
    p[1] = (uint8_t)(color >> 24);
    p[2] = (uint8_t)(color >> 16);
    p[3] = (uint8_t)(color >> 8);
    return lm_send(light, rt, mt, attr, RM_PROTO_VERSION_V1, 0,
                   RM_CMD_LIGHT_COLOR_2B, p, sizeof(p), 1u, 0u, 0u, 0u);
}

/* command 5 / 6: {R, G, B, 0} */
static rm_err_t lm_color_56(rm_light_mgr_t *light, uint16_t cmd, uint8_t rt,
                        uint8_t mt, uint8_t attr, uint32_t color)
{
    uint8_t p[4];

    p[0] = (uint8_t)(color >> 24);
    p[1] = (uint8_t)(color >> 16);
    p[2] = (uint8_t)(color >> 8);
    p[3] = 0u;
    return lm_send(light, rt, mt, attr, RM_PROTO_VERSION_V1, 0, cmd, p, sizeof(p),
            1u, 0u, 0u, 0u);
}

/* 0x1162 reset */
static void lm_reset(rm_light_mgr_t *light, uint8_t channel)
{
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, RM_CMD_LIGHT_RESET,
            &channel, sizeof(channel), 1u, 0u, 0u, 0u);
}

/* 0x1154 solid */
static rm_err_t lm_solid(rm_light_mgr_t *light, uint8_t channel, uint32_t color)
{
    uint8_t p[7];

    p[0] = 0xfeu;
    p[1] = channel;
    p[2] = 1u;
    p[3] = (uint8_t)(color >> 8);
    p[4] = (uint8_t)(color >> 24);
    p[5] = (uint8_t)(color >> 16);
    p[6] = 0u;
    return lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0,
                   RM_CMD_LIGHT_SOLID, p, sizeof(p), 1u, 0u, 0u, 0u);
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
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, RM_CMD_LIGHT_BLINK, p,
            sizeof(p), 1u, 0u, 0u, 0u);
}

/* 0x1156 bar level */
static rm_err_t lm_bar(rm_light_mgr_t *light, uint32_t color, uint8_t level)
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
    return lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, RM_CMD_LIGHT_BAR, p,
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
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, RM_CMD_LIGHT_CHARGE,
            p, sizeof(p), 1u, 0u, 0u, 0u);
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
    rm_put_be32(p + 6, RM_LIGHT_REVIVE_FIXED_WORD);
    p[10] = (uint8_t)(color >> 8);
    p[11] = (uint8_t)(color >> 24);
    p[12] = (uint8_t)(color >> 16);
    p[13] = 0u;
    lm_send(light, 5u, 0u, 0u, RM_PROTO_VERSION_V1, 0, RM_CMD_LIGHT_REVIVE,
            p, sizeof(p), 1u, 0u, 0u, 0u);
}

/* 0x1502 forward */
static void lm_forward_1502(rm_light_mgr_t *light, uint8_t value)
{
    lm_send(light, 5u, 7u, 0x1fu, RM_PROTO_VERSION_V1, 0, RM_CMD_LIGHT_FORWARD, &value,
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
    if (light->chan[channel].tick == RM_LIGHT_TICK_INFINITE) {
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
            if (ch->tick == RM_LIGHT_TICK_INFINITE) {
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
            lm_bar(light, light->active_color, (uint8_t)hp);
            done = 1;
        } else if (tick < 0x15u) {
            done = 1;
        }
        if (done == 0) {
            if (hp <= light->hp_percent_last ||
                light->hp_flash_deadline != RM_LIGHT_TICK_INFINITE) {
                if (hp < light->hp_percent_last &&
                    light->hp_flash_deadline == RM_LIGHT_TICK_INFINITE) {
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
                light->hp_flash_deadline = RM_LIGHT_TICK_INFINITE;
            } else if (light->hp_percent_last != (uint16_t)hp ||
                       light->hp_flash_deadline != RM_LIGHT_TICK_INFINITE) {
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
            }
            if (tick < 3u) {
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
                light->effect_mask &= ~RM_LIGHT_EFF_SRV_BIT6;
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
            if (light->shoot_flash_deadline == RM_LIGHT_TICK_INFINITE) {
                float span = (float)progress / 100.0f * 30.0f;
                light->shoot_flash_deadline =
                    (uint32_t)((float)now + span);
                lm_charge(light, RM_LIGHT_GREEN, progress & 0xffu, 1u);
            }
            if (light->shoot_flash_deadline < (uint32_t)now - 100u) {
                light->shoot_flash_deadline = RM_LIGHT_TICK_INFINITE;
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
            }
            if (tick < 3u) {
                lm_solid(light, 1u, RM_LIGHT_DARK);
            }
        } else if (channel == 1u) {
            if (tick == 0u) {
                lm_reset(light, 2u);
            }
            if (tick < 3u) {
                lm_solid(light, 2u, RM_LIGHT_DARK);
            }
        } else if (channel == 2u) {
            if (tick < 3u) {
                lm_color_56(light, RM_CMD_ROBOT_COLOR, 4u, 0u, 0u, RM_LIGHT_DARK);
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
            }
            if (tick < 3u) {
                lm_solid(light, 1u, RM_LIGHT_YELLOW);
            }
        } else {
            if (tick == 0u) {
                lm_reset(light, 2u);
            }
            if (tick < 3u) {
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
            }
            if (tick < 3u) {
                lm_solid(light, 2u, color);
            }
        } else {
            if (tick < 3u) {
                lm_color_56(light, RM_CMD_ROBOT_COLOR, 4u, 0u, 0u, color);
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
            light->effect_mask &= ~RM_LIGHT_EFF_IR_RECV;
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
            lm_color_56(light, RM_CMD_ROBOT_COLOR, 4u, 0u, 0u, light->active_color);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_TEAM_CH2:
        if (tick < 2u) {
            lm_color_56(light, RM_CMD_ROBOT_COLOR, 4u, 0u, 0u, RM_LIGHT_DARK);
        } else if (tick == 2u) {
            lm_color_56(light, RM_CMD_ROBOT_COLOR, 4u, 0u, 0u, light->active_color);
            if (tick > 1u) {
                ch->tick = 0u;
            }
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_FLASH_DARK_CH2:
        if (tick < 3u) {
            lm_color_56(light, RM_CMD_ROBOT_COLOR, 4u, 0u, 0u, RM_LIGHT_DARK);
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
                /* Lurking: show the enemy colour. */
                color = robot_color == 2 ? RM_LIGHT_RGB_RED
                                         : RM_LIGHT_RGB_BLUE;
            } else if (lurk == 0u) {
                /* Normal play: show the own team colour. */
                color = robot_color == 2 ? RM_LIGHT_RGB_BLUE
                                         : RM_LIGHT_RGB_RED;
            }
            lm_color_56(light, RM_CMD_LIGHT_COLOR, 2u, 7u, 0x1fu, color);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_PULSE_PURPLE_CH3:
        if (tick == 0u) {
            lm_color_2b(light, 2u, 7u, 0x1fu, light->active_color, 0u);
            lm_color_56(light, RM_CMD_LIGHT_COLOR, 2u, 7u, 0x1fu, light->active_color);
        }
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            lm_color_56(light, RM_CMD_LIGHT_COLOR, 2u, 7u, 0x1fu, RM_LIGHT_PURPLE);
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_PURPLE_CH3:
        if (robot_type == RM_ROBOT_TYPE_SENTRY) {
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
                    color = RM_LIGHT_RGB_BLUE;
                } else {
                    color = RM_LIGHT_RGB_RED;
                }
            }
            lm_color_56(light, RM_CMD_LIGHT_COLOR, 2u, 7u, 0x1fu, color);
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
        if ((light->shooter_fx_mask & RM_SHOOTER_FX_L1(0)) != 0u) {
            lm_color_2b(light, 3u, 0u, 0u, color, 1u);
        }
        if ((light->shooter_fx_mask & RM_SHOOTER_FX_L1(1)) != 0u) {
            lm_color_2b(light, 3u, 1u, 1u, color, 1u);
        }
        if ((light->shooter_fx_mask & RM_SHOOTER_FX_L1(2)) != 0u) {
            lm_color_2b(light, 3u, 0u, 2u, color, 1u);
        }
        lm_tick_advance(light, channel);
        break;
    }

    case RM_LIGHT_FX_DECAY_HEAT_CH4: {
        uint32_t variant = robot_type == 5 ? 2u : 0u;

        if (tick < 2u) {
            if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(0)) != 0u) {
                lm_color_2b(light, 3u, 0u, 0u, light->team_color, 1u);
            }
            if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(1)) != 0u) {
                lm_color_2b(light, 3u, 1u, 1u, light->team_color, 1u);
            }
        } else if (tick > 3u) {
            if (tick < 6u) {
                if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(0)) != 0u) {
                    lm_color_2b(light, 3u, 0u, 0u, light->active_color,
                                (uint8_t)variant);
                    light->shooter_fx_mask &= ~RM_SHOOTER_FX_L2(0);
                    lm_stop_timer(light, 0u);
                }
                if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(1)) != 0u) {
                    lm_color_2b(light, 3u, 1u, 1u, light->active_color,
                                (uint8_t)variant);
                    light->shooter_fx_mask &= ~RM_SHOOTER_FX_L2(1);
                    lm_stop_timer(light, 1u);
                }
                if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(2)) != 0u) {
                    lm_color_2b(light, 3u, 0u, 2u, light->active_color,
                                (uint8_t)variant);
                    light->shooter_fx_mask &= ~RM_SHOOTER_FX_L2(2);
                    lm_stop_timer(light, 2u);
                }
            }
            lm_tick_advance(light, channel);
            break;
        } else {
            if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(0)) != 0u) {
                lm_color_2b(light, 3u, 0u, 0u, light->active_color, 1u);
            }
            if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(1)) != 0u) {
                lm_color_2b(light, 3u, 1u, 1u, light->active_color, 1u);
            }
        }
        if ((light->shooter_fx_mask & RM_SHOOTER_FX_L2(2)) != 0u) {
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
        } else {
            lm_color_2b(light, 3u, 0u, 0u, RM_LIGHT_DARK, 2u);
            lm_color_2b(light, 3u, 1u, 1u, RM_LIGHT_DARK, 2u);
            lm_color_2b(light, 3u, 0u, 2u, RM_LIGHT_DARK, 2u);
        }
        if (tick > 1u) {
            light->effect_mask &= ~RM_LIGHT_EFF_IR_RECV;
        }
        lm_tick_advance(light, channel);
        break;

    case RM_LIGHT_FX_BLINK_BULLET_CH4:
        if (tick % RM_LIGHT_BLINK_INTERVAL == 0u) {
            color = RM_LIGHT_RGB_GREEN_TINY;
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
        light->active_color = RM_LIGHT_RGB_BLUE_DIM;
        light->enemy_color = RM_LIGHT_RGB_BLUE_DIM;
        light->team_color = RM_LIGHT_RGB_RED_DIM;
    } else {
        light->active_color = RM_LIGHT_RGB_RED_DIM;
        light->enemy_color = RM_LIGHT_RGB_RED_DIM;
        light->team_color = RM_LIGHT_RGB_BLUE_DIM;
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
        if (param != 0u) {
            light->chan[i].tick = 0u;
            if (i < 2u && !light->chan[i].manual_set) {
                lm_reset(light, (uint8_t)(i + 1u));
                lm_solid(light, (uint8_t)(i + 1u), light->active_color);
            }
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
        uint32_t bit = RM_SHOOTER_FX_L1(i);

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

    module_work = RM_MODULE_ARMOR_FIRST;
    offline_lo = rm_get_be32(real_offline + 12u);
    mask_work = rm_get_be32(real_offline + 8u);
    /*
     * Rescan Armor0-9 in the offline mask: modules whose fault code is
     * fatal (the module is unusable, not merely offline) are dropped
     * from the offline count and mask.
     */
    if ((offline_lo & RM_MOD_MASK_LIGHT_SCAN) != 0u) {
        do {
            uint32_t module_index = module_work;
            uint32_t bit = 1u << module_index;
            uint32_t code = light->cfg.errno_db != NULL
                                ? (uint32_t)rm_errno_db_get(
                                      light->cfg.errno_db, module_index)
                                : RM_ERRNO_OFFLINE;

            if ((offline_lo & bit) != 0u && code > RM_ERRNO_FATAL_FIRST &&
                code != RM_ERRNO_OFFLINE) {
                real_count--;
                offline_lo &= ~bit;
            }
            module_work = module_index + 1u;
        } while (module_work != RM_MODULE_ARMOR_LAST + 1u);
    }
    offline_lo |= fault_lo;
    mask_work |= fault_hi;
    vital = light->cfg.robot_cfg != NULL
                ? rm_robot_cfg_get_vital_module_mask(light->cfg.robot_cfg)
                : 0u;
    /* Keep only the offline/fault entries of vital (configured) modules. */
    mask_work &= (uint32_t)(vital >> 32);
    offline_lo &= (uint32_t)vital;

    {
        uint32_t module_lo = offline_lo;
        uint32_t hi = mask_work;

        effect = work_mode == 0 ? light->effect_mask | RM_LIGHT_EFF_IN_GAME
                                : light->effect_mask & ~RM_LIGHT_EFF_IN_GAME;
        effect = (server_bits & RM_SERVER_LIGHT_BIT_3) != 0u
                     ? effect | RM_LIGHT_EFF_SRV_BIT3
                     : effect & ~RM_LIGHT_EFF_SRV_BIT3;
        effect = (server_bits & RM_SERVER_LIGHT_BIT_10) != 0u
                     ? effect | RM_LIGHT_EFF_SRV_BIT10
                     : effect & ~RM_LIGHT_EFF_SRV_BIT10;
        effect = (light->shooter_fx_mask & RM_SHOOTER_FX_L1_ANY) != 0u
                     ? effect | RM_LIGHT_EFF_HEAT_L1
                     : effect & ~RM_LIGHT_EFF_HEAT_L1;
        effect = (light->shooter_fx_mask & RM_SHOOTER_FX_L2_ANY) != 0u
                     ? effect | RM_LIGHT_EFF_HEAT_L2
                     : effect & ~RM_LIGHT_EFF_HEAT_L2;
        {
            int offline_any = (module_lo != 0u || hi != 0u);
            int count_none = (offline_count == 0u && real_count == 0u);

            if (!offline_any || progress == RM_GAME_PROGRESS_CALCULATING) {
                effect &= ~RM_LIGHT_EFF_OFFLINE;
                if (!offline_any && !count_none &&
                    progress != RM_GAME_PROGRESS_CALCULATING) {
                    effect |= RM_LIGHT_EFF_ALL_ONLINE;
                } else {
                    goto lbl_46c;
                }
            } else {
                effect |= RM_LIGHT_EFF_OFFLINE;
                goto lbl_46c;
            }
        lbl_480:
            if (count_none || progress != RM_GAME_PROGRESS_CALCULATING) {
                goto lbl_4bc;
            }
            effect |= RM_LIGHT_EFF_NO_MODULES;
            goto lbl_4f0;
        lbl_46c:
            effect &= ~RM_LIGHT_EFF_ALL_ONLINE;
            if (!offline_any) {
                goto lbl_480;
            }
        lbl_4bc:
            effect &= ~RM_LIGHT_EFF_NO_MODULES;
            if (!offline_any || progress != RM_GAME_PROGRESS_CALCULATING) {
                goto lbl_4f0;
            }
            mask_work = effect | RM_LIGHT_EFF_OFFLINE_P5;
            goto lbl_after;
        lbl_4f0:
            mask_work = effect & ~RM_LIGHT_EFF_OFFLINE_P5;
        lbl_after:
            ;
        }
    }

    if ((server_bits & (RM_SERVER_LIGHT_BIT_1 | RM_SERVER_LIGHT_BIT_2)) == 0u) {
        mask_work &= ~RM_LIGHT_EFF_SRV_STATE12;
    } else {
        mask_work |= RM_LIGHT_EFF_SRV_STATE12;
    }
    /* Server fx state bit 0: set when the state is odd. */
    if ((server_bits & 1u) == 0u) {
        mask_work &= ~RM_LIGHT_EFF_SRV_STATE_ODD;
    } else {
        mask_work |= RM_LIGHT_EFF_SRV_STATE_ODD;
    }
    if ((server_bits & RM_SERVER_LIGHT_BIT_7) == 0u) {
        mask_work &= ~RM_LIGHT_EFF_SRV_BIT7;
    } else {
        mask_work |= RM_LIGHT_EFF_SRV_BIT7;
    }
    if ((server_bits & RM_SERVER_LIGHT_STATE_MASK) ==
        RM_SERVER_LIGHT_STATE_MASK) {
        effect = mask_work | RM_LIGHT_EFF_SRV_STATE3;
    } else {
        effect = mask_work & ~RM_LIGHT_EFF_SRV_STATE3;
    }
    if (work_mode != 0) {
        if ((light_bits & RM_LIGHT_BIT_ARMOR_42MM) == 0u) {
            effect &= ~RM_LIGHT_EFF_HIT_42MM;
        } else {
            effect |= RM_LIGHT_EFF_HIT_42MM;
        }
        if ((light_bits & RM_LIGHT_BIT_ARMOR_17MM) == 0u) {
            effect &= ~RM_LIGHT_EFF_HIT_17MM;
        } else {
            effect |= RM_LIGHT_EFF_HIT_17MM;
        }
    } else {
        effect &= ~(RM_LIGHT_EFF_HIT_42MM | RM_LIGHT_EFF_HIT_17MM);
    }
    if ((server_bits & RM_SERVER_LIGHT_BIT_6) != 0u) {
        effect |= RM_LIGHT_EFF_SRV_BIT6;
    }
    if (progress == RM_GAME_PROGRESS_FINISHED || light->revive_progress > 99u ||
        lm_hp_percent(light) > RM_LIGHT_HP_REVIVE_PCT) {
        if (light->cfg.game_state != NULL) {
            rm_game_state_clear_light_effect_bits(light->cfg.game_state,
                                                  RM_LIGHT_BIT_REVIVE);
        }
    }
    if ((light_bits & RM_LIGHT_BIT_REVIVE) == 0u) {
        effect &= ~RM_LIGHT_EFF_REVIVE;
    } else {
        effect |= RM_LIGHT_EFF_REVIVE;
    }
    if (light->cfg.game_state != NULL &&
        rm_game_state_get_cur_hp(light->cfg.game_state) == 0) {
        mask_work = effect | RM_LIGHT_EFF_DEAD;
    } else {
        mask_work = effect & ~RM_LIGHT_EFF_DEAD;
    }
    if ((server_bits & RM_SERVER_LIGHT_BIT_5) == 0u) {
        mask_work &= ~RM_LIGHT_EFF_SRV_BIT5;
    } else {
        mask_work |= RM_LIGHT_EFF_SRV_BIT5;
    }
    if ((server_bits & RM_SERVER_LIGHT_BIT_8) == 0u) {
        mask_work &= ~RM_LIGHT_EFF_SRV_BIT8;
    } else {
        mask_work |= RM_LIGHT_EFF_SRV_BIT8;
    }
    if ((light_bits & RM_LIGHT_BIT_FIND_ROBOT) == 0u) {
        mask_work &= ~RM_LIGHT_EFF_FIND_ROBOT;
    } else {
        mask_work |= RM_LIGHT_EFF_FIND_ROBOT;
    }
    if ((light_bits & RM_LIGHT_BIT_KICK_OUT) == 0u) {
        effect = mask_work & ~RM_LIGHT_EFF_KICK_OUT;
    } else {
        effect = mask_work | RM_LIGHT_EFF_KICK_OUT;
    }
    /* Sentry / standard-2 only: server light bit 11 sets the white alert. */
    if ((server_bits & RM_SERVER_LIGHT_BIT_11) == 0u ||
        (lm_robot_type(light) != RM_ROBOT_TYPE_SENTRY &&
         lm_robot_type(light) != RM_ROBOT_TYPE_STANDARD_2)) {
        light_bits = effect & ~RM_LIGHT_EFF_SRV_BIT11;
    } else {
        light_bits = effect | RM_LIGHT_EFF_SRV_BIT11;
    }
    if (light->cfg.game_state != NULL &&
        rm_game_state_get_lurk_state(light->cfg.game_state) == 1u) {
        light->effect_mask = light_bits | RM_LIGHT_EFF_LURK;
    } else {
        light->effect_mask = light_bits & ~RM_LIGHT_EFF_LURK;
    }
}

static int lm_manual_color(rm_light_mgr_t *light, unsigned channel, uint32_t color,
                           uint8_t level)
{
    rm_err_t first;
    rm_err_t second;
    rm_err_t third;

    switch (channel) {
    case 0u:
        return lm_bar(light, color, level) == RM_OK;
    case 1u:
        return lm_solid(light, (uint8_t)(channel + 1u), color) == RM_OK;
    case 2u:
        first = lm_color_2b(light, 4u, 0u, 0u, color, 0u);
        second = lm_color_56(light, RM_CMD_ROBOT_COLOR, 4u, 0u, 0u, color);
        return first == RM_OK && second == RM_OK;
    case 3u:
        first = lm_color_2b(light, 2u, 7u, 0x1fu, color, 0u);
        second = lm_color_56(light, RM_CMD_LIGHT_COLOR, 2u, 7u, 0x1fu, color);
        return first == RM_OK && second == RM_OK;
    case 4u:
        first = lm_color_2b(light, 3u, 0u, 0u, color, light->module_color_variant);
        second = lm_color_2b(light, 3u, 1u, 1u, color, light->module_color_variant);
        third = lm_color_2b(light, 3u, 0u, 2u, color, light->module_color_variant);
        return first == RM_OK && second == RM_OK && third == RM_OK;
    default:
        return 0;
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

        if (ch->manual_set) {
            uint8_t level = channel == 0u ? (uint8_t)lm_hp_percent(light) : 0u;

            if (ch->tick == 0u && channel < 2u) {
                lm_reset(light, (uint8_t)(channel + 1u));
            }
            if (!ch->manual_dispatched || ch->tick == 0u ||
                level != ch->manual_level ||
                (channel == 3u && ch->tick % RM_LIGHT_BLINK_INTERVAL == 0u)) {
                ch->manual_dispatched = (uint8_t)lm_manual_color(
                    light, channel, ch->manual_color, level);
                ch->manual_level = level;
            }
            ch->manual_active = 1u;
            lm_tick_advance(light, channel);
            continue;
        }
        if (ch->manual_active) {
            if (ch->enabled == 0u) {
                if (channel < 2u) {
                    lm_reset(light, (uint8_t)(channel + 1u));
                }
                (void)lm_manual_color(light, channel, RM_LIGHT_DARK, 0u);
            }
            ch->manual_active = 0u;
            ch->manual_dispatched = 0u;
            ch->changed = 0u;
            ch->tick = 0u;
        }
        if (ch->enabled == 0u) {
            continue;
        }
        for (bit = 0u; bit < RM_LIGHT_EFFECT_BITS; bit++) {
            if (((light->effect_mask | light->api_effect) & (1u << bit)) == 0u) {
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
    if (topic == RM_CMD_SHOOTER_DETECT) {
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
            light->shooter_fx_mask |= RM_SHOOTER_FX_L2(idx);
        }
    } else if (topic == RM_CMD_LIGHT_FORWARD) {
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
            light->shooter_fx_mask &= ~RM_SHOOTER_FX_L2(i);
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
    /* Golden event_subscriber_create size 0x55. */
    light->inbox = rm_event_inbox_create(cfg->bus, 16u, 0x55u);
    if (light->inbox == NULL) {
        (void)rm_mutex_destroy(&light->lock);
        free(light);
        return NULL;
    }
    /* Golden msg sizes: 0x1200 -> 0x26, 0x1502 -> 0x12 (see cmd_ids.h). */
    if (rm_event_inbox_attach(light->inbox, RM_CMD_SHOOTER_DETECT, 0x26u, lm_event_cb,
                              light) != RM_OK ||
        rm_event_inbox_attach(light->inbox, RM_CMD_LIGHT_FORWARD, 0x12u, lm_event_cb,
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
    light->hp_flash_deadline = RM_LIGHT_TICK_INFINITE;
    light->shoot_flash_deadline = RM_LIGHT_TICK_INFINITE;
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
            light->shooter_fx_mask &= ~RM_SHOOTER_FX_L2(i);
            light->shooter_glow_until[i] = 0u;
        }
    }
    if (light->robot_color != (uint8_t)lm_robot_color(light)) {
        lm_update_colors(light);
        for (i = 0u; i < RM_LIGHT_CHANNELS; i++) {
            if (!light->chan[i].manual_set) {
                light->chan[i].tick = 0u;
            }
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
    light->effect_mask |= RM_LIGHT_EFF_OFF;
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_manager_on(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask &= ~RM_LIGHT_EFF_OFF;
    (void)rm_mutex_unlock(&light->lock);
}

uint32_t rm_light_manager_is_off(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = light->effect_mask & RM_LIGHT_EFF_OFF;
    (void)rm_mutex_unlock(&light->lock);
    return value;
}

void rm_light_manager_bullet_test_on(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask |= RM_LIGHT_EFF_BULLET_TEST;
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_manager_bullet_test_off(rm_light_mgr_t *light)
{
    if (light == NULL) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->effect_mask &= ~RM_LIGHT_EFF_BULLET_TEST;
    (void)rm_mutex_unlock(&light->lock);
}

uint32_t rm_light_manager_bullet_test_is_off(rm_light_mgr_t *light)
{
    uint32_t value;

    if (light == NULL) {
        return 1u;
    }
    (void)rm_mutex_lock(&light->lock);
    value = ((light->effect_mask & RM_LIGHT_EFF_BULLET_TEST) == 0u) ? 1u : 0u;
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
    light->effect_mask |= RM_LIGHT_EFF_IR_RECV;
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

uint32_t rm_light_api_effect(rm_light_mgr_t *light, uint32_t mask, int set)
{
    uint32_t result;

    (void)rm_mutex_lock(&light->lock);
    if (set) {
        light->api_effect |= mask & RM_LIGHT_API_MASK;
    } else {
        light->api_effect &= ~mask;
    }
    result = light->api_effect;
    (void)rm_mutex_unlock(&light->lock);
    return result;
}

void rm_light_api_color(rm_light_mgr_t *light, unsigned channel,
                        uint32_t color, int set)
{
    if (light == NULL || channel >= RM_LIGHT_CHANNELS) {
        return;
    }
    (void)rm_mutex_lock(&light->lock);
    light->chan[channel].manual_color = color;
    light->chan[channel].manual_set = set != 0;
    light->chan[channel].tick = 0u;
    light->chan[channel].manual_dispatched = 0u;
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_api_status(rm_light_mgr_t *light, rm_light_channel_status_t *out,
                         uint32_t *effect_mask)
{
    unsigned i;

    (void)rm_mutex_lock(&light->lock);
    *effect_mask = light->effect_mask | light->api_effect;
    for (i = 0u; i < RM_LIGHT_CHANNELS; i++) {
        const rm_light_chan_t *ch = &light->chan[i];

        out[i] = (rm_light_channel_status_t){ch->enabled, ch->manual_set,
                                            ch->manual_active, ch->manual_dispatched,
                                            ch->manual_color,
                                            ch->effect, ch->priority};
    }
    (void)rm_mutex_unlock(&light->lock);
}

void rm_light_api_reset(rm_light_mgr_t *light)
{
    unsigned i;

    (void)rm_mutex_lock(&light->lock);
    light->api_effect = 0u;
    for (i = 0u; i < RM_LIGHT_CHANNELS; i++) {
        light->chan[i].manual_set = 0u;
    }
    (void)rm_mutex_unlock(&light->lock);
}
