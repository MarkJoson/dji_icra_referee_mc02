/*
 * RM MC02 v2 - event bus tests, including multithreaded stress.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>

#include "rm/core/event_bus.h"
#include "rm/osal/osal.h"
#include "test_harness.h"

static uint64_t wall_us(void)
{
    struct timeval tv;

    (void)gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000000u + (uint64_t)tv.tv_usec;
}

#define STRESS_TOPIC 0x1234u
#define CHURN_TOPIC 0x5678u
#define STRESS_PUBLISHERS 4u
#define STRESS_PER_PUBLISHER 2000u
#define STRESS_TOTAL (STRESS_PUBLISHERS * STRESS_PER_PUBLISHER)

typedef struct stress_event {
    uint32_t seq;
    uint32_t publisher;
} stress_event_t;

typedef struct stress_ctx {
    rm_event_bus_t *bus;
    rm_event_sub_t *sub;
    uint32_t publisher;
} stress_ctx_t;

static void *stress_publisher(void *arg)
{
    stress_ctx_t *ctx = (stress_ctx_t *)arg;
    uint32_t seq;

    for (seq = 0; seq < STRESS_PER_PUBLISHER; seq++) {
        stress_event_t event;

        event.seq = seq;
        event.publisher = ctx->publisher;
        (void)rm_event_bus_publish(ctx->bus, STRESS_TOPIC, &event,
                                   sizeof(event));
    }
    return NULL;
}

static void test_event_bus_basic(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_sub_t *sub = NULL;
    uint32_t values[3] = {11u, 22u, 33u};
    uint32_t out = 0;
    size_t len = 0;
    unsigned i;

    TEST_ASSERT(bus != NULL);
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(bus, 7u, sizeof(uint32_t),
                                              4u, NULL, NULL, &sub),
                       RM_OK);
    TEST_ASSERT(sub != NULL);
    TEST_ASSERT_EQ_U64(rm_event_bus_topic(sub), 7u);
    TEST_ASSERT_EQ_U64(rm_event_bus_payload_size(sub), sizeof(uint32_t));
    TEST_ASSERT_EQ_INT(rm_event_bus_is_active(sub), 1);

    for (i = 0; i < 3u; i++) {
        TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 7u, &values[i],
                                                sizeof(uint32_t)),
                           1u);
    }
    TEST_ASSERT_EQ_U64(rm_event_bus_pending(sub), 3u);
    TEST_ASSERT_EQ_U64(rm_event_bus_dropped(sub), 0u);

    for (i = 0; i < 3u; i++) {
        TEST_ASSERT_EQ_INT(rm_event_bus_dispatch(sub, &out, sizeof(out),
                                                 &len, 0u),
                           RM_OK);
        TEST_ASSERT_EQ_U64(rm_event_bus_payload_size(sub), len);
        TEST_ASSERT_EQ_U64(out, values[i]);
    }
    TEST_ASSERT_EQ_INT(rm_event_bus_dispatch(sub, &out, sizeof(out), &len,
                                             0u),
                       RM_ERR_AGAIN);

    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(sub), RM_OK);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 7u, &values[0],
                                            sizeof(uint32_t)),
                       0u);
    rm_event_bus_destroy(bus);
}

static void test_event_bus_overflow_and_copy(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_sub_t *short_sub = NULL;
    rm_event_sub_t *long_sub = NULL;
    uint8_t payload[8] = {1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u};
    uint8_t out[8];
    size_t len = 0;
    unsigned i;

    TEST_ASSERT(bus != NULL);
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(bus, 1u, 4u, 2u, NULL, NULL,
                                              &short_sub),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(bus, 1u, 8u, 2u, NULL, NULL,
                                              &long_sub),
                       RM_OK);

    /* Payload size mismatch: only the matching subscriber enqueues. */
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 1u, payload, 4u), 1u);
    TEST_ASSERT_EQ_U64(rm_event_bus_pending(short_sub), 1u);
    TEST_ASSERT_EQ_U64(rm_event_bus_pending(long_sub), 0u);
    TEST_ASSERT_EQ_U64(rm_event_bus_dropped(long_sub), 1u);

    /* Queue depth overflow drops new events. */
    for (i = 0; i < 5u; i++) {
        (void)rm_event_bus_publish(bus, 1u, payload, 4u);
    }
    TEST_ASSERT_EQ_U64(rm_event_bus_pending(short_sub), 2u);
    TEST_ASSERT_EQ_U64(rm_event_bus_dropped(short_sub), 4u);

    /* Copy semantics: mutating the source does not affect queued events. */
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 1u, payload, 8u), 1u);
    memset(payload, 0xff, sizeof(payload));
    TEST_ASSERT_EQ_INT(rm_event_bus_dispatch(long_sub, out, sizeof(out),
                                             &len, 0u),
                       RM_OK);
    TEST_ASSERT_EQ_U64(len, 8u);
    TEST_ASSERT_MEM_EQ(out, "\x01\x02\x03\x04\x05\x06\x07\x08", 8u);

    /* Truncated copy is reported with the real payload length. */
    TEST_ASSERT_EQ_INT(rm_event_bus_dispatch(short_sub, out, 2u, &len, 0u),
                       RM_OK);
    TEST_ASSERT_EQ_U64(len, 4u);
    TEST_ASSERT_MEM_EQ(out, "\x01\x02", 2u);

    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(short_sub), RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(long_sub), RM_OK);
    rm_event_bus_destroy(bus);
}

