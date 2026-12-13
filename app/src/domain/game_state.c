/*
 * RM MC02 v2 - thread-safe game/robot state and work-mode transitions.
 */
#include "rm/domain/game_state.h"
#include "rm/domain/module_bits.h"

#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"
#include "rm/api/api_mode.h"

struct rm_game_state {
    rm_mutex_t lock;

    uint8_t work_mode;
    uint8_t area;
    uint8_t progress;
    uint16_t remain_time;
    uint32_t utc_time;
    uint8_t level;
    int32_t cur_hp;
    int32_t max_hp;
    uint16_t alive_state;
    uint16_t base_inverted_shield;
    uint32_t light_effect;
    uint32_t server_light_effect;

    float shoot_heat[RM_GAME_SHOOTER_COUNT];
    float shoot_heat_threshold[RM_GAME_SHOOTER_COUNT];
    float shoot_heat_cd[RM_GAME_SHOOTER_COUNT];

    uint8_t module_state[RM_MODULE_COUNT];
    uint8_t module_errno[RM_MODULE_COUNT];
    uint16_t module_offline_cnt[RM_MODULE_COUNT];
    uint64_t module_online_mask;
    uint64_t module_inuse_mask;
    uint8_t module_inuse_cnt;

    /*
     * 0x1204 angle cache: two rows of three floats, stride 12, exactly like
     * the golden g_game_chassis_pose_x[9] table at 0x48ae50.  The wire
     * carries little-endian floats, so the raw bytes are stored verbatim;
     * row 0 feeds the offline path and row 1 the module-0x0c online path.
     */
    uint8_t pose_wire[3][12];

    uint8_t lurk_state;
    uint8_t last_login_status;
    uint8_t kick_out_stash;
    int kick_out_active;
};

rm_game_state_t *rm_game_state_create(void)
{
    rm_game_state_t *gs = (rm_game_state_t *)calloc(1u, sizeof(*gs));

    if (gs == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&gs->lock) != RM_OK) {
        free(gs);
        return NULL;
    }
    memset(gs->module_errno, 0xff, sizeof(gs->module_errno));
    return gs;
}

void rm_game_state_destroy(rm_game_state_t *gs)
{
    if (gs == NULL) {
        return;
    }
    rm_mutex_destroy(&gs->lock);
    free(gs);
}

/* ------------------------------------------------------------------ */
/* Scalar accessors                                                    */
/* ------------------------------------------------------------------ */

void rm_game_state_set_work_mode(rm_game_state_t *gs, int work_mode)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    if (work_mode == 1 && gs->work_mode == 2u) {
        gs->work_mode = 3u;
    } else {
        gs->work_mode = (uint8_t)work_mode;
    }
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_set_work_mode_direct(rm_game_state_t *gs, uint8_t work_mode,
                                         const uint8_t *area)
{
    (void)rm_mutex_lock(&gs->lock);
    gs->work_mode = work_mode;
    if (area != NULL) {
        gs->area = *area;
    }
    (void)rm_mutex_unlock(&gs->lock);
}

uint8_t rm_game_state_get_work_mode(rm_game_state_t *gs)
{
    uint8_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->work_mode;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_area(rm_game_state_t *gs, uint8_t area)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->area = area;
    (void)rm_mutex_unlock(&gs->lock);
}

uint8_t rm_game_state_get_area(rm_game_state_t *gs)
{
    uint8_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->area;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

#define GS_U8_ACCESSORS(name, field)                                        \
    void name(rm_game_state_t *gs, uint8_t value)                           \
    {                                                                       \
        if (gs == NULL) {                                                   \
            return;                                                         \
        }                                                                   \
        (void)rm_mutex_lock(&gs->lock);                                     \
        gs->field = value;                                                  \
        (void)rm_mutex_unlock(&gs->lock);                                   \
    }

#define GS_U8_GETTER(name, field)                                           \
    uint8_t name(rm_game_state_t *gs)                                       \
    {                                                                       \
        uint8_t value;                                                      \
        if (gs == NULL) {                                                   \
            return 0u;                                                      \
        }                                                                   \
        (void)rm_mutex_lock(&gs->lock);                                     \
        value = gs->field;                                                  \
        (void)rm_mutex_unlock(&gs->lock);                                   \
        return value;                                                       \
    }

GS_U8_ACCESSORS(rm_game_state_set_progress, progress)
GS_U8_GETTER(rm_game_state_get_progress, progress)
GS_U8_ACCESSORS(rm_game_state_set_level, level)
GS_U8_GETTER(rm_game_state_get_level, level)

void rm_game_state_set_remain_time(rm_game_state_t *gs, uint16_t remain_time)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->remain_time = remain_time;
    (void)rm_mutex_unlock(&gs->lock);
}

