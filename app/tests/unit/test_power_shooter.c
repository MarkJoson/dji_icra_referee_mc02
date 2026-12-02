/*
 * RM MC02 v2 - power manager / power calculation / shooter engine tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/core/stimer.h"
#include "rm/domain/power_shooter.h"
#include "rm/osal/osal.h"
#include "test_harness.h"

#define CAPTURE_MAX 64u

typedef struct capture {
    unsigned count;
    uint16_t cmd;
    uint8_t retry;
    uint16_t period_ms;
    uint8_t band;
    uint8_t crypto;
    size_t len;
    uint8_t payload[CAPTURE_MAX];
} capture_t;

static void capture_send(void *user, uint16_t cmd_id, uint8_t retry,
                         uint16_t period_ms, uint8_t band, uint8_t crypto,
                         const void *payload, size_t len)
{
    capture_t *cap = (capture_t *)user;

    cap->count++;
    cap->cmd = cmd_id;
    cap->retry = retry;
    cap->period_ms = period_ms;
    cap->band = band;
    cap->crypto = crypto;
    cap->len = len;
    memset(cap->payload, 0, sizeof(cap->payload));
    if (payload != NULL && len <= sizeof(cap->payload)) {
        memcpy(cap->payload, payload, len);
    }
}

static int near(float a, float b, float eps)
{
    float d = a - b;

    if (d < 0.0f) {
        d = -d;
    }
    return d <= eps;
}

static void fill_power_payload(uint8_t out[0x30], float v0, float c0,
                               float p0, float b0)
{
    memset(out, 0, 0x30u);
    rm_put_le_f32(out + 0, v0);
    rm_put_le_f32(out + 4, c0);
    rm_put_le_f32(out + 8, p0);
    rm_put_le_f32(out + 12, b0);
}

static void set_native_float(uint8_t *p, float value)
{
    memcpy(p, &value, sizeof(value));
}

static float get_native_float(const uint8_t *p)
{
    float value;

    memcpy(&value, p, sizeof(value));
    return value;
}

static void test_power_data_and_calc(void)
{
    capture_t cap;
    rm_power_shooter_cfg_t cfg;
    rm_power_shooter_t *ps;
    rm_robot_power_cfg_t power_cfg;
    uint8_t data[0x30];

    memset(&cap, 0, sizeof(cap));
    memset(&cfg, 0, sizeof(cfg));
    cfg.send = capture_send;
    cfg.send_user = &cap;
    ps = rm_power_shooter_create(&cfg);
    TEST_ASSERT(ps != NULL);
    rm_power_mgr_init(ps);
    fill_power_payload(data, 12.5f, 3.25f, 42.0f, 0.0f);
    rm_power_mgr_data_update(ps, data);
    TEST_ASSERT(near(rm_power_mgr_get_voltage(ps, 0), 12.5f, 1e-4f));
    TEST_ASSERT(near(rm_power_mgr_get_current(ps, 0), 3.25f, 1e-4f));
    TEST_ASSERT(near(rm_power_mgr_get_power(ps, 0), 42.0f, 1e-4f));
    TEST_ASSERT(near(rm_power_mgr_get_powerbuffer(ps, 0), 0.0f, 1e-4f));
    TEST_ASSERT(near(rm_power_mgr_get_voltage(ps, 3), 0.0f, 1e-4f));

    memset(&power_cfg, 0, sizeof(power_cfg));
    power_cfg.threshold = 100u;
    power_cfg.limit = 120u;
    power_cfg.level[0] = 0u;
    power_cfg.level[1] = 10u;
    power_cfg.level[2] = 20u;
    power_cfg.level[3] = 10u;
    power_cfg.level[4] = 40u;
    power_cfg.level[5] = 20u;
    rm_power_mgr_calc_init(ps, &power_cfg);
    TEST_ASSERT_EQ_INT(cap.count, 1);
    TEST_ASSERT_EQ_INT(cap.cmd, 0x1804);
    TEST_ASSERT_EQ_INT(cap.retry, 2);
    TEST_ASSERT_EQ_INT(cap.period_ms, 500);
    TEST_ASSERT_EQ_INT(cap.band, 1);
    TEST_ASSERT_EQ_U64(cap.len, 24u);
    TEST_ASSERT(near(rm_get_le_f32(cap.payload), 100.0f, 1e-4f));
    TEST_ASSERT(near(rm_get_le_f32(cap.payload + 4), 120.0f, 1e-4f));
    TEST_ASSERT(near(rm_power_get_powerbuffer(ps), 120.0f, 1e-4f));
    TEST_ASSERT_EQ_INT(rm_power_get_threshold(ps), 100);

    /* No buffer left, power 150: (150-100)*100/100 = 50% > 40% => coef 20. */
    fill_power_payload(data, 12.5f, 3.25f, 150.0f, 0.0f);
    rm_power_mgr_data_update(ps, data);
    TEST_ASSERT_EQ_INT(rm_power_mgr_calc_update(ps), 1);
    TEST_ASSERT(near(rm_power_get_hurt_percent(ps), 2.0f, 1e-4f));
    TEST_ASSERT(near(rm_power_get_hurt_percent(ps), 0.0f, 1e-4f));
    TEST_ASSERT(near(rm_power_get_powerbuffer(ps), 0.0f, 1e-4f));

    /* Positive buffer below limit: no hurt, buffer is reported. */
    fill_power_payload(data, 12.5f, 3.25f, 999.0f, 50.0f);
    rm_power_mgr_data_update(ps, data);
    TEST_ASSERT_EQ_INT(rm_power_mgr_calc_update(ps), 0);
    TEST_ASSERT(near(rm_power_get_powerbuffer(ps), 50.0f, 1e-4f));
    TEST_ASSERT(near(rm_power_get_hurt_percent(ps), 0.0f, 1e-4f));

    /* Positive buffer above the limit: clamped to the limit. */
    fill_power_payload(data, 12.5f, 3.25f, 999.0f, 130.0f);
    rm_power_mgr_data_update(ps, data);
    TEST_ASSERT_EQ_INT(rm_power_mgr_calc_update(ps), 0);
    TEST_ASSERT(near(rm_power_get_powerbuffer(ps), 120.0f, 1e-4f));

    rm_power_set_threshold(ps, 80);
    TEST_ASSERT_EQ_INT(rm_power_get_threshold(ps), 80);
    TEST_ASSERT_EQ_INT(cap.cmd, 0x1804);
    TEST_ASSERT_EQ_INT(cap.crypto, 2);
    TEST_ASSERT(near(rm_get_le_f32(cap.payload), 80.0f, 1e-4f));
    TEST_ASSERT(near(rm_get_le_f32(cap.payload + 4), 120.0f, 1e-4f));

    rm_power_set_l2_power_buffer(ps, 77.5f);
    TEST_ASSERT_EQ_INT(cap.cmd, 0x1808);
    TEST_ASSERT_EQ_U64(cap.len, 5u);
    TEST_ASSERT_EQ_INT(cap.payload[0], 0);
    TEST_ASSERT(near(rm_get_le_f32(cap.payload + 1), 77.5f, 1e-4f));

    rm_power_reset_power_buffer(ps);
    TEST_ASSERT_EQ_INT(cap.cmd, 0x1806);
    TEST_ASSERT_EQ_U64(cap.len, 1u);
    TEST_ASSERT(near(rm_power_get_powerbuffer(ps), 120.0f, 1e-4f));

    rm_power_shooter_destroy(ps);
}

