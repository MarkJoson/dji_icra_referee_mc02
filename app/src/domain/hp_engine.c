/*
 * RM MC02 v2 - HP and damage settlement engine.
 */
#include "rm/domain/hp_engine.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "rm/api/api_mode.h"
#include "rm/core/endian.h"
#include "rm/osal/osal.h"
#include "rm/proto/cmd_ids.h"

struct rm_hp_engine {
    rm_event_bus_t *bus;
    rm_game_state_t *state;
    rm_robot_cfg_t *robot_cfg;
    rm_power_shooter_t *power;
    rm_event_inbox_t *inbox;
    rm_mutex_t lock;
    rm_thread_t thread;
    uint32_t tick_ms;
    int running;
    int last_work_mode;
    int last_hp;
    void (*settled)(void *user, uint32_t topic, uint8_t channel,
                    uint8_t detail, float metric, int32_t before, int32_t after);
    void *user;
    uint16_t armor_samples[32][50];
    uint8_t armor_sample_count[32];
    uint8_t armor_sample_next[32];
    uint64_t dead_enter_ms;
};

static void hp_power_config(rm_hp_engine_t *hp, uint8_t state)
{
    rm_power_mgr_config(hp->power, 0, state);
    rm_power_mgr_config(hp->power, 1, state);
    rm_power_mgr_config(hp->power, 2, state);
}

static void hp_apply_damage(rm_hp_engine_t *hp, uint32_t topic,
                            uint8_t channel, uint8_t detail,
                            float metric, int32_t damage)
{
    int32_t before;
    int32_t after = rm_game_state_deduct_hp(hp->state, damage, &before);

    if (hp->settled != NULL && rm_api_mode_enabled()) {
        hp->settled(hp->user, topic, channel, detail, metric, before, after);
    }
}

static int hp_local_settlement(rm_hp_engine_t *hp)
{
    uint8_t mode = rm_game_state_get_work_mode(hp->state);

    return mode == 1u || (mode == 2u && rm_api_mode_enabled());
}

static float hp_read_float(const void *p)
{
    float value;

    memcpy(&value, p, sizeof(value));
    return value;
}

static void hp_apply_percent_damage(rm_hp_engine_t *hp, uint32_t topic,
                                    uint8_t channel, uint8_t detail, float percent)
{
    int32_t max_hp = rm_game_state_get_max_hp(hp->state);
    double damage;

    if (!isfinite(percent) || percent < 0.0f || max_hp < 0) {
        return;
    }
    damage = percent * (float)max_hp / 100.0f + 0.5f;
    hp_apply_damage(hp, topic, channel, detail, percent,
                   damage > INT32_MAX ? INT32_MAX : (int32_t)damage);
}

static void hp_cb_ignore_rfid(rm_event_inbox_t *inbox, uint32_t topic,
                              const void *payload, size_t len, void *user)
{
    RM_UNUSED(inbox);
    RM_UNUSED(topic);
    RM_UNUSED(payload);
    RM_UNUSED(len);
    RM_UNUSED(user);
}

static void hp_cb_armor_hit(rm_event_inbox_t *inbox, uint32_t topic,
                            const void *payload, size_t len, void *user)
{
    rm_hp_engine_t *hp = (rm_hp_engine_t *)user;
    const uint8_t *frame = (const uint8_t *)payload;
    rm_robot_health_cfg_t health;
    uint8_t armor_type;
    uint16_t damage = 0u;

    RM_UNUSED(inbox);
    RM_UNUSED(topic);
    if (frame == NULL || len < 0x18u) {
        return;
    }
    if (!hp_local_settlement(hp)) {
        return;
    }
    armor_type = (uint8_t)(frame[0x17] & 0x03u);
    rm_robot_cfg_get_health(hp->robot_cfg, &health);
    if (armor_type == 1u) {
        damage = health.armor_damage[0];
    } else if (armor_type == 2u) {
        damage = health.armor_damage[1];
    } else if (armor_type == 3u) {
        damage = health.armor_damage[2];
    }
    if (rm_api_mode_enabled()) {
        unsigned slot = frame[9] & 0x1fu;
        uint16_t sample = rm_get_be16(frame + 10u);
        unsigned i;

        for (i = 0; i < hp->armor_sample_count[slot]; i++) {
            if (hp->armor_samples[slot][i] == sample) {
                return;
            }
        }
        i = hp->armor_sample_next[slot];
        hp->armor_samples[slot][i] = sample;
        hp->armor_sample_next[slot] = (uint8_t)((i + 1u) % 50u);
        if (hp->armor_sample_count[slot] < 50u) {
            hp->armor_sample_count[slot]++;
        }
    }
    hp_apply_damage(hp, topic, frame[9] & 0x1fu, armor_type,
                    rm_get_le_f32(frame + 0x0fu), damage);
}