static int g_callback_count;
static uint32_t g_callback_last;

static void event_callback(rm_event_sub_t *sub, uint32_t topic,
                           const void *payload, size_t len, void *user)
{
    uint32_t value = 0u;

    (void)sub;
    (void)user;
    TEST_ASSERT_EQ_U64(topic, 42u);
    TEST_ASSERT_EQ_U64(len, sizeof(uint32_t));
    memcpy(&value, payload, sizeof(value));
    g_callback_last = value;
    g_callback_count++;
}

static void test_event_bus_callback_and_timeout(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_sub_t *sub = NULL;
    uint32_t value = 99u;
    uint64_t start;
    uint64_t elapsed;

    TEST_ASSERT(bus != NULL);
    g_callback_count = 0;
    g_callback_last = 0u;
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(bus, 42u, sizeof(uint32_t),
                                              4u, event_callback, NULL,
                                              &sub),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 42u, &value,
                                            sizeof(value)),
                       1u);
    TEST_ASSERT_EQ_INT(rm_event_bus_dispatch(sub, NULL, 0u, NULL, 0u),
                       RM_OK);
    TEST_ASSERT_EQ_INT(g_callback_count, 1);
    TEST_ASSERT_EQ_U64(g_callback_last, 99u);

    start = rm_now_ms();
    TEST_ASSERT_EQ_INT(rm_event_bus_dispatch(sub, NULL, 0u, NULL, 50u),
                       RM_ERR_AGAIN);
    elapsed = rm_now_ms() - start;
    TEST_ASSERT_MSG(elapsed >= 40u, "timed wait returned too early");
    TEST_ASSERT_MSG(elapsed < 2000u, "timed wait returned too late");

    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(sub), RM_OK);
    rm_event_bus_destroy(bus);
}

typedef struct forever_ctx {
    rm_event_bus_t *bus;
} forever_ctx_t;

static void *forever_publisher(void *arg)
{
    forever_ctx_t *ctx = (forever_ctx_t *)arg;
    uint32_t value = 0xbeefu;

    rm_sleep_ms(30u);
    (void)rm_event_bus_publish(ctx->bus, 5u, &value, sizeof(value));
    return NULL;
}

