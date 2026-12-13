/*
 * RM MC02 v2 - power manager / power calculation / shooter engine.
 */
#include "rm/domain/power_shooter.h"

#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"

#define PS_POWER_DATA_SIZE 0x30u
#define PS_CALC_PACKET_SIZE 0x18u

typedef struct rm_shooter_row {
    float hurt;
    uint8_t heat_ratio;
    uint16_t heat_cd;
    /*
     * Golden Shooter_DetectShoot() reads these two limits as signed
     * 16-bit values (the decompiler's short_u naming is misleading): -1
     * is the "no overheat / no frequency limit" sentinel, while an
     * unsigned read would turn it into 65535 and enable the limit.
     */
    int16_t heat_threshold;
    float heat;
    float speed_threshold;
    uint8_t speed_thr[3];
    uint8_t speed_val[3];
    int16_t freq_threshold;
    uint8_t freq_thr[3];
    uint8_t freq_val[3];
} rm_shooter_row_t;

struct rm_power_shooter {
    rm_mutex_t lock;
    rm_proto_engine_t *engine;
    rm_power_send_fn send;
    void *send_user;

    float voltage[RM_POWER_CHANNELS];
    float current[RM_POWER_CHANNELS];
    float power[RM_POWER_CHANNELS];
    float power_buffer[RM_POWER_CHANNELS];
    uint8_t switch_current[RM_POWER_CHANNELS];
    uint8_t switch_target[RM_POWER_CHANNELS];

    int16_t calc_threshold;
    float calc_limit;
    float calc_buffer;
    float hurt_percent;
    uint8_t levels[6];

    rm_shooter_row_t shooters[RM_SHOOTER_CHANNELS];
    rm_stimer_t *off_timer[RM_POWER_CHANNELS];
};

static float ps_read_native_f32(const void *p)
{
    float value;

    memcpy(&value, p, sizeof(value));
    return value;
}

static void ps_write_native_f32(void *p, float value)
{
    memcpy(p, &value, sizeof(value));
}

static void ps_send(rm_power_shooter_t *ps, uint16_t cmd_id, uint8_t retry,
                    uint16_t period_ms, uint8_t band, uint8_t crypto,
                    const void *payload, size_t len)
{
    if (ps->send != NULL) {
        ps->send(ps->send_user, cmd_id, retry, period_ms, band, crypto,
                 payload, len);
        return;
    }
    if (ps->engine != NULL) {
        rm_proto_sendcfg_t cfg;

        rm_proto_sendcfg_init(&cfg);
        cfg.receiver_robot_type = 0x0fu;
        cfg.receiver_module_type = 0u;
        cfg.receiver_module_attr = 0u;
        cfg.retry = retry;
        cfg.period_ms = period_ms;
        cfg.band = band;
        cfg.crypto = crypto;
        (void)rm_proto_send(ps->engine, &cfg, cmd_id, payload, len);
    }
}

static rm_shooter_row_t *ps_row(rm_power_shooter_t *ps, uint32_t id)
{
    return &ps->shooters[id & 0xffu];
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_power_shooter_t *rm_power_shooter_create(
    const rm_power_shooter_cfg_t *cfg)
{
    rm_power_shooter_t *ps = (rm_power_shooter_t *)calloc(1u, sizeof(*ps));

    if (ps == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&ps->lock) != RM_OK) {
        free(ps);
        return NULL;
    }
    if (cfg != NULL) {
        ps->engine = cfg->engine;
        ps->send = cfg->send;
        ps->send_user = cfg->send_user;
    }
    return ps;
}

void rm_power_shooter_destroy(rm_power_shooter_t *ps)
{
    if (ps == NULL) {
        return;
    }
    rm_mutex_destroy(&ps->lock);
    free(ps);
}

/* ------------------------------------------------------------------ */
/* Power manager                                                       */
/* ------------------------------------------------------------------ */