static void hp_cb_power_hurt(rm_event_inbox_t *inbox, uint32_t topic,
                             const void *payload, size_t len, void *user)
{
    rm_hp_engine_t *hp = (rm_hp_engine_t *)user;

    RM_UNUSED(inbox);
    RM_UNUSED(topic);
    if (payload == NULL || len < 4u) {
        return;
    }
    if (!hp_local_settlement(hp)) {
        return;
    }
    hp_apply_percent_damage(hp, topic, 0u, 0u, hp_read_float(payload));
}

static void hp_cb_shooter_hurt(rm_event_inbox_t *inbox, uint32_t topic,
                               const void *payload, size_t len, void *user)
{
    rm_hp_engine_t *hp = (rm_hp_engine_t *)user;
    const uint8_t *pkt = (const uint8_t *)payload;

    RM_UNUSED(inbox);
    RM_UNUSED(topic);
    if (pkt == NULL || len < 8u) {
        return;
    }
    if (!hp_local_settlement(hp)) {
        return;
    }
    hp_apply_percent_damage(hp, topic, pkt[0], pkt[1], hp_read_float(pkt + 4u));
}

/* Dead-state helper: golden enterDeadState() only acts in work mode 1. */
static void hp_enter_dead(rm_hp_engine_t *hp)
{
    rm_game_ctx_t ctx;

    memset(&ctx, 0, sizeof(ctx));
    ctx.state = hp->state;
    ctx.power = hp->power;
    rm_game_enter_dead_state(&ctx);
}

static void hp_enter_live(rm_hp_engine_t *hp)
{
    rm_game_ctx_t ctx;

    memset(&ctx, 0, sizeof(ctx));
    ctx.state = hp->state;
    ctx.power = hp->power;
    rm_game_enter_live_state(&ctx);
}

static void hp_grace_check(rm_hp_engine_t *hp, uint64_t now_ms)
{
    if ((uint32_t)(now_ms - hp->dead_enter_ms) > RM_HP_DEAD_GRACE_MS) {
        if (rm_game_state_get_cur_hp(hp->state) > 0) {
            hp_enter_dead(hp);
            rm_game_state_set_cur_hp(hp->state, 0);
            hp_power_config(hp, 1u);
        }
    }
}

rm_hp_engine_t *rm_hp_engine_create(const rm_hp_engine_cfg_t *cfg)
{
    rm_hp_engine_t *hp;

    if (cfg == NULL || cfg->bus == NULL || cfg->state == NULL ||
        cfg->robot_cfg == NULL || cfg->power == NULL) {
        return NULL;
    }
    hp = (rm_hp_engine_t *)calloc(1u, sizeof(*hp));
    if (hp == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&hp->lock) != RM_OK) {
        free(hp);
        return NULL;
    }
    hp->bus = cfg->bus;
    hp->state = cfg->state;
    hp->robot_cfg = cfg->robot_cfg;
    hp->power = cfg->power;
    hp->settled = cfg->settled;
    hp->user = cfg->user;
    hp->tick_ms = cfg->tick_ms != 0u ? cfg->tick_ms
                                     : RM_HP_THREAD_PERIOD_MS;
    hp->inbox = rm_event_inbox_create(cfg->bus, 64u, 0x200u);
    if (hp->inbox == NULL) {
        rm_mutex_destroy(&hp->lock);
        free(hp);
        return NULL;
    }
    if (rm_event_inbox_attach(hp->inbox, RM_CMD_GAME_STATUS, 0x19u,
                              hp_cb_ignore_rfid, hp) != RM_OK ||
        rm_event_inbox_attach(hp->inbox, RM_CMD_ARMOR_HIT, 0x1au,
                              hp_cb_armor_hit, hp) != RM_OK ||
        rm_event_inbox_attach(hp->inbox, RM_EVT_POWER_HURT, 4u,
                              hp_cb_power_hurt, hp) != RM_OK ||
        rm_event_inbox_attach(hp->inbox, RM_EVT_SHOOTER_HURT, 8u,
                              hp_cb_shooter_hurt, hp) != RM_OK) {
        rm_event_inbox_destroy(hp->inbox);
        rm_mutex_destroy(&hp->lock);
        free(hp);
        return NULL;
    }
    hp->last_work_mode = 0;
    hp->last_hp = 0;
    return hp;
}