static void test_power_switch_and_timer(void)
{
    capture_t cap;
    rm_power_shooter_cfg_t cfg;
    rm_power_shooter_t *ps;
    rm_stimer_mgr_t *mgr;
    uint8_t state[3];

    memset(&cap, 0, sizeof(cap));
    memset(&cfg, 0, sizeof(cfg));
    cfg.send = capture_send;
    cfg.send_user = &cap;
    ps = rm_power_shooter_create(&cfg);
    TEST_ASSERT(ps != NULL);
    rm_power_mgr_get_switch_state_current(ps, state);
    TEST_ASSERT_EQ_INT(state[0], 0);

    rm_power_mgr_config(ps, 0, 1u);
    TEST_ASSERT_EQ_INT(cap.cmd, 0x1802);
    TEST_ASSERT_EQ_U64(cap.len, 3u);
    TEST_ASSERT_MEM_EQ(cap.payload, "\0\0\0", 3u);
    rm_power_mgr_get_switch_state_target(ps, state);
    TEST_ASSERT_EQ_INT(state[0], 1);

    /* Current not yet echoed: power_mgr_loop emits the target. */
    rm_power_mgr_loop(ps);
    TEST_ASSERT_EQ_INT(cap.cmd, 0x1802);
    TEST_ASSERT_EQ_U64(cap.len, 3u);
    TEST_ASSERT_EQ_INT(cap.payload[0], 1);
    TEST_ASSERT_EQ_INT(cap.payload[1], 0);
    TEST_ASSERT_EQ_INT(cap.payload[2], 0);

    rm_power_mgr_set_switch_state_current(ps, 1u, 0u, 0u);
    {
        unsigned before = cap.count;

        rm_power_mgr_loop(ps);
        TEST_ASSERT_EQ_INT(cap.count, (int)before);
    }

    mgr = rm_stimer_mgr_create();
    TEST_ASSERT(mgr != NULL);
    rm_power_mgr_config(ps, 1, 1u);
    rm_power_mgr_set_switch_state_current(ps, 1u, 1u, 0u);
    TEST_ASSERT_EQ_INT(rm_power_mgr_start_off_timer(ps, mgr, 1, 25u), RM_OK);
    rm_sleep_ms(120u);
    rm_power_mgr_get_switch_state_target(ps, state);
    TEST_ASSERT_EQ_INT(state[1], 2);
    rm_power_mgr_loop(ps);
    TEST_ASSERT_EQ_INT(cap.cmd, 0x1802);
    TEST_ASSERT_EQ_INT(cap.payload[1], 2);
    TEST_ASSERT_EQ_INT(cap.payload[0], 0);
    TEST_ASSERT_EQ_INT(cap.payload[2], 0);

    rm_stimer_mgr_destroy(mgr);
    rm_power_shooter_destroy(ps);
}