uint16_t rm_game_state_get_remain_time(rm_game_state_t *gs)
{
    uint16_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->remain_time;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_utc_time(rm_game_state_t *gs, uint32_t utc_time)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->utc_time = utc_time;
    (void)rm_mutex_unlock(&gs->lock);
}

uint32_t rm_game_state_get_utc_time(rm_game_state_t *gs)
{
    uint32_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->utc_time;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_get_hp(rm_game_state_t *gs, int32_t *current, int32_t *max)
{
    (void)rm_mutex_lock(&gs->lock);
    *current = gs->cur_hp;
    *max = gs->max_hp;
    (void)rm_mutex_unlock(&gs->lock);
}

int rm_game_state_update_hp(rm_game_state_t *gs, const int32_t *current,
                            const int32_t *max)
{
    int32_t next_current;
    int32_t next_max;
    int valid;

    (void)rm_mutex_lock(&gs->lock);
    next_current = current != NULL ? *current : gs->cur_hp;
    next_max = max != NULL ? *max : gs->max_hp;
    if (current == NULL && max != NULL && next_max >= 0) {
        next_current = next_current < 0 || next_current > next_max
                           ? next_max : next_current;
    }
    valid = next_max >= 0 && next_current >= 0 && next_current <= next_max;
    if (valid) {
        gs->cur_hp = next_current;
        gs->max_hp = next_max;
    }
    (void)rm_mutex_unlock(&gs->lock);
    return valid;
}

int32_t rm_game_state_deduct_hp(rm_game_state_t *gs, int32_t damage,
                                int32_t *before)
{
    int32_t after;

    (void)rm_mutex_lock(&gs->lock);
    *before = gs->cur_hp;
    if (damage > 0 && gs->cur_hp > 0) {
        gs->cur_hp = damage >= gs->cur_hp ? 0 : gs->cur_hp - damage;
    }
    after = gs->cur_hp;
    (void)rm_mutex_unlock(&gs->lock);
    return after;
}

void rm_game_state_set_cur_hp(rm_game_state_t *gs, int32_t cur_hp)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->cur_hp = cur_hp;
    (void)rm_mutex_unlock(&gs->lock);
}

