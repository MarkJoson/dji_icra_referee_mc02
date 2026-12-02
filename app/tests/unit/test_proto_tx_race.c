/*
 * RM MC02 v2 - concurrent tx scheduler / ACK removal stress test.
 *
 * Exercises the in_flight / refs / acked lifetime rules in
 * src/proto/tx_scheduler.c: producers enqueue retrying frames while an ACK
 * worker hammers rm_proto_tx_ack_remove() for the same (route_key, seq)
 * pairs and a drain worker keeps the send/resend lists moving.  Built with
 * -fsanitize=address,undefined in the host test configuration, so any
 * use-after-free or double-free in the node lifetime logic aborts.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/event_bus.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "rm/proto/link_test.h"

#include "../../src/proto/proto_internal.h"
#include "test_harness.h"

#define TX_RACE_COUNT 400u
#define TX_RACE_RETRY 3u
#define TX_RACE_INTERVAL_MS 4u

typedef struct race_ctx {
    rm_proto_engine_t *engine;
    volatile uint32_t done_ok;
    volatile uint32_t done_fail;
    volatile uint32_t acks;
} race_ctx_t;

static void race_done(void *user, int delivered)
{
    race_ctx_t *ctx = (race_ctx_t *)user;

    if (delivered) {
        (void)__atomic_add_fetch(&ctx->done_ok, 1u, __ATOMIC_RELAXED);
    } else {
        (void)__atomic_add_fetch(&ctx->done_fail, 1u, __ATOMIC_RELAXED);
    }
}

static void race_ack(void *user)
{
    race_ctx_t *ctx = (race_ctx_t *)user;

    (void)__atomic_add_fetch(&ctx->acks, 1u, __ATOMIC_RELAXED);
}

static uint32_t race_route_key(uint32_t index)
{
    return 0x0e000000u | (index << 16);
}

static int enqueue_one(race_ctx_t *ctx, uint32_t index)
{
    rm_proto_frame_params_t params;
    rm_proto_sendcfg_t cfg;
    uint8_t wire[64];
    size_t len = 0u;
    uint8_t *frame;
    uint16_t seq = (uint16_t)index;

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = seq;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0x80u;
    params.receiver_module_type = 0u;
    params.sender_module_type = 0x80u;
    params.cmd_id = 0x0080u;
    params.payload = &index;
    params.payload_len = sizeof(index);
    if (rm_proto_frame_encode(&params, wire, sizeof(wire), &len) != RM_OK) {
        return -1;
    }
    frame = (uint8_t *)malloc(len);
    if (frame == NULL) {
        return -1;
    }
    memcpy(frame, wire, len);

    memset(&cfg, 0, sizeof(cfg));
    cfg.done_cb = race_done;
    cfg.ack_cb = race_ack;
    cfg.user = ctx;
    return rm_proto_tx_enqueue(ctx->engine, RM_PROTO_PORT_UART1, frame, len,
                               race_route_key(index), seq, 7u,
                               TX_RACE_RETRY, TX_RACE_INTERVAL_MS, NULL,
                               &cfg) == RM_OK
               ? 0
               : -1;
}

static void *race_producer(void *arg)
{
    race_ctx_t *ctx = (race_ctx_t *)arg;
    uint32_t i;

    for (i = 0u; i < TX_RACE_COUNT; i++) {
        (void)enqueue_one(ctx, i);
        if ((i & 7u) == 0u) {
            rm_sleep_ms(1u);
        }
    }
    return NULL;
}

static void *race_acker(void *arg)
{
    race_ctx_t *ctx = (race_ctx_t *)arg;
    unsigned pass;

    for (pass = 0u; pass < 6u; pass++) {
        uint32_t i;

        for (i = 0u; i < TX_RACE_COUNT; i++) {
            /* May fire before enqueue, mid-send, or after a retransmit. */
            rm_proto_tx_ack_remove(ctx->engine, race_route_key(i),
                                   (uint16_t)i);
        }
        rm_sleep_ms(2u);
    }
    return NULL;
}

static void *race_flusher(void *arg)
{
    race_ctx_t *ctx = (race_ctx_t *)arg;
    unsigned i;

    for (i = 0u; i < 40u; i++) {
        rm_proto_tx_flush_all(ctx->engine);
        rm_sleep_ms(2u);
    }
    return NULL;
}