static void init_shooter(rm_power_shooter_t *ps, uint32_t id,
                         uint16_t heat_threshold, uint8_t ratio,
                         uint16_t cd, float speed_threshold,
                         float freq_threshold)
{
    rm_robot_heat_cfg_t heat;
    rm_robot_speed_cfg_t speed;
    rm_robot_speed_cfg_t freq;

    memset(&heat, 0, sizeof(heat));
    memset(&speed, 0, sizeof(speed));
    memset(&freq, 0, sizeof(freq));
    heat.threshold = heat_threshold;
    heat.ratio = ratio;
    heat.cd = cd;
    speed.threshold = speed_threshold;
    speed.profile[0] = 5u;
    speed.profile[1] = 1u;
    speed.profile[2] = 10u;
    speed.profile[3] = 2u;
    speed.profile[4] = 20u;
    speed.profile[5] = 3u;
    freq.threshold = freq_threshold;
    freq.profile[0] = 1u;
    freq.profile[1] = 1u;
    freq.profile[2] = 2u;
    freq.profile[3] = 2u;
    freq.profile[4] = 3u;
    freq.profile[5] = 3u;
    rm_shooter_calc_init(ps, id, &heat, &speed, &freq);
}

static void test_shooter_engine(void)
{
    rm_power_shooter_cfg_t cfg;
    rm_power_shooter_t *ps;
    uint8_t state[12];
    float speed;
    float freq;
    uint32_t flags;

    memset(&cfg, 0, sizeof(cfg));
    ps = rm_power_shooter_create(&cfg);
    TEST_ASSERT(ps != NULL);
    init_shooter(ps, 0u, 100u, 10u, 50u, 30.0f, 50.0f);
    TEST_ASSERT_EQ_INT(rm_shooter_get_heat_threshold(ps, 0u), 100);
    TEST_ASSERT(near(rm_shooter_get_speed_threshold(ps, 0u), 30.0f, 1e-4f));
    TEST_ASSERT_EQ_INT(rm_shooter_get_freq_threshold(ps, 0u), 50);

    /* Even channel: heat +10, speed budget 40 -> 10, val1=2; freq val2=3. */
    memset(state, 0, sizeof(state));
    set_native_float(state + 2, 40.0f);
    set_native_float(state + 6, 60.0f);
    flags = rm_shooter_detect_shoot(ps, 0u, state);
    TEST_ASSERT_EQ_U64(flags, 5u);
    TEST_ASSERT(near(get_native_float(state + 2), 10.0f, 1e-4f));
    TEST_ASSERT(near(get_native_float(state + 6), 10.0f, 1e-4f));
    /* Heat accumulates separately; hurt = speed tier 2 + frequency tier 3. */
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 10.0f, 1e-4f));
    TEST_ASSERT(near(rm_shooter_get_hurt_percent(ps, 0u), 5.0f, 1e-4f));

    /* Over-heat: heat 250 + 10 > 200 => flags 2, hurt (260-100)/2.5. */
    rm_shooter_set_heat(ps, 0u, 250.0f);
    memset(state, 0, sizeof(state));
    set_native_float(state + 2, 5.0f);
    flags = rm_shooter_detect_shoot(ps, 0u, state);
    TEST_ASSERT_EQ_U64(flags, 2u);
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 200.0f, 1e-4f));
    TEST_ASSERT(near(rm_shooter_get_hurt_percent(ps, 0u), 64.0f, 1e-3f));

    /* HeatCD: over-heat damage then cool by cd/ratio. */
    flags = rm_shooter_heat_cd(ps, 0u, 0);
    TEST_ASSERT_EQ_U64(flags, 2u);
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 195.0f, 1e-4f));
    TEST_ASSERT(near(rm_shooter_get_hurt_percent(ps, 0u), 4.0f, 1e-4f));
    flags = rm_shooter_heat_cd(ps, 0u, 1);
    TEST_ASSERT_EQ_U64(flags, 2u);
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 185.0f, 1e-4f));
    TEST_ASSERT(near(rm_shooter_get_hurt_percent(ps, 0u), 3.8f, 1e-4f));

    rm_shooter_set_heat(ps, 0u, 50.0f);
    TEST_ASSERT_EQ_U64(rm_shooter_heat_cd(ps, 0u, 0), 0u);
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 45.0f, 1e-4f));
    rm_shooter_set_heat(ps, 0u, 1.0f);
    TEST_ASSERT_EQ_U64(rm_shooter_heat_cd(ps, 0u, 0), 0u);
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 0.0f, 1e-4f));

    /* Odd channel: speed budget becomes a percentage of the threshold. */
    init_shooter(ps, 1u, 100u, 10u, 50u, 30.0f, 0.0f);
    memset(state, 0, sizeof(state));
    set_native_float(state + 2, 50.0f);
    flags = rm_shooter_detect_shoot(ps, 1u, state);
    TEST_ASSERT_EQ_U64(flags, 1u);
    speed = get_native_float(state + 2);
    TEST_ASSERT(near(speed, 66.6667f, 1e-2f));
    /* Odd channel heats by 100; the speed tier sets hurt (val2 = 3). */
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 1u), 100.0f, 1e-4f));
    TEST_ASSERT(near(rm_shooter_get_hurt_percent(ps, 1u), 3.0f, 1e-4f));

    /* No speed budget => immediate return 0. */
    memset(state, 0, sizeof(state));
    set_native_float(state + 2, 0.0f);
    TEST_ASSERT_EQ_U64(rm_shooter_detect_shoot(ps, 1u, state), 0u);

    /*
     * Simultaneous over-speed + below-first-tier frequency: both flags are
     * reported, but the frequency branch must not reuse the speed tier
     * penalty when no frequency tier qualifies.
     */
    {
        rm_robot_heat_cfg_t heat_cfg;
        rm_robot_speed_cfg_t speed_cfg;
        rm_robot_speed_cfg_t freq_cfg;

        memset(&heat_cfg, 0, sizeof(heat_cfg));
        memset(&speed_cfg, 0, sizeof(speed_cfg));
        memset(&freq_cfg, 0, sizeof(freq_cfg));
        heat_cfg.threshold = 100u;
        heat_cfg.ratio = 10u;
        heat_cfg.cd = 50u;
        speed_cfg.threshold = 10.0f;
        speed_cfg.profile[0] = 1u;
        speed_cfg.profile[1] = 1u; /* thr0=1, val0=1 */
        speed_cfg.profile[2] = 2u;
        speed_cfg.profile[3] = 2u; /* thr1=2, val1=2 */
        speed_cfg.profile[4] = 3u;
        speed_cfg.profile[5] = 3u; /* thr2=3, val2=3 */
        freq_cfg.threshold = 50.0f;
        freq_cfg.profile[0] = 5u;
        freq_cfg.profile[1] = 1u;
        freq_cfg.profile[2] = 6u;
        freq_cfg.profile[3] = 2u;
        freq_cfg.profile[4] = 7u;
        freq_cfg.profile[5] = 3u;
        rm_shooter_calc_init(ps, 0u, &heat_cfg, &speed_cfg, &freq_cfg);
        memset(state, 0, sizeof(state));
        set_native_float(state + 2, 12.0f); /* -> budget 2 => val1 = 2 */
        set_native_float(state + 6, 51.0f); /* -> budget 1, below thr0 */
        flags = rm_shooter_detect_shoot(ps, 0u, state);
        TEST_ASSERT_EQ_U64(flags, 5u);
        TEST_ASSERT(near(get_native_float(state + 2), 2.0f, 1e-4f));
        TEST_ASSERT(near(get_native_float(state + 6), 1.0f, 1e-4f));
        TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 10.0f, 1e-4f));
        TEST_ASSERT(near(rm_shooter_get_hurt_percent(ps, 0u), 2.0f, 1e-4f));
    }

    freq = rm_shooter_get_heat(ps, 0u); /* silence unused-variable warning */
    TEST_ASSERT(freq >= 0.0f);
    rm_power_shooter_destroy(ps);
}

