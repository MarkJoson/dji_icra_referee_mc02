/*
 * RM MC02 v2 - protocol-level link test manager (0x0103..0x0106).
 *
 * Clean-room implementation of the golden protocol_link_test_* units
 * (cluster_03_protocol_core.c 173-454), verified against the golden
 * wifiapp.elf disassembly:
 *
 *   0x0103 probe payload (114 bytes = 100-byte data area + 14-byte head)
 *     [0]     aux/retry byte (0 on a fresh probe)
 *     [1..4]  big-endian probe sequence (first probe is sequence 0)
 *     [5..8]  big-endian transmit timestamp (ms, protocol clock)
 *     [9..12] big-endian test id (reply match key)
 *     [13..]  zeroed probe data
 *
 *   0x0104 echo handling uses those exact field offsets: id at payload+9,
 *   sequence at payload+1, timestamp at payload+5 and payload[0] is folded
 *   into the auxiliary sum.  An echo whose sequence no longer matches an
 *   outstanding probe is counted as out-of-order, not discarded silently.
 *
 * The manager is owned by the protocol engine and stepped from its tx
 * thread; the tx scheduler calls the retry hook before every
 * retransmission with the mutable wire frame.
 */
#include "rm/proto/link_test.h"

#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/osal/osal.h"
#include "rm/proto/link_test.h"

/*
 * Golden debug_process(): payload length = node[6] + 0x0e, where node[6]
 * is the caller-supplied probe payload length clamped to 0x100.
 */
#define LT_PAYLOAD_MAX 0x100u
#define LT_PROBE_HEADER_LEN 0x0eu
#define LT_PROBE_PAYLOAD (LT_PAYLOAD_MAX + LT_PROBE_HEADER_LEN)
#define LT_NODE_COUNT RM_PROTO_LINK_TEST_MAX_NODES
#define LT_ROOT_PERIOD_MS 500u
#define LT_OUTSTANDING_MAX 64u
#define LT_OUTSTANDING_LIMIT 0x32u
#define LT_RESEND_EXPIRE_MS 2000u
#define LT_WIRE_MIN_FOR_0103 (RM_PROTO_V1_HEADER_LEN + 13u + 2u)

typedef struct lt_node {
    int in_use;
    uint32_t id;
    uint32_t target;
    uint32_t payload_len;
    uint32_t done_count;
    uint32_t period_ms;
    uint32_t resend_limit;
    uint32_t sent;
    uint32_t recv;
    uint32_t retries;
    uint32_t last_seq;
    uint32_t last_recv_seq;
    uint32_t last_send_ms;
    uint32_t last_recv_ms;
    uint32_t delay_sum;
    uint32_t delay_max;
    uint32_t delay_min;
    uint32_t timeouts;
    uint32_t aux_sum;
    uint32_t out_of_order;
    int active;
    /* Golden resend list: one record per probe still awaiting its echo. */
    uint32_t out_seq[LT_OUTSTANDING_MAX];
    uint32_t out_ts[LT_OUTSTANDING_MAX];
    uint32_t out_count;
} lt_node_t;

struct rm_proto_link_test {
    rm_proto_engine_t *engine;
    rm_mutex_t lock;
    uint32_t next_id;
    uint64_t now_ms;
    lt_node_t nodes[LT_NODE_COUNT];
    rm_proto_link_test_results_t result;
};

static uint64_t lt_now(rm_proto_link_test_t *lt)
{
    return lt->now_ms != 0u ? lt->now_ms : rm_now_ms();
}

static lt_node_t *lt_find_id(rm_proto_link_test_t *lt, uint32_t id)
{
    unsigned i;

    for (i = 0u; i < LT_NODE_COUNT; i++) {
        if (lt->nodes[i].in_use && lt->nodes[i].id == id) {
            return &lt->nodes[i];
        }
    }
    return NULL;
}

