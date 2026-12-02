/*
 * RM MC02 v2 - software timer manager tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/core/stimer.h"
#include "rm/osal/osal.h"
#include "test_harness.h"

static int wait_counter(volatile int *counter, int target, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    while (*counter < target) {
        if (rm_now_ms() >= deadline) {
            return -1;
        }
        rm_sleep_ms(2u);
    }
    return 0;
}

typedef struct cb_counter {
    volatile int count;
} cb_counter_t;

static void count_callback(rm_stimer_t *timer, void *user)
{
    cb_counter_t *counter = (cb_counter_t *)user;

    (void)timer;
    counter->count++;
}

static void test_stimer_one_shot(void)
{
    rm_stimer_mgr_t *mgr = rm_stimer_mgr_create();
    cb_counter_t counter = {0};
    rm_stimer_t *timer;

    TEST_ASSERT(mgr != NULL);
    timer = rm_stimer_create(mgr, count_callback, &counter);
    TEST_ASSERT(timer != NULL);
    TEST_ASSERT_EQ_INT(rm_stimer_is_active(timer), 0);
    TEST_ASSERT_EQ_INT(rm_stimer_start(timer, 30u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_is_active(timer), 1);
    TEST_ASSERT(rm_stimer_remaining_ms(timer) > 0u);
    TEST_ASSERT_EQ_INT(wait_counter(&counter.count, 1, 2000u), 0);
    TEST_ASSERT_EQ_INT(rm_stimer_is_active(timer), 0);
    rm_sleep_ms(80u);
    TEST_ASSERT_EQ_INT(counter.count, 1);
    TEST_ASSERT_EQ_INT(rm_stimer_delete(timer), RM_OK);
    rm_stimer_mgr_destroy(mgr);
}

static void test_stimer_periodic(void)
{
    rm_stimer_mgr_t *mgr = rm_stimer_mgr_create();
    cb_counter_t counter = {0};
    rm_stimer_t *timer;
    int snapshot;

    TEST_ASSERT(mgr != NULL);
    timer = rm_stimer_create(mgr, count_callback, &counter);
    TEST_ASSERT(timer != NULL);
    TEST_ASSERT_EQ_INT(rm_stimer_start_periodic(timer, 20u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_period(timer), 20);
    TEST_ASSERT_EQ_INT(wait_counter(&counter.count, 3, 3000u), 0);
    TEST_ASSERT_EQ_INT(rm_stimer_stop(timer), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_is_active(timer), 0);
    /* Let any already-dispatched callback drain, then ensure no more fire. */
    snapshot = counter.count;
    for (;;) {
        int before = snapshot;

        rm_sleep_ms(50u);
        snapshot = counter.count;
        if (snapshot == before) {
            break;
        }
    }
    rm_sleep_ms(100u);
    TEST_ASSERT_EQ_INT(counter.count, snapshot);
    TEST_ASSERT_EQ_INT(rm_stimer_delete(timer), RM_OK);
    rm_stimer_mgr_destroy(mgr);
}