static void test_event_bus_blocking_dispatch(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_sub_t *sub = NULL;
    forever_ctx_t ctx;
    rm_thread_t thread;
    uint32_t out = 0u;
    size_t len = 0u;

    TEST_ASSERT(bus != NULL);
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(bus, 5u, sizeof(uint32_t),
                                              2u, NULL, NULL, &sub),
                       RM_OK);
    ctx.bus = bus;
    TEST_ASSERT_EQ_INT(rm_thread_start(&thread, forever_publisher, &ctx,
                                       "publisher"),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_bus_dispatch(sub, &out, sizeof(out), &len,
                                             RM_EVENT_WAIT_FOREVER),
                       RM_OK);
    TEST_ASSERT_EQ_U64(out, 0xbeefu);
    TEST_ASSERT_EQ_INT(rm_thread_join(&thread, NULL), RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(sub), RM_OK);
    rm_event_bus_destroy(bus);
}

static void test_event_bus_concurrent(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_sub_t *sub = NULL;
    stress_ctx_t contexts[STRESS_PUBLISHERS];
    rm_thread_t threads[STRESS_PUBLISHERS];
    uint32_t next_expected[STRESS_PUBLISHERS];
    unsigned received = 0;
    uint64_t deadline;
    unsigned i;

    TEST_ASSERT(bus != NULL);
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(bus, STRESS_TOPIC,
                                              sizeof(stress_event_t),
                                              STRESS_TOTAL, NULL, NULL,
                                              &sub),
                       RM_OK);
    memset(next_expected, 0, sizeof(next_expected));
    for (i = 0; i < STRESS_PUBLISHERS; i++) {
        contexts[i].bus = bus;
        contexts[i].sub = sub;
        contexts[i].publisher = i;
        TEST_ASSERT_EQ_INT(rm_thread_start(&threads[i], stress_publisher,
                                           &contexts[i], "eb_pub"),
                           RM_OK);
    }

    deadline = rm_now_ms() + 15000u;
    while (received < STRESS_TOTAL && rm_now_ms() < deadline) {
        stress_event_t event;
        size_t len = 0u;

        if (rm_event_bus_dispatch(sub, &event, sizeof(event), &len, 100u) !=
            RM_OK) {
            continue;
        }
        TEST_ASSERT_EQ_U64(len, sizeof(event));
        TEST_ASSERT(event.publisher < STRESS_PUBLISHERS);
        if (event.publisher < STRESS_PUBLISHERS) {
            TEST_ASSERT_EQ_U64(event.seq, next_expected[event.publisher]);
            next_expected[event.publisher]++;
        }
        received++;
    }
    for (i = 0; i < STRESS_PUBLISHERS; i++) {
        TEST_ASSERT_EQ_INT(rm_thread_join(&threads[i], NULL), RM_OK);
    }
    TEST_ASSERT_EQ_U64(received, STRESS_TOTAL);
    TEST_ASSERT_EQ_U64(rm_event_bus_pending(sub), 0u);
    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(sub), RM_OK);
    rm_event_bus_destroy(bus);
}

typedef struct churn_ctx {
    rm_event_bus_t *bus;
    int running;
} churn_ctx_t;

static void *churn_thread(void *arg)
{
    churn_ctx_t *ctx = (churn_ctx_t *)arg;
    unsigned i;

    for (i = 0; i < 500u; i++) {
        rm_event_sub_t *sub = NULL;
        uint32_t value = i;

        if (rm_event_bus_subscribe(ctx->bus, CHURN_TOPIC, sizeof(uint32_t),
                                   4u, NULL, NULL, &sub) == RM_OK) {
            (void)rm_event_bus_publish(ctx->bus, CHURN_TOPIC, &value,
                                       sizeof(value));
            (void)rm_event_bus_unsubscribe(sub);
        }
    }
    ctx->running = 0;
    return NULL;
}

