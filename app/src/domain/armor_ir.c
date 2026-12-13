/*
 * RM MC02 v2 - armor auto-ID manager and NEC IR receiver.
 */
#include "rm/domain/armor_ir.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/config.h"
#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/domain/module_mon.h"
#include "rm/osal/osal.h"
#include "rm/osal/proc_exec.h"
#include "rm/api/api_mode.h"

#define ARMOR_FILE_SIZE 0x8eu
#define ARMOR_ACQ_STRIDE 0x0eu
#define ARMOR_IR_MAX_RECORDS 16

/*
 * Armor/IR wire commands: golden k_armor_cmd_* names map to the sent-only
 * RM_CMD_* ids in cmd_ids.h (0x1017 send cfg, 0x1018 reset cfg, 0x1010
 * cpuID request, 0x1011 cpuID report, 0x1005 auto-id request, 0x0025 hit
 * report).
 */

/* Armor config word (frame[8..9] BE16 << 16):
 * [receiver id 8b][module type 3b][cfg index 5b]. */
#define RM_ARMOR_CFG_RECV_ID_SHIFT 24u
#define RM_ARMOR_CFG_MODULE_SHIFT  21u
#define RM_ARMOR_CFG_MODULE_MASK   0x07u
#define RM_ARMOR_CFG_INDEX_SHIFT   16u
#define RM_ARMOR_CFG_INDEX_MASK    0x1fu

/*
 * IR message header word (wire BE32 at payload+4): a 14-bit module id,
 * 10 reserved bits and an 8-bit direction (0 = store/compare, 1 = CRC
 * verify).  Golden: module_id = hdr_be >> 18, direction = hdr_word >> 24.
 */
#define RM_IR_HDR_MODULE_ID_SHIFT 18u
#define RM_IR_HDR_MODULE_ID_MASK  0x3fffu
#define RM_IR_HDR_DIRECTION_MASK  0xffu
#define RM_IR_HDR_DIRECTION_VERIFY 1u /* golden hdr_word >> 24 == 1 */

/*
 * IR code word: the NEC receiver stores the 3 code bytes plus a CRC byte;
 * the code proper is the low 24 bits.
 */
#define RM_IR_CODE_MASK 0x00ffffffu

/*
 * Armor hit report word (wire BE32): [armor type 8b][damage BE16]
 * [shooter id 5b].  damage arrives little-endian from the hit frame, so
 * its two bytes are swapped into wire order.
 */
#define RM_HIT_ARMOR_TYPE_MASK 0x03u
#define RM_HIT_SHOOTER_MASK    0x1fu

typedef struct rm_armor_node {
    uint8_t cpuid[8];
    uint16_t module_id;
    uint8_t used;
} rm_armor_node_t;

typedef struct rm_armor_hit_hist {
    uint16_t samples[RM_ARMOR_HIT_SAMPLES];
    uint32_t index;
    uint8_t used;
} rm_armor_hit_hist_t;

struct rm_armor_ir {
    rm_armor_ir_cfg_t cfg;
    rm_mutex_t lock;

    /* IR receiver state */
    rm_hal_ir_t *ir;
    uint8_t ir_open;
    uint32_t ir_raw;
    uint32_t ir_code;

    /* Auto-ID state (g_armor_autoid_*) */
    uint32_t autoid_state;
    uint32_t autoid_retry;
    uint8_t autoid_pending;
    uint64_t autoid_deadline_ms;

    /* g_armor_cpuid_*: persisted table (cpuid + be16 id). */
    uint8_t cpuid_cnt;
    uint8_t cpuid_tab[RM_ARMOR_CPUID_MAX][RM_ARMOR_CPUID_LEN];
    uint16_t cpuid_id_tab[RM_ARMOR_CPUID_MAX];

    /* g_armor_cpuid_acq_*: auto-ID candidates. */
    uint8_t acq_cnt;
    uint8_t acq_tab[RM_ARMOR_CPUID_MAX][RM_ARMOR_CPUID_LEN];
    uint16_t acq_id_tab[RM_ARMOR_CPUID_MAX];

    /* p_armor_mon_list: module descriptors seen from 0x1807. */
    rm_armor_node_t nodes[RM_ARMOR_MON_MAX];
    uint32_t node_cnt;

    rm_armor_hit_hist_t hit[RM_ARMOR_HIT_SLOTS];
    uint64_t hit_light_until[2];
};

/* ------------------------------------------------------------------ */
/* Wire helpers                                                        */
/* ------------------------------------------------------------------ */

static rm_proto_engine_t *ai_engine(rm_armor_ir_t *ai)
{
    return ai->cfg.engine;
}

