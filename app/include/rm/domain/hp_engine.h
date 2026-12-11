/*
 * RM MC02 v2 - HP and damage settlement engine (20 ms golden thread).
 *
 * Golden reference: cluster_09_game_state.c hp_calc_thread_main plus the
 * five hp_calc_* callbacks.  Damage is published as synthetic bus events:
 *   0x20000001 - 4-byte little-endian/native float power hurt percentage
 *   0x20000002 - 8-byte packet {u8 shooter_idx, pad[3], float hurt}
 *   0x1000     - canonical protocol frame carrying an armor-hit payload
 */
#ifndef RM_DOMAIN_HP_ENGINE_H
#define RM_DOMAIN_HP_ENGINE_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_HP_DEAD_GRACE_MS 2000u
#define RM_HP_THREAD_PERIOD_MS 20u

typedef struct rm_hp_engine rm_hp_engine_t;

typedef struct rm_hp_engine_cfg {
    rm_event_bus_t *bus;        /* required */
    rm_game_state_t *state;     /* required */
    rm_robot_cfg_t *robot_cfg;  /* required */
    rm_power_shooter_t *power;  /* required */
    void (*settled)(void *user, uint32_t topic, uint8_t channel,
                    uint8_t detail, float metric, int32_t before, int32_t after);
    void *user;
    uint32_t tick_ms;           /* 0 => RM_HP_THREAD_PERIOD_MS */
} rm_hp_engine_cfg_t;

rm_hp_engine_t *rm_hp_engine_create(const rm_hp_engine_cfg_t *cfg);
void rm_hp_engine_destroy(rm_hp_engine_t *hp);

rm_err_t rm_hp_engine_start(rm_hp_engine_t *hp);
rm_err_t rm_hp_engine_stop(rm_hp_engine_t *hp);
int rm_hp_engine_is_running(rm_hp_engine_t *hp);

/*
 * Deterministic loop tick.  Drains pending events, applies mode transitions,
 * the mode-3 dead grace timer and the live/dead HP flag transitions.
 * Returns the number of bus events drained.
 */
size_t rm_hp_engine_step(rm_hp_engine_t *hp, uint64_t now_ms);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_HP_ENGINE_H */