static void *churn_publisher(void *arg)
{
    churn_ctx_t *ctx = (churn_ctx_t *)arg;
    unsigned i;

    for (i = 0; i < 4000u; i++) {
        uint32_t value = i;

        (void)rm_event_bus_publish(ctx->bus, CHURN_TOPIC, &value,
                                   sizeof(value));
    }
    return NULL;
}

static void test_event_bus_subscribe_unsubscribe_stress(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    churn_ctx_t ctx;
    rm_thread_t churn;
    rm_thread_t publishers[2];
    unsigned i;

    TEST_ASSERT(bus != NULL);
    ctx.bus = bus;
    ctx.running = 1;
    TEST_ASSERT_EQ_INT(rm_thread_start(&churn, churn_thread, &ctx, "churn"),
                       RM_OK);
    for (i = 0; i < 2u; i++) {
        TEST_ASSERT_EQ_INT(rm_thread_start(&publishers[i], churn_publisher,
                                           &ctx, "churn_pub"),
                           RM_OK);
    }
    TEST_ASSERT_EQ_INT(rm_thread_join(&churn, NULL), RM_OK);
    for (i = 0; i < 2u; i++) {
        TEST_ASSERT_EQ_INT(rm_thread_join(&publishers[i], NULL), RM_OK);
    }
    TEST_ASSERT_EQ_INT(ctx.running, 0);
    rm_event_bus_destroy(bus);
}


/* ------------------------------------------------------------------ */
/* Multi-topic inbox                                                    */
/* ------------------------------------------------------------------ */

typedef struct inbox_probe {
    unsigned hits;
    uint32_t last_topic;
    uint32_t last_value;
    size_t last_len;
} inbox_probe_t;

static void inbox_probe_cb(rm_event_inbox_t *inbox, uint32_t topic,
                           const void *payload, size_t len, void *user)
{
    inbox_probe_t *probe = (inbox_probe_t *)user;
    uint32_t value = 0u;

    (void)inbox;
    if (len >= sizeof(value)) {
        memcpy(&value, payload, sizeof(value));
    }
    probe->hits++;
    probe->last_topic = topic;
    probe->last_value = value;
    probe->last_len = len;
}

static void test_event_inbox_multi_topic(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_inbox_t *inbox;
    inbox_probe_t probe_a;
    inbox_probe_t probe_b;
    uint32_t four = 0x1111u;
    uint8_t eight[8] = {1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u};
    unsigned i;

    TEST_ASSERT(bus != NULL);
    inbox = rm_event_inbox_create(bus, 8u, 8u);
    TEST_ASSERT(inbox != NULL);
    memset(&probe_a, 0, sizeof(probe_a));
    memset(&probe_b, 0, sizeof(probe_b));
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach(inbox, 10u, 4u, inbox_probe_cb,
                                             &probe_a),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach(inbox, 20u, 8u, inbox_probe_cb,
                                             &probe_b),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_inbox_is_attached(inbox, 10u), 1);
    TEST_ASSERT_EQ_INT(rm_event_inbox_is_attached(inbox, 30u), 0);

    /* Publishing a topic with no attachment is not delivered. */
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 30u, &four, 4u), 0u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_pending(inbox), 0u);

    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 10u, &four, 4u), 1u);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 10u, &four, 4u), 1u);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 20u, eight, 8u), 1u);
    /* Wrong length for the attached topic is dropped. */
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 20u, eight, 4u), 0u);

    TEST_ASSERT_EQ_U64(rm_event_inbox_pending(inbox), 3u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_drain(inbox, 8u, 0u), 3u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_pending(inbox), 0u);
    TEST_ASSERT_EQ_INT(probe_a.hits, 2);
    TEST_ASSERT_EQ_U64(probe_a.last_topic, 10u);
    TEST_ASSERT_EQ_U64(probe_a.last_value, 0x1111u);
    TEST_ASSERT_EQ_INT(probe_b.hits, 1);
    TEST_ASSERT_EQ_U64(probe_b.last_topic, 20u);
    TEST_ASSERT_EQ_U64(probe_b.last_len, 8u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_dropped(inbox), 1u);

    /* Detach stops delivery. */
    TEST_ASSERT_EQ_INT(rm_event_inbox_detach(inbox, 10u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_inbox_is_attached(inbox, 10u), 0);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 10u, &four, 4u), 0u);
    TEST_ASSERT_EQ_INT(rm_event_inbox_detach(inbox, 10u), RM_ERR_NOENT);

    for (i = 0; i < 2u; i++) {
        (void)rm_event_bus_publish(bus, 20u, eight, 8u);
    }
    rm_event_inbox_destroy(inbox);
    rm_event_bus_destroy(bus);
}

