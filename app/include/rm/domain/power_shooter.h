/*
 * RM MC02 v2 - power manager, power calculation and shooter engines.
 *
 * Golden references (cluster_10_power_shooter.c):
 *   power_mgr_init/data_update/config/loop/calc_init/calc_update,
 *   Power_Get / Power_Set families, PowerResetPowerBuffer,
 *   PowerSetL2PowerBuffer, Shooter_CalcInit/DetectShoot/HeatCD and the
 *   Shooter_Get / Shooter_Set family.
 *
 * Wire encoding notes verified from the golden:
 *   - power/shooter packets carry IEEE-754 floats little-endian
 *     (HOST_ENDIAN_FLOAT byte-swaps on the big-endian target),
 *   - power manager commands are addressed to module 0x0f and use
 *     sendcfg attr (retry, period_ms, band, crypto) as recorded below.
 *
 * Three power rails are indexed 0=chassis, 1=gimbal, 2=shooter.  Switch
 * target/current values are the protocol values: 1 = off, 2 = on.
 */
#ifndef RM_DOMAIN_POWER_SHOOTER_H
#define RM_DOMAIN_POWER_SHOOTER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "rm/core/stimer.h"
#include "rm/domain/robot_cfg.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_POWER_CHANNELS 3u
#define RM_SHOOTER_CHANNELS 3u

typedef struct rm_power_shooter rm_power_shooter_t;

/*
 * Optional custom sender; when NULL the engine (if any) is used with
 * receiver robot type 0x0f and the golden send configuration.
 */
typedef void (*rm_power_send_fn)(void *user, uint16_t cmd_id, uint8_t retry,
                                 uint16_t period_ms, uint8_t band,
                                 uint8_t crypto, const void *payload,
                                 size_t len);

typedef struct rm_power_shooter_cfg {
    rm_proto_engine_t *engine; /* optional wire sink */
    rm_power_send_fn send;     /* optional override */
    void *send_user;
} rm_power_shooter_cfg_t;

rm_power_shooter_t *rm_power_shooter_create(const rm_power_shooter_cfg_t *cfg);
void rm_power_shooter_destroy(rm_power_shooter_t *ps);

/* ------------------------------------------------------------------ */
/* Power manager                                                       */
/* ------------------------------------------------------------------ */

void rm_power_mgr_init(rm_power_shooter_t *ps);
void rm_power_mgr_data_update(rm_power_shooter_t *ps,
                              const void *payload_0x30);
void rm_power_mgr_config(rm_power_shooter_t *ps, int channel_id,
                         uint8_t switch_state);
void rm_power_mgr_loop(rm_power_shooter_t *ps);
void rm_power_mgr_switch_current_update(rm_power_shooter_t *ps);
void rm_power_mgr_get_switch_state_current(rm_power_shooter_t *ps,
                                           uint8_t out[3]);
void rm_power_mgr_get_switch_state_target(rm_power_shooter_t *ps,
                                          uint8_t out[3]);
/* 0x1803 echo handler / test hook. */
void rm_power_mgr_set_switch_state_current(rm_power_shooter_t *ps,
                                           uint8_t ch0, uint8_t ch1,
                                           uint8_t ch2);
float rm_power_mgr_get_voltage(rm_power_shooter_t *ps, int channel_id);
float rm_power_mgr_get_current(rm_power_shooter_t *ps, int channel_id);
float rm_power_mgr_get_power(rm_power_shooter_t *ps, int channel_id);
float rm_power_mgr_get_powerbuffer(rm_power_shooter_t *ps, int channel_id);

/*
 * Create (lazily) and start the golden chassis/gimbal/shooter power-off
 * timer.  The callback performs power_mgr_config(channel, 2).
 */
rm_err_t rm_power_mgr_start_off_timer(rm_power_shooter_t *ps,
                                      rm_stimer_mgr_t *mgr, int channel_id,
                                      uint32_t delay_ms);

/* ------------------------------------------------------------------ */
/* Power calculation engine                                            */
/* ------------------------------------------------------------------ */

void rm_power_mgr_calc_init(rm_power_shooter_t *ps,
                            const rm_robot_power_cfg_t *cfg);
int rm_power_mgr_calc_update(rm_power_shooter_t *ps);
int rm_power_get_threshold(rm_power_shooter_t *ps);
void rm_power_set_threshold(rm_power_shooter_t *ps, int16_t threshold);
float rm_power_get_powerbuffer(rm_power_shooter_t *ps);
float rm_power_get_hurt_percent(rm_power_shooter_t *ps); /* read + clear */
float rm_power_get_power(rm_power_shooter_t *ps);
float rm_power_get_current(rm_power_shooter_t *ps);
float rm_power_get_voltage(rm_power_shooter_t *ps);
void rm_power_reset_power_buffer(rm_power_shooter_t *ps);
void rm_power_set_l2_power_buffer(rm_power_shooter_t *ps, float power_value);

/* ------------------------------------------------------------------ */
/* Shooter calculation engine                                          */
/* ------------------------------------------------------------------ */

void rm_shooter_calc_init(rm_power_shooter_t *ps, uint32_t shooter_id,
                          const rm_robot_heat_cfg_t *heat_cfg,
                          const rm_robot_speed_cfg_t *speed_cfg,
                          const rm_robot_speed_cfg_t *freq_cfg);

/*
 * Consume one 0x1200 shooter event.  shoot_state points at a >=10-byte
 * native buffer (float speed budget at +2, float frequency budget at +6).
 * Returns the golden hurt_flags bitmask.
 */
uint32_t rm_shooter_detect_shoot(rm_power_shooter_t *ps, uint32_t shooter_id,
                                 void *shoot_state);

/* Apply one cooling tick; double_cd mirrors the golden char argument. */
uint32_t rm_shooter_heat_cd(rm_power_shooter_t *ps, uint32_t shooter_id,
                            int double_cd);

float rm_shooter_get_heat(rm_power_shooter_t *ps, uint32_t shooter_id);
void rm_shooter_set_heat(rm_power_shooter_t *ps, uint32_t shooter_id,
                         float heat);
/* Signed 16-bit limits: -1 disables the heat/frequency limit. */
int16_t rm_shooter_get_heat_threshold(rm_power_shooter_t *ps,
                                      uint32_t shooter_id);
void rm_shooter_set_heat_threshold(rm_power_shooter_t *ps,
                                   uint32_t shooter_id, int16_t threshold);
float rm_shooter_get_speed_threshold(rm_power_shooter_t *ps,
                                     uint32_t shooter_id);
void rm_shooter_set_speed_threshold(rm_power_shooter_t *ps,
                                    uint32_t shooter_id, float threshold);
int16_t rm_shooter_get_freq_threshold(rm_power_shooter_t *ps,
                                      uint32_t shooter_id);
void rm_shooter_set_freq_threshold(rm_power_shooter_t *ps,
                                   uint32_t shooter_id, int16_t threshold);
/* Read and clear the accumulated hurt percentage. */
float rm_shooter_get_hurt_percent(rm_power_shooter_t *ps,
                                  uint32_t shooter_id);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_POWER_SHOOTER_H */