static void lt_store_result(rm_proto_link_test_t *lt, const lt_node_t *n)
{
    rm_proto_link_test_results_t *r = &lt->result;

    memset(r, 0, sizeof(*r));
    r->id = n->id;
    r->target = n->target;
    r->send_count = n->done_count;
    r->period_ms = n->period_ms;
    r->resend_limit = n->resend_limit;
    r->sent = n->sent;
    r->recv = n->recv;
    r->lost = n->sent > n->recv ? n->sent - n->recv : 0u;
    r->status_code = n->active ? 0xffffffffu
                               : (r->lost == 0u ? 0u : 1u);
    r->retries = n->retries;
    r->avg_delay_ms = n->recv != 0u
                          ? (float)n->delay_sum / (float)n->recv
                          : 0.0f;
    r->max_delay_ms = n->delay_max;
    r->min_delay_ms = n->delay_min == 0xffffffffu ? 0u : n->delay_min;
    r->active = n->active ? 1u : 0u;
    r->lost_total = n->out_count;
    r->out_of_order = n->out_of_order;
    r->timeouts = n->timeouts;
    r->aux_sum = n->aux_sum;
}

static void lt_mark_finished(rm_proto_link_test_t *lt, lt_node_t *n)
{
    n->active = 0;
    lt_store_result(lt, n);
}

static void lt_remove_outstanding(lt_node_t *n, uint32_t seq)
{
    uint32_t i;

    for (i = 0u; i < n->out_count; i++) {
        if (n->out_seq[i] == seq) {
            if (i + 1u < n->out_count) {
                memmove(&n->out_seq[i], &n->out_seq[i + 1u],
                        (n->out_count - i - 1u) * sizeof(n->out_seq[0]));
                memmove(&n->out_ts[i], &n->out_ts[i + 1u],
                        (n->out_count - i - 1u) * sizeof(n->out_ts[0]));
            }
            n->out_count--;
            return;
        }
    }
}

static int lt_find_outstanding(const lt_node_t *n, uint32_t seq)
{
    uint32_t i;

    for (i = 0u; i < n->out_count; i++) {
        if (n->out_seq[i] == seq) {
            return 1;
        }
    }
    return 0;
}

static void lt_retry_hook_cb(void *user, uint8_t *frame, size_t frame_len,
                             uint8_t attempt)
{
    protocol_link_test_resend_flush_hook((rm_proto_link_test_t *)user, frame,
                                         frame_len, attempt);
}

static void lt_send_probe(rm_proto_link_test_t *lt, lt_node_t *n,
                          uint32_t now)
{
    rm_proto_sendcfg_t cfg;
    uint8_t payload[LT_PROBE_PAYLOAD];
    size_t wire_len = (size_t)n->payload_len + LT_PROBE_HEADER_LEN;
    uint32_t seq = n->sent;

    if (wire_len > sizeof(payload)) {
        wire_len = sizeof(payload);
    }
    memset(payload, 0, sizeof(payload));
    /* Golden payload layout: aux, seq, timestamp, test id. */
    rm_put_be32(payload + 1u, seq);
    rm_put_be32(payload + 5u, now);
    rm_put_be32(payload + 9u, n->id);
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = (uint8_t)(n->target >> 24);
    cfg.receiver_module_type = (uint8_t)((n->target >> 21) & 0x07u);
    cfg.receiver_module_attr = (uint8_t)((n->target >> 16) & 0x1fu);
    cfg.retry = (uint8_t)n->resend_limit;
    cfg.period_ms = LT_ROOT_PERIOD_MS;
    cfg.band = 1u;
    cfg.retry_hook = lt_retry_hook_cb;
    cfg.user = lt;
    if (rm_proto_send(lt->engine, &cfg, 0x0103u, payload,
                      wire_len) == RM_OK) {
        n->last_seq = seq;
        n->last_send_ms = now;
        n->sent++;
        if (n->out_count < LT_OUTSTANDING_MAX) {
            n->out_seq[n->out_count] = seq;
            n->out_ts[n->out_count] = now;
            n->out_count++;
        }
        lt_store_result(lt, n);
    }
}

