/*
 * RM MC02 v2 - per-robot-type working configuration (RobotCfgTab).
 *
 * Golden reference: cluster_09_game_state.c robot_cfg_* / RobotCfgTab_* /
 * robot_vtm_* units.
 *
 * The 0x145-byte RobotCfgTab image (verified against the golden default
 * tables and a real device param.dat) is stored in network/host-order
 * canonical form:
 *
 *   off  size  field
 *   0x00   1   config format version (2)
 *   0x01   1   robot colour
 *   0x02   6   module-count descriptor bytes (RobotState_ModuleInUseUpdate)
 *   0x08   2   initial HP          (be16)
 *   0x0a   2   maximum HP          (be16)
 *   0x0c   6   armor damage 1..3   (be16 each)
 *   0x12   2   power threshold     (be16)
 *   0x14   2   power limit         (be16)
 *   0x16   2   power limit alt     (be16)
 *   0x18   2   power field 0x18    (be16)
 *   0x1a   6   power level bytes [thr0,coef0,thr1,coef1,thr2,coef2]
 *   0x20   6   reserved
 *   0x26  54   3 x speed limit entries (18 bytes each, float be + profile[6])
 *   0x5c  57   3 x heat limit entries (19 bytes each, be16 fields)
 *   0x95  54   3 x frequency limit entries (18 bytes each)
 *   0xcb 120   10 x armor config entries (12 bytes: three little-endian floats)
 *   0x143  2   reserved
 *
 * CRC16 (rm_crc16_verify) is stored in the last two bytes of persisted
 * records (param ids 2..10); the network update packet prepends a
 * little-endian magic 0x783a084f and a body whose selected fields arrive
 * little-endian.  VTM channel data is persisted under param id 0x0c as a
 * 0x3f-byte table plus a 0x5f23a123 magic word at +0x40.
 */
#ifndef RM_DOMAIN_ROBOT_CFG_H
#define RM_DOMAIN_ROBOT_CFG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "rm/core/kvstore.h"
#include "rm/domain/sysparam.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_ROBOT_CFG_WORK_SIZE 0x145u
#define RM_ROBOT_CFG_UPDATE_MAGIC 0x783a084fu
#define RM_ROBOT_CFG_UPDATE_LEN 0x149u /* magic + work image */
#define RM_ROBOT_CFG_WIRE_BODY_SIZE 0x143u /* body without flash CRC16 */
/* Real RMServer 0x0023 payload: magic + 0x143-byte body, no CRC16 tail. */
#define RM_ROBOT_CFG_UPDATE_WIRE_LEN 0x147u
#define RM_ROBOT_CFG_UPDATE_BODY 4u
#define RM_ROBOT_VTM_TABLE_SIZE 0x3fu
#define RM_ROBOT_VTM_CH_SIZE 0x15u
#define RM_ROBOT_VTM_CHANNELS 3u
#define RM_ROBOT_VTM_FLASH_SIZE 0x44u
#define RM_ROBOT_VTM_MAGIC 0x5f23a123u
#define RM_ROBOT_VTM_MAGIC_OFF 0x40u
#define RM_ROBOT_CFG_ARMOR_COUNT 10u
#define RM_ROBOT_CFG_ARMOR_SIZE 0x0cu
#define RM_ROBOT_CFG_SHOOTER_COUNT 3u

typedef struct rm_robot_cfg rm_robot_cfg_t;

typedef struct rm_robot_cfg_cfg {
    const char *param_path; /* NULL => RM_CFG_PATH_PARAM                  */
    rm_sysparam_t *sysparam; /* optional; used by save_local()            */
    /*
     * Optional borrowed store shared with rm_sysparam (one handle/mutex for
     * the whole param.dat, matching the golden default handle).  The caller
     * keeps ownership; param_path is ignored when this is non-NULL.
     */
    rm_kv_t *shared_kv;
} rm_robot_cfg_cfg_t;

typedef struct rm_robot_health_cfg {
    uint16_t cur_hp;
    uint16_t max_hp;
    uint16_t armor_damage[3];
} rm_robot_health_cfg_t;

typedef struct rm_robot_power_cfg {
    uint16_t threshold;
    uint16_t limit;
    uint16_t field16;
    uint16_t field18;
    uint8_t level[6]; /* thr0,coef0,thr1,coef1,thr2,coef2 */
} rm_robot_power_cfg_t;

typedef struct rm_robot_speed_cfg {
    float threshold;     /* be32 IEEE-754 in the config image */
    uint8_t profile[6];  /* thr0,val0,thr1,val1,thr2,val2 */
} rm_robot_speed_cfg_t;

typedef struct rm_robot_heat_cfg {
    uint16_t threshold;
    uint8_t ratio;
    uint16_t cd;
} rm_robot_heat_cfg_t;