static void test_event_inbox_drop_and_blocking(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_inbox_t *inbox;
    inbox_probe_t probe;
    forever_ctx_t ctx;
    rm_thread_t thread;
    uint32_t one = 1u;
    uint32_t two = 2u;
    uint32_t three = 3u;
    uint64_t start;
    uint64_t elapsed;
    unsigned i;

    TEST_ASSERT(bus != NULL);
    inbox = rm_event_inbox_create(bus, 2u, 4u);
    TEST_ASSERT(inbox != NULL);
    memset(&probe, 0, sizeof(probe));
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach(inbox, 5u, 4u, inbox_probe_cb,
                                             &probe),
                       RM_OK);

    for (i = 0; i < 5u; i++) {
        (void)rm_event_bus_publish(bus, 5u, &one, 4u);
    }
    TEST_ASSERT_EQ_U64(rm_event_inbox_pending(inbox), 2u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_dropped(inbox), 3u);
    /* Non-blocking drain of an empty inbox returns 0 after a drain. */
    TEST_ASSERT_EQ_U64(rm_event_inbox_drain(inbox, 8u, 0u), 2u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_drain(inbox, 8u, 0u), 0u);

    /* Timed wait without events. */
    start = rm_now_ms();
    TEST_ASSERT_EQ_U64(rm_event_inbox_drain(inbox, 1u, 40u), 0u);
    elapsed = rm_now_ms() - start;
    TEST_ASSERT_MSG(elapsed >= 30u, "inbox timed wait returned too early");

    /* Blocking drain: a publisher thread wakes the consumer. */
    ctx.bus = bus;
    TEST_ASSERT_EQ_INT(rm_thread_start(&thread, forever_publisher, &ctx,
                                       "inbox_pub"),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_event_inbox_drain(inbox, 1u,
                                            RM_EVENT_WAIT_FOREVER),
                       1u);
    TEST_ASSERT_EQ_INT(probe.hits, 3);
    TEST_ASSERT_EQ_U64(probe.last_value, 0xbeefu);
    TEST_ASSERT_EQ_INT(rm_thread_join(&thread, NULL), RM_OK);

    rm_event_inbox_destroy(inbox);
    rm_event_bus_destroy(bus);
    (void)two;
    (void)three;
}

typedef struct inbox_stress_ctx {
    rm_event_bus_t *bus;
    uint32_t publisher;
} inbox_stress_ctx_t;

static void *inbox_stress_publisher(void *arg)
{
    inbox_stress_ctx_t *ctx = (inbox_stress_ctx_t *)arg;
    uint32_t seq;

    for (seq = 0; seq < STRESS_PER_PUBLISHER; seq++) {
        stress_event_t event;

        event.seq = seq;
        event.publisher = ctx->publisher;
        (void)rm_event_bus_publish(ctx->bus, STRESS_TOPIC, &event,
                                   sizeof(event));
    }
    return NULL;
}