void *protocol_link_test_start(rm_proto_link_test_t *lt, uint32_t robot_addr,
                               uint32_t payload_len, uint32_t send_count,
                               uint32_t period, uint8_t resend_limit)
{
    lt_node_t *n = NULL;
    unsigned i;

    if (lt == NULL || lt->engine == NULL) {
        return NULL;
    }
    (void)rm_mutex_lock(&lt->lock);
    for (i = 0u; i < LT_NODE_COUNT; i++) {
        if (!lt->nodes[i].in_use) {
            n = &lt->nodes[i];
            break;
        }
    }
    if (n == NULL) {
        (void)rm_mutex_unlock(&lt->lock);
        return NULL;
    }
    memset(n, 0, sizeof(*n));
    n->in_use = 1;
    n->id = lt->next_id++;
    n->target = robot_addr;
    /*
     * P1-9: the golden 0x100 clamp applies to the probe PAYLOAD-LENGTH
     * parameter (node[6] / a1), never to the probe count.  The count and
     * the resend limit keep their own golden bounds.
     */
    n->payload_len = payload_len > LT_PAYLOAD_MAX ? LT_PAYLOAD_MAX
                                                  : payload_len;
    n->done_count = send_count;
    n->period_ms = period;
    n->resend_limit = resend_limit > 5u ? 5u : resend_limit;
    n->active = 1;
    n->delay_min = 0xffffffffu;
    n->last_send_ms = (uint32_t)lt_now(lt);
    lt_store_result(lt, n);
    (void)rm_mutex_unlock(&lt->lock);
    return n;
}

void protocol_link_test_relase(rm_proto_link_test_t *lt, void *handle)
{
    lt_node_t *n = (lt_node_t *)handle;
    unsigned i;

    if (lt == NULL) {
        return;
    }
    (void)rm_mutex_lock(&lt->lock);
    for (i = 0u; i < LT_NODE_COUNT; i++) {
        if (&lt->nodes[i] == n) {
            lt_store_result(lt, n);
            memset(n, 0, sizeof(*n));
            break;
        }
    }
    (void)rm_mutex_unlock(&lt->lock);
}

void protocol_link_test_pack_handle(rm_proto_link_test_t *lt,
                                    const rm_proto_frame_t *frame,
                                    const uint8_t *pkt, size_t len)
{
    const uint8_t *payload;
    size_t payload_len;
    rm_proto_sendcfg_t cfg;
    lt_node_t *n;
    uint32_t id;
    uint32_t seq;
    uint32_t stamp;
    uint32_t now;

    if (lt == NULL || frame == NULL || pkt == NULL ||
        len < RM_PROTO_V1_HEADER_LEN) {
        return;
    }
    payload = pkt + RM_PROTO_V1_HEADER_LEN;
    payload_len = len - RM_PROTO_V1_HEADER_LEN;
    (void)rm_mutex_lock(&lt->lock);
    now = (uint32_t)lt_now(lt);
    switch (frame->cmd_id) {
    case 0x0103u: {
        /* Echo 0x0104; retry comes from probe payload byte 13, max 5. */
        uint8_t retry = payload_len > 13u ? payload[13] : 0u;

        if (retry > 5u) {
            retry = 5u;
        }
        rm_proto_sendcfg_init(&cfg);
        cfg.version = frame->version;
        cfg.receiver_robot_type = frame->sender_robot_type;
        cfg.receiver_module_type = frame->sender_module_type;
        cfg.receiver_module_attr = frame->sender_module_attr;
        cfg.retry = retry;
        cfg.period_ms = LT_ROOT_PERIOD_MS;
        cfg.band = 1u;
        (void)rm_proto_send(lt->engine, &cfg, 0x0104u, payload,
                            payload_len);
        break;
    }
    case 0x0104u:
        /* Golden reply field offsets: id +9, seq +1, timestamp +5. */
        if (payload_len < 13u) {
            break;
        }
        id = rm_get_be32(payload + 9u);
        seq = rm_get_be32(payload + 1u);
        stamp = rm_get_be32(payload + 5u);
        n = lt_find_id(lt, id);
        if (n == NULL || !n->active) {
            break;
        }
        if (!lt_find_outstanding(n, seq)) {
            /* Echo for a probe that was never sent / already answered. */
            n->out_of_order++;
            lt_store_result(lt, n);
            break;
        }
        lt_remove_outstanding(n, seq);
        n->aux_sum += payload[0];
        n->recv++;
        n->delay_sum += now >= stamp ? now - stamp : 0u;
        n->delay_max = now >= stamp && now - stamp > n->delay_max
                           ? now - stamp
                           : n->delay_max;
        if (now >= stamp && now - stamp < n->delay_min) {
            n->delay_min = now - stamp;
        }
        n->last_recv_seq = seq;
        n->last_recv_ms = now;
        lt_store_result(lt, n);
        break;
    case 0x0105u: /* stateless echo pair, three transmissions */
        rm_proto_sendcfg_init(&cfg);
        cfg.version = frame->version;
        cfg.receiver_robot_type = frame->sender_robot_type;
        cfg.receiver_module_type = frame->sender_module_type;
        cfg.receiver_module_attr = frame->sender_module_attr;
        cfg.retry = 3u;
        cfg.period_ms = LT_ROOT_PERIOD_MS;
        cfg.band = 1u;
        (void)rm_proto_send(lt->engine, &cfg, 0x0106u, payload,
                            payload_len);
        break;
    case 0x0106u:
        break;
    default:
        break;
    }
    (void)rm_mutex_unlock(&lt->lock);
}