/*
 * P0-7: heat/frequency limits are signed 16-bit (-1 disables the limit)
 * and a NaN speed budget is rejected before any heat mutation.
 */
static void test_shooter_signed_limits_and_nan(void)
{
    rm_power_shooter_cfg_t cfg;
    rm_power_shooter_t *ps;
    uint8_t state[12];
    uint32_t nan_bits = 0x7fc00000u;
    float nan_value;
    uint32_t flags;

    memcpy(&nan_value, &nan_bits, sizeof(nan_value));
    memset(&cfg, 0, sizeof(cfg));
    ps = rm_power_shooter_create(&cfg);
    TEST_ASSERT(ps != NULL);

    /* -1 heat limit: no overheat clamp even with heat far above 0. */
    init_shooter(ps, 0u, 0xffffu, 10u, 50u, 30.0f, -1.0f);
    TEST_ASSERT_EQ_INT(rm_shooter_get_heat_threshold(ps, 0u), -1);
    TEST_ASSERT_EQ_INT(rm_shooter_get_freq_threshold(ps, 0u), -1);
    rm_shooter_set_heat(ps, 0u, 250.0f);
    memset(state, 0, sizeof(state));
    set_native_float(state + 2, 1.0f);
    set_native_float(state + 6, 999.0f);
    flags = rm_shooter_detect_shoot(ps, 0u, state);
    TEST_ASSERT_EQ_U64(flags, 0u);
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 260.0f, 1e-4f));
    TEST_ASSERT(near(rm_shooter_get_hurt_percent(ps, 0u), 0.0f, 1e-4f));

    /* NaN speed: rejected before the +10 heat accumulator runs. */
    init_shooter(ps, 0u, 100u, 10u, 50u, 30.0f, 50.0f);
    rm_shooter_set_heat(ps, 0u, 0.0f);
    memset(state, 0, sizeof(state));
    set_native_float(state + 2, nan_value);
    flags = rm_shooter_detect_shoot(ps, 0u, state);
    TEST_ASSERT_EQ_U64(flags, 0u);
    TEST_ASSERT(near(rm_shooter_get_heat(ps, 0u), 0.0f, 1e-6f));

    rm_power_shooter_destroy(ps);
}

int main(void)
{
    RUN_TEST(test_power_data_and_calc);
    RUN_TEST(test_power_switch_and_timer);
    RUN_TEST(test_shooter_engine);
    RUN_TEST(test_shooter_signed_limits_and_nan);
    return rm_test_summary("power_shooter");
}
