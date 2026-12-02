/*
 * RM MC02 v2 - protocol-level link test (commands 0x0103..0x0106).
 *
 * Golden reference: cluster_03_protocol_core.c
 *   protocol_link_test_start()       0x0043aa90
 *   protocol_link_test_pack_handle() 0x0043ae88
 *   protocol_link_test_get_results() 0x0043adcc
 *   protocol_link_test_relase()      0x0043adec
 *   protocol_link_test_resend_flush_hook() 0x0043b144
 *
 * A test node sends `send_count` 0x0103 probes addressed to `robot_addr`
 * every `period` ms.  The peer answers each probe with a 0x0104 echo; the
 * node records the round-trip delay and the number of lost replies.  When
 * the test window closes the 0x50-byte result record is published through
 * protocol_link_test_get_results().  Commands 0x0105/0x0106 are the
 * stateless echo pair (three retransmissions, 500 ms period).
 *
 * The manager is owned by the protocol engine and driven from the engine
 * tx thread; it is exposed here so the autotest service can start a test
 * from the protocol_auto case.
 */
#ifndef RM_PROTO_LINK_TEST_H
#define RM_PROTO_LINK_TEST_H

#include <stddef.h>
#include <stdint.h>

#include "rm/proto/engine.h"
#include "rm/proto/frame.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_PROTO_LINK_TEST_RESULT_SIZE 0x50u
#define RM_PROTO_LINK_TEST_MAX_NODES 4u

/*
 * Golden result record snapshot (0x50 bytes).  The golden autotest
 * completion check is "sent == configured test count and no reply is
 * still outstanding".  `lost_total` is the number of probes whose echo
 * has not arrived yet (node +0x3c in the golden record).
 */
typedef struct rm_proto_link_test_results {
    uint32_t id;           /* 0x00 test id                         */
    uint32_t target;       /* 0x04 route word                      */
    uint32_t send_count;   /* 0x08 probes requested                */
    uint32_t period_ms;    /* 0x0c probe interval                  */
    uint32_t timeout_ms;   /* 0x10 final completion grace          */
    uint32_t resend_limit; /* 0x14 retransmission limit            */
    uint32_t sent;         /* 0x18 probes transmitted              */
    uint32_t recv;         /* 0x1c echoes received                 */
    uint32_t lost;         /* 0x20 sent - recv                     */
    uint32_t status_code;  /* 0x24 0 = pass when finished          */
    uint32_t retries;      /* 0x28 retransmissions                 */
    float avg_delay_ms;    /* 0x2c                                 */
    uint32_t max_delay_ms; /* 0x30                                 */
    uint32_t min_delay_ms; /* 0x34                                 */
    uint32_t active;       /* 0x38 still running                   */
    uint32_t lost_total;   /* 0x3c outstanding (unanswered) echoes */
    uint32_t out_of_order; /* 0x40 unmatched/duplicate echoes      */
    uint32_t timeouts;     /* 0x44 resend entries expired (>2 s)   */
    uint32_t aux_sum;      /* 0x48 sum of reply payload[0] bytes   */
} rm_proto_link_test_results_t;

typedef struct rm_proto_link_test rm_proto_link_test_t;

rm_proto_link_test_t *rm_proto_link_test_create(rm_proto_engine_t *engine);
void rm_proto_link_test_destroy(rm_proto_link_test_t *lt);

/*
 * protocol_link_test_start(): returns an opaque handle or NULL when the
 * node table is full.  robot_addr packs
 *   bits 31..24 receiver robot type
 *   bits 23..16 receiver module type
 *   bits 15..0  test target id (also the reply match key)
 *
 * Golden protocol_link_test_start() ABI:
 *   a1 = probe payload length (<= 0x100, clamped; the wire 0x0103 body
 *        is payload_len + 0x0e bytes),
 *   a2 = probe count (NOT clamped to 256),
 *   a3 = probe period in ms,
 *   a4 = retransmission limit (clamped to 5).
 */
void *protocol_link_test_start(rm_proto_link_test_t *lt, uint32_t robot_addr,
                               uint32_t payload_len, uint32_t send_count,
                               uint32_t period, uint8_t resend_limit);

/*
 * protocol_link_test_pack_handle(): consume a received 0x0103..0x0106
 * frame.  `pkt` is the canonical internal frame (header + payload).
 */
void protocol_link_test_pack_handle(rm_proto_link_test_t *lt,
                                    const rm_proto_frame_t *frame,
                                    const uint8_t *pkt, size_t len);

/* protocol_link_test_get_results(): copy the most recent 0x50-byte record. */
void protocol_link_test_get_results(const rm_proto_link_test_t *lt,
                                    void *dst);
/*
 * Snapshot under the manager mutex.  The writer runs on the engine tx
 * thread, so consumers (autotest) must use this entry point instead of
 * copying the record non-atomically.  Returns RM_OK.
 */
rm_err_t rm_proto_link_test_get_results_copy(const rm_proto_link_test_t *lt,
                                             void *dst);
void protocol_link_test_relase(rm_proto_link_test_t *lt, void *handle);
/*
 * Golden protocol_link_test_resend_flush_hook(): for a retransmitted
 * 0x0104 echo, copy the 1-based retransmission attempt index into
 * payload[0]; for 0x0103, bump the matching test's retry counter.
 */
void protocol_link_test_resend_flush_hook(rm_proto_link_test_t *lt,
                                          uint8_t *frame, size_t frame_len,
                                          uint8_t attempt);

/* Engine tx-thread tick (also callable by deterministic tests). */
void protocol_link_test_step(rm_proto_link_test_t *lt, uint64_t now_ms);

/* Diagnostics (all take the manager mutex before reading). */
uint32_t rm_proto_link_test_active_count(const rm_proto_link_test_t *lt);
uint32_t rm_proto_link_test_sent(const rm_proto_link_test_t *lt);
uint32_t rm_proto_link_test_recv(const rm_proto_link_test_t *lt);
uint32_t rm_proto_link_test_retries(const rm_proto_link_test_t *lt);
uint32_t rm_proto_link_test_out_of_order(const rm_proto_link_test_t *lt);
uint32_t rm_proto_link_test_timeouts(const rm_proto_link_test_t *lt);

#ifdef __cplusplus
}
#endif

#endif /* RM_PROTO_LINK_TEST_H */