void rm_hp_engine_destroy(rm_hp_engine_t *hp)
{
    if (hp == NULL) {
        return;
    }
    (void)rm_hp_engine_stop(hp);
    if (hp->inbox != NULL) {
        rm_event_inbox_destroy(hp->inbox);
        hp->inbox = NULL;
    }
    rm_mutex_destroy(&hp->lock);
    free(hp);
}

size_t rm_hp_engine_step(rm_hp_engine_t *hp, uint64_t now_ms)
{
    size_t drained;
    int work_mode;
    int32_t cur_hp;

    if (hp == NULL) {
        return 0u;
    }
    drained = rm_event_inbox_drain(hp->inbox, 64u, 0u);
    work_mode = (int)rm_game_state_get_work_mode(hp->state);
    if (work_mode != hp->last_work_mode) {
        hp->last_work_mode = work_mode;
        if (work_mode == 1) {
            hp_enter_live(hp);
        } else if (work_mode == 3) {
            hp->dead_enter_ms = now_ms;
            hp_grace_check(hp, now_ms);
        }
    } else if (hp->last_work_mode == 3) {
        hp_grace_check(hp, now_ms);
    }
    cur_hp = rm_game_state_get_cur_hp(hp->state);
    if (cur_hp == 0) {
        if (hp->last_hp != 0 && hp->last_work_mode != 0 &&
            (rm_api_mode_enabled() || !rm_robot_cfg_get_valid(hp->robot_cfg))) {
            hp_enter_dead(hp);
        }
    } else if (hp->last_hp == 0 && hp->last_work_mode != 0 &&
               (rm_api_mode_enabled() || !rm_robot_cfg_get_valid(hp->robot_cfg))) {
        hp_enter_live(hp);
    }
    hp->last_hp = rm_game_state_get_cur_hp(hp->state);
    return drained;
}

static void *hp_thread_main(void *arg)
{
    rm_hp_engine_t *hp = (rm_hp_engine_t *)arg;

    while (1) {
        int running;

        (void)rm_mutex_lock(&hp->lock);
        running = hp->running;
        (void)rm_mutex_unlock(&hp->lock);
        if (!running) {
            break;
        }
        (void)rm_hp_engine_step(hp, rm_now_ms());
        rm_sleep_ms(hp->tick_ms);
    }
    return NULL;
}

rm_err_t rm_hp_engine_start(rm_hp_engine_t *hp)
{
    rm_err_t rc;

    if (hp == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&hp->lock);
    if (hp->running) {
        (void)rm_mutex_unlock(&hp->lock);
        return RM_OK;
    }
    hp->running = 1;
    (void)rm_mutex_unlock(&hp->lock);
    rc = rm_thread_start(&hp->thread, hp_thread_main, hp, "rm_hp");
    if (rc != RM_OK) {
        (void)rm_mutex_lock(&hp->lock);
        hp->running = 0;
        (void)rm_mutex_unlock(&hp->lock);
        return rc;
    }
    return RM_OK;
}

rm_err_t rm_hp_engine_stop(rm_hp_engine_t *hp)
{
    if (hp == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&hp->lock);
    if (!hp->running) {
        (void)rm_mutex_unlock(&hp->lock);
        return RM_OK;
    }
    hp->running = 0;
    (void)rm_mutex_unlock(&hp->lock);
    return rm_thread_join(&hp->thread, NULL);
}

int rm_hp_engine_is_running(rm_hp_engine_t *hp)
{
    int running;

    if (hp == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&hp->lock);
    running = hp->running;
    (void)rm_mutex_unlock(&hp->lock);
    return running;
}