static void ai_send(rm_armor_ir_t *ai, uint8_t recv_type, uint8_t recv_mod,
                    uint8_t recv_attr, uint8_t version, int v0,
                    uint16_t cmd, const void *payload, size_t len,
                    uint8_t retry, uint16_t period, uint8_t band,
                    uint8_t crypto)
{
    rm_proto_sendcfg_t cfg;

    if (ai_engine(ai) == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = recv_type;
    cfg.receiver_module_type = recv_mod;
    cfg.receiver_module_attr = recv_attr;
    cfg.version = version;
    cfg.retry = retry;
    cfg.period_ms = period;
    cfg.band = band;
    cfg.crypto = crypto;
    if (v0) {
        (void)rm_proto_send_v0(ai_engine(ai), &cfg, cmd, payload, len);
    } else {
        (void)rm_proto_send(ai_engine(ai), &cfg, cmd, payload, len);
    }
}

/* protocol_sendcfg_receiver(2,7,0x1f) + version 1 + attr(1,0,0,0). */
static void ai_send_broadcast(rm_armor_ir_t *ai, uint16_t cmd,
                              const void *payload, size_t len)
{
    ai_send(ai, 2u, 7u, 0x1fu, RM_PROTO_VERSION_V1, 0, cmd, payload, len,
            1u, 0u, 0u, 0u);
}

/* ------------------------------------------------------------------ */
/* IR receiver                                                         */
/* ------------------------------------------------------------------ */

rm_err_t rm_ir_init(rm_armor_ir_t *ai)
{
    if (ai == NULL) {
        return RM_ERR_PARAM;
    }
    ai->ir_raw = 0u;
    ai->ir_code = 0u;
    return RM_OK;
}

int rm_ir_update(rm_armor_ir_t *ai)
{
    uint8_t record[RM_ARMOR_IR_RECORD_SIZE];
    ssize_t got;

    if (ai == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&ai->lock);
    if (ai->cfg.game_state != NULL) {
        static const uint32_t bits[] = {RM_LIGHT_BIT_ARMOR_17MM, RM_LIGHT_BIT_ARMOR_42MM};
        uint64_t now = rm_now_ms();
        unsigned i;

        for (i = 0u; i < RM_ARRAY_SIZE(bits); i++) {
            if (ai->hit_light_until[i] != 0u && now >= ai->hit_light_until[i]) {
                rm_game_state_clear_light_effect_bits(ai->cfg.game_state, bits[i]);
                ai->hit_light_until[i] = 0u;
            }
        }
    }
    (void)rm_mutex_unlock(&ai->lock);
    if (ai->ir == NULL) {
        ai->ir_raw = 0u;
        return 0;
    }
    got = ai->cfg.hal->ops->ir_read(ai->ir, record, sizeof(record));
    if (got < (ssize_t)sizeof(record)) {
        /* Golden IR_UpdateData() clears the raw word when nothing (or a
         * short record) was read. */
        ai->ir_raw = 0u;
        return 0;
    }
    if (record[0] == 1u) {
        ai->ir_raw = rm_get_be32(record + 4u);
        return 1;
    }
    if (record[0] == 2u) {
        /* Golden IR_UpdateData(): a type-2 record keeps the previous word. */
        return 2;
    }
    ai->ir_raw = 0u;
    return 0;
}

uint32_t rm_ir_get_code(rm_armor_ir_t *ai)
{
    uint8_t le[4];
    uint32_t swapped;
    uint32_t code = 0u;

    if (ai == NULL) {
        return 0u;
    }
    swapped = rm_bswap32(ai->ir_raw);
    /* Store swapped as a big-endian word: the golden verifies the three
     * low-order code bytes followed by the CRC byte. */
    le[0] = (uint8_t)(swapped >> 24);
    le[1] = (uint8_t)(swapped >> 16);
    le[2] = (uint8_t)(swapped >> 8);
    le[3] = (uint8_t)swapped;
    if (rm_crc8_verify(le, sizeof(le))) {
        code = ai->ir_raw & RM_IR_CODE_MASK;
        if (ai->cfg.bus != NULL) {
            (void)rm_event_bus_publish(ai->cfg.bus, RM_EVT_IR_COMMAND, &code,
                                       sizeof(code));
        }
    }
    ai->ir_code = code;
    return code;
}

uint32_t rm_ir_get_code_verify(const rm_armor_ir_t *ai)
{
    return ai == NULL ? 0u : ai->ir_code;
}

uint32_t rm_ir_get_raw(const rm_armor_ir_t *ai)
{
    return ai == NULL ? 0u : ai->ir_raw;
}

void rm_armor_ir_step(rm_armor_ir_t *ai, uint64_t now_ms)
{
    (void)now_ms;
    if (ai == NULL) {
        return;
    }
    /*
     * Golden polling is one IR_UpdateData() followed by one IR_GetCode()
     * per iteration (the device read blocks on real hardware); an empty
     * poll clears the raw word and IR_GetCode() therefore stores 0.
     */
    (void)rm_ir_update(ai);
    (void)rm_ir_get_code(ai);
}

/* ------------------------------------------------------------------ */
/* Armor manager                                                       */
/* ------------------------------------------------------------------ */

void rm_armon_mon_init(rm_armor_ir_t *ai)
{
    if (ai == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ai->lock);
    memset(ai->nodes, 0, sizeof(ai->nodes));
    ai->node_cnt = 0u;
    (void)rm_mutex_unlock(&ai->lock);
}

void rm_armon_set_autoid_state(rm_armor_ir_t *ai, uint32_t state)
{
    if (ai == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ai->lock);
    ai->autoid_state = state;
    (void)rm_mutex_unlock(&ai->lock);
}

uint32_t rm_armon_get_autoid_state(const rm_armor_ir_t *ai)
{
    return ai == NULL ? 0u : ai->autoid_state;
}

void rm_armor_send_cfg(rm_armor_ir_t *ai, uint32_t cfg_word)
{
    uint32_t cfg_index;
    uint8_t receiver_id;
    uint8_t block[RM_ARMOR_CFG_BLOCK_SIZE];

    if (ai == NULL) {
        return;
    }
    cfg_index = (cfg_word >> RM_ARMOR_CFG_INDEX_SHIFT) &
                RM_ARMOR_CFG_INDEX_MASK;
    if (cfg_index >= RM_ARMOR_CFG_MAX_INDEX) {
        return;
    }
    receiver_id = (uint8_t)(cfg_word >> RM_ARMOR_CFG_RECV_ID_SHIFT);
    memset(block, 0, sizeof(block));
    if (ai->cfg.robot_cfg != NULL && cfg_index < RM_ROBOT_CFG_ARMOR_COUNT) {
        rm_robot_cfg_get_armor(ai->cfg.robot_cfg, cfg_index, block);
    }
    ai_send(ai, receiver_id,
            (uint8_t)((cfg_word >> RM_ARMOR_CFG_MODULE_SHIFT) &
                      RM_ARMOR_CFG_MODULE_MASK),
            (uint8_t)cfg_index, RM_PROTO_VERSION_V1, 0, RM_CMD_ARMOR_CFG_SEND,
            block, sizeof(block), 2u, 500u, 1u, 0u);
}

static void ai_write_cpuid_file(rm_armor_ir_t *ai)
{
    uint8_t buf[ARMOR_FILE_SIZE];
    uint32_t i;

    if (ai->cfg.cpuid_path == NULL) {
        return;
    }
    memset(buf, 0, sizeof(buf));
    buf[0] = ai->cpuid_cnt;
    for (i = 0u; i < ai->cpuid_cnt && i < RM_ARMOR_CPUID_MAX; i++) {
        uint8_t *entry = buf + 2u + i * RM_ARMOR_CPUID_ENTRY_SIZE;

        memcpy(entry, ai->cpuid_tab[i], RM_ARMOR_CPUID_LEN);
        rm_put_be16(entry + RM_ARMOR_CPUID_LEN, ai->cpuid_id_tab[i]);
    }
    (void)rm_file_write(ai->cfg.cpuid_path, buf, sizeof(buf));
}

int rm_armor_save_cpuid(rm_armor_ir_t *ai)
{
    if (ai == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&ai->lock);
    ai_write_cpuid_file(ai);
    (void)rm_mutex_unlock(&ai->lock);
    return RM_OK;
}

int rm_armor_load_cpuid(rm_armor_ir_t *ai)
{
    uint8_t buf[ARMOR_FILE_SIZE];
    size_t got = 0u;
    uint32_t i;

    if (ai == NULL) {
        return RM_ERR_PARAM;
    }
    memset(buf, 0, sizeof(buf));
    if (ai->cfg.cpuid_path != NULL) {
        (void)rm_file_read(ai->cfg.cpuid_path, buf, sizeof(buf), &got);
    }
    (void)rm_mutex_lock(&ai->lock);
    memset(ai->cpuid_tab, 0, sizeof(ai->cpuid_tab));
    memset(ai->cpuid_id_tab, 0, sizeof(ai->cpuid_id_tab));
    ai->cpuid_cnt = (got >= 1u) ? buf[0] : 0u;
    if (ai->cpuid_cnt > RM_ARMOR_CPUID_MAX) {
        ai->cpuid_cnt = RM_ARMOR_CPUID_MAX;
    }
    for (i = 0u; i < ai->cpuid_cnt; i++) {
        const uint8_t *entry = buf + 2u + i * RM_ARMOR_CPUID_ENTRY_SIZE;

        if (2u + (i + 1u) * RM_ARMOR_CPUID_ENTRY_SIZE > sizeof(buf)) {
            ai->cpuid_cnt = (uint8_t)i;
            break;
        }
        memcpy(ai->cpuid_tab[i], entry, RM_ARMOR_CPUID_LEN);
        ai->cpuid_id_tab[i] = rm_get_be16(entry + RM_ARMOR_CPUID_LEN);
    }
    (void)rm_mutex_unlock(&ai->lock);
    return RM_OK;
}

void rm_armor_cpuid_to_hex(const uint8_t cpuid[RM_ARMOR_CPUID_LEN],
                           char *out, size_t out_cap)
{
    size_t off = 0u;
    uint32_t i;
    int n;

    if (out == NULL || out_cap == 0u) {
        return;
    }
    out[0] = '\0';
    if (cpuid == NULL) {
        return;
    }
    for (i = 0u; i < RM_ARMOR_CPUID_LEN; i++) {
        n = snprintf(out + off, out_cap - off, "%x", cpuid[i]);
        if (n < 0 || (size_t)n >= out_cap - off) {
            break;
        }
        off += (size_t)n;
    }
}

static rm_armor_node_t *ai_alloc_node(rm_armor_ir_t *ai, uint16_t module_id,
                                      const uint8_t *prefix8)
{
    rm_armor_node_t *node;

    if (ai->node_cnt >= RM_ARMOR_MON_MAX) {
        return NULL;
    }
    node = &ai->nodes[ai->node_cnt];
    memset(node, 0, sizeof(*node));
    memcpy(node->cpuid, prefix8, 8u);
    node->module_id = module_id;
    node->used = 1u;
    ai->node_cnt++;
    return node;
}

void rm_armor_acq_id(rm_armor_ir_t *ai, const uint8_t *frame, size_t len)
{
    const uint8_t *d;
    uint32_t hdr_be;
    uint8_t direction;
    uint16_t module_id;
    uint8_t cpuid_len;
    uint8_t prefix8[8];
    uint8_t crc_in[RM_ARMOR_CPUID_LEN];
    uint32_t i;
    uint32_t prefix_len;
    uint8_t is_new = 1u;
    int have_node = 0;

    if (ai == NULL || frame == NULL || len < RM_PROTO_V1_HEADER_LEN + 9u) {
        return;
    }
    d = frame + RM_PROTO_V1_HEADER_LEN;
    hdr_be = ((uint32_t)d[7] << 24) | ((uint32_t)d[6] << 16) |
             ((uint32_t)d[5] << 8) | (uint32_t)d[4];
    /* Wire BE32 header: [module_id 14b][reserved 10b][direction 8b]. */
    direction = (uint8_t)(hdr_be & RM_IR_HDR_DIRECTION_MASK);
    module_id = (uint16_t)((hdr_be >> RM_IR_HDR_MODULE_ID_SHIFT) &
                           RM_IR_HDR_MODULE_ID_MASK);
    cpuid_len = d[8];
    if (cpuid_len > RM_ARMOR_CPUID_LEN) {
        cpuid_len = RM_ARMOR_CPUID_LEN;
    }
    if (len < RM_PROTO_V1_HEADER_LEN + 9u + cpuid_len) {
        return;
    }
    /*
     * The golden always copies the first 8 bytes of the cpuID chunk into a
     * new list node, regardless of the declared length.
     */
    memset(prefix8, 0, sizeof(prefix8));
    prefix_len = len - (RM_PROTO_V1_HEADER_LEN + 9u);
    if (prefix_len > 8u) {
        prefix_len = 8u;
    }
    memcpy(prefix8, d + 9u, prefix_len);

    (void)rm_mutex_lock(&ai->lock);
    /*
     * p_armor_mon_list semantics: one candidate node per (provisional
     * module id, 8-byte prefix).  A direction-0 report with a different
     * prefix adds a *new* node instead of overwriting the first one, so
     * two devices sharing a provisional id stay distinguishable until
     * their full 12-byte CPU IDs are known.
     */
    for (i = 0u; i < ai->node_cnt; i++) {
        rm_armor_node_t *node = &ai->nodes[i];

        if (node->used == 0u || node->module_id != module_id) {
            continue;
        }
        have_node = 1;
        if (direction == 0u) {
            uint32_t cmp_len = cpuid_len < 8u ? cpuid_len : 8u;

            if (memcmp(node->cpuid, d + 9u, cmp_len) == 0) {
                is_new = 0u;
            }
        } else if (direction == 1u) {
            /* A commit never creates a second node for a known module id. */
            is_new = 0u;
        }
    }
    /*
     * Golden armor_acq_id(): after walking the candidate list, is_new
     * still true for a module id never seen before -- including a
     * continuation (direction 1) packet that arrives FIRST.  The node is
     * allocated with the packet body as the provisional prefix and the
     * function returns without touching the acquired table.
     */
    if (is_new != 0u && ai->node_cnt < RM_ARMOR_MON_MAX) {
        (void)ai_alloc_node(ai, module_id, prefix8);
        (void)rm_mutex_unlock(&ai->lock);
        return;
    }
    if (!have_node || direction != 1u) {
        (void)rm_mutex_unlock(&ai->lock);
        return;
    }
    /*
     * Direction 1: validate CRC over the stored 8 bytes plus the four
     * continuation bytes; the golden checks the 5th continuation byte
     * (payload offset 13, i.e. d[9 + 4]) regardless of cpuid_len.
     */
    for (i = 0u; i < ai->node_cnt; i++) {
        rm_armor_node_t *node = &ai->nodes[i];
        uint8_t crc_rx;
        uint8_t found = 0u;
        uint32_t j;

        if (node->used == 0u || node->module_id != module_id) {
            continue;
        }
        memcpy(crc_in, node->cpuid, 8u);
        memset(crc_in + 8u, 0, 4u);
        memcpy(crc_in + 8u, d + 9u, cpuid_len < 4u ? cpuid_len : 4u);
        if (len < RM_PROTO_V1_HEADER_LEN + 9u + 5u) {
            continue;
        }
        crc_rx = d[13u];
        if (rm_crc8(crc_in, RM_ARMOR_CPUID_LEN, 0x77u) != crc_rx) {
            continue;
        }
        for (j = 0u; j < ai->acq_cnt; j++) {
            if (memcmp(ai->acq_tab[j], crc_in, RM_ARMOR_CPUID_LEN) == 0) {
                found = 1u;
                break;
            }
        }
        if (found == 0u && ai->acq_cnt < RM_ARMOR_CPUID_MAX) {
            uint8_t index = ai->acq_cnt;

            memcpy(ai->acq_tab[index], crc_in, RM_ARMOR_CPUID_LEN);
            ai->acq_id_tab[index] = module_id;
            ai->acq_cnt++;
        }
    }
    (void)rm_mutex_unlock(&ai->lock);
}

void rm_armor_get_cpuid_handler(rm_armor_ir_t *ai, const uint8_t *frame,
                                size_t len)
{
    uint16_t cpuid_id;
    uint32_t i;
    uint8_t index;

    if (ai == NULL || frame == NULL ||
        len < RM_PROTO_V1_HEADER_LEN + RM_ARMOR_CPUID_LEN) {
        return;
    }
    (void)rm_mutex_lock(&ai->lock);
    if (ai->cpuid_cnt >= RM_ARMOR_CPUID_MAX) {
        (void)rm_mutex_unlock(&ai->lock);
        return;
    }
    cpuid_id = (uint16_t)((frame[9] & 0x1fu) + RM_ARMOR_CPUID_ID_BASE);
    for (i = 0u; i < ai->cpuid_cnt; i++) {
        if (ai->cpuid_id_tab[i] == cpuid_id) {
            (void)rm_mutex_unlock(&ai->lock);
            return;
        }
    }
    index = ai->cpuid_cnt;
    ai->cpuid_id_tab[index] = cpuid_id;
    memcpy(ai->cpuid_tab[index], frame + RM_PROTO_V1_HEADER_LEN,
           RM_ARMOR_CPUID_LEN);
    ai->cpuid_cnt++;
    (void)rm_mutex_unlock(&ai->lock);
}

void rm_armor_reset_cfg(rm_armor_ir_t *ai)
{
    uint8_t zero = 0u;

    if (ai == NULL) {
        return;
    }
    ai_send(ai, 2u, 7u, 0x1fu, RM_PROTO_VERSION_V1, 0, RM_CMD_ARMOR_CFG_RESET,
            &zero, sizeof(zero), 1u, 0u, 0u, 0u);
}

void rm_armor_get_cfg_handler(rm_armor_ir_t *ai, const uint8_t *frame,
                              size_t len)
{
    uint32_t cfg_index;
    uint8_t cfg[RM_ARMOR_CFG_BLOCK_SIZE];
    uint32_t cfg_word;

    if (ai == NULL || frame == NULL ||
        len < RM_PROTO_V1_HEADER_LEN + 9u) {
        return;
    }
    cfg_index = frame[9] & 0x1fu;
    memset(cfg, 0, sizeof(cfg));
    if (ai->cfg.robot_cfg != NULL && cfg_index < RM_ROBOT_CFG_ARMOR_COUNT) {
        rm_robot_cfg_get_armor(ai->cfg.robot_cfg, cfg_index, cfg);
    }
    if (cfg_index < RM_ROBOT_CFG_ARMOR_COUNT &&
        memcmp(cfg, frame + RM_PROTO_V1_HEADER_LEN,
               RM_ARMOR_CFG_BLOCK_SIZE) != 0) {
        cfg_word = ((uint32_t)rm_get_be16(frame + 8u)) << 16;
        rm_armor_send_cfg(ai, cfg_word);
    }
}

void rm_armor_req_cfg_handler(rm_armor_ir_t *ai, const uint8_t *frame,
                              size_t len)
{
    uint32_t cfg_word;

    if (ai == NULL || frame == NULL || len < 10u) {
        return;
    }
    cfg_word = ((uint32_t)rm_get_be16(frame + 8u)) << 16;
    rm_armor_send_cfg(ai, cfg_word);
}

static void ai_send_autoid_req(rm_armor_ir_t *ai, uint8_t offline_slot,
                               uint8_t receiver_attr)
{
    ai_send(ai, 2u, 7u, receiver_attr, RM_PROTO_VERSION_V1, 0,
            RM_CMD_ARMOR_SET_GROUP, &offline_slot, 1u, 1u, 0u, 0u, 0u);
}

static void ai_send_cpuid_report(rm_armor_ir_t *ai, uint8_t module_id,
                                 const uint8_t cpuid[RM_ARMOR_CPUID_LEN])
{
    uint8_t payload[1u + RM_ARMOR_CPUID_LEN];

    payload[0] = module_id;
    memcpy(payload + 1u, cpuid, RM_ARMOR_CPUID_LEN);
    ai_send_broadcast(ai, RM_CMD_ARMOR_CPUID_REPORT, payload, sizeof(payload));
}

void rm_armor_loop_handler(rm_armor_ir_t *ai, uint64_t now_ms)
{
    uint8_t module_num[6];
    uint32_t scan_val;
    uint32_t offline_slots[2];
    uint32_t offline_cnt = 0u;
    uint32_t module_idx;
    uint32_t i;

    if (ai == NULL) {
        return;
    }
    (void)rm_mutex_lock(&ai->lock);
    switch (ai->autoid_state) {
    case RM_ARMOR_AUTOID_IDLE:
        memset(&ai->acq_cnt, 0, ARMOR_FILE_SIZE);
        memset(&ai->cpuid_cnt, 0, ARMOR_FILE_SIZE);
        (void)rm_mutex_unlock(&ai->lock);
        (void)rm_armor_load_cpuid(ai);
        ai->autoid_state = RM_ARMOR_AUTOID_ALLOC;
        return;
    case RM_ARMOR_AUTOID_REQ:
        ai->cpuid_cnt = 0u;
        memset(ai->cpuid_tab, 0, sizeof(ai->cpuid_tab));
        memset(ai->cpuid_id_tab, 0, sizeof(ai->cpuid_id_tab));
        (void)rm_mutex_unlock(&ai->lock);
        ai_send_broadcast(ai, RM_CMD_ARMOR_CPUID_REQ, NULL, 0u);
        ai->autoid_deadline_ms = now_ms;
        ai->autoid_state = RM_ARMOR_AUTOID_WAIT;
        return;
    case RM_ARMOR_AUTOID_WAIT:
        (void)rm_mutex_unlock(&ai->lock);
        if (now_ms <= ai->autoid_deadline_ms + 1000u) {
            return;
        }
        (void)rm_armor_save_cpuid(ai);
        rm_armon_mon_init(ai);
        ai->acq_cnt = 0u;
        memset(ai->acq_tab, 0, sizeof(ai->acq_tab));
        memset(ai->acq_id_tab, 0, sizeof(ai->acq_id_tab));
        ai->autoid_state = RM_ARMOR_AUTOID_ALLOC;
        return;
    case RM_ARMOR_AUTOID_ALLOC:
        break;
    case RM_ARMOR_AUTOID_SETTLE:
        (void)rm_mutex_unlock(&ai->lock);
        if (ai->autoid_deadline_ms + 1000u < now_ms) {
            ai->autoid_state = RM_ARMOR_AUTOID_REQ;
        }
        return;
    case RM_ARMOR_AUTOID_RETRY: {
        uint8_t off = 0u;

        memset(module_num, 0, sizeof(module_num));
        if (ai->cfg.robot_cfg != NULL) {
            rm_robot_cfg_get_module_num(ai->cfg.robot_cfg, module_num);
        }
        scan_val = (uint32_t)(module_num[0] & 0x0fu) +
                   (uint32_t)(module_num[0] >> 4);
        for (module_idx = 0u; module_idx < scan_val; module_idx++) {
            uint8_t id = (uint8_t)(module_idx + 1u);
            int errno_code = ai->cfg.errno_db != NULL
                                 ? (int)rm_errno_db_get(ai->cfg.errno_db, id)
                                 : 0;

            if (errno_code == 0 && ai->cfg.game_state != NULL &&
                rm_game_state_module_is_online(ai->cfg.game_state, id)) {
                continue;
            }
            off++;
        }
        (void)rm_mutex_unlock(&ai->lock);
        if (off != 0u) {
            ai->autoid_retry = 0u;
            return;
        }
        if (ai->autoid_retry < 5u) {
            ai->autoid_retry++;
            return;
        }
        ai->autoid_retry = 0u;
        ai->autoid_state = RM_ARMOR_AUTOID_REQ;
        return;
    }
    default:
        (void)rm_mutex_unlock(&ai->lock);
        return;
    }

    /* RM_ARMOR_AUTOID_ALLOC */
    memset(module_num, 0, sizeof(module_num));
    if (ai->cfg.robot_cfg != NULL) {
        rm_robot_cfg_get_module_num(ai->cfg.robot_cfg, module_num);
    }
    scan_val = (uint32_t)(module_num[0] & 0x0fu) +
               (uint32_t)(module_num[0] >> 4);
    for (module_idx = 0u; module_idx < scan_val; module_idx++) {
        uint8_t id = (uint8_t)((module_idx & 0xffu) + 1u);
        int errno_code = ai->cfg.errno_db != NULL
                             ? (int)rm_errno_db_get(ai->cfg.errno_db, id)
                             : 0;

        if (errno_code == 0 && ai->cfg.game_state != NULL &&
            rm_game_state_module_is_online(ai->cfg.game_state, id)) {
            continue;
        }
        if (offline_cnt < 2u) {
            offline_slots[offline_cnt] = module_idx;
        }
        offline_cnt++;
    }

    if (ai->acq_cnt == 0u) {
        uint32_t addr;

        if (offline_cnt != 1u) {
            ai->autoid_pending = 0u;
            (void)rm_mutex_unlock(&ai->lock);
            return;
        }
        if (ai->autoid_pending == 0u) {
            ai->autoid_pending = 1u;
            (void)rm_mutex_unlock(&ai->lock);
            return;
        }
        addr = scan_val;
        for (;;) {
            if (addr > 9u) {
                if (addr == 10u) {
                    (void)rm_mutex_unlock(&ai->lock);
                    return;
                }
                break;
            }
            if (ai->cfg.game_state != NULL &&
                rm_game_state_module_is_online(ai->cfg.game_state,
                                               (uint8_t)(addr + 1u))) {
                break;
            }
            addr++;
        }
        (void)rm_mutex_unlock(&ai->lock);
        ai_send_autoid_req(ai, (uint8_t)offline_slots[0],
                           (uint8_t)(addr & 0xffu));
        ai->autoid_deadline_ms = now_ms + 5000u;
        ai->autoid_state = RM_ARMOR_AUTOID_SETTLE;
        return;
    }

    if (ai->acq_cnt != 2u || offline_cnt != 2u) {
        ai->autoid_pending = 0u;
        (void)rm_mutex_unlock(&ai->lock);
        return;
    }
    if (ai->autoid_pending == 0u) {
        ai->autoid_pending = 1u;
        (void)rm_mutex_unlock(&ai->lock);
        return;
    }
    ai->autoid_pending = 0u;

    for (i = 0u; i < ai->acq_cnt && i < 2u; i++) {
        uint16_t proposed_id = (uint16_t)(RM_ARMOR_CPUID_ID_BASE +
                                          offline_slots[i]);
        uint32_t j;
        int have = 0;

        for (j = 0u; j < ai->cpuid_cnt; j++) {
            if (ai->cpuid_id_tab[j] == proposed_id) {
                memcpy(ai->cpuid_tab[j], ai->acq_tab[i],
                       RM_ARMOR_CPUID_LEN);
                have = 1;
                break;
            }
        }
        RM_UNUSED(have);
        ai_send_cpuid_report(ai, (uint8_t)(proposed_id - 0x40u),
                             ai->acq_tab[i]);
    }
    (void)rm_mutex_unlock(&ai->lock);
    (void)rm_armor_save_cpuid(ai);
    ai->autoid_deadline_ms = now_ms;
    ai->autoid_state = RM_ARMOR_AUTOID_SETTLE;
}

/* ------------------------------------------------------------------ */
/* IR command handling (golden ir_cmd_cb)                              */
/* ------------------------------------------------------------------ */

static void ai_prepare_mode(rm_armor_ir_t *ai, uint8_t mode)
{
    if (ai->cfg.prepare_work_mode != NULL) {
        ai->cfg.prepare_work_mode(ai->cfg.user, mode);
    }
}

static void ai_detach(rm_armor_ir_t *ai, uint32_t topic)
{
    if (ai->cfg.detach_topic != NULL) {
        ai->cfg.detach_topic(ai->cfg.user, topic);
    }
}

static int ai_work_mode_is(uint8_t mode, uint8_t expected)
{
    return mode == expected;
}

void rm_armor_ir_cmd_cb(rm_armor_ir_t *ai, uint32_t code)
{
    uint8_t area;
    uint8_t mode;

    if (ai == NULL) {
        return;
    }
    if (ai->cfg.light != NULL) {
        rm_light_manager_ir_recv_handler(ai->cfg.light);
    }
    if (ai->cfg.game_state == NULL) {
        return;
    }
    area = rm_game_state_get_area(ai->cfg.game_state);
    mode = rm_game_state_get_work_mode(ai->cfg.game_state);
    switch (code) {
    case 1u:
        ai_detach(ai, RM_CMD_GAME_STATUS);
        ai_detach(ai, RM_EVT_IR_COMMAND);
        ai_prepare_mode(ai, 1u);
        return;
    case 2u:
        if (area == 2u && ai_work_mode_is(mode, 1u)) {
            ai_prepare_mode(ai, 2u);
        }
        return;
    case 3u:
        if (area == 3u && ai_work_mode_is(mode, 1u)) {
            ai_prepare_mode(ai, 3u);
        }
        return;
    case 4u:
        if (area == 4u && ai_work_mode_is(mode, 1u)) {
            ai_prepare_mode(ai, 4u);
        }
        return;
    case 5u:
        if (area == 5u && ai_work_mode_is(mode, 1u)) {
            ai_prepare_mode(ai, 5u);
        }
        return;
    case 6u:
        if (area == 7u && ai_work_mode_is(mode, 1u)) {
            ai_prepare_mode(ai, 7u);
        }
        return;
    case 7u:
        if (ai->cfg.enter_offline_mode != NULL) {
            ai->cfg.enter_offline_mode(ai->cfg.user);
        }
        return;
    case 8u:
        rm_game_state_set_cur_hp(ai->cfg.game_state, 0);
        return;
    case 9u:
        rm_game_state_set_cur_hp(ai->cfg.game_state,
                                 rm_game_state_get_max_hp(ai->cfg.game_state));
        return;
    case 10u:
        if (area == 6u && ai_work_mode_is(mode, 1u)) {
            ai_prepare_mode(ai, 6u);
        }
        return;
    case 11u:
        if (ai->cfg.developer_option_cmd != NULL) {
            ai->cfg.developer_option_cmd(ai->cfg.user, 1);
        }
        return;
    default:
        return;
    }
}

/* ------------------------------------------------------------------ */
/* Armor hit forwarding (golden armor_hit_forward_handle)              */
/* ------------------------------------------------------------------ */

int rm_armor_hit_seen(rm_armor_hit_history_t *history, const uint8_t *frame,
                      size_t len)
{
    uint8_t report[RM_ARMOR_HIT_REPORT_SIZE] = {0};
    size_t end = len < RM_ARMOR_HIT_FRAME_SIZE ? len : RM_ARMOR_HIT_FRAME_SIZE;
    unsigned i;

    /* A retried report repeats its sender, sequence, and hit data. */
    memcpy(report, frame + RM_ARMOR_HIT_SOURCE_OFFSET, end - RM_ARMOR_HIT_SOURCE_OFFSET);
    for (i = 0u; i < history->count; i++) {
        if (memcmp(history->reports[i], report, sizeof(report)) == 0) {
            return 1;
        }
    }
    memcpy(history->reports[history->next], report, sizeof(report));
    history->next = (uint8_t)((history->next + 1u) % RM_ARMOR_HIT_SAMPLES);
    if (history->count < RM_ARMOR_HIT_SAMPLES) {
        history->count++;
    }
    return 0;
}

uint16_t rm_armor_hit_value(const uint8_t *payload)
{
    float value = rm_get_le_f32(payload + 4u);

    if (!(value > 0.0f)) {
        return 0u;
    }
    return value >= (float)UINT16_MAX ? UINT16_MAX : (uint16_t)value;
}

void rm_armor_hit_forward_handle(rm_armor_ir_t *ai, const uint8_t *frame,
                                 size_t len, const uint32_t *timestamp_sec,
                                 const uint32_t *timestamp_usec)
{
    const uint8_t *d;
    uint32_t slot;
    uint8_t armor_type;
    uint32_t damage;
    uint8_t report[16];
    uint64_t usec = 0u;
    uint32_t i;

    if (ai == NULL || frame == NULL || len < 0x1au) {
        return;
    }
    d = frame + RM_PROTO_V1_HEADER_LEN;
    slot = frame[9] & 0x1fu;
    if (slot < RM_ARMOR_HIT_SLOTS) {
        rm_armor_hit_hist_t *hist = &ai->hit[slot];
        uint16_t sample = rm_get_be16(frame + 10u);

        if (hist->used == 0u) {
            hist->used = 1u;
            for (i = 0u; i < RM_ARMOR_HIT_SAMPLES; i++) {
                hist->samples[i] = sample;
            }
            hist->index = 0u;
        } else {
            for (i = 0u; i < RM_ARMOR_HIT_SAMPLES; i++) {
                if (hist->samples[i] == sample) {
                    return; /* duplicate hit */
                }
            }
            hist->samples[hist->index] = sample;
            hist->index++;
            if (hist->index > RM_ARMOR_HIT_LAST_SAMPLE) {
                hist->index = 0u;
            }
        }
    }
    armor_type = (uint8_t)(d[8] & RM_HIT_ARMOR_TYPE_MASK);
    damage = rm_armor_hit_value(d);
    /*
     * Hit report word (wire BE32): [armor type][damage BE16][shooter 5b].
     * The golden MIPS sequence inserts damage little-endian, then swaps the
     * middle two bytes; the wire bytes below are identical: armor type,
     * damage high byte, damage low byte, shooter id.
     */
    report[0] = armor_type;
    report[1] = (uint8_t)(damage >> 8);
    report[2] = (uint8_t)damage;
    report[3] = (uint8_t)(frame[9] & RM_HIT_SHOOTER_MASK);
    memcpy(report + 4u, d, 4u);
    if (timestamp_sec != NULL && timestamp_usec != NULL) {
        usec = (uint64_t)(*timestamp_sec) * 1000000u +
               (uint64_t)(*timestamp_usec);
    }
    rm_put_le32(report + 8u, (uint32_t)usec);
    rm_put_le32(report + 12u, (uint32_t)(usec >> 32));
    if (ai->cfg.engine != NULL) {
        (void)rm_proto_send_server(ai->cfg.engine, 2u, 500u, 1u, 0u,
                                   RM_CMD_ARMOR_HIT_FWD,
                                   report, sizeof(report));
    }
    if ((armor_type == 1u || armor_type == 2u) && ai->cfg.game_state != NULL) {
        (void)rm_mutex_lock(&ai->lock);
        rm_game_state_set_light_effect_bits(ai->cfg.game_state,
            armor_type == 1u ? RM_LIGHT_BIT_ARMOR_17MM : RM_LIGHT_BIT_ARMOR_42MM);
        ai->hit_light_until[armor_type - 1u] = rm_now_ms() + RM_ARMOR_HIT_LIGHT_MS;
        (void)rm_mutex_unlock(&ai->lock);
    }
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_armor_ir_t *rm_armor_ir_create(const rm_armor_ir_cfg_t *cfg)
{
    rm_armor_ir_t *ai;

    if (cfg == NULL) {
        return NULL;
    }
    ai = (rm_armor_ir_t *)calloc(1u, sizeof(*ai));
    if (ai == NULL) {
        return NULL;
    }
    ai->cfg = *cfg;
    if (ai->cfg.cpuid_path == NULL) {
        ai->cfg.cpuid_path = RM_CFG_PATH_ARMOR_CPUID;
    }
    if (rm_mutex_init(&ai->lock) != RM_OK) {
        free(ai);
        return NULL;
    }
    rm_armon_mon_init(ai);
    ai->ir_code = 0u;
    ai->ir_raw = 0u;
    return ai;
}

void rm_armor_ir_destroy(rm_armor_ir_t *ai)
{
    if (ai == NULL) {
        return;
    }
    rm_armor_ir_stop(ai);
    (void)rm_mutex_destroy(&ai->lock);
    free(ai);
}

void rm_armor_ir_set_work_hooks(
    rm_armor_ir_t *ai, void (*prepare_work_mode)(void *user, uint8_t mode),
    void (*enter_offline_mode)(void *user),
    void (*developer_option_cmd)(void *user, int enable),
    void (*detach_topic)(void *user, uint32_t topic), void *user)
{
    if (ai == NULL) {
        return;
    }
    ai->cfg.prepare_work_mode = prepare_work_mode;
    ai->cfg.enter_offline_mode = enter_offline_mode;
    ai->cfg.developer_option_cmd = developer_option_cmd;
    ai->cfg.detach_topic = detach_topic;
    ai->cfg.user = user;
}

void rm_armor_ir_set_deps(rm_armor_ir_t *ai, rm_light_mgr_t *light,
                          rm_errno_db_t *errno_db)
{
    if (ai == NULL) {
        return;
    }
    ai->cfg.light = light;
    ai->cfg.errno_db = errno_db;
}

rm_err_t rm_armor_ir_start(rm_armor_ir_t *ai)
{
    if (ai == NULL) {
        return RM_ERR_PARAM;
    }
    if (rm_ir_init(ai) != RM_OK) {
        return RM_ERR;
    }
    if (ai->cfg.hal == NULL) {
        return RM_OK;
    }
    if (ai->ir_open) {
        return RM_ERR_STATE;
    }
    if (ai->cfg.hal->ops->ir_open(ai->cfg.hal, &ai->ir) != RM_OK) {
        ai->ir = NULL;
        return RM_ERR_IO;
    }
    if (ai->cfg.hal->ops->ir_start(ai->ir) != RM_OK) {
        (void)ai->cfg.hal->ops->ir_close(ai->ir);
        ai->ir = NULL;
        return RM_ERR_IO;
    }
    ai->ir_open = 1u;
    return RM_OK;
}

void rm_armor_ir_stop(rm_armor_ir_t *ai)
{
    if (ai == NULL || !ai->ir_open) {
        return;
    }
    (void)ai->cfg.hal->ops->ir_stop(ai->ir);
    (void)ai->cfg.hal->ops->ir_close(ai->ir);
    ai->ir = NULL;
    ai->ir_open = 0u;
}

/* ------------------------------------------------------------------ */
/* Diagnostics                                                         */
/* ------------------------------------------------------------------ */

uint32_t rm_armor_cpuid_count(const rm_armor_ir_t *ai)
{
    return ai == NULL ? 0u : ai->cpuid_cnt;
}

const uint8_t *rm_armor_cpuid_at(const rm_armor_ir_t *ai, uint32_t idx)
{
    if (ai == NULL || idx >= RM_ARMOR_CPUID_MAX) {
        return NULL;
    }
    return ai->cpuid_tab[idx];
}

uint16_t rm_armor_cpuid_id_at(const rm_armor_ir_t *ai, uint32_t idx)
{
    if (ai == NULL || idx >= RM_ARMOR_CPUID_MAX) {
        return 0u;
    }
    return ai->cpuid_id_tab[idx];
}

uint32_t rm_armor_acq_count(const rm_armor_ir_t *ai)
{
    return ai == NULL ? 0u : ai->acq_cnt;
}

const uint8_t *rm_armor_acq_at(const rm_armor_ir_t *ai, uint32_t idx)
{
    if (ai == NULL || idx >= RM_ARMOR_CPUID_MAX) {
        return NULL;
    }
    return ai->acq_tab[idx];
}

uint16_t rm_armor_acq_id_at(const rm_armor_ir_t *ai, uint32_t idx)
{
    if (ai == NULL || idx >= RM_ARMOR_CPUID_MAX) {
        return 0u;
    }
    return ai->acq_id_tab[idx];
}

uint32_t rm_armor_mon_count(const rm_armor_ir_t *ai)
{
    return ai == NULL ? 0u : ai->node_cnt;
}