static void test_stimer_reset_and_period(void)
{
    rm_stimer_mgr_t *mgr = rm_stimer_mgr_create();
    cb_counter_t counter = {0};
    rm_stimer_t *timer;
    int before;

    TEST_ASSERT(mgr != NULL);
    timer = rm_stimer_create(mgr, count_callback, &counter);
    TEST_ASSERT(timer != NULL);
    TEST_ASSERT_EQ_INT(rm_stimer_start(timer, 500u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_reset(timer, 20u), RM_OK);
    TEST_ASSERT_EQ_INT(wait_counter(&counter.count, 1, 400u), 0);

    TEST_ASSERT_EQ_INT(rm_stimer_set_period(timer, 15u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_period(timer), 15);
    before = counter.count;
    TEST_ASSERT_EQ_INT(rm_stimer_start_periodic(timer, 15u), RM_OK);
    TEST_ASSERT_EQ_INT(wait_counter(&counter.count, before + 2, 2000u), 0);
    TEST_ASSERT_EQ_INT(rm_stimer_stop(timer), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_delete(timer), RM_OK);
    rm_stimer_mgr_destroy(mgr);
}

static void test_stimer_stop_and_delete(void)
{
    rm_stimer_mgr_t *mgr = rm_stimer_mgr_create();
    cb_counter_t counter = {0};
    rm_stimer_t *stopped;
    rm_stimer_t *deleted;

    TEST_ASSERT(mgr != NULL);
    stopped = rm_stimer_create(mgr, count_callback, &counter);
    deleted = rm_stimer_create(mgr, count_callback, &counter);
    TEST_ASSERT(stopped != NULL && deleted != NULL);
    TEST_ASSERT_EQ_INT(rm_stimer_start(stopped, 30u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_stop(stopped), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_start(deleted, 30u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_delete(deleted), RM_OK);
    rm_sleep_ms(120u);
    TEST_ASSERT_EQ_INT(counter.count, 0);
    TEST_ASSERT_EQ_INT(rm_stimer_delete(stopped), RM_OK);
    rm_stimer_mgr_destroy(mgr);
}

typedef struct order_ctx {
    volatile int order[3];
    volatile int count;
} order_ctx_t;

typedef struct order_entry {
    rm_stimer_t *timer;
    int index;
} order_entry_t;

static order_ctx_t g_order_ctx;
static order_entry_t g_order_entries[3];

static void indexed_callback(rm_stimer_t *timer, void *user)
{
    order_ctx_t *ctx = (order_ctx_t *)user;
    int index = -1;
    unsigned i;

    (void)timer;
    for (i = 0; i < 3u; i++) {
        if (g_order_entries[i].timer == timer) {
            index = g_order_entries[i].index;
        }
    }
    if (ctx->count < 3 && index >= 0) {
        ctx->order[ctx->count] = index;
        ctx->count++;
    }
}

static void test_stimer_ordering(void)
{
    rm_stimer_mgr_t *mgr = rm_stimer_mgr_create();
    uint32_t delays[3] = {20u, 45u, 70u};
    unsigned i;

    TEST_ASSERT(mgr != NULL);
    memset(&g_order_ctx, 0, sizeof(g_order_ctx));
    for (i = 0; i < 3u; i++) {
        g_order_entries[i].timer = rm_stimer_create(mgr, indexed_callback,
                                                    &g_order_ctx);
        g_order_entries[i].index = (int)i;
        TEST_ASSERT(g_order_entries[i].timer != NULL);
        TEST_ASSERT_EQ_INT(rm_stimer_start(g_order_entries[i].timer,
                                           delays[i]),
                           RM_OK);
    }
    TEST_ASSERT_EQ_INT(wait_counter(&g_order_ctx.count, 3, 3000u), 0);
    TEST_ASSERT_EQ_INT(g_order_ctx.order[0], 0);
    TEST_ASSERT_EQ_INT(g_order_ctx.order[1], 1);
    TEST_ASSERT_EQ_INT(g_order_ctx.order[2], 2);
    for (i = 0; i < 3u; i++) {
        TEST_ASSERT_EQ_INT(rm_stimer_delete(g_order_entries[i].timer),
                           RM_OK);
    }
    rm_stimer_mgr_destroy(mgr);
}

typedef struct self_delete_ctx {
    volatile int fired;
} self_delete_ctx_t;

static void self_delete_callback(rm_stimer_t *timer, void *user)
{
    self_delete_ctx_t *ctx = (self_delete_ctx_t *)user;

    ctx->fired++;
    (void)rm_stimer_delete(timer);
}

static void test_stimer_self_delete(void)
{
    rm_stimer_mgr_t *mgr = rm_stimer_mgr_create();
    self_delete_ctx_t ctx = {0};
    cb_counter_t counter = {0};
    rm_stimer_t *timer;
    rm_stimer_t *probe;

    TEST_ASSERT(mgr != NULL);
    timer = rm_stimer_create(mgr, self_delete_callback, &ctx);
    TEST_ASSERT(timer != NULL);
    TEST_ASSERT_EQ_INT(rm_stimer_start(timer, 20u), RM_OK);
    TEST_ASSERT_EQ_INT(wait_counter(&ctx.fired, 1, 2000u), 0);
    rm_sleep_ms(60u);
    TEST_ASSERT_EQ_INT(ctx.fired, 1);

    probe = rm_stimer_create(mgr, count_callback, &counter);
    TEST_ASSERT(probe != NULL);
    TEST_ASSERT_EQ_INT(rm_stimer_start(probe, 20u), RM_OK);
    TEST_ASSERT_EQ_INT(wait_counter(&counter.count, 1, 2000u), 0);
    TEST_ASSERT_EQ_INT(rm_stimer_delete(probe), RM_OK);
    rm_stimer_mgr_destroy(mgr);
}

static void test_stimer_destroy_with_active(void)
{
    rm_stimer_mgr_t *mgr = rm_stimer_mgr_create();
    cb_counter_t counter = {0};
    rm_stimer_t *a;
    rm_stimer_t *b;

    TEST_ASSERT(mgr != NULL);
    a = rm_stimer_create(mgr, count_callback, &counter);
    b = rm_stimer_create(mgr, count_callback, &counter);
    TEST_ASSERT(a != NULL && b != NULL);
    TEST_ASSERT_EQ_INT(rm_stimer_start(a, 5000u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_stimer_start_periodic(b, 5000u), RM_OK);
    rm_stimer_mgr_destroy(mgr);
    TEST_ASSERT_EQ_INT(counter.count, 0);
}

int main(void)
{
    RUN_TEST(test_stimer_one_shot);
    RUN_TEST(test_stimer_periodic);
    RUN_TEST(test_stimer_reset_and_period);
    RUN_TEST(test_stimer_stop_and_delete);
    RUN_TEST(test_stimer_ordering);
    RUN_TEST(test_stimer_self_delete);
    RUN_TEST(test_stimer_destroy_with_active);
    return rm_test_summary("test_stimer");
}
