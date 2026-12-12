/*
 * RM MC02 v2 - persistent system parameters (param.dat id 1).
 *
 * Golden reference: cluster_08_sysparam.c (sysparam_init/save/read and every
 * getter/setter) plus cluster_23_misc_3.c (string lookups and
 * transform_idx_to_module_type).  The 0x54-byte block layout below was
 * verified against a real device param.dat (tests/fixtures/param_real.dat):
 *
 *   off  size  field
 *   0x00   4   format magic 0x00000018
 *   0x04   4   loader version (from loader_param +0)
 *   0x08   4   app version    (from loader_param +4)
 *   0x0c   4   format version 7
 *   0x10   1   robot type
 *   0x11   1   robot id
 *   0x12   1   identity reserved (1)
 *   0x13   2   identity padding
 *   0x15  24   remembered SSID ("uNkNoWn1297nxiFwp2Lk" default)
 *   0x2d   3   padding
 *   0x30   4   function mask
 *   0x34   1   robot colour
 *   0x35  21   mark timestamp block
 *   0x4a   2   padding
 *   0x4c   4   NTP server IP (big-endian)
 *   0x50   4   coredump enable
 *
 * The factory record (param id 0x0d) is four bytes. Committed markers
 * are 00 00 07 e5 or the vendor layout 07 e5 02 00.
 * loader_param is 10 bytes: two big-endian u32 words
 * (loader version, app version).  Missing/short file => 0xffffffff.
 */
#ifndef RM_DOMAIN_SYSPARAM_H
#define RM_DOMAIN_SYSPARAM_H

#include <stddef.h>
#include <stdint.h>

#include "rm/config.h"
#include "rm/core/kvstore.h"
#include "rm/hal/hal.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_SYSPARAM_BLOCK_SIZE 0x54u
#define RM_SYSPARAM_MARK_TS_SIZE 0x15u
#define RM_SYSPARAM_FORMAT_MAGIC 0x00000018u
#define RM_SYSPARAM_RESET_MAGIC 0xf23a6fb1u
#define RM_SYSPARAM_FORMAT_VERSION 7u
#define RM_SYSPARAM_FACTORY_MAGIC 0x07e5u
#define RM_SYSPARAM_FACTORY_RECORD_SIZE 4u
#define RM_SYSPARAM_MARK_TS_MAGIC 0xe409ff5du
#define RM_SYSPARAM_MARK_TS_DEFAULT_FLAGS 0x01000000u
#define RM_SYSPARAM_DEFAULT_SSID "uNkNoWn1297nxiFwp2Lk"
#define RM_SYSPARAM_SSID_FIELD_SIZE 0x18u
#define RM_SYSPARAM_LOADER_PARAM_READ 10u
#define RM_SYSPARAM_VERSION_INVALID 0xffffffffu

typedef struct rm_sysparam rm_sysparam_t;

typedef struct rm_sysparam_cfg {
    const char *param_path;        /* NULL => RM_CFG_PATH_PARAM           */
    const char *loader_param_path; /* NULL => RM_CFG_PATH_LOADER_PARAM    */
    /*
     * Optional borrowed store shared with rm_robot_cfg (golden
     * cluster_08_sysparam.c uses one default handle and one mutex for all
     * param.dat users).  When non-NULL the caller keeps ownership and must
     * outlive this object; param_path/open fallback are then ignored.
     */
    rm_kv_t *shared_kv;
} rm_sysparam_cfg_t;

rm_sysparam_t *rm_sysparam_create(const rm_sysparam_cfg_t *cfg);
/* Shared param.dat handle (for KV 0x0B dynamic language persistence). */
rm_kv_t *rm_sysparam_kv(rm_sysparam_t *sp);
void rm_sysparam_destroy(rm_sysparam_t *sp);

/* Golden sysparam_init(): load, repair defaults, read loader_param. */
rm_err_t rm_sysparam_init(rm_sysparam_t *sp);

/* Golden sysparam_save().  Returns 0 or -1 (RM_ERR). */
void rm_sysparam_pending_identity(rm_sysparam_t *sp, int *robot_id, int *robot_type);
rm_err_t rm_sysparam_stage_config(rm_sysparam_t *sp, uint32_t config_id,
                                  const uint8_t *data, size_t len,
                                  int robot_id, int robot_type);
rm_err_t rm_sysparam_save(rm_sysparam_t *sp);