int32_t rm_game_state_get_cur_hp(rm_game_state_t *gs)
{
    int32_t value;

    if (gs == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->cur_hp;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_max_hp(rm_game_state_t *gs, int32_t max_hp)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->max_hp = max_hp;
    (void)rm_mutex_unlock(&gs->lock);
}

int32_t rm_game_state_get_max_hp(rm_game_state_t *gs)
{
    int32_t value;

    if (gs == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->max_hp;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_alive_state(rm_game_state_t *gs, uint16_t alive)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->alive_state = alive;
    (void)rm_mutex_unlock(&gs->lock);
}

uint16_t rm_game_state_get_alive_state(rm_game_state_t *gs)
{
    uint16_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->alive_state;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_base_inverted_shield(rm_game_state_t *gs,
                                            uint16_t shield)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->base_inverted_shield = shield;
    (void)rm_mutex_unlock(&gs->lock);
}

uint16_t rm_game_state_get_base_inverted_shield(rm_game_state_t *gs)
{
    uint16_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->base_inverted_shield;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_light_effect_bits(rm_game_state_t *gs, uint32_t bits)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->light_effect |= bits;
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_clear_light_effect_bits(rm_game_state_t *gs,
                                           uint32_t bits)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->light_effect &= ~bits;
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_set_light_effect(rm_game_state_t *gs, uint32_t value)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->light_effect = value;
    (void)rm_mutex_unlock(&gs->lock);
}

uint32_t rm_game_state_get_light_effect(rm_game_state_t *gs)
{
    uint32_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->light_effect;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_server_light_effect(rm_game_state_t *gs,
                                           uint32_t value)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->server_light_effect = value;
    (void)rm_mutex_unlock(&gs->lock);
}

uint32_t rm_game_state_get_server_light_effect(rm_game_state_t *gs)
{
    uint32_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->server_light_effect;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

static int gs_valid_idx(uint32_t idx)
{
    return idx < RM_GAME_SHOOTER_COUNT;
}

void rm_game_state_set_shoot_heat(rm_game_state_t *gs, uint32_t idx,
                                  float heat)
{
    if (gs == NULL || !gs_valid_idx(idx)) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->shoot_heat[idx] = heat;
    (void)rm_mutex_unlock(&gs->lock);
}

float rm_game_state_get_shoot_heat(rm_game_state_t *gs, uint32_t idx)
{
    float value;

    if (gs == NULL || !gs_valid_idx(idx)) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->shoot_heat[idx];
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_shoot_heat_threshold(rm_game_state_t *gs,
                                            uint32_t idx, float threshold)
{
    if (gs == NULL || !gs_valid_idx(idx)) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->shoot_heat_threshold[idx] = threshold;
    (void)rm_mutex_unlock(&gs->lock);
}

float rm_game_state_get_shoot_heat_threshold(rm_game_state_t *gs,
                                             uint32_t idx)
{
    float value;

    if (gs == NULL || !gs_valid_idx(idx)) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->shoot_heat_threshold[idx];
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_shoot_heat_cd(rm_game_state_t *gs, uint32_t idx,
                                     float cd)
{
    if (gs == NULL || !gs_valid_idx(idx)) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->shoot_heat_cd[idx] = cd;
    (void)rm_mutex_unlock(&gs->lock);
}

float rm_game_state_get_shoot_heat_cd(rm_game_state_t *gs, uint32_t idx)
{
    float value;

    if (gs == NULL || !gs_valid_idx(idx)) {
        return 0.0f;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->shoot_heat_cd[idx];
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

/* ------------------------------------------------------------------ */
/* Module tracking                                                     */
/* ------------------------------------------------------------------ */

static int gs_module_idx(uint32_t idx)
{
    return idx < RM_MODULE_COUNT;
}

void rm_game_state_module_state_update(rm_game_state_t *gs, uint32_t idx,
                                       uint8_t state)
{
    if (gs == NULL || !gs_module_idx(idx)) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_state[idx] = state;
    (void)rm_mutex_unlock(&gs->lock);
}

uint8_t rm_game_state_module_state_get(rm_game_state_t *gs, uint32_t idx)
{
    uint8_t value;

    if (gs == NULL || !gs_module_idx(idx)) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->module_state[idx];
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_module_errno_set(rm_game_state_t *gs, uint32_t idx,
                                    uint8_t code)
{
    if (gs == NULL || !gs_module_idx(idx)) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_errno[idx] = code;
    (void)rm_mutex_unlock(&gs->lock);
}

uint8_t rm_game_state_module_errno_get(rm_game_state_t *gs, uint32_t idx)
{
    uint8_t value;

    if (gs == NULL || !gs_module_idx(idx)) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->module_errno[idx];
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_module_cnt_set(rm_game_state_t *gs, uint32_t idx,
                                  uint16_t cnt)
{
    if (gs == NULL || !gs_module_idx(idx)) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_offline_cnt[idx] = cnt;
    (void)rm_mutex_unlock(&gs->lock);
}

uint16_t rm_game_state_module_offline_cnt_get(rm_game_state_t *gs,
                                              uint32_t idx)
{
    uint16_t value;

    if (gs == NULL || !gs_module_idx(idx)) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->module_offline_cnt[idx];
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

int rm_game_state_module_is_online(rm_game_state_t *gs, uint8_t idx)
{
    int online = 0;

    if (gs == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&gs->lock);
    if (idx < 64u) {
        online = (int)((gs->module_online_mask >> idx) & 1u);
    }
    (void)rm_mutex_unlock(&gs->lock);
    return online;
}

void rm_game_state_module_online_add(rm_game_state_t *gs, uint8_t idx)
{
    if (gs == NULL || idx >= 64u) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_online_mask |= (uint64_t)1u << idx;
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_module_forget(rm_game_state_t *gs, uint8_t idx)
{
    if (gs == NULL || !gs_module_idx(idx)) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_offline_cnt[idx] = 0u;
    gs->module_online_mask &= ~((uint64_t)1u << idx);
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_module_online_dec(rm_game_state_t *gs, uint8_t idx)
{
    if (gs == NULL || idx >= 64u) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_online_mask &= ~((uint64_t)1u << idx);
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_module_offline_cnt_dec(rm_game_state_t *gs,
                                          rm_module_offline_cb_t cb,
                                          void *user)
{
    uint32_t idx;

    if (gs == NULL) {
        return;
    }
    for (idx = 0; idx < RM_MODULE_COUNT; idx++) {
        uint16_t cnt;
        int call_offline = 0;

        (void)rm_mutex_lock(&gs->lock);
        cnt = gs->module_offline_cnt[idx];
        if (cnt < 2u) {
            if (cnt != 0u) {
                gs->module_offline_cnt[idx] = 0u;
                gs->module_online_mask &= ~((uint64_t)1u << idx);
                call_offline = 1;
            }
        } else {
            gs->module_offline_cnt[idx] = (uint16_t)(cnt - 1u);
        }
        (void)rm_mutex_unlock(&gs->lock);
        if (call_offline && cb != NULL) {
            cb(user, (uint8_t)idx);
        }
    }
}

void rm_game_state_module_in_use_update(rm_game_state_t *gs,
                                        const uint8_t cfg_bytes[6])
{
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t b4;
    uint8_t b5;
    uint32_t sum;
    uint8_t sum_clamped;
    uint8_t pair_b2;
    uint8_t has_b4_bit1;
    uint8_t cnt_b4_bits3;
    uint8_t cnt_b1_nibble;
    uint8_t cnt_b5_bits3;
    uint8_t cnt_b1_bits4;
    uint8_t cnt_b2_bits2;
    uint8_t cnt_b2_bits4;
    uint8_t cnt_b2_bits6;
    uint32_t inuse_cnt;
    uint64_t mask = 0u;
    uint32_t i;

    if (gs == NULL || cfg_bytes == NULL) {
        return;
    }
    /*
     * The 6-byte module-number config packs per-group counts; each group
     * sets a run of module bits in the 64-bit mask (see module_bits.h):
     *   b0[3:0] + b0[7:4]  count of Armor0-9        (mask bits 1..10)
     *   b1[3:0]            count starting at bit 0  (LightInd + armors)
     *   b1[5:4]            count starting at bit 17 (PowerMgr + CapMgr)
     *   b1[7:6]            0x40 -> SpeedMon0, 0x80 -> SpeedMon0 + SpeedMon2
     *   b2[1:0] (+b1[7:6]) count pairing for SpeedMon1 (bit 12)
     *   b2[3:2]            count starting at bit 15 (Camera + Locator)
     *   b2[5:4]            count starting at bit 14 (RFID + Camera)
     *   b2[7:6]            count starting at bit 16 (Locator + PowerMgr)
     *   b4[1]              CapMgr present           (bit 18)
     *   b4[5:3]            count of ExtA0-6         (bits 19..25)
     *   b5[1:0]            count of ExtB0-2         (bits 26..28)
     *   b5[4:3]            count of ExtC0-2         (bits 29..31)
     */
    b0 = cfg_bytes[0];
    b1 = cfg_bytes[1];
    b2 = cfg_bytes[2];
    b4 = cfg_bytes[4];
    b5 = cfg_bytes[5];
    sum = (uint32_t)(b0 >> 4) + (uint32_t)(b0 & 0x0fu);
    sum_clamped = sum > 10u ? 10u : (uint8_t)sum;
    pair_b2 = (uint8_t)((b2 & 0x03u) + (b1 >> 6));
    if (pair_b2 > 3u) {
        pair_b2 = 3u;
    }
    has_b4_bit1 = (uint8_t)((b4 >> 1) & 1u);
    cnt_b4_bits3 = (uint8_t)((b4 >> 3) & 7u);
    cnt_b1_nibble = (uint8_t)(b1 & 0x0fu);
    cnt_b5_bits3 = (uint8_t)((b5 >> 3) & 3u);
    cnt_b1_bits4 = (uint8_t)((b1 >> 4) & 3u);
    cnt_b2_bits2 = (uint8_t)((b2 >> 2) & 3u);
    cnt_b2_bits4 = (uint8_t)((b2 >> 4) & 3u);
    cnt_b2_bits6 = (uint8_t)(b2 >> 6);
    inuse_cnt = (uint32_t)cnt_b4_bits3 + has_b4_bit1 +
                (uint32_t)(b5 & 3u) + cnt_b5_bits3 +
                (cnt_b1_nibble != 0u ? 1u : 0u) +
                (cnt_b1_bits4 != 0u ? 1u : 0u) +
                (cnt_b2_bits2 != 0u ? 1u : 0u) +
                (cnt_b2_bits4 != 0u ? 1u : 0u) +
                (cnt_b2_bits6 != 0u ? 1u : 0u) + sum_clamped + pair_b2;
    for (i = 0; i < sum; i++) {
        if (i + 1u < 64u) {
            mask |= (uint64_t)1u << (i + 1u); /* Armor0-9: bits 1..10 */
        }
    }
    for (i = 0; i < cnt_b1_nibble; i++) {
        if (i < 64u) {
            mask |= (uint64_t)1u << i; /* LightInd + armors: bits 0.. */
        }
    }
    for (i = 0; i < cnt_b1_bits4; i++) {
        if (i + RM_MODULE_POWERMGR_IDX < 64u) {
            mask |= (uint64_t)1u << (i + RM_MODULE_POWERMGR_IDX);
        }
    }
    if (has_b4_bit1 != 0u) {
        mask |= RM_MOD_BIT(RM_MODULE_CAPMGR_IDX);
    }
    for (i = 0; i < cnt_b4_bits3; i++) {
        if (i + RM_MODULE_EXT_A_FIRST < 64u) {
            mask |= (uint64_t)1u << (i + RM_MODULE_EXT_A_FIRST);
        }
    }
    for (i = 0; i < (uint32_t)(b5 & 3u); i++) {
        if (i + RM_MODULE_EXT_B_FIRST < 64u) {
            mask |= (uint64_t)1u << (i + RM_MODULE_EXT_B_FIRST);
        }
    }
    for (i = 0; i < cnt_b5_bits3; i++) {
        if (i + RM_MODULE_EXT_C_FIRST < 64u) {
            mask |= (uint64_t)1u << (i + RM_MODULE_EXT_C_FIRST);
        }
    }
    if ((b1 & 0xc0u) == 0x40u) {
        mask |= RM_MOD_MASK_SPEEDMON0;
    } else if ((b1 & 0xc0u) == 0x80u) {
        mask |= RM_MOD_MASK_SPEEDMON0_2;
    }
    if ((b2 & 0x03u) == 1u) {
        mask |= RM_MOD_MASK_SPEEDMON1;
    }
    for (i = 0; i < cnt_b2_bits2; i++) {
        if (i + RM_MODULE_CAMERA_IDX < 64u) {
            mask |= (uint64_t)1u << (i + RM_MODULE_CAMERA_IDX);
        }
    }
    for (i = 0; i < cnt_b2_bits4; i++) {
        if (i + RM_MODULE_RFID_IDX < 64u) {
            mask |= (uint64_t)1u << (i + RM_MODULE_RFID_IDX);
        }
    }
    for (i = 0; i < cnt_b2_bits6; i++) {
        if (i + RM_MODULE_LOCATOR_IDX < 64u) {
            mask |= (uint64_t)1u << (i + RM_MODULE_LOCATOR_IDX);
        }
    }
    (void)rm_mutex_lock(&gs->lock);
    if (gs->work_mode == 2u) {
        inuse_cnt++;
    }
    gs->module_inuse_cnt = (uint8_t)inuse_cnt;
    gs->module_inuse_mask = mask;
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_set_module_in_use(rm_game_state_t *gs, uint8_t count,
                                     uint64_t mask)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_inuse_cnt = count;
    gs->module_inuse_mask = mask;
    (void)rm_mutex_unlock(&gs->lock);
}

uint8_t rm_game_state_get_module_in_use_count(rm_game_state_t *gs)
{
    uint8_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->module_inuse_cnt;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

uint64_t rm_game_state_get_module_in_use_mask(rm_game_state_t *gs)
{
    uint64_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->module_inuse_mask;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

uint64_t rm_game_state_get_module_online_mask(rm_game_state_t *gs)
{
    uint64_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->module_online_mask;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

uint8_t rm_game_state_get_module_online_count(rm_game_state_t *gs)
{
    return (uint8_t)__builtin_popcountll(rm_game_state_get_module_online_mask(gs));
}

int rm_game_state_module_get_in_use_bit(rm_game_state_t *gs, uint32_t idx)
{
    int bit = 0;

    if (gs == NULL) {
        return 0;
    }
    /* Golden RobotState_GetModuleInUse(): (1 << idx) & (u8)mask_lo. */
    (void)rm_mutex_lock(&gs->lock);
    if (idx < 8u) {
        bit = (int)((1u << idx) &
                    (uint32_t)(uint8_t)(gs->module_inuse_mask & 0xffu));
    }
    (void)rm_mutex_unlock(&gs->lock);
    return bit;
}

void rm_game_state_ignore_offline_module(rm_game_state_t *gs)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->module_inuse_mask = gs->module_online_mask;
    gs->module_inuse_cnt = (uint8_t)__builtin_popcountll(gs->module_inuse_mask);
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_module_get_real_offline(rm_game_state_t *gs,
                                           uint8_t *count, uint64_t *mask)
{
    uint64_t offline;
    uint8_t cnt = 0u;
    unsigned i;

    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    offline = gs->module_inuse_mask & ~gs->module_online_mask;
    for (i = 0; i < 64u; i++) {
        if (((offline >> i) & 1u) != 0u) {
            cnt++;
        }
    }
    (void)rm_mutex_unlock(&gs->lock);
    if (count != NULL) {
        *count = cnt;
    }
    if (mask != NULL) {
        *mask = offline;
    }
}

/* ------------------------------------------------------------------ */
/* Pose data                                                           */
/* ------------------------------------------------------------------ */

void rm_game_state_set_pose(rm_game_state_t *gs, uint32_t slot, float x,
                            float y, float theta)
{
    uint8_t wire[12];

    if (gs == NULL || slot >= 3u) {
        return;
    }
    /* 0x1204 floats are little-endian on the wire. */
    rm_put_le_f32(wire, x);
    rm_put_le_f32(wire + 4u, y);
    rm_put_le_f32(wire + 8u, theta);
    rm_game_state_set_pose_wire(gs, slot, wire);
}

void rm_game_state_set_pose_wire(rm_game_state_t *gs, uint32_t slot,
                                 const uint8_t wire[12])
{
    if (gs == NULL || wire == NULL || slot >= 3u) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    memcpy(gs->pose_wire[slot], wire, 12u);
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_get_pose_wire(rm_game_state_t *gs, uint32_t slot,
                                 uint8_t out[12])
{
    if (gs == NULL || out == NULL || slot >= 3u) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    memcpy(out, gs->pose_wire[slot], 12u);
    (void)rm_mutex_unlock(&gs->lock);
}

void rm_game_state_get_chassis_pose(rm_game_state_t *gs, uint32_t slot,
                                    float *x, float *y, float *theta)
{
    uint8_t wire[12];

    if (gs == NULL || slot >= 3u) {
        return;
    }
    rm_game_state_get_pose_wire(gs, slot, wire);
    if (x != NULL) {
        *x = rm_get_le_f32(wire);
    }
    if (y != NULL) {
        *y = rm_get_le_f32(wire + 4u);
    }
    if (theta != NULL) {
        *theta = rm_get_le_f32(wire + 8u);
    }
}

void rm_game_state_get_robot2_pose(rm_game_state_t *gs, float *x, float *y,
                                   float *theta)
{
    /* Row 1 of the same 0x1204 cache (golden g_game_robot2_pose_*). */
    rm_game_state_get_chassis_pose(gs, 1u, x, y, theta);
}

void rm_game_state_set_lurk_state(rm_game_state_t *gs, uint8_t lurk)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->lurk_state = lurk;
    (void)rm_mutex_unlock(&gs->lock);
}

uint8_t rm_game_state_get_lurk_state(rm_game_state_t *gs)
{
    uint8_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->lurk_state;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

void rm_game_state_set_last_login_status(rm_game_state_t *gs, uint8_t status)
{
    if (gs == NULL) {
        return;
    }
    (void)rm_mutex_lock(&gs->lock);
    gs->last_login_status = status;
    (void)rm_mutex_unlock(&gs->lock);
}

uint8_t rm_game_state_get_last_login_status(rm_game_state_t *gs)
{
    uint8_t value;

    if (gs == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&gs->lock);
    value = gs->last_login_status;
    (void)rm_mutex_unlock(&gs->lock);
    return value;
}

uint8_t rm_game_get_kick_out_stash(rm_game_ctx_t *ctx)
{
    uint8_t value = 0u;

    if (ctx == NULL || ctx->state == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&ctx->state->lock);
    value = ctx->state->kick_out_stash;
    (void)rm_mutex_unlock(&ctx->state->lock);
    return value;
}

int rm_game_get_kick_out_active(rm_game_ctx_t *ctx)
{
    int value = 0;

    if (ctx == NULL || ctx->state == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&ctx->state->lock);
    value = ctx->state->kick_out_active;
    (void)rm_mutex_unlock(&ctx->state->lock);
    return value;
}

/* ------------------------------------------------------------------ */
/* Work-mode transitions                                               */
/* ------------------------------------------------------------------ */

static void gs_call_wifi_type(rm_game_ctx_t *ctx, uint8_t type)
{
    /* Skip WiFi operations in API mode */
    if (rm_api_mode_enabled()) {
        return;
    }

    if (ctx->wifi_connect_type != NULL) {
        ctx->wifi_connect_type(ctx->user, type);
    }
}

static void gs_ensure_customer_fun(rm_game_ctx_t *ctx)
{
    if (ctx->sysparam == NULL) {
        return;
    }
    if (rm_sysparam_get_fun_en(ctx->sysparam, 1u) != 1 ||
        rm_sysparam_get_fun_en(ctx->sysparam, 0u) != 0) {
        rm_sysparam_set_fun_en(ctx->sysparam, 1u, 1);
        rm_sysparam_set_fun_en(ctx->sysparam, 0u, 0);
        (void)rm_sysparam_save(ctx->sysparam);
    }
}

void rm_game_prepare_work_mode(rm_game_ctx_t *ctx, uint8_t work_mode)
{
    uint8_t area;

    if (ctx == NULL || ctx->state == NULL) {
        return;
    }
    rm_game_state_set_area(ctx->state, work_mode);
    area = rm_game_state_get_area(ctx->state);
    if (area >= 1u && area <= 7u) {
        uint8_t setup_type = ctx->wifi_get_setup_type != NULL
                                 ? ctx->wifi_get_setup_type(ctx->user)
                                 : 0u;

        gs_ensure_customer_fun(ctx);
        if (area == 1u) {
            if (ctx->ui_enter_game_area != NULL) {
                ctx->ui_enter_game_area(ctx->user);
            }
            if (ctx->sysparam != NULL) {
                rm_sysparam_set_remember_ssid(ctx->sysparam,
                                              RM_SYSPARAM_DEFAULT_SSID);
                (void)rm_sysparam_save(ctx->sysparam);
            }
            if (ctx->robot_cfg != NULL && ctx->state != NULL) {
                uint8_t cfg_bytes[6];

                rm_robot_cfg_get_module_num(ctx->robot_cfg, cfg_bytes);
                rm_game_state_module_in_use_update(ctx->state, cfg_bytes);
            }
            if (setup_type != 1u) {
                gs_call_wifi_type(ctx, 1u);
            }
        } else if (area == 2u || area == 3u) {
            if (setup_type != 2u) {
                gs_call_wifi_type(ctx, 2u);
            }
        } else if (area == 4u) {
            if (setup_type != 3u) {
                gs_call_wifi_type(ctx, 3u);
            }
        } else if (area == 5u || area == 6u) {
            if (setup_type != 4u) {
                gs_call_wifi_type(ctx, 4u);
            }
        } else if (area == 7u) {
            if (!rm_api_mode_enabled() && setup_type != 5u && ctx->sysparam != NULL &&
                ctx->wifi_connect_ssid != NULL) {
                ctx->wifi_connect_ssid(
                    ctx->user, rm_sysparam_get_remember_ssid(ctx->sysparam));
            }
        }
        if (ctx->sysparam != NULL &&
            rm_sysparam_get_fun_en(ctx->sysparam, 1u) != 0 &&
            ctx->camera_update != NULL) {
            ctx->camera_update(ctx->user);
        }
    }
    if (rm_game_state_get_area(ctx->state) == 8u) {
        gs_call_wifi_type(ctx, 0u);
        if (ctx->sysparam != NULL &&
            rm_sysparam_get_fun_en(ctx->sysparam, 1u) != 0 &&
            ctx->camera_update != NULL) {
            ctx->camera_update(ctx->user);
        }
    }
}

void rm_game_apply_work_mode(rm_game_ctx_t *ctx, int work_mode)
{
    unsigned i;

    if (ctx == NULL || ctx->state == NULL) {
        return;
    }
    if (rm_game_state_get_cur_hp(ctx->state) > 0) {
        rm_game_enter_live_state(ctx);
    }
    rm_game_state_set_work_mode(ctx->state, work_mode);
    if (ctx->power != NULL && ctx->robot_cfg != NULL) {
        rm_robot_power_cfg_t power_cfg;

        rm_robot_cfg_get_power_limit(ctx->robot_cfg, &power_cfg);
        rm_power_mgr_calc_init(ctx->power, &power_cfg);
        for (i = 0; i < RM_GAME_SHOOTER_COUNT; i++) {
            rm_robot_heat_cfg_t heat;
            rm_robot_speed_cfg_t speed;
            rm_robot_speed_cfg_t freq;

            rm_robot_cfg_get_heat_limit(ctx->robot_cfg, i, &heat);
            rm_robot_cfg_get_speed_limit(ctx->robot_cfg, i, &speed);
            rm_robot_cfg_get_freq_limit(ctx->robot_cfg, i, &freq);
            rm_shooter_calc_init(ctx->power, i, &heat, &speed, &freq);
            rm_game_state_set_shoot_heat_threshold(
                ctx->state, i,
                (float)rm_shooter_get_heat_threshold(ctx->power, i));
        }
    }
    if (ctx->send_robot_info != NULL) {
        ctx->send_robot_info(ctx->user);
    }
}

void rm_game_enter_offline_mode(rm_game_ctx_t *ctx)
{
    rm_robot_health_cfg_t health;
    unsigned i;

    if (ctx == NULL || ctx->state == NULL) {
        return;
    }
    if (rm_game_state_get_area(ctx->state) == 1u) {
        return;
    }
    if (ctx->wifi_get_setup_type != NULL &&
        ctx->wifi_get_setup_type(ctx->user) != 0u) {
        gs_call_wifi_type(ctx, 0u);
    }
    if (ctx->robot_cfg != NULL && ctx->sysparam != NULL) {
        uint8_t cfg_bytes[6];

        (void)rm_robot_cfg_load(ctx->robot_cfg,
                               rm_sysparam_get_robot_type(ctx->sysparam));
        rm_robot_cfg_get_module_num(ctx->robot_cfg, cfg_bytes);
        rm_game_state_module_in_use_update(ctx->state, cfg_bytes);
        rm_robot_cfg_get_health(ctx->robot_cfg, &health);
        rm_game_state_set_cur_hp(ctx->state, health.cur_hp);
        rm_game_state_set_max_hp(ctx->state, health.max_hp);
        for (i = 0; i < RM_GAME_SHOOTER_COUNT; i++) {
            rm_robot_heat_cfg_t heat;

            rm_robot_cfg_get_heat_limit(ctx->robot_cfg, i, &heat);
            rm_game_state_set_shoot_heat_cd(ctx->state, i, (float)heat.cd);
        }
    }
    rm_game_state_set_level(ctx->state, 1u);
    rm_game_state_set_area(ctx->state, 0u);
    rm_game_apply_work_mode(ctx, 1);
}

void rm_game_enter_kick_out_mode(rm_game_ctx_t *ctx)
{
    uint8_t area;

    if (ctx == NULL || ctx->state == NULL) {
        return;
    }
    area = rm_game_state_get_area(ctx->state);
    (void)rm_mutex_lock(&ctx->state->lock);
    ctx->state->kick_out_stash = area;
    (void)rm_mutex_unlock(&ctx->state->lock);
    if (ctx->send_kick_state != NULL) {
        ctx->send_kick_state(ctx->user, 3u);
    }
    if (area != 1u) {
        (void)rm_mutex_lock(&ctx->state->lock);
        ctx->state->kick_out_active = 1;
        (void)rm_mutex_unlock(&ctx->state->lock);
        if (ctx->kick_out_active != NULL) {
            ctx->kick_out_active(ctx->user, 1);
        }
    }
    rm_game_prepare_work_mode(ctx, 8u);
}

static uint8_t gs_finish_kick_out(rm_game_ctx_t *ctx)
{
    uint8_t stash;
    int active;
    if (ctx->send_kick_state != NULL) {
        ctx->send_kick_state(ctx->user, 1u);
    }
    (void)rm_mutex_lock(&ctx->state->lock);
    stash = ctx->state->kick_out_stash;
    active = ctx->state->kick_out_active;
    ctx->state->kick_out_active = 0;
    (void)rm_mutex_unlock(&ctx->state->lock);
    if (active && ctx->kick_out_active != NULL) {
        ctx->kick_out_active(ctx->user, 0);
    }
    return stash;
}

void rm_game_leave_kick_out_mode(rm_game_ctx_t *ctx)
{
    if (ctx != NULL && ctx->state != NULL) {
        rm_game_prepare_work_mode(ctx, gs_finish_kick_out(ctx));
    }
}

void rm_game_cancel_kick_out_mode(rm_game_ctx_t *ctx)
{
    if (ctx != NULL && ctx->state != NULL) {
        uint8_t stash = gs_finish_kick_out(ctx);

        if (rm_game_state_get_area(ctx->state) == 8u) {
            rm_game_state_set_area(ctx->state, stash);
        }
    }
}

void rm_game_enter_dead_state(rm_game_ctx_t *ctx)
{
    uint8_t mode;

    if (ctx == NULL || ctx->state == NULL) {
        return;
    }
    mode = rm_game_state_get_work_mode(ctx->state);
    if ((mode == 1u || (mode == 2u && rm_api_mode_enabled())) && ctx->power != NULL) {
        rm_power_mgr_config(ctx->power, 0, 1u);
        rm_power_mgr_config(ctx->power, 1, 1u);
        rm_power_mgr_config(ctx->power, 2, 1u);
    }
}

void rm_game_enter_live_state(rm_game_ctx_t *ctx)
{
    uint8_t mode;

    if (ctx == NULL || ctx->state == NULL) {
        return;
    }
    mode = rm_game_state_get_work_mode(ctx->state);
    if ((mode == 1u || (mode == 2u && rm_api_mode_enabled())) && ctx->power != NULL) {
        rm_power_mgr_config(ctx->power, 0, 2u);
        rm_power_mgr_config(ctx->power, 1, 2u);
        rm_power_mgr_config(ctx->power, 2, 2u);
    }
}