rm_err_t rm_proto_link_test_get_results_copy(const rm_proto_link_test_t *lt,
                                             void *dst)
{
    if (lt == NULL || dst == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&lt->lock);
    memcpy(dst, &lt->result, sizeof(lt->result));
    (void)rm_mutex_unlock((rm_mutex_t *)&lt->lock);
    return RM_OK;
}

void protocol_link_test_get_results(const rm_proto_link_test_t *lt,
                                    void *dst)
{
    (void)rm_proto_link_test_get_results_copy(lt, dst);
}

void protocol_link_test_resend_flush_hook(rm_proto_link_test_t *lt,
                                          uint8_t *frame, size_t frame_len,
                                          uint8_t attempt)
{
    lt_node_t *n;
    uint16_t cmd;
    size_t payload_len;
    size_t total;

    if (lt == NULL || frame == NULL || frame_len < LT_WIRE_MIN_FOR_0103) {
        return;
    }
    /*
     * `frame` is the mutable v1 wire image.  The link-test commands keep
     * the golden canonical offsets: cmd low/high at +13/+14, payload at
     * +15.  P1-9: golden protocol_link_test_resend_flush_hook() loads
     * the two command bytes with a big-endian 16-bit access:
     *
     *   lbu v1,13(v0); lbu a1,14(v0); sll v1,8; or v1,a1,v1
     *
     * The canonical v1 wire frame stores cmd low at +13 and cmd high at
     * +14, so this compares the byte-SWAPPED value (0x0301 for 0x0103,
     * 0x0401 for 0x0104).  Consequently the golden hook never matches a
     * canonical link-test frame and leaves the retry counter at 0; v2
     * must reproduce that exact accounting instead of "fixing" the byte
     * order.  Only a deliberately byte-swapped frame (cmd high at +13)
     * enters the 0x0104/0x0103 branches, exactly as on the target.
     */
    cmd = (uint16_t)(((uint16_t)frame[13] << 8) | frame[14]);
    payload_len = (size_t)frame[1] | ((size_t)(frame[2] & 0x0fu) << 8);
    total = RM_PROTO_V1_HEADER_LEN + payload_len + 2u;
    if (total > frame_len) {
        total = frame_len;
    }
    (void)rm_mutex_lock(&lt->lock);
    if (cmd == 0x0104u) {
        frame[RM_PROTO_V1_HEADER_LEN] = attempt;
        frame[3] = rm_crc8_dji(frame, 3u);
        if (total >= 3u && total <= frame_len) {
            rm_crc16_append(frame, total);
        }
    } else if (cmd == 0x0103u && payload_len >= 13u) {
        n = lt_find_id(lt, rm_get_be32(frame + RM_PROTO_V1_HEADER_LEN + 9u));
        if (n != NULL) {
            n->retries++;
            lt_store_result(lt, n);
        }
    }
    (void)rm_mutex_unlock(&lt->lock);
}