static void test_tx_ack_retry_race(void)
{
    race_ctx_t ctx;
    rm_hal_t *hal;
    rm_proto_engine_cfg_t cfg;
    rm_thread_t producer;
    rm_thread_t acker;
    rm_thread_t flusher;
    uint64_t deadline;

    memset(&ctx, 0, sizeof(ctx));
    hal = rm_hal_create();
    TEST_ASSERT(hal != NULL);
    rm_hal_mock_reset(hal);
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = hal;
    cfg.robot_type = 0xffu;
    cfg.robot_id = 0xffu;
    cfg.module_type = 1u;
    ctx.engine = rm_proto_engine_create(&cfg);
    TEST_ASSERT(ctx.engine != NULL);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(ctx.engine), RM_OK);

    TEST_ASSERT_EQ_INT(rm_thread_start(&producer, race_producer, &ctx,
                                       "tx_prod"),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_thread_start(&acker, race_acker, &ctx, "tx_ack"),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_thread_start(&flusher, race_flusher, &ctx,
                                       "tx_flush"),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_thread_join(&producer, NULL), RM_OK);
    TEST_ASSERT_EQ_INT(rm_thread_join(&acker, NULL), RM_OK);
    TEST_ASSERT_EQ_INT(rm_thread_join(&flusher, NULL), RM_OK);

    /* Let retries and reclamation finish under ASan. */
    deadline = rm_now_ms() + 3000u;
    while (rm_now_ms() < deadline) {
        rm_sleep_ms(10u);
    }
    (void)rm_proto_engine_stop(ctx.engine);
    rm_proto_engine_destroy(ctx.engine);
    rm_hal_destroy(hal);

    /* The ACK worker must have matched at least some in-flight nodes. */
    TEST_ASSERT(ctx.acks > 0u);
    TEST_ASSERT(ctx.acks <= TX_RACE_COUNT);
    TEST_ASSERT(ctx.done_ok + ctx.done_fail <= TX_RACE_COUNT);
}

/*
 * P0-1: USB handle lifetime.  A writer hammers the USB transport while
 * the rx thread's recovery path repeatedly closes/frees and reopens it
 * (sometimes failing the reopen).  usb_io_mutex must keep the handle
 * alive for the writer; ASan turns any unsynchronised free into an
 * immediate abort.
 */
typedef struct usb_race_ctx {
    rm_proto_engine_t *engine;
    rm_hal_t *hal;
    volatile int stop;
    volatile unsigned writes;
    volatile unsigned fd_queries;
} usb_race_ctx_t;

static void *usb_race_writer(void *arg)
{
    usb_race_ctx_t *ctx = (usb_race_ctx_t *)arg;
    uint8_t payload[64];

    memset(payload, 0x5a, sizeof(payload));
    while (!ctx->stop) {
        (void)rm_proto_transmit_raw(ctx->engine, RM_PROTO_PORT_USB,
                                    payload, sizeof(payload), 0u, 0x80u,
                                    0u);
        (void)rm_proto_engine_port_fd(ctx->engine, RM_PROTO_PORT_USB);
        ctx->writes++;
        ctx->fd_queries++;
    }
    return NULL;
}

static void test_usb_handle_recovery_race(void)
{
    usb_race_ctx_t ctx;
    rm_proto_engine_cfg_t cfg;
    rm_thread_t writer;
    uint64_t deadline;
    unsigned i;

    memset(&ctx, 0, sizeof(ctx));
    ctx.hal = rm_hal_create();
    TEST_ASSERT(ctx.hal != NULL);
    rm_hal_mock_reset(ctx.hal);
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = ctx.hal;
    cfg.robot_type = 1u;
    cfg.robot_id = 1u;
    cfg.module_type = 1u;
    ctx.engine = rm_proto_engine_create(&cfg);
    TEST_ASSERT(ctx.engine != NULL);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(ctx.engine), RM_OK);

    TEST_ASSERT_EQ_INT(rm_thread_start(&writer, usb_race_writer, &ctx,
                                       "usb_race"),
                       RM_OK);
    deadline = rm_now_ms() + 800u;
    i = 0u;
    while (rm_now_ms() < deadline) {
        /* Force close+reopen of the handle; every few attempts let the
         * reopen fail so the writer also observes a NULL handle. */
        rm_hal_mock_usb_set_open_fail(ctx.hal, (i % 7u) == 0u ? 1 : 0);
        rm_proto_engine_set_usb_reset_pending(ctx.engine, 1);
        rm_sleep_ms(1u);
        i++;
    }
    ctx.stop = 1;
    TEST_ASSERT_EQ_INT(rm_thread_join(&writer, NULL), RM_OK);
    rm_hal_mock_usb_set_open_fail(ctx.hal, 0);
    rm_proto_engine_set_usb_reset_pending(ctx.engine, 1);
    deadline = rm_now_ms() + 500u;
    while (rm_proto_engine_usb_reset_pending(ctx.engine) != 0 &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(5u);
    }
    TEST_ASSERT_EQ_INT(rm_proto_engine_usb_reset_pending(ctx.engine), 0);
    TEST_ASSERT(ctx.writes > 0u);
    TEST_ASSERT(ctx.fd_queries > 0u);
    TEST_ASSERT(rm_hal_mock_usb_reset_count(ctx.hal) > 0u);

    (void)rm_proto_engine_stop(ctx.engine);
    rm_proto_engine_destroy(ctx.engine);
    rm_hal_destroy(ctx.hal);
}

