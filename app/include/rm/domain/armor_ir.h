/*
 * RM MC02 v2 - armor auto-ID manager and NEC IR receiver.
 *
 * Golden references:
 *   cluster_11_armor_ir.c  IR_init / IR_UpdateData / IR_GetCode,
 *                          armor_send_cfg / armor_save_cpuid /
 *                          armor_cpuid_to_hex / armor_acq_id /
 *                          armor_get_cpuid_handler / armor_reset_cfg /
 *                          armor_get_cfg_handler / armor_req_cfg_handler /
 *                          armor_loop_handler / ir_cmd_cb /
 *                          armor_hit_forward_handle
 *   cluster_23_misc_3.c    armon_mon_init / armon_set_autoid_state /
 *                          get_ir_code_verify
 *
 * IR device ABI (verified against /dev/rm_gpio_ir and lib_ir_read):
 *   every read returns one 8-byte record {u8 type; u8 pad[3]; u32 code_be}.
 *   type 1 is a received NEC frame, type 2 is ignored.  IR_GetCode()
 *   byte-swaps the native word and verifies verify_crc8(word, 4) (CRC8
 *   reflected 0x8C / seed 0x77 over the first three bytes); on success the
 *   low 24 bits are published on synthetic event 0x20000003 as a native
 *   u32 and returned by get_ir_code_verify().
 *
 * Armor auto-ID protocol (verified from 0x0042df98 / 0x0042e398):
 *   0x1807 request payload (relative to the 15-byte frame header):
 *     +4..7   big-endian header word: byte +4 is the direction
 *             (0 = cpuid report, 1 = CRC commit), the 14-bit module id is
 *             ((payload[7] << 6) | (payload[6] >> 2)).
 *     +8      cpuid length
 *     +9..    cpuid bytes, followed by the CRC8 byte.
 *   The CRC is computed over the 12-byte candidate window
 *   [8 stored cpuid bytes][first 4 new cpuid bytes] with seed 0x77; the
 *   CRC byte sits at payload[9 + cpuid_len] (cpuid_len == 4 for a commit).
 *   Accepted 12-byte cpuids are appended to the acquisition table (max 10)
 *   together with the module id and formatted with armor_cpuid_to_hex().
 *
 * Armor config commands:
 *   0x1017 12-byte armor config block, receiver derived from the packed
 *          cfg word {robot_type:8, module_type:3, index:5}.
 *   0x1018 reset request (1-byte zero payload, module 0x1f).
 *   0x1019 config re-request (reply is 0x1017).
 *   0x1010 cpuid report from the armor modules (12-byte cpuid).
 *
 * The cpuid file /etc/robomaster/config/armor_cpuid has the golden layout:
 *   byte 0     entry count (0..10)
 *   entries    12-byte cpuid followed by a big-endian u16 id (14 bytes)
 */
#ifndef RM_DOMAIN_ARMOR_IR_H
#define RM_DOMAIN_ARMOR_IR_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/game_state.h"
#include "rm/domain/light_mgr.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_ARMOR_CPUID_LEN 12u
#define RM_ARMOR_CPUID_ENTRY_SIZE 14u /* cpuid[12] + be16 id */
#define RM_ARMOR_CPUID_MAX 10u
/*
 * Provisional candidate list (golden p_armor_mon_list) is heap-backed and
 * independent of the acquired-ID table cap above.  A continuation packet
 * arriving before its prefix still allocates a candidate node.
 */
#define RM_ARMOR_MON_MAX 32u
#define RM_ARMOR_CPUID_ID_BASE 0x240u
#define RM_ARMOR_CFG_BLOCK_SIZE 0x0cu
#define RM_ARMOR_CFG_MAX_INDEX 0x0bu
#define RM_ARMOR_HIT_SLOTS 10u
#define RM_ARMOR_HIT_SAMPLES 0x32u
#define RM_ARMOR_HIT_STRIDE 0x6cu
#define RM_ARMOR_HIT_WORD_STRIDE 0x36u
#define RM_ARMOR_HIT_LAST_SAMPLE 0x31u
#define RM_ARMOR_HIT_LIGHT_MS 300u
#define RM_ARMOR_HIT_SOURCE_OFFSET 8u
#define RM_ARMOR_HIT_FRAME_SIZE 0x1au
#define RM_ARMOR_HIT_REPORT_SIZE (RM_ARMOR_HIT_FRAME_SIZE - RM_ARMOR_HIT_SOURCE_OFFSET)