void protocol_link_test_step(rm_proto_link_test_t *lt, uint64_t now_ms)
{
    unsigned i;

    if (lt == NULL) {
        return;
    }
    (void)rm_mutex_lock(&lt->lock);
    lt->now_ms = now_ms;
    for (i = 0u; i < LT_NODE_COUNT; i++) {
        lt_node_t *n = &lt->nodes[i];
        uint32_t now;
        uint32_t j;

        if (!n->in_use || !n->active) {
            continue;
        }
        now = (uint32_t)now_ms;
        /*
         * Golden protocol_debug_process(): expire resend records older
         * than 2000 ms (counted as timeouts / lost replies), then send
         * the next probe while sent < test count, fewer than 50 replies
         * are outstanding and the probe interval elapsed.
         */
        j = 0u;
        while (j < n->out_count) {
            if ((uint32_t)(now - n->out_ts[j]) > LT_RESEND_EXPIRE_MS) {
                lt_remove_outstanding(n, n->out_seq[j]);
                n->timeouts++;
            } else {
                j++;
            }
        }
        if (n->sent < n->done_count &&
            n->out_count < LT_OUTSTANDING_LIMIT &&
            (uint32_t)(now - n->last_send_ms) > n->period_ms) {
            lt_send_probe(lt, n, now);
        }
        if (n->active && n->sent >= n->done_count &&
            n->out_count == 0u) {
            lt_mark_finished(lt, n);
        } else if (n->active) {
            lt_store_result(lt, n);
        }
    }
    (void)rm_mutex_unlock(&lt->lock);
}

uint32_t rm_proto_link_test_active_count(const rm_proto_link_test_t *lt)
{
    uint32_t count = 0u;
    unsigned i;

    if (lt == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&lt->lock);
    for (i = 0u; i < LT_NODE_COUNT; i++) {
        if (lt->nodes[i].in_use && lt->nodes[i].active) {
            count++;
        }
    }
    (void)rm_mutex_unlock((rm_mutex_t *)&lt->lock);
    return count;
}

uint32_t rm_proto_link_test_sent(const rm_proto_link_test_t *lt)
{
    uint32_t value;

    if (lt == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&lt->lock);
    value = lt->result.sent;
    (void)rm_mutex_unlock((rm_mutex_t *)&lt->lock);
    return value;
}

uint32_t rm_proto_link_test_recv(const rm_proto_link_test_t *lt)
{
    uint32_t value;

    if (lt == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&lt->lock);
    value = lt->result.recv;
    (void)rm_mutex_unlock((rm_mutex_t *)&lt->lock);
    return value;
}

uint32_t rm_proto_link_test_retries(const rm_proto_link_test_t *lt)
{
    uint32_t value;

    if (lt == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&lt->lock);
    value = lt->result.retries;
    (void)rm_mutex_unlock((rm_mutex_t *)&lt->lock);
    return value;
}

uint32_t rm_proto_link_test_out_of_order(const rm_proto_link_test_t *lt)
{
    uint32_t value;

    if (lt == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&lt->lock);
    value = lt->result.out_of_order;
    (void)rm_mutex_unlock((rm_mutex_t *)&lt->lock);
    return value;
}

uint32_t rm_proto_link_test_timeouts(const rm_proto_link_test_t *lt)
{
    uint32_t value;

    if (lt == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&lt->lock);
    value = lt->result.timeouts;
    (void)rm_mutex_unlock((rm_mutex_t *)&lt->lock);
    return value;
}

rm_proto_link_test_t *rm_proto_link_test_create(rm_proto_engine_t *engine)
{
    rm_proto_link_test_t *lt;

    if (engine == NULL) {
        return NULL;
    }
    lt = (rm_proto_link_test_t *)calloc(1u, sizeof(*lt));
    if (lt == NULL) {
        return NULL;
    }
    lt->engine = engine;
    if (rm_mutex_init(&lt->lock) != RM_OK) {
        free(lt);
        return NULL;
    }
    return lt;
}

void rm_proto_link_test_destroy(rm_proto_link_test_t *lt)
{
    if (lt == NULL) {
        return;
    }
    (void)rm_mutex_destroy(&lt->lock);
    free(lt);
}
