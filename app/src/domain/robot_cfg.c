/*
 * RM MC02 v2 - per-robot-type working configuration.
 *
 * All persisted/on-wire transformations were derived from the golden
 * RobotCfgTab_Update / robot_cfg_load_default / robot_vtm_* disassembly.
 */
#include "rm/domain/robot_cfg.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/domain/module_bits.h"
#include "rm/osal/osal.h"

#define RC_OFF_HEALTH 0x08u
#define RC_OFF_POWER 0x12u
#define RC_OFF_LEVELS 0x1au
#define RC_OFF_SPEED 0x26u
#define RC_OFF_HEAT 0x5cu
#define RC_OFF_FREQ 0x95u
#define RC_OFF_ARMOR 0xcbu
#define RC_SPEED_STRIDE 0x12u
#define RC_HEAT_STRIDE 0x13u
#define RC_ARMOR_STRIDE 0x0cu

struct rm_robot_cfg {
    rm_mutex_t lock;
    rm_kv_t *kv;
    int owns_kv;
    rm_sysparam_t *sysparam;
    uint8_t work[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t vtm[RM_ROBOT_VTM_FLASH_SIZE];
    uint8_t valid;
    uint8_t robot_type;
    uint32_t vital_lo;
    uint32_t vital_hi;
};

#include "robot_cfg_defaults.inc"

/* ------------------------------------------------------------------ */
/* Helpers                                                             */
/* ------------------------------------------------------------------ */

static void rc_bswap4(uint8_t *p)
{
    uint8_t t0 = p[0];
    uint8_t t1 = p[1];

    p[0] = p[3];
    p[1] = p[2];
    p[2] = t1;
    p[3] = t0;
}

static void rc_le16_to_be16(uint8_t *p)
{
    uint16_t value = rm_get_le16(p);

    rm_put_be16(p, value);
}

static uint32_t rc_ld_be16(const uint8_t *p)
{
    return rm_get_be16(p);
}

/*
 * Vital-mask config bits: the work config table (wire 0x1202 image)
 * packs per-group module presence into bytes 5..7; each group expands to
 * its module bits of the 64-bit vital mask (see rm/domain/module_bits.h).
 */
#define RC_CFG_BIT_ARMORS       0x03u /* w[5]: Armor0-9                    */
#define RC_CFG_BIT_SPEEDMON_PAIR 0x10u /* w[5]: SpeedMon0 + SpeedMon2      */
#define RC_CFG_BIT_SPEEDMON1    0x20u /* w[5]: SpeedMon1                   */
#define RC_CFG_BIT_RFID         0x80u /* w[5]: RFID                        */
#define RC_CFG_BIT_CAMERA       0x40u /* w[5]: Camera                      */
#define RC_CFG_BIT_POWERMGR     0x08u /* w[5]: PowerMgr                    */
#define RC_CFG_BIT_LIGHT_IND    0x04u /* w[5]: LightInd                    */
#define RC_CFG_BIT_LOCATOR      0x01u /* w[6]: Locator                     */
#define RC_CFG_BIT_CAPMGR       0x04u /* w[6]: CapMgr                      */
#define RC_CFG_BIT_EXT_A        0x40u /* w[6]: ExtA0-6                     */
#define RC_CFG_BIT_EXT_B        0x04u /* w[7]: ExtB0-2                     */
#define RC_CFG_BIT_EXT_C        0x20u /* w[7]: ExtC0-2                     */

static void rc_update_vital_mask(rm_robot_cfg_t *rc)
{
    const uint8_t *w = rc->work;
    uint32_t hi = 0u;
    uint32_t lo = 0u;

    if ((w[5] & RC_CFG_BIT_ARMORS) != 0u) {
        lo |= RM_MOD_MASK_ARMORS;
    }
    if ((w[5] & RC_CFG_BIT_SPEEDMON_PAIR) != 0u) {
        lo |= RM_MOD_MASK_SPEEDMON0_2;
    }
    if ((w[5] & RC_CFG_BIT_SPEEDMON1) != 0u) {
        lo |= RM_MOD_MASK_SPEEDMON1;
    }
    if ((w[5] & RC_CFG_BIT_RFID) != 0u) {
        lo |= RM_MOD_MASK_RFID;
    }
    if ((w[5] & RC_CFG_BIT_CAMERA) != 0u) {
        lo |= RM_MOD_MASK_CAMERA;
    }
    if ((w[5] & RC_CFG_BIT_POWERMGR) != 0u) {
        lo |= RM_MOD_MASK_POWERMGR;
    }
    if ((w[5] & RC_CFG_BIT_LIGHT_IND) != 0u) {
        lo |= RM_MOD_MASK_LIGHT_IND;
    }
    if ((w[6] & RC_CFG_BIT_LOCATOR) != 0u) {
        lo |= RM_MOD_MASK_LOCATOR;
    }
    if ((w[6] & RC_CFG_BIT_CAPMGR) != 0u) {
        lo |= RM_MOD_MASK_CAPMGR;
    }
    if ((w[6] & RC_CFG_BIT_EXT_A) != 0u) {
        lo |= RM_MOD_MASK_EXT_A;
    }
    if ((w[7] & RC_CFG_BIT_EXT_B) != 0u) {
        lo |= RM_MOD_MASK_EXT_B;
    }
    if ((w[7] & RC_CFG_BIT_EXT_C) != 0u) {
        lo |= RM_MOD_MASK_EXT_C;
    }
    rc->vital_hi = hi;
    rc->vital_lo = lo;
}

static const uint8_t *rc_default_table(uint8_t robot_type)
{
    switch (robot_type) {
    case 1:
        return k_default_cfg_type_01;
    case 2:
        return k_default_cfg_type_02;
    case 3:
        return k_default_cfg_type_03;
    case 4:
        return k_default_cfg_type_04;
    case 5:
        return k_default_cfg_type_05;
    case 0x41:
        return k_default_cfg_type_41;
    case 0x42:
        return k_default_cfg_type_42;
    case 0x43:
        return k_default_cfg_type_43;
    case 6:
    case 7:
    case 8:
        /* Stock has no templates for these station types. */
    case 0x80:
        return k_default_cfg_type_80;
    default:
        return NULL;
    }
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_robot_cfg_t *rm_robot_cfg_create(const rm_robot_cfg_cfg_t *cfg)
{
    rm_robot_cfg_t *rc;
    const char *path = RM_CFG_PATH_PARAM;
    rm_kv_t *shared_kv = cfg != NULL ? cfg->shared_kv : NULL;

    if (cfg != NULL && cfg->param_path != NULL) {
        path = cfg->param_path;
    }
    rc = (rm_robot_cfg_t *)calloc(1u, sizeof(*rc));
    if (rc == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&rc->lock) != RM_OK) {
        free(rc);
        return NULL;
    }
    rc->kv = shared_kv != NULL ? shared_kv : rm_kv_open(path);
    if (rc->kv == NULL) {
        rm_mutex_destroy(&rc->lock);
        free(rc);
        return NULL;
    }
    rc->owns_kv = shared_kv == NULL ? 1 : 0;
    rc->sysparam = cfg != NULL ? cfg->sysparam : NULL;
    rc->valid = 0u;
    rm_robot_cfg_vtm_init(rc);
    return rc;
}

void rm_robot_cfg_destroy(rm_robot_cfg_t *rc)
{
    if (rc == NULL) {
        return;
    }
    if (rc->kv != NULL && rc->owns_kv) {
        rm_kv_close(rc->kv);
    }
    rc->kv = NULL;
    rm_mutex_destroy(&rc->lock);
    free(rc);
}

uint32_t rm_robot_cfg_type_to_param_id(uint8_t robot_type)
{
    switch (robot_type) {
    case 5:
        return 5u;
    case 2:
        return 3u;
    case 1:
        return 2u;
    case 3:
        return 4u;
    case 4:
        return 6u;
    case 0x42:
        return 9u;
    case 0x41:
        return 8u;
    case 0x43:
        return 10u;
    case 0x80:
        return 7u;
    /* Keep the station types' records separate from the stock records. */
    case 6:
        return 0x0eu;
    case 7:
        return 0x0fu;
    case 8:
        return 0x10u;
    default:
        return 0u;
    }
}

rm_err_t rm_robot_cfg_load_default(rm_robot_cfg_t *rc, uint8_t robot_type)
{
    const uint8_t *src;
    unsigned i;

    if (rc == NULL) {
        return RM_ERR_PARAM;
    }
    src = rc_default_table(robot_type);
    if (src == NULL) {
        return RM_ERR_NOTSUP;
    }
    (void)rm_mutex_lock(&rc->lock);
    memcpy(rc->work, src, RM_ROBOT_CFG_WORK_SIZE);
    /* Golden robot_cfg_load_default(): armor floats are little-endian in
     * the rodata templates and are byte-swapped into native order. */
    for (i = 0; i < RM_ROBOT_CFG_ARMOR_COUNT; i++) {
        uint8_t *entry = rc->work + RC_OFF_ARMOR + i * RC_ARMOR_STRIDE;

        rc_bswap4(entry);
        rc_bswap4(entry + 4u);
        rc_bswap4(entry + 8u);
    }
    rc->robot_type = robot_type;
    (void)rm_mutex_unlock(&rc->lock);
    return RM_OK;
}

rm_err_t rm_robot_cfg_load(rm_robot_cfg_t *rc, uint8_t robot_type)
{
    uint32_t param_id;
    ssize_t len;
    int valid_crc = 0;

    if (rc == NULL) {
        return RM_ERR_PARAM;
    }
    param_id = rm_robot_cfg_type_to_param_id(robot_type);
    (void)rm_mutex_lock(&rc->lock);
    memset(rc->work, 0, sizeof(rc->work));
    len = param_id != 0u
              ? rm_kv_get(rc->kv, param_id, rc->work, sizeof(rc->work))
              : RM_ERR_NOENT;
    if (len == (ssize_t)RM_ROBOT_CFG_WORK_SIZE) {
        valid_crc = rm_crc16_verify(rc->work, RM_ROBOT_CFG_WORK_SIZE);
    }
    (void)rm_mutex_unlock(&rc->lock);
    if (!valid_crc) {
        rm_err_t rc_default = rm_robot_cfg_load_default(rc, robot_type);

        if (rc_default != RM_OK) {
            return rc_default;
        }
    }
    (void)rm_mutex_lock(&rc->lock);
    rc->robot_type = robot_type;
    rc_update_vital_mask(rc);
    (void)rm_mutex_unlock(&rc->lock);
    return RM_OK;
}

rm_err_t rm_robot_cfg_save(rm_robot_cfg_t *rc, uint8_t robot_type,
                           uint8_t cfg_data[RM_ROBOT_CFG_WORK_SIZE])
{
    uint8_t readback[RM_ROBOT_CFG_WORK_SIZE];
    uint32_t param_id;
    rm_err_t result = RM_OK;

    if (rc == NULL || cfg_data == NULL) {
        return RM_ERR_PARAM;
    }
    param_id = rm_robot_cfg_type_to_param_id(robot_type);
    if (param_id == 0u) {
        return RM_ERR_NOTSUP;
    }
    rm_crc16_append(cfg_data, RM_ROBOT_CFG_WORK_SIZE);
    memset(readback, 0, sizeof(readback));
    (void)rm_kv_get(rc->kv, param_id, readback, sizeof(readback));
    if (memcmp(readback, cfg_data, RM_ROBOT_CFG_WORK_SIZE) != 0) {
        result = rm_kv_put(rc->kv, param_id, cfg_data,
                           RM_ROBOT_CFG_WORK_SIZE);
    }
    return result;
}

rm_err_t rm_robot_cfg_save_local(rm_robot_cfg_t *rc)
{
    uint32_t param_id;
    uint8_t robot_type;
    rm_err_t result;

    if (rc == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&rc->lock);
    robot_type = rc->sysparam != NULL
                     ? rm_sysparam_get_robot_type(rc->sysparam)
                     : rc->robot_type;
    param_id = rm_robot_cfg_type_to_param_id(robot_type);
    if (param_id == 0u) {
        result = RM_ERR_NOTSUP;
    } else {
        rm_crc16_append(rc->work, RM_ROBOT_CFG_WORK_SIZE);
        result = rm_kv_put(rc->kv, param_id, rc->work, RM_ROBOT_CFG_WORK_SIZE);
    }
    (void)rm_mutex_unlock(&rc->lock);
    return result;
}

rm_err_t rm_robot_cfg_commit_raw(rm_robot_cfg_t *rc,
                                  const uint8_t *expected, uint8_t *next,
                                  int robot_id, int robot_type)
{
    rm_err_t result = RM_ERR_BUSY;
    uint32_t id;

    (void)rm_mutex_lock(&rc->lock);
    if (memcmp(rc->work, expected, sizeof(rc->work)) == 0) {
        id = rm_robot_cfg_type_to_param_id(rc->robot_type);
        if (id == 0u) {
            result = RM_ERR_NOTSUP;
        } else {
            rm_crc16_append(next, sizeof(rc->work));
            if (robot_id >= 0 || robot_type >= 0) {
                result = rm_sysparam_stage_config(rc->sysparam, id, next,
                                                 sizeof(rc->work), robot_id,
                                                 robot_type);
            } else {
                result = rm_kv_put_atomic(rc->kv, id, next, sizeof(rc->work));
            }
            if (result == RM_OK) {
                memcpy(rc->work, next, sizeof(rc->work));
                rc->valid = 1u;
                rc_update_vital_mask(rc);
            }
        }
    }
    (void)rm_mutex_unlock(&rc->lock);
    return result;
}

static void rc_invalidate(rm_robot_cfg_t *rc)
{
    (void)rm_mutex_lock(&rc->lock);
    rc->valid = 0u;
    (void)rm_mutex_unlock(&rc->lock);
}

rm_err_t rm_robot_cfg_update(rm_robot_cfg_t *rc, void *cfg_pkt, size_t len)
{
    uint8_t work[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t *pkt = (uint8_t *)cfg_pkt;
    uint8_t *body = work;
    size_t copyback;
    unsigned i;

    if (rc == NULL || pkt == NULL || len < RM_ROBOT_CFG_UPDATE_WIRE_LEN) {
        if (rc != NULL) {
            rc_invalidate(rc);
        }
        return RM_ERR_PARAM;
    }
    if (rm_get_le32(pkt) != RM_ROBOT_CFG_UPDATE_MAGIC ||
        pkt[RM_ROBOT_CFG_UPDATE_BODY] != 0x02u) {
        rc_invalidate(rc);
        return RM_ERR;
    }
    /*
     * The real RMServer payload carries only the 0x143-byte wire body; the
     * last two bytes of the 0x145-byte work image are the flash CRC16 and
     * are never part of the wire payload.  Transform a private copy so a
     * short (0x147-byte) caller buffer is neither over-read nor mutated,
     * and the const frame handed to the event callback is never written.
     */
    memset(work, 0, sizeof(work));
    memcpy(work, pkt + RM_ROBOT_CFG_UPDATE_BODY,
           RM_ROBOT_CFG_WIRE_BODY_SIZE);
    /* Nine leading u16 fields (health, power header) arrive little-endian. */
    rc_le16_to_be16(body + 0x08u);
    rc_le16_to_be16(body + 0x0au);
    rc_le16_to_be16(body + 0x0cu);
    rc_le16_to_be16(body + 0x0eu);
    rc_le16_to_be16(body + 0x10u);
    rc_le16_to_be16(body + 0x12u);
    rc_le16_to_be16(body + 0x14u);
    rc_le16_to_be16(body + 0x16u);
    rc_le16_to_be16(body + 0x18u);
    for (i = 0; i < RM_ROBOT_CFG_SHOOTER_COUNT; i++) {
        uint8_t *speed = body + RC_OFF_SPEED + i * RC_SPEED_STRIDE;
        uint8_t *heat = body + RC_OFF_HEAT + i * RC_HEAT_STRIDE;
        uint8_t *freq = body + RC_OFF_FREQ + i * RC_SPEED_STRIDE;
        uint8_t *misc;
        uint8_t b0;
        uint8_t b1;
        uint8_t b2;
        uint8_t b3;

        rc_bswap4(speed);
        rc_le16_to_be16(speed + 4u);
        rc_le16_to_be16(heat);
        rc_le16_to_be16(heat + 2u);
        rc_le16_to_be16(heat + 0x11u);
        rc_bswap4(freq);
        misc = freq + 3u;
        b0 = misc[0];
        b1 = misc[1];
        b2 = misc[2];
        b3 = misc[3];
        misc[0] = b0;
        misc[1] = b2;
        misc[2] = b1;
        misc[3] = b3;
    }
    /*
     * The last two body bytes of the work image are the CRC16 tail of the
     * 0x145-byte record.  The golden Update/Save pair always re-appends it
     * (append_crc16(body, 0x145)); the wire body copy above zeroed those
     * bytes, so the result is deterministic.
     */
    rm_crc16_append(work, RM_ROBOT_CFG_WORK_SIZE);
    (void)rm_mutex_lock(&rc->lock);
    memcpy(rc->work, work, RM_ROBOT_CFG_WORK_SIZE);
    rc_update_vital_mask(rc);
    (void)rm_mutex_unlock(&rc->lock);
    /*
     * Historical behaviour: a caller passing a full 0x149-byte image also
     * gets the transformed work image written back in place.  Short wire
     * payloads only receive the 0x143-byte body; either way the copy stays
     * inside the caller's buffer.
     */
    copyback = len >= RM_ROBOT_CFG_UPDATE_LEN ? RM_ROBOT_CFG_WORK_SIZE
                                              : RM_ROBOT_CFG_WIRE_BODY_SIZE;
    memcpy(pkt + RM_ROBOT_CFG_UPDATE_BODY, work, copyback);
    return RM_OK;
}

bool rm_robot_cfg_get_valid(rm_robot_cfg_t *rc)
{
    bool valid;

    if (rc == NULL) {
        return false;
    }
    (void)rm_mutex_lock(&rc->lock);
    valid = rc->valid != 0u;
    (void)rm_mutex_unlock(&rc->lock);
    return valid;
}

void rm_robot_cfg_set_valid(rm_robot_cfg_t *rc, uint8_t valid)
{
    if (rc == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    rc->valid = valid;
    (void)rm_mutex_unlock(&rc->lock);
}

/* ------------------------------------------------------------------ */
/* Accessors                                                           */
/* ------------------------------------------------------------------ */

void rm_robot_cfg_get_raw(rm_robot_cfg_t *rc,
                          uint8_t out[RM_ROBOT_CFG_WORK_SIZE])
{
    if (rc == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    memcpy(out, rc->work, RM_ROBOT_CFG_WORK_SIZE);
    (void)rm_mutex_unlock(&rc->lock);
}

uint8_t rm_robot_cfg_get_color(rm_robot_cfg_t *rc)
{
    uint8_t value;

    if (rc == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&rc->lock);
    value = rc->work[1];
    (void)rm_mutex_unlock(&rc->lock);
    return value;
}

void rm_robot_cfg_set_color(rm_robot_cfg_t *rc, uint8_t color)
{
    (void)rm_mutex_lock(&rc->lock);
    rc->work[1] = color;
    rm_crc16_append(rc->work, sizeof(rc->work));
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_get_module_num(rm_robot_cfg_t *rc, uint8_t out[6])
{
    if (rc == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    memcpy(out, rc->work + 2u, 6u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_get_health(rm_robot_cfg_t *rc, rm_robot_health_cfg_t *out)
{
    if (rc == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    out->cur_hp = (uint16_t)rc_ld_be16(rc->work + RC_OFF_HEALTH);
    out->max_hp = (uint16_t)rc_ld_be16(rc->work + RC_OFF_HEALTH + 2u);
    out->armor_damage[0] =
        (uint16_t)rc_ld_be16(rc->work + RC_OFF_HEALTH + 4u);
    out->armor_damage[1] =
        (uint16_t)rc_ld_be16(rc->work + RC_OFF_HEALTH + 6u);
    out->armor_damage[2] =
        (uint16_t)rc_ld_be16(rc->work + RC_OFF_HEALTH + 8u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_get_power_limit(rm_robot_cfg_t *rc,
                                  rm_robot_power_cfg_t *out)
{
    if (rc == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    out->threshold = (uint16_t)rc_ld_be16(rc->work + RC_OFF_POWER);
    out->limit = (uint16_t)rc_ld_be16(rc->work + RC_OFF_POWER + 2u);
    out->field16 = (uint16_t)rc_ld_be16(rc->work + RC_OFF_POWER + 4u);
    out->field18 = (uint16_t)rc_ld_be16(rc->work + RC_OFF_POWER + 6u);
    memcpy(out->level, rc->work + RC_OFF_LEVELS, 6u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_get_speed_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                  rm_robot_speed_cfg_t *out)
{
    const uint8_t *entry;

    if (rc == NULL || out == NULL || idx >= RM_ROBOT_CFG_SHOOTER_COUNT) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    entry = rc->work + RC_OFF_SPEED + idx * RC_SPEED_STRIDE;
    out->threshold = rm_get_be_f32(entry);
    memcpy(out->profile, entry + 6u, 6u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_get_heat_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                 rm_robot_heat_cfg_t *out)
{
    const uint8_t *entry;

    if (rc == NULL || out == NULL || idx >= RM_ROBOT_CFG_SHOOTER_COUNT) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    entry = rc->work + RC_OFF_HEAT + idx * RC_HEAT_STRIDE;
    out->threshold = (uint16_t)rc_ld_be16(entry);
    out->ratio = entry[0x10u];
    out->cd = (uint16_t)rc_ld_be16(entry + 0x11u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_set_health(rm_robot_cfg_t *rc,
                             const rm_robot_health_cfg_t *health)
{
    uint8_t *p;

    if (rc == NULL || health == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    p = rc->work + RC_OFF_HEALTH;
    rm_put_be16(p, health->cur_hp);
    rm_put_be16(p + 2u, health->max_hp);
    rm_put_be16(p + 4u, health->armor_damage[0]);
    rm_put_be16(p + 6u, health->armor_damage[1]);
    rm_put_be16(p + 8u, health->armor_damage[2]);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_set_power_limit(rm_robot_cfg_t *rc,
                                  const rm_robot_power_cfg_t *power)
{
    uint8_t *p;

    if (rc == NULL || power == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    p = rc->work + RC_OFF_POWER;
    rm_put_be16(p, power->threshold);
    rm_put_be16(p + 2u, power->limit);
    rm_put_be16(p + 4u, power->field16);
    rm_put_be16(p + 6u, power->field18);
    memcpy(rc->work + RC_OFF_LEVELS, power->level, 6u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_set_speed_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                  const rm_robot_speed_cfg_t *speed)
{
    uint8_t *entry;

    if (rc == NULL || speed == NULL || idx >= RM_ROBOT_CFG_SHOOTER_COUNT) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    entry = rc->work + RC_OFF_SPEED + idx * RC_SPEED_STRIDE;
    rm_put_be_f32(entry, speed->threshold);
    memcpy(entry + 6u, speed->profile, 6u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_set_heat_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                 const rm_robot_heat_cfg_t *heat)
{
    uint8_t *entry;

    if (rc == NULL || heat == NULL || idx >= RM_ROBOT_CFG_SHOOTER_COUNT) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    entry = rc->work + RC_OFF_HEAT + idx * RC_HEAT_STRIDE;
    rm_put_be16(entry, heat->threshold);
    entry[0x10u] = heat->ratio;
    rm_put_be16(entry + 0x11u, heat->cd);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_get_freq_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                 rm_robot_speed_cfg_t *out)
{
    const uint8_t *entry;

    if (rc == NULL || out == NULL || idx >= RM_ROBOT_CFG_SHOOTER_COUNT) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    entry = rc->work + RC_OFF_FREQ + idx * RC_SPEED_STRIDE;
    out->threshold = rm_get_be_f32(entry);
    memcpy(out->profile, entry + 6u, 6u);
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_get_armor(rm_robot_cfg_t *rc, uint32_t idx,
                            uint8_t out[RM_ROBOT_CFG_ARMOR_SIZE])
{
    if (rc == NULL || out == NULL || idx >= RM_ROBOT_CFG_ARMOR_COUNT) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    memcpy(out, rc->work + RC_OFF_ARMOR + idx * RC_ARMOR_STRIDE,
           RM_ROBOT_CFG_ARMOR_SIZE);
    (void)rm_mutex_unlock(&rc->lock);
}

uint64_t rm_robot_cfg_get_vital_module_mask(rm_robot_cfg_t *rc)
{
    uint64_t mask;

    if (rc == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&rc->lock);
    mask = ((uint64_t)rc->vital_hi << 32) | rc->vital_lo;
    (void)rm_mutex_unlock(&rc->lock);
    return mask;
}

uint8_t rm_robot_cfg_get_robot_type(rm_robot_cfg_t *rc)
{
    uint8_t type;

    if (rc == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&rc->lock);
    type = rc->robot_type;
    (void)rm_mutex_unlock(&rc->lock);
    return type;
}

/* ------------------------------------------------------------------ */
/* VTM channel table                                                   */
/* ------------------------------------------------------------------ */

void rm_robot_cfg_vtm_init(rm_robot_cfg_t *rc)
{
    ssize_t len;

    if (rc == NULL) {
        return;
    }
    memset(rc->vtm, 0, sizeof(rc->vtm));
    len = rm_kv_get(rc->kv, 0x0cu, rc->vtm, sizeof(rc->vtm));
    if (len < 0) {
        rc->vtm[RM_ROBOT_VTM_MAGIC_OFF] = 0u; /* force default below */
    }
    if (len < 0 ||
        rm_get_be32(rc->vtm + RM_ROBOT_VTM_MAGIC_OFF) != RM_ROBOT_VTM_MAGIC) {
        rm_robot_cfg_vtm_update(rc, NULL);
    }
}

void rm_robot_cfg_vtm_update(rm_robot_cfg_t *rc, const uint8_t *vtm_table)
{
    if (rc == NULL) {
        return;
    }
    if (vtm_table == NULL) {
        vtm_table = k_default_vtm_table;
    }
    (void)rm_mutex_lock(&rc->lock);
    if (memcmp(vtm_table, rc->vtm, RM_ROBOT_VTM_TABLE_SIZE) != 0 ||
        rm_get_be32(rc->vtm + RM_ROBOT_VTM_MAGIC_OFF) !=
            RM_ROBOT_VTM_MAGIC) {
        memcpy(rc->vtm, vtm_table, RM_ROBOT_VTM_TABLE_SIZE);
        rm_put_be32(rc->vtm + RM_ROBOT_VTM_MAGIC_OFF, RM_ROBOT_VTM_MAGIC);
        (void)rm_kv_put(rc->kv, 0x0cu, rc->vtm, RM_ROBOT_VTM_FLASH_SIZE);
    }
    (void)rm_mutex_unlock(&rc->lock);
}

void rm_robot_cfg_vtm_get(rm_robot_cfg_t *rc,
                          uint8_t out[RM_ROBOT_VTM_TABLE_SIZE])
{
    if (rc == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rc->lock);
    memcpy(out, rc->vtm, RM_ROBOT_VTM_TABLE_SIZE);
    (void)rm_mutex_unlock(&rc->lock);
}

uint8_t rm_robot_cfg_vtm_ch_get(rm_robot_cfg_t *rc, uint32_t channel,
                                uint32_t index)
{
    uint32_t base;
    uint8_t value = 0u;

    if (rc == NULL) {
        return 0u;
    }
    base = channel < RM_ROBOT_VTM_CHANNELS
               ? channel * RM_ROBOT_VTM_CH_SIZE
               : RM_ROBOT_VTM_CH_SIZE;
    index &= 0xffu;
    (void)rm_mutex_lock(&rc->lock);
    if (index < 0x0bu) {
        value = rc->vtm[base + index];
    } else if (index - 0x65u < 10u) {
        value = rc->vtm[base + (index - 0x5au)];
    }
    (void)rm_mutex_unlock(&rc->lock);
    return value;
}

void rm_robot_cfg_vtm_reset_def(rm_robot_cfg_t *rc)
{
    rm_robot_cfg_vtm_update(rc, k_default_vtm_table);
}