typedef struct rm_armor_hit_history {
    uint8_t reports[RM_ARMOR_HIT_SAMPLES][RM_ARMOR_HIT_REPORT_SIZE];
    uint8_t count;
    uint8_t next;
} rm_armor_hit_history_t;

int rm_armor_hit_seen(rm_armor_hit_history_t *history, const uint8_t *frame,
                      size_t len);
uint16_t rm_armor_hit_value(const uint8_t *payload);
#define RM_ARMOR_IR_RECORD_SIZE 8u

/* Golden auto-ID state values (g_armor_autoid_state). */
#define RM_ARMOR_AUTOID_IDLE 0u
#define RM_ARMOR_AUTOID_REQ 1u
#define RM_ARMOR_AUTOID_WAIT 2u
#define RM_ARMOR_AUTOID_ALLOC 3u
#define RM_ARMOR_AUTOID_SETTLE 4u
#define RM_ARMOR_AUTOID_RETRY 5u

typedef struct rm_armor_ir rm_armor_ir_t;
typedef struct rm_errno_db rm_errno_db_t;

typedef struct rm_armor_ir_cfg {
    rm_hal_t *hal;             /* IR device (optional)                     */
    rm_event_bus_t *bus;       /* 0x20000003 publisher (optional)          */
    rm_proto_engine_t *engine; /* wire sink (optional)                     */
    rm_sysparam_t *sysparam;   /* required for work-mode/ID helpers        */
    rm_robot_cfg_t *robot_cfg; /* required for config blocks               */
    rm_game_state_t *game_state;
    rm_light_mgr_t *light;     /* optional IR light notification           */
    rm_errno_db_t *errno_db;   /* optional module errno lookup             */
    const char *cpuid_path; /* NULL => RM_CFG_PATH_ARMOR_CPUID */

    /* Work-mode side effects; NULL callbacks are no-ops. */
    void (*prepare_work_mode)(void *user, uint8_t work_mode);
    void (*enter_offline_mode)(void *user);
    void (*developer_option_cmd)(void *user, int enable);
    /* Golden unsubscribes 0x1600 and 0x20000003 while kicked out. */
    void (*detach_topic)(void *user, uint32_t topic);
    void *user;
} rm_armor_ir_cfg_t;

rm_armor_ir_t *rm_armor_ir_create(const rm_armor_ir_cfg_t *cfg);
void rm_armor_ir_destroy(rm_armor_ir_t *ai);

/* Late-bind the IR-command side effects (used by rm_module_mon). */
void rm_armor_ir_set_work_hooks(
    rm_armor_ir_t *ai, void (*prepare_work_mode)(void *user, uint8_t mode),
    void (*enter_offline_mode)(void *user),
    void (*developer_option_cmd)(void *user, int enable),
    void (*detach_topic)(void *user, uint32_t topic), void *user);
/* Late-bind the light manager and module errno registry. */
void rm_armor_ir_set_deps(rm_armor_ir_t *ai, rm_light_mgr_t *light,
                          rm_errno_db_t *errno_db);

/* Open/start the IR receiver (golden IR_init + lib_ir_init). */
rm_err_t rm_armor_ir_start(rm_armor_ir_t *ai);
void rm_armor_ir_stop(rm_armor_ir_t *ai);

/*
 * Deterministic IR iteration: consume every pending IR record
 * (IR_UpdateData + IR_GetCode).  The golden UI thread polls every 200 ms;
 * rm_module_mon_step() calls this on its own 200 ms cadence.
 */