static void test_event_inbox_concurrent(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_inbox_t *inbox;
    inbox_stress_ctx_t contexts[STRESS_PUBLISHERS];
    rm_thread_t threads[STRESS_PUBLISHERS];
    inbox_probe_t probe;
    uint32_t next_expected[STRESS_PUBLISHERS];
    unsigned received = 0;
    uint64_t deadline;
    unsigned i;

    TEST_ASSERT(bus != NULL);
    inbox = rm_event_inbox_create(bus, STRESS_TOTAL, sizeof(stress_event_t));
    TEST_ASSERT(inbox != NULL);
    memset(&probe, 0, sizeof(probe));
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach(inbox, STRESS_TOPIC,
                                             sizeof(stress_event_t),
                                             NULL, NULL),
                       RM_OK);
    memset(next_expected, 0, sizeof(next_expected));
    for (i = 0; i < STRESS_PUBLISHERS; i++) {
        contexts[i].bus = bus;
        contexts[i].publisher = i;
        TEST_ASSERT_EQ_INT(rm_thread_start(&threads[i],
                                           inbox_stress_publisher,
                                           &contexts[i], "inbox_pub"),
                           RM_OK);
    }
    deadline = rm_now_ms() + 15000u;
    while (received < STRESS_TOTAL && rm_now_ms() < deadline) {
        size_t drained = rm_event_inbox_drain(inbox, 32u, 20u);

        if (drained == 0u) {
            continue;
        }
        received += (unsigned)drained;
    }
    for (i = 0; i < STRESS_PUBLISHERS; i++) {
        TEST_ASSERT_EQ_INT(rm_thread_join(&threads[i], NULL), RM_OK);
    }
    TEST_ASSERT_EQ_U64(received, STRESS_TOTAL);
    TEST_ASSERT_EQ_U64(rm_event_inbox_pending(inbox), 0u);
    TEST_ASSERT_EQ_INT(probe.hits, 0); /* no callback attached */
    rm_event_inbox_destroy(inbox);
    rm_event_bus_destroy(bus);
}

/* ------------------------------------------------------------------ */
/* Publication timestamps, latest-value slots and per-topic bounds      */
/* ------------------------------------------------------------------ */

static rm_event_meta_t g_ex_meta;
static unsigned g_ex_hits;

static void ex_sub_cb(rm_event_sub_t *sub, uint32_t topic,
                      const void *payload, size_t len,
                      const rm_event_meta_t *meta, void *user)
{
    (void)sub;
    (void)topic;
    (void)payload;
    (void)len;
    (void)user;
    g_ex_hits++;
    if (meta != NULL) {
        g_ex_meta = *meta;
    }
}

static void ex_inbox_cb(rm_event_inbox_t *inbox, uint32_t topic,
                        const void *payload, size_t len,
                        const rm_event_meta_t *meta, void *user)
{
    (void)inbox;
    (void)topic;
    (void)payload;
    (void)len;
    (void)user;
    g_ex_hits++;
    if (meta != NULL) {
        g_ex_meta = *meta;
    }
}

static void test_event_bus_timestamps(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_sub_t *sub = NULL;
    uint32_t value = 7u;
    uint32_t out = 0u;
    size_t len = 0u;
    rm_event_meta_t meta;
    uint64_t before;
    uint64_t after;

    TEST_ASSERT(bus != NULL);
    g_ex_hits = 0u;
    memset(&g_ex_meta, 0, sizeof(g_ex_meta));
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe_ex(bus, 0x77u,
                                                 sizeof(uint32_t), 4u,
                                                 ex_sub_cb, NULL, &sub),
                       RM_OK);
    before = wall_us();
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 0x77u, &value,
                                            sizeof(value)),
                       1u);
    after = wall_us();
    TEST_ASSERT_EQ_INT(rm_event_bus_dispatch_ex(sub, &out, sizeof(out), &len,
                                                &meta, 0u),
                       RM_OK);
    TEST_ASSERT_EQ_U64(out, value);
    TEST_ASSERT_EQ_INT(g_ex_hits, 1);
    TEST_ASSERT(meta.pub_ts_us >= before);
    TEST_ASSERT(meta.pub_ts_us <= after);
    TEST_ASSERT_EQ_U64(meta.pub_ts_ms, meta.pub_ts_us / 1000u);
    TEST_ASSERT_EQ_U64(g_ex_meta.pub_ts_us, meta.pub_ts_us);
    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(sub), RM_OK);
    rm_event_bus_destroy(bus);
}