/*
 * Batch 4B: the engine tx thread mutates the link-test result record while
 * consumers snapshot it.  All reads must go through the mutex-protected
 * copy; ASan/UBSan abort on any torn lifetime bug.
 */
typedef struct lt_snap_ctx {
    rm_proto_link_test_t *lt;
    volatile int stop;
    volatile uint32_t reads;
    volatile uint32_t starts;
    volatile uint32_t bad;
} lt_snap_ctx_t;

static void *lt_snap_writer(void *arg)
{
    lt_snap_ctx_t *ctx = (lt_snap_ctx_t *)arg;
    uint32_t i = 0u;

    while (!ctx->stop) {
        void *handle = protocol_link_test_start(ctx->lt, 0x05510000u, 100u,
                                                4u, 0u, 1u);

        if (handle != NULL) {
            ctx->starts++;
            protocol_link_test_step(ctx->lt, rm_now_ms() + i);
            protocol_link_test_step(ctx->lt, rm_now_ms() + i + 1u);
            protocol_link_test_relase(ctx->lt, handle);
        }
        i += 10u;
        if ((i & 0x3fu) == 0u) {
            rm_sleep_ms(1u);
        }
    }
    return NULL;
}

static void *lt_snap_reader(void *arg)
{
    lt_snap_ctx_t *ctx = (lt_snap_ctx_t *)arg;

    while (!ctx->stop) {
        rm_proto_link_test_results_t snap;

        if (rm_proto_link_test_get_results_copy(ctx->lt, &snap) != RM_OK ||
            snap.sent < snap.recv || snap.lost_total > 0x100u) {
            ctx->bad++;
        }
        ctx->reads++;
    }
    return NULL;
}

static void test_link_test_snapshot_race(void)
{
    lt_snap_ctx_t ctx;
    rm_hal_t *hal;
    rm_proto_engine_cfg_t cfg;
    rm_thread_t writer;
    rm_thread_t reader;
    uint64_t deadline;

    memset(&ctx, 0, sizeof(ctx));
    hal = rm_hal_create();
    TEST_ASSERT(hal != NULL);
    rm_hal_mock_reset(hal);
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = hal;
    cfg.robot_type = 0xffu;
    cfg.robot_id = 0xffu;
    cfg.module_type = 1u;
    {
        rm_proto_engine_t *engine = rm_proto_engine_create(&cfg);

        TEST_ASSERT(engine != NULL);
        TEST_ASSERT_EQ_INT(rm_proto_engine_start(engine), RM_OK);
        ctx.lt = rm_proto_link_test_create(engine);
        TEST_ASSERT(ctx.lt != NULL);

        TEST_ASSERT_EQ_INT(rm_thread_start(&writer, lt_snap_writer, &ctx,
                                           "lt_wr"),
                           RM_OK);
        TEST_ASSERT_EQ_INT(rm_thread_start(&reader, lt_snap_reader, &ctx,
                                           "lt_rd"),
                           RM_OK);
        deadline = rm_now_ms() + 400u;
        while (rm_now_ms() < deadline) {
            rm_sleep_ms(5u);
        }
        ctx.stop = 1;
        TEST_ASSERT_EQ_INT(rm_thread_join(&writer, NULL), RM_OK);
        TEST_ASSERT_EQ_INT(rm_thread_join(&reader, NULL), RM_OK);
        TEST_ASSERT(ctx.reads > 0u);
        TEST_ASSERT(ctx.starts > 0u);
        TEST_ASSERT_EQ_U64(ctx.bad, 0u);

        rm_proto_link_test_destroy(ctx.lt);
        (void)rm_proto_engine_stop(engine);
        rm_proto_engine_destroy(engine);
    }
    rm_hal_destroy(hal);
}

int main(void)
{
    RUN_TEST(test_tx_ack_retry_race);
    RUN_TEST(test_usb_handle_recovery_race);
    RUN_TEST(test_link_test_snapshot_race);
    return rm_test_summary("test_proto_tx_race");
}