void rm_armor_ir_step(rm_armor_ir_t *ai, uint64_t now_ms);

/* ------------------------------------------------------------------ */
/* IR receiver (IR_init / IR_UpdateData / IR_GetCode)                  */
/* ------------------------------------------------------------------ */

/* Create the 0x20000003 publisher (no HAL required). */
rm_err_t rm_ir_init(rm_armor_ir_t *ai);
/* Read one pending record; returns 1 when a type==1 record was consumed,
 * 0 when no record was pending, negative on device errors. */
int rm_ir_update(rm_armor_ir_t *ai);
/* Verify the last raw word, publish it and return the accepted 24-bit
 * code (or 0 when the CRC failed). */
uint32_t rm_ir_get_code(rm_armor_ir_t *ai);
/* get_ir_code_verify() */
uint32_t rm_ir_get_code_verify(const rm_armor_ir_t *ai);
uint32_t rm_ir_get_raw(const rm_armor_ir_t *ai);

/* ------------------------------------------------------------------ */
/* Armor manager                                                       */
/* ------------------------------------------------------------------ */

void rm_armon_mon_init(rm_armor_ir_t *ai);
void rm_armon_set_autoid_state(rm_armor_ir_t *ai, uint32_t state);
uint32_t rm_armon_get_autoid_state(const rm_armor_ir_t *ai);

void rm_armor_send_cfg(rm_armor_ir_t *ai, uint32_t cfg_word);
int rm_armor_save_cpuid(rm_armor_ir_t *ai);
int rm_armor_load_cpuid(rm_armor_ir_t *ai);
/* "%x" per byte, exactly like armor_cpuid_to_hex(); out_cap >= 25. */
void rm_armor_cpuid_to_hex(const uint8_t cpuid[RM_ARMOR_CPUID_LEN],
                           char *out, size_t out_cap);

void rm_armor_acq_id(rm_armor_ir_t *ai, const uint8_t *frame, size_t len);
void rm_armor_get_cpuid_handler(rm_armor_ir_t *ai, const uint8_t *frame,
                                size_t len);
void rm_armor_reset_cfg(rm_armor_ir_t *ai);
void rm_armor_get_cfg_handler(rm_armor_ir_t *ai, const uint8_t *frame,
                              size_t len);
void rm_armor_req_cfg_handler(rm_armor_ir_t *ai, const uint8_t *frame,
                              size_t len);
void rm_armor_loop_handler(rm_armor_ir_t *ai, uint64_t now_ms);

/*
 * 0x20000003 consumer (golden ir_cmd_cb): notifies the light manager and
 * switches work mode / HP according to the IR command code.
 */
void rm_armor_ir_cmd_cb(rm_armor_ir_t *ai, uint32_t code);

/*
 * Golden armor_hit_forward_handle(): dedupe per armor slot, forward the
 * 16-byte 0x0025 packet to the server and set the hit light bit.  The
 * packet uses the little-endian float convention of the golden.
 * timestamp_sec/usec may be NULL (timestamp fields zeroed).
 */
void rm_armor_hit_forward_handle(rm_armor_ir_t *ai, const uint8_t *frame,
                                 size_t len, const uint32_t *timestamp_sec,
                                 const uint32_t *timestamp_usec);

/* Test/diagnostic accessors. */
uint32_t rm_armor_cpuid_count(const rm_armor_ir_t *ai);
const uint8_t *rm_armor_cpuid_at(const rm_armor_ir_t *ai, uint32_t idx);
uint16_t rm_armor_cpuid_id_at(const rm_armor_ir_t *ai, uint32_t idx);
uint32_t rm_armor_acq_count(const rm_armor_ir_t *ai);
const uint8_t *rm_armor_acq_at(const rm_armor_ir_t *ai, uint32_t idx);
uint16_t rm_armor_acq_id_at(const rm_armor_ir_t *ai, uint32_t idx);
uint32_t rm_armor_mon_count(const rm_armor_ir_t *ai);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_ARMOR_IR_H */