void rm_power_mgr_init(rm_power_shooter_t *ps)
{
    if (ps == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    memset(ps->voltage, 0, sizeof(ps->voltage));
    memset(ps->current, 0, sizeof(ps->current));
    memset(ps->power, 0, sizeof(ps->power));
    memset(ps->power_buffer, 0, sizeof(ps->power_buffer));
    (void)rm_mutex_unlock(&ps->lock);
}

void rm_power_mgr_data_update(rm_power_shooter_t *ps,
                              const void *payload_0x30)
{
    const uint8_t *p = (const uint8_t *)payload_0x30;
    unsigned i;

    if (ps == NULL || p == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    for (i = 0; i < RM_POWER_CHANNELS; i++) {
        ps->voltage[i] = rm_get_le_f32(p + i * 16u);
        ps->current[i] = rm_get_le_f32(p + i * 16u + 4u);
        ps->power[i] = rm_get_le_f32(p + i * 16u + 8u);
        ps->power_buffer[i] = rm_get_le_f32(p + i * 16u + 12u);
    }
    (void)rm_mutex_unlock(&ps->lock);
}

void rm_power_mgr_switch_current_update(rm_power_shooter_t *ps)
{
    static const uint8_t zeros[3] = {0u, 0u, 0u};

    if (ps == NULL) {
        return;
    }
    ps_send(ps, RM_CMD_POWER_SWITCH, 2u, 500u, 1u, 0u, zeros, sizeof(zeros));
}

void rm_power_mgr_config(rm_power_shooter_t *ps, int channel_id,
                         uint8_t switch_state)
{
    if (ps == NULL) {
        return;
    }
    /* Golden power_mgr_config() emits the current-state refresh first. */
    rm_power_mgr_switch_current_update(ps);
    (void)rm_mutex_lock(&ps->lock);
    if (channel_id >= 0 && channel_id < (int)RM_POWER_CHANNELS) {
        ps->switch_target[channel_id] = switch_state;
    }
    (void)rm_mutex_unlock(&ps->lock);
}

void rm_power_mgr_loop(rm_power_shooter_t *ps)
{
    uint8_t current[RM_POWER_CHANNELS];
    uint8_t target[RM_POWER_CHANNELS];
    uint8_t cmd[3] = {0u, 0u, 0u};
    int channel = -1;
    unsigned i;

    if (ps == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    memcpy(current, ps->switch_current, sizeof(current));
    memcpy(target, ps->switch_target, sizeof(target));
    (void)rm_mutex_unlock(&ps->lock);
    for (i = 0; i < RM_POWER_CHANNELS; i++) {
        if (current[i] != target[i] && target[i] != 0u) {
            channel = (int)i;
            break;
        }
    }
    if (channel < 0) {
        return;
    }
    cmd[channel] = target[channel];
    ps_send(ps, RM_CMD_POWER_SWITCH, 2u, 500u, 1u, 0u, cmd, sizeof(cmd));
}

void rm_power_mgr_get_switch_state_current(rm_power_shooter_t *ps,
                                           uint8_t out[3])
{
    if (ps == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    memcpy(out, ps->switch_current, 3u);
    (void)rm_mutex_unlock(&ps->lock);
}

void rm_power_mgr_get_switch_state_target(rm_power_shooter_t *ps,
                                          uint8_t out[3])
{
    if (ps == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    memcpy(out, ps->switch_target, 3u);
    (void)rm_mutex_unlock(&ps->lock);
}

void rm_power_mgr_set_switch_state_current(rm_power_shooter_t *ps,
                                           uint8_t ch0, uint8_t ch1,
                                           uint8_t ch2)
{
    if (ps == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    ps->switch_current[0] = ch0;
    ps->switch_current[1] = ch1;
    ps->switch_current[2] = ch2;
    (void)rm_mutex_unlock(&ps->lock);
}

static float ps_power_get(const float *table, int channel_id)
{
    if (channel_id < 0 || channel_id >= (int)RM_POWER_CHANNELS) {
        return 0.0f;
    }
    return table[channel_id];
}

float rm_power_mgr_get_voltage(rm_power_shooter_t *ps, int channel_id)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_power_get(ps->voltage, channel_id);
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

float rm_power_mgr_get_current(rm_power_shooter_t *ps, int channel_id)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_power_get(ps->current, channel_id);
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

float rm_power_mgr_get_power(rm_power_shooter_t *ps, int channel_id)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_power_get(ps->power, channel_id);
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

float rm_power_mgr_get_powerbuffer(rm_power_shooter_t *ps, int channel_id)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_power_get(ps->power_buffer, channel_id);
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

static void ps_off_cb0(rm_stimer_t *timer, void *user)
{
    RM_UNUSED(timer);
    rm_power_mgr_config((rm_power_shooter_t *)user, 0, 2u);
}

static void ps_off_cb1(rm_stimer_t *timer, void *user)
{
    RM_UNUSED(timer);
    rm_power_mgr_config((rm_power_shooter_t *)user, 1, 2u);
}

static void ps_off_cb2(rm_stimer_t *timer, void *user)
{
    RM_UNUSED(timer);
    rm_power_mgr_config((rm_power_shooter_t *)user, 2, 2u);
}

rm_err_t rm_power_mgr_start_off_timer(rm_power_shooter_t *ps,
                                      rm_stimer_mgr_t *mgr, int channel_id,
                                      uint32_t delay_ms)
{
    static rm_stimer_cb_t const callbacks[RM_POWER_CHANNELS] = {
        ps_off_cb0, ps_off_cb1, ps_off_cb2
    };
    rm_stimer_t *timer;
    rm_err_t rc;

    if (ps == NULL || mgr == NULL || channel_id < 0 ||
        channel_id >= (int)RM_POWER_CHANNELS) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&ps->lock);
    timer = ps->off_timer[channel_id];
    if (timer == NULL) {
        timer = rm_stimer_create(mgr, callbacks[channel_id], ps);
        if (timer == NULL) {
            (void)rm_mutex_unlock(&ps->lock);
            return RM_ERR_NOMEM;
        }
        ps->off_timer[channel_id] = timer;
    }
    (void)rm_mutex_unlock(&ps->lock);
    rc = rm_stimer_reset(timer, delay_ms);
    return rc;
}

/* ------------------------------------------------------------------ */
/* Power calculation                                                   */
/* ------------------------------------------------------------------ */

void rm_power_mgr_calc_init(rm_power_shooter_t *ps,
                            const rm_robot_power_cfg_t *cfg)
{
    uint8_t packet[PS_CALC_PACKET_SIZE];
    float limit_f;
    float threshold_f;

    if (ps == NULL || cfg == NULL) {
        return;
    }
    threshold_f = (float)(int16_t)cfg->threshold;
    limit_f = (float)(int16_t)cfg->limit;
    (void)rm_mutex_lock(&ps->lock);
    ps->calc_threshold = (int16_t)cfg->threshold;
    ps->calc_limit = limit_f;
    ps->calc_buffer = limit_f;
    memcpy(ps->levels, cfg->level, sizeof(ps->levels));
    (void)rm_mutex_unlock(&ps->lock);
    memset(packet, 0, sizeof(packet));
    rm_put_le_f32(packet, threshold_f);
    rm_put_le_f32(packet + 4u, limit_f);
    ps_send(ps, RM_CMD_POWER_THRESHOLD, 2u, 500u, 1u, 0u, packet, sizeof(packet));
}

int rm_power_mgr_calc_update(rm_power_shooter_t *ps)
{
    float buffer;
    float limit;
    float power;
    float percent;
    float threshold_f;
    uint8_t coef = 0u;
    int have_level = 0;
    int threshold;
    uint8_t levels[6];

    if (ps == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&ps->lock);
    buffer = ps->power_buffer[0];
    power = ps->power[0];
    threshold = ps->calc_threshold;
    limit = ps->calc_limit;
    memcpy(levels, ps->levels, sizeof(levels));
    if (threshold < 1) {
        ps->calc_buffer = limit;
        (void)rm_mutex_unlock(&ps->lock);
        return 0;
    }
    ps->calc_buffer = buffer;
    if (buffer > 0.0f) {
        ps->hurt_percent = 0.0f;
        if (buffer <= limit) {
            (void)rm_mutex_unlock(&ps->lock);
            return 0;
        }
        ps->calc_buffer = limit;
        (void)rm_mutex_unlock(&ps->lock);
        return 0;
    }
    threshold_f = (float)threshold;
    percent = (power - threshold_f) * 100.0f;
    percent /= threshold_f;
    if (percent > (float)levels[4]) {
        coef = levels[5];
        have_level = 1;
    } else if (percent > (float)levels[2]) {
        coef = levels[3];
        have_level = 1;
    } else if (percent > (float)levels[0]) {
        coef = levels[1];
        have_level = 1;
    }
    if (have_level) {
        ps->hurt_percent = (float)coef * 0.1f;
    }
    (void)rm_mutex_unlock(&ps->lock);
    return 1;
}

int rm_power_get_threshold(rm_power_shooter_t *ps)
{
    int value;

    if (ps == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps->calc_threshold;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

void rm_power_set_threshold(rm_power_shooter_t *ps, int16_t threshold)
{
    uint8_t packet[PS_CALC_PACKET_SIZE];
    float limit_f;

    if (ps == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    ps->calc_threshold = threshold;
    limit_f = ps->calc_limit;
    (void)rm_mutex_unlock(&ps->lock);
    memset(packet, 0, sizeof(packet));
    rm_put_le_f32(packet, (float)threshold);
    rm_put_le_f32(packet + 4u, limit_f);
    if (threshold >= 0) {
        ps_send(ps, RM_CMD_POWER_THRESHOLD, 2u, 500u, 1u, 2u, packet, sizeof(packet));
    }
}

float rm_power_get_powerbuffer(rm_power_shooter_t *ps)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps->calc_buffer;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

float rm_power_get_hurt_percent(rm_power_shooter_t *ps)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps->hurt_percent;
    ps->hurt_percent = 0.0f;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

float rm_power_get_power(rm_power_shooter_t *ps)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps->power[0];
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

float rm_power_get_current(rm_power_shooter_t *ps)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps->current[0];
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

float rm_power_get_voltage(rm_power_shooter_t *ps)
{
    float value;

    if (ps == NULL) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps->voltage[0];
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

void rm_power_reset_power_buffer(rm_power_shooter_t *ps)
{
    uint8_t payload = 0u;

    if (ps == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    ps->calc_buffer = ps->calc_limit;
    (void)rm_mutex_unlock(&ps->lock);
    ps_send(ps, RM_CMD_POWER_BUFFER, 2u, 500u, 1u, 0u, &payload, 1u);
}

void rm_power_set_l2_power_buffer(rm_power_shooter_t *ps, float power_value)
{
    uint8_t payload[5];

    if (ps == NULL) {
        return;
    }
    payload[0] = 0u;
    rm_put_le_f32(payload + 1u, power_value);
    ps_send(ps, RM_CMD_POWER_THRESHOLD_RPT, 2u, 500u, 1u, 0u, payload, sizeof(payload));
}

/* ------------------------------------------------------------------ */
/* Shooter engine                                                      */
/* ------------------------------------------------------------------ */

void rm_shooter_calc_init(rm_power_shooter_t *ps, uint32_t shooter_id,
                          const rm_robot_heat_cfg_t *heat_cfg,
                          const rm_robot_speed_cfg_t *speed_cfg,
                          const rm_robot_speed_cfg_t *freq_cfg)
{
    rm_shooter_row_t *row;
    unsigned i;

    if (ps == NULL || heat_cfg == NULL || speed_cfg == NULL ||
        freq_cfg == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    row = ps_row(ps, shooter_id);
    memset(row, 0, sizeof(*row));
    row->heat_ratio = heat_cfg->ratio;
    row->heat_cd = heat_cfg->cd;
    row->heat_threshold = (int16_t)heat_cfg->threshold;
    row->speed_threshold = speed_cfg->threshold;
    for (i = 0; i < 3u; i++) {
        row->speed_thr[i] = speed_cfg->profile[i * 2u];
        row->speed_val[i] = speed_cfg->profile[i * 2u + 1u];
    }
    /*
     * Golden Shooter_CalcInit() stores __fixsfsi(freq_threshold) in a
     * 16-bit slot; the truncated pattern is consumed as signed.
     */
    row->freq_threshold = (int16_t)(int)freq_cfg->threshold;
    for (i = 0; i < 3u; i++) {
        row->freq_thr[i] = freq_cfg->profile[i * 2u];
        row->freq_val[i] = freq_cfg->profile[i * 2u + 1u];
    }
    (void)rm_mutex_unlock(&ps->lock);
}

uint32_t rm_shooter_detect_shoot(rm_power_shooter_t *ps, uint32_t shooter_id,
                                 void *shoot_state)
{
    rm_shooter_row_t *row;
    uint8_t *state = (uint8_t *)shoot_state;
    float heat_threshold2;
    float speed_value;
    float input;
    uint32_t flags = 0u;
    int hurt_level = -1;

    if (ps == NULL || state == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return 0u;
    }
    (void)rm_mutex_lock(&ps->lock);
    row = ps_row(ps, shooter_id);
    heat_threshold2 = (float)row->heat_threshold +
                      (float)row->heat_threshold;
    input = ps_read_native_f32(state + 2u);
    /*
     * Golden: cmp = __gtsf2(speed, 0); if (cmp < 1) return 0.
     * Write this as !(input > 0) so NaN is rejected before any heat or
     * hurt accumulator is mutated.
     */
    if (!(input > 0.0f)) {
        (void)rm_mutex_unlock(&ps->lock);
        return 0u;
    }
    if ((shooter_id & 1u) == 0u) {
        row->heat += 10.0f;
        if (row->speed_threshold > 0.0f && input > row->speed_threshold) {
            speed_value = input - row->speed_threshold;
            ps_write_native_f32(state + 2u, speed_value);
            if (speed_value >= (float)row->speed_thr[2]) {
                hurt_level = row->speed_val[2];
            } else if (speed_value >= (float)row->speed_thr[1]) {
                hurt_level = row->speed_val[1];
            } else if (speed_value > (float)row->speed_thr[0]) {
                hurt_level = row->speed_val[0];
            } else {
                flags |= 1u;
            }
            if (hurt_level >= 0) {
                /*
                 * Golden LAB_00430e50 stores the speed penalty in the
                 * separate hurt accumulator, never in the heat accumulator.
                 */
                row->hurt = (float)hurt_level;
                flags |= 1u;
            }
        }
    } else {
        row->heat += 100.0f;
        if (row->speed_threshold > 0.0f && input > row->speed_threshold) {
            speed_value = input - row->speed_threshold;
            ps_write_native_f32(state + 2u, speed_value);
            speed_value = speed_value * 100.0f / row->speed_threshold;
            ps_write_native_f32(state + 2u, speed_value);
            if (speed_value > (float)row->speed_thr[2]) {
                hurt_level = row->speed_val[2];
            } else if (speed_value > (float)row->speed_thr[1]) {
                hurt_level = row->speed_val[1];
            } else if (speed_value > (float)row->speed_thr[0]) {
                hurt_level = row->speed_val[0];
            } else {
                flags |= 1u;
            }
            if (hurt_level >= 0) {
                row->hurt = (float)hurt_level;
                flags |= 1u;
            }
        }
    }
    if (heat_threshold2 > 0.0f && row->heat > heat_threshold2) {
        flags |= 2u;
        row->hurt = (row->heat - (float)row->heat_threshold) / 2.5f;
        row->heat = heat_threshold2;
    }
    if (row->freq_threshold > 0) {
        float freq_budget = ps_read_native_f32(state + 6u);
        float freq_threshold_f = (float)row->freq_threshold;

        if (freq_budget > freq_threshold_f) {
            /*
             * Independent frequency tier selection: the preceding speed
             * penalty must not leak into this branch when no frequency tier
             * qualifies (golden jumps straight to LAB_00430fac).
             */
            int freq_level = -1;

            freq_budget -= freq_threshold_f;
            ps_write_native_f32(state + 6u, freq_budget);
            if (freq_budget >= (float)row->freq_thr[2]) {
                freq_level = row->freq_val[2];
            } else if (freq_budget >= (float)row->freq_thr[1]) {
                freq_level = row->freq_val[1];
            } else if (freq_budget > (float)row->freq_thr[0]) {
                freq_level = row->freq_val[0];
            }
            if (freq_level >= 0) {
                row->hurt += (float)freq_level;
            }
            flags |= 4u;
        }
    }
    (void)rm_mutex_unlock(&ps->lock);
    return flags;
}

uint32_t rm_shooter_heat_cd(rm_power_shooter_t *ps, uint32_t shooter_id,
                            int double_cd)
{
    rm_shooter_row_t *row;
    uint32_t flags = 0u;
    float cd;
    float ratio;

    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return 0u;
    }
    (void)rm_mutex_lock(&ps->lock);
    row = ps_row(ps, shooter_id);
    if (row->heat_threshold > 0 &&
        row->heat > (float)row->heat_threshold) {
        flags = 2u;
        row->hurt = (row->heat - (float)row->heat_threshold) * 0.1f / 2.5f;
    }
    cd = (float)row->heat_cd;
    if (double_cd != 0) {
        cd += cd;
    }
    ratio = (float)row->heat_ratio;
    if (ratio <= 0.0f) {
        ratio = 10.0f;
    }
    row->heat -= cd / ratio;
    if (row->heat < 0.0f) {
        row->heat = 0.0f;
    }
    (void)rm_mutex_unlock(&ps->lock);
    return flags;
}

float rm_shooter_get_heat(rm_power_shooter_t *ps, uint32_t shooter_id)
{
    float value;

    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_row(ps, shooter_id)->heat;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

void rm_shooter_set_heat(rm_power_shooter_t *ps, uint32_t shooter_id,
                         float heat)
{
    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    ps_row(ps, shooter_id)->heat = heat;
    (void)rm_mutex_unlock(&ps->lock);
}

int16_t rm_shooter_get_heat_threshold(rm_power_shooter_t *ps,
                                      uint32_t shooter_id)
{
    int16_t value;

    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return 0;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_row(ps, shooter_id)->heat_threshold;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

void rm_shooter_set_heat_threshold(rm_power_shooter_t *ps,
                                   uint32_t shooter_id, int16_t threshold)
{
    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    ps_row(ps, shooter_id)->heat_threshold = threshold;
    (void)rm_mutex_unlock(&ps->lock);
}

float rm_shooter_get_speed_threshold(rm_power_shooter_t *ps,
                                     uint32_t shooter_id)
{
    float value;

    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_row(ps, shooter_id)->speed_threshold;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

void rm_shooter_set_speed_threshold(rm_power_shooter_t *ps,
                                    uint32_t shooter_id, float threshold)
{
    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    ps_row(ps, shooter_id)->speed_threshold = threshold;
    (void)rm_mutex_unlock(&ps->lock);
}

int16_t rm_shooter_get_freq_threshold(rm_power_shooter_t *ps,
                                      uint32_t shooter_id)
{
    int16_t value;

    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return 0;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_row(ps, shooter_id)->freq_threshold;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}

void rm_shooter_set_freq_threshold(rm_power_shooter_t *ps,
                                   uint32_t shooter_id, int16_t threshold)
{
    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return;
    }
    (void)rm_mutex_lock(&ps->lock);
    ps_row(ps, shooter_id)->freq_threshold = threshold;
    (void)rm_mutex_unlock(&ps->lock);
}

float rm_shooter_get_hurt_percent(rm_power_shooter_t *ps,
                                  uint32_t shooter_id)
{
    float value;

    if (ps == NULL || shooter_id >= RM_SHOOTER_CHANNELS) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&ps->lock);
    value = ps_row(ps, shooter_id)->hurt;
    ps_row(ps, shooter_id)->hurt = 0.0f;
    (void)rm_mutex_unlock(&ps->lock);
    return value;
}