static void test_event_bus_latest_value(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_sub_t *sub = NULL;
    uint32_t values[3] = {0xaaaa1111u, 0xbbbb2222u, 0xcccc3333u};
    uint32_t out = 0u;
    size_t len = 0u;
    rm_event_meta_t meta;
    rm_event_meta_t first_meta;
    unsigned i;

    TEST_ASSERT(bus != NULL);
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe_latest(bus, 0x88u,
                                                     sizeof(uint32_t), NULL,
                                                     NULL, &sub),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_sub_get_last(sub, &out, sizeof(out), &len,
                                             &meta),
                       RM_ERR_NOENT);
    for (i = 0; i < 3u; i++) {
        TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 0x88u, &values[i],
                                                sizeof(values[i])),
                           1u);
        if (i == 0u) {
            TEST_ASSERT_EQ_INT(rm_event_sub_get_last(sub, &out, sizeof(out),
                                                     &len, &first_meta),
                               RM_OK);
        }
    }
    /* Nothing is queued; the slot holds only the newest value. */
    TEST_ASSERT_EQ_U64(rm_event_bus_pending(sub), 0u);
    TEST_ASSERT_EQ_INT(rm_event_sub_get_last(sub, &out, sizeof(out), &len,
                                             &meta),
                       RM_OK);
    TEST_ASSERT_EQ_U64(out, values[2]);
    TEST_ASSERT_EQ_U64(len, sizeof(uint32_t));
    TEST_ASSERT(meta.pub_ts_us >= first_meta.pub_ts_us);
    TEST_ASSERT_EQ_U64(meta.pub_ts_ms, meta.pub_ts_us / 1000u);
    TEST_ASSERT_EQ_INT(rm_event_bus_unsubscribe(sub), RM_OK);
    rm_event_bus_destroy(bus);
}

static void ex_probe_cb(rm_event_inbox_t *inbox, uint32_t topic,
                        const void *payload, size_t len,
                        const rm_event_meta_t *meta, void *user)
{
    (void)meta;
    inbox_probe_cb(inbox, topic, payload, len, user);
}

static void test_event_inbox_topic_bounds(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_inbox_t *inbox;
    rm_event_attach_opts_t opts;
    inbox_probe_t probe_a;
    inbox_probe_t probe_b;
    uint32_t value = 0x5a5a5a5au;
    unsigned i;

    TEST_ASSERT(bus != NULL);
    inbox = rm_event_inbox_create(bus, 8u, 4u);
    TEST_ASSERT(inbox != NULL);
    memset(&probe_a, 0, sizeof(probe_a));
    memset(&probe_b, 0, sizeof(probe_b));
    memset(&opts, 0, sizeof(opts));
    opts.max_queued = 2u;
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach_ex(inbox, 0x10u, 4u, &opts,
                                                ex_probe_cb, &probe_a),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach_ex(inbox, 0x11u, 4u, NULL,
                                                ex_probe_cb, &probe_b),
                       RM_OK);

    /* A burst on topic 0x10 is capped at two and cannot fill the global
     * FIFO ahead of topic 0x11. */
    for (i = 0; i < 5u; i++) {
        (void)rm_event_bus_publish(bus, 0x10u, &value, sizeof(value));
    }
    TEST_ASSERT_EQ_U64(rm_event_inbox_topic_queued(inbox, 0x10u), 2u);
    for (i = 0; i < 3u; i++) {
        (void)rm_event_bus_publish(bus, 0x11u, &value, sizeof(value));
    }
    TEST_ASSERT_EQ_U64(rm_event_inbox_pending(inbox), 5u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_drain(inbox, 8u, 0u), 5u);
    TEST_ASSERT_EQ_INT(probe_a.hits, 2);
    TEST_ASSERT_EQ_INT(probe_b.hits, 3);
    TEST_ASSERT_EQ_U64(rm_event_inbox_topic_queued(inbox, 0x10u), 0u);
    rm_event_inbox_destroy(inbox);
    rm_event_bus_destroy(bus);
}