/* Golden sysparam_read(): reload param id 1 without re-checking magic. */
void rm_sysparam_read(rm_sysparam_t *sp);

/* Dirty flag (g_sysparam_dirty). */
int rm_sysparam_is_dirty(rm_sysparam_t *sp);

uint32_t rm_sysparam_get_loader_version(rm_sysparam_t *sp);
uint32_t rm_sysparam_get_app_version(rm_sysparam_t *sp);

/* 5-byte identity: {robot_type, robot_id, reserved, pad, pad}. */
void rm_sysparam_get_identity(rm_sysparam_t *sp, uint8_t out[5]);

/* Robot types (official referee enum, wire value 0x80 = sentry). */
#define RM_ROBOT_TYPE_HERO 0x01u
#define RM_ROBOT_TYPE_ENGINEER 0x02u
#define RM_ROBOT_TYPE_STANDARD_1 0x03u
#define RM_ROBOT_TYPE_STANDARD_2 0x04u
#define RM_ROBOT_TYPE_STANDARD_3 0x05u
#define RM_ROBOT_TYPE_SENTRY 0x80u

uint8_t rm_sysparam_get_robot_type(rm_sysparam_t *sp);
uint8_t rm_sysparam_get_robot_id(rm_sysparam_t *sp);
uint8_t rm_sysparam_get_robot_color(rm_sysparam_t *sp);
void rm_sysparam_set_robot_type(rm_sysparam_t *sp, uint8_t robot_type);
void rm_sysparam_set_robot_id(rm_sysparam_t *sp, uint8_t robot_id);
void rm_sysparam_set_robot_color(rm_sysparam_t *sp, uint8_t robot_color);

uint32_t rm_sysparam_get_fun_mask(rm_sysparam_t *sp);
void rm_sysparam_set_fun_mask(rm_sysparam_t *sp, uint32_t fun_mask);
void rm_sysparam_set_fun_en(rm_sysparam_t *sp, uint32_t func_id, int enabled);
int rm_sysparam_get_fun_en(rm_sysparam_t *sp, uint32_t func_id);

/* Remembered SSID: 24-byte field, always NUL terminated. */
void rm_sysparam_set_remember_ssid(rm_sysparam_t *sp, const char *ssid);
const char *rm_sysparam_get_remember_ssid(rm_sysparam_t *sp);

/* 21-byte mark timestamp block; set validates the magic word. */
int rm_sysparam_set_mark_timestamp(rm_sysparam_t *sp, const uint8_t ts[21]);
const uint8_t *rm_sysparam_get_mark_timestamp(rm_sysparam_t *sp,
                                              uint8_t out[21]);

uint32_t rm_sysparam_get_ntp_ip(rm_sysparam_t *sp);
void rm_sysparam_set_ntp_ip(rm_sysparam_t *sp, uint32_t ntp_ip);

uint8_t rm_sysparam_get_coredump_enable(rm_sysparam_t *sp);
void rm_sysparam_set_coredump_enable(rm_sysparam_t *sp, uint8_t enable);

/* Factory record state (g_sysparam_factory_pending). */
uint8_t rm_sysparam_factory_pending(rm_sysparam_t *sp);
void rm_sysparam_set_factory_pending(rm_sysparam_t *sp, uint8_t pending);

/* Diagnostic dump (golden sysparam_show is a no-op). */
void rm_sysparam_show(rm_sysparam_t *sp);

/* ------------------------------------------------------------------ */
/* String / module lookup tables (cluster_23_misc_3.c)                 */
/* ------------------------------------------------------------------ */

const char *rm_robot_type_str(uint8_t robot_type);
const char *rm_robot_name_str(uint8_t robot_id);
const char *rm_robot_name_str_dynamic(uint8_t robot_id, char *buf,
                                      size_t cap);
const char *rm_module_name_str(uint32_t module_index);

/*
 * transform_idx_to_module_type(): map a 2-byte wire module descriptor to
 * the 0..0x20 module table index.  Returns -1 when the descriptor is not
 * recognised (golden returns (char)-1).
 */
int rm_transform_idx_to_module_type(const uint8_t module_info[2]);

/*
 * update_random_ip_addr(): fill the last octet of a 192.168.x.y address
 * exactly like the golden helper.  addr[3] is written; addr[0..2] are not
 * touched by this function.
 */
void rm_update_random_ip_addr(rm_hal_t *hal, uint8_t robot_id, uint8_t addr[4]);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_SYSPARAM_H */