rm_robot_cfg_t *rm_robot_cfg_create(const rm_robot_cfg_cfg_t *cfg);
void rm_robot_cfg_destroy(rm_robot_cfg_t *rc);

/* robot_cfg_type_to_param_id(): 0 for unsupported types. */
uint32_t rm_robot_cfg_type_to_param_id(uint8_t robot_type);

/* RobotCfgTab_Load / LoadDefault / Save / SaveLocal / Update. */
rm_err_t rm_robot_cfg_load(rm_robot_cfg_t *rc, uint8_t robot_type);
rm_err_t rm_robot_cfg_load_default(rm_robot_cfg_t *rc, uint8_t robot_type);
rm_err_t rm_robot_cfg_save(rm_robot_cfg_t *rc, uint8_t robot_type,
                           uint8_t cfg_data[RM_ROBOT_CFG_WORK_SIZE]);
rm_err_t rm_robot_cfg_save_local(rm_robot_cfg_t *rc);

/*
 * Consume a 0x0023 config-update payload.
 *
 * len may be the real RMServer wire payload (RM_ROBOT_CFG_UPDATE_WIRE_LEN,
 * magic + 0x143-byte body) or the older magic + 0x145-byte work image
 * (RM_ROBOT_CFG_UPDATE_LEN).  The wire body is transformed and CRC16
 * appended in a private buffer, so bytes past the caller's payload are
 * never read or written.  For compatibility, callers whose buffer holds a
 * full work image still receive the transformed image in place; buffers
 * shorter than RM_ROBOT_CFG_UPDATE_LEN only receive the 0x143-byte body.
 * Returns RM_OK or RM_ERR.
 */
rm_err_t rm_robot_cfg_update(rm_robot_cfg_t *rc, void *cfg_pkt, size_t len);

bool rm_robot_cfg_get_valid(rm_robot_cfg_t *rc);
void rm_robot_cfg_set_valid(rm_robot_cfg_t *rc, uint8_t valid);

/* Snapshot of the full 0x145 image. */
rm_err_t rm_robot_cfg_commit_raw(rm_robot_cfg_t *rc,
                                  const uint8_t *expected, uint8_t *next,
                                  int robot_id, int robot_type);
void rm_robot_cfg_get_raw(rm_robot_cfg_t *rc,
                          uint8_t out[RM_ROBOT_CFG_WORK_SIZE]);

uint8_t rm_robot_cfg_get_color(rm_robot_cfg_t *rc);
void rm_robot_cfg_set_color(rm_robot_cfg_t *rc, uint8_t color);
void rm_robot_cfg_get_module_num(rm_robot_cfg_t *rc, uint8_t out[6]);
void rm_robot_cfg_get_health(rm_robot_cfg_t *rc, rm_robot_health_cfg_t *out);
void rm_robot_cfg_set_health(rm_robot_cfg_t *rc,
                             const rm_robot_health_cfg_t *health);
void rm_robot_cfg_get_power_limit(rm_robot_cfg_t *rc,
                                  rm_robot_power_cfg_t *out);
void rm_robot_cfg_set_power_limit(rm_robot_cfg_t *rc,
                                  const rm_robot_power_cfg_t *power);
void rm_robot_cfg_get_speed_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                  rm_robot_speed_cfg_t *out);
void rm_robot_cfg_set_speed_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                  const rm_robot_speed_cfg_t *speed);
void rm_robot_cfg_get_heat_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                 rm_robot_heat_cfg_t *out);
void rm_robot_cfg_set_heat_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                 const rm_robot_heat_cfg_t *heat);
void rm_robot_cfg_get_freq_limit(rm_robot_cfg_t *rc, uint32_t idx,
                                 rm_robot_speed_cfg_t *out);
void rm_robot_cfg_get_armor(rm_robot_cfg_t *rc, uint32_t idx,
                            uint8_t out[RM_ROBOT_CFG_ARMOR_SIZE]);
uint64_t rm_robot_cfg_get_vital_module_mask(rm_robot_cfg_t *rc);
uint8_t rm_robot_cfg_get_robot_type(rm_robot_cfg_t *rc);

/* ------------------------------------------------------------------ */
/* VTM channel table (persisted as param id 0x0c)                      */
/* ------------------------------------------------------------------ */

void rm_robot_cfg_vtm_init(rm_robot_cfg_t *rc);
void rm_robot_cfg_vtm_update(rm_robot_cfg_t *rc,
                             const uint8_t *vtm_table /* 0x3f, or NULL */);
void rm_robot_cfg_vtm_get(rm_robot_cfg_t *rc,
                          uint8_t out[RM_ROBOT_VTM_TABLE_SIZE]);
uint8_t rm_robot_cfg_vtm_ch_get(rm_robot_cfg_t *rc, uint32_t channel,
                                uint32_t index);
void rm_robot_cfg_vtm_reset_def(rm_robot_cfg_t *rc);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_ROBOT_CFG_H */