static void test_event_inbox_meta_and_latest(void)
{
    rm_event_bus_t *bus = rm_event_bus_create();
    rm_event_inbox_t *inbox;
    rm_event_attach_opts_t latest_opts;
    uint32_t value = 0x12345678u;
    uint32_t out = 0u;
    size_t len = 0u;
    rm_event_meta_t meta;
    uint64_t before;

    TEST_ASSERT(bus != NULL);
    inbox = rm_event_inbox_create(bus, 8u, 4u);
    TEST_ASSERT(inbox != NULL);
    g_ex_hits = 0u;
    memset(&g_ex_meta, 0, sizeof(g_ex_meta));
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach_ex(inbox, 0x20u, 4u, NULL,
                                                ex_inbox_cb, NULL),
                       RM_OK);
    before = wall_us();
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(bus, 0x20u, &value,
                                            sizeof(value)),
                       1u);
    TEST_ASSERT_EQ_U64(rm_event_inbox_drain(inbox, 4u, 0u), 1u);
    TEST_ASSERT_EQ_INT(g_ex_hits, 1);
    TEST_ASSERT(g_ex_meta.pub_ts_us >= before);
    TEST_ASSERT_EQ_U64(g_ex_meta.pub_ts_ms, g_ex_meta.pub_ts_us / 1000u);

    /* latest mode: no queueing, get_last replaces in place. */
    memset(&latest_opts, 0, sizeof(latest_opts));
    latest_opts.latest = 1;
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach_ex(inbox, 0x21u, 4u,
                                                &latest_opts, NULL, NULL),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_inbox_get_last(inbox, 0x21u, &out,
                                               sizeof(out), &len, &meta),
                       RM_ERR_NOENT);
    value = 1u;
    (void)rm_event_bus_publish(bus, 0x21u, &value, sizeof(value));
    value = 2u;
    (void)rm_event_bus_publish(bus, 0x21u, &value, sizeof(value));
    TEST_ASSERT_EQ_U64(rm_event_inbox_pending(inbox), 0u);
    TEST_ASSERT_EQ_INT(rm_event_inbox_get_last(inbox, 0x21u, &out,
                                               sizeof(out), &len, &meta),
                       RM_OK);
    TEST_ASSERT_EQ_U64(out, 2u);
    TEST_ASSERT_EQ_U64(len, 4u);
    TEST_ASSERT(meta.pub_ts_us > 0u);
    rm_event_inbox_destroy(inbox);
    rm_event_bus_destroy(bus);
}

int main(void)
{
    RUN_TEST(test_event_bus_basic);
    RUN_TEST(test_event_bus_overflow_and_copy);
    RUN_TEST(test_event_bus_callback_and_timeout);
    RUN_TEST(test_event_bus_blocking_dispatch);
    RUN_TEST(test_event_bus_concurrent);
    RUN_TEST(test_event_bus_subscribe_unsubscribe_stress);
    RUN_TEST(test_event_inbox_multi_topic);
    RUN_TEST(test_event_inbox_drop_and_blocking);
    RUN_TEST(test_event_inbox_concurrent);
    RUN_TEST(test_event_bus_timestamps);
    RUN_TEST(test_event_bus_latest_value);
    RUN_TEST(test_event_inbox_topic_bounds);
    RUN_TEST(test_event_inbox_meta_and_latest);
    return rm_test_summary("test_event_bus");
}
