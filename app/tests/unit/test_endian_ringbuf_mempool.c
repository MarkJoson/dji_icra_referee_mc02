/*
 * RM MC02 v2 - endian, ring buffer and memory pool tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/core/mempool.h"
#include "rm/core/ringbuf.h"
#include "rm/osal/osal.h"
#include "test_harness.h"

RM_STATIC_ASSERT(sizeof(uint32_t) == 4u, uint32_is_four_bytes);
RM_STATIC_ASSERT(sizeof(uint64_t) == 8u, uint64_is_eight_bytes);

static void test_endian(void)
{
    static const uint8_t be16[2] = {0x12u, 0x34u};
    static const uint8_t le16[2] = {0x34u, 0x12u};
    static const uint8_t be32[4] = {0x89u, 0xabu, 0xcdu, 0xefu};
    static const uint8_t le32[4] = {0xefu, 0xcdu, 0xabu, 0x89u};
    static const uint8_t be64[8] = {0x01u, 0x23u, 0x45u, 0x67u,
                                    0x89u, 0xabu, 0xcdu, 0xefu};
    static const uint8_t le64[8] = {0xefu, 0xcdu, 0xabu, 0x89u,
                                    0x67u, 0x45u, 0x23u, 0x01u};
    static const uint8_t be_f32[4] = {0x3fu, 0xc0u, 0x00u, 0x00u};
    static const uint8_t le_f32[4] = {0x00u, 0x00u, 0xc0u, 0x3fu};
    uint8_t buffer[32];

    TEST_ASSERT_EQ_U64(RM_ARRAY_SIZE(be16), 2u);
    TEST_ASSERT_EQ_U64(RM_ARRAY_SIZE(be64), 8u);
    TEST_ASSERT_EQ_INT(rm_get_be16(be16), 0x1234);
    TEST_ASSERT_EQ_INT(rm_get_le16(le16), 0x1234);
    TEST_ASSERT_EQ_INT(rm_get_be32(be32), 0x89abcdefu);
    TEST_ASSERT_EQ_INT(rm_get_le32(le32), 0x89abcdefu);
    TEST_ASSERT_EQ_U64(rm_get_be64(be64), 0x0123456789abcdefull);
    TEST_ASSERT_EQ_U64(rm_get_le64(le64), 0x0123456789abcdefull);

    memset(buffer, 0xaa, sizeof(buffer));
    rm_put_be32(buffer + 1, 0x89abcdefu);
    TEST_ASSERT_MEM_EQ(buffer + 1, be32, 4u);
    rm_put_le32(buffer + 5, 0x89abcdefu);
    TEST_ASSERT_MEM_EQ(buffer + 5, le32, 4u);
    rm_put_be64(buffer + 9, 0x0123456789abcdefull);
    TEST_ASSERT_MEM_EQ(buffer + 9, be64, 8u);
    rm_put_le64(buffer + 17, 0x0123456789abcdefull);
    TEST_ASSERT_MEM_EQ(buffer + 17, le64, 8u);

    rm_put_be_f32(buffer, 1.5f);
    TEST_ASSERT_MEM_EQ(buffer, be_f32, 4u);
    rm_put_le_f32(buffer, 1.5f);
    TEST_ASSERT_MEM_EQ(buffer, le_f32, 4u);
    TEST_ASSERT(rm_get_be_f32(be_f32) == 1.5f);
    TEST_ASSERT(rm_get_le_f32(le_f32) == 1.5f);

    /* Round-trip from unaligned offsets. */
    {
        unsigned offset;

        for (offset = 0; offset < 9u; offset++) {
            rm_put_be16(buffer + offset, 0xbeefu);
            TEST_ASSERT_EQ_INT(rm_get_be16(buffer + offset), 0xbeefu);
            rm_put_le16(buffer + offset, 0xbeefu);
            TEST_ASSERT_EQ_INT(rm_get_le16(buffer + offset), 0xbeefu);
            rm_put_be32(buffer + offset, 0xdeadbeefu);
            TEST_ASSERT_EQ_INT(rm_get_be32(buffer + offset), 0xdeadbeefu);
            rm_put_le32(buffer + offset, 0xdeadbeefu);
            TEST_ASSERT_EQ_INT(rm_get_le32(buffer + offset), 0xdeadbeefu);
        }
    }
}

static void test_ringbuf_basic(void)
{
    rm_ringbuf_t *rb = rm_ringbuf_create(10u);
    char out[16];

    TEST_ASSERT(rb != NULL);
    TEST_ASSERT_EQ_U64(rm_ringbuf_capacity(rb), 10u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_available(rb), 0u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_space(rb), 10u);

    TEST_ASSERT_EQ_U64(rm_ringbuf_write(rb, "abcdef", 6u), 6u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_available(rb), 6u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_write(rb, "ghijkl", 6u), 4u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_available(rb), 10u);

    TEST_ASSERT_EQ_U64(rm_ringbuf_read(rb, out, 4u), 4u);
    TEST_ASSERT_MEM_EQ(out, "abcd", 4u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_peek(rb, out, 3u), 3u);
    TEST_ASSERT_MEM_EQ(out, "efg", 3u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_available(rb), 6u);

    memset(out, 0, sizeof(out));
    TEST_ASSERT_EQ_U64(rm_ringbuf_read(rb, out, sizeof(out)), 6u);
    TEST_ASSERT_MEM_EQ(out, "efghij", 6u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_available(rb), 0u);

    TEST_ASSERT_EQ_INT(rm_ringbuf_write_exact(rb, "0123456789", 10u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ringbuf_write_exact(rb, "x", 1u), RM_ERR_NOSPC);
    TEST_ASSERT_EQ_INT(rm_ringbuf_read_exact(rb, out, 11u), RM_ERR_AGAIN);
    TEST_ASSERT_EQ_INT(rm_ringbuf_read_exact(rb, out, 10u), RM_OK);
    TEST_ASSERT_MEM_EQ(out, "0123456789", 10u);

    /* Wrap-around correctness. */
    TEST_ASSERT_EQ_U64(rm_ringbuf_write(rb, "12345678", 8u), 8u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_read(rb, out, 5u), 5u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_write(rb, "abcdefgh", 8u), 7u);
    TEST_ASSERT_EQ_U64(rm_ringbuf_read(rb, out, 10u), 10u);
    TEST_ASSERT_MEM_EQ(out, "678abcdefg", 10u);

    rm_ringbuf_clear(rb);
    TEST_ASSERT_EQ_U64(rm_ringbuf_available(rb), 0u);
    rm_ringbuf_destroy(rb);
}

typedef struct rb_stress {
    rm_ringbuf_t *rb;
    size_t total;
    volatile int writer_done;
} rb_stress_t;

static uint8_t pattern_byte(size_t position)
{
    return (uint8_t)((position * 7u + 3u) & 0xffu);
}

static void *rb_writer_thread(void *arg)
{
    rb_stress_t *stress = (rb_stress_t *)arg;
    size_t position = 0;

    while (position < stress->total) {
        uint8_t chunk[37];
        size_t want = 1u + (position % sizeof(chunk));
        size_t i;
        size_t accepted;

        if (want > stress->total - position) {
            want = stress->total - position;
        }
        for (i = 0; i < want; i++) {
            chunk[i] = pattern_byte(position + i);
        }
        accepted = rm_ringbuf_write(stress->rb, chunk, want);
        position += accepted;
        if (accepted == 0u) {
            rm_sleep_us(20u);
        }
    }
    stress->writer_done = 1;
    return NULL;
}

static void test_ringbuf_threads(void)
{
    rm_ringbuf_t *rb = rm_ringbuf_create(257u);
    rb_stress_t stress;
    rm_thread_t thread;
    size_t received = 0;
    int idle = 0;

    TEST_ASSERT(rb != NULL);
    stress.rb = rb;
    stress.total = 200000u;
    stress.writer_done = 0;
    TEST_ASSERT_EQ_INT(rm_thread_start(&thread, rb_writer_thread, &stress,
                                       "rb_writer"),
                       RM_OK);

    while (received < stress.total) {
        uint8_t chunk[64];
        size_t got = rm_ringbuf_read(rb, chunk, sizeof(chunk));
        size_t i;

        if (got == 0u) {
            idle++;
            if (stress.writer_done && idle > 50) {
                break;
            }
            rm_sleep_us(20u);
            continue;
        }
        idle = 0;
        for (i = 0; i < got; i++) {
            TEST_ASSERT(chunk[i] == pattern_byte(received + i));
        }
        received += got;
    }
    TEST_ASSERT_EQ_INT(rm_thread_join(&thread, NULL), RM_OK);
    TEST_ASSERT_EQ_U64(stress.writer_done, 1u);
    TEST_ASSERT_EQ_U64(received, stress.total);
    TEST_ASSERT_EQ_U64(rm_ringbuf_available(rb), 0u);
    rm_ringbuf_destroy(rb);
}

static void test_mempool_basic(void)
{
    rm_mempool_t *pool = rm_mempool_create(64u, 8u);
    void *blocks[8];
    void *extra;
    int i;
    rm_mempool_stats_t stats;

    TEST_ASSERT(pool != NULL);
    TEST_ASSERT_EQ_U64(rm_mempool_block_size(pool), 64u);
    TEST_ASSERT_EQ_U64(rm_mempool_capacity(pool), 512u);
    TEST_ASSERT_EQ_U64(rm_mempool_free_bytes(pool), 512u);
    TEST_ASSERT_EQ_U64(rm_mempool_ever_free_bytes(pool), 512u);

    for (i = 0; i < 8; i++) {
        blocks[i] = rm_mempool_alloc(pool);
        TEST_ASSERT(blocks[i] != NULL);
        memset(blocks[i], i, 64u);
        TEST_ASSERT_EQ_U64(rm_mempool_free_bytes(pool),
                           (size_t)(7 - i) * 64u);
    }
    TEST_ASSERT_EQ_U64(rm_mempool_ever_free_bytes(pool), 0u);
    extra = rm_mempool_alloc(pool);
    TEST_ASSERT(extra == NULL);

    TEST_ASSERT_EQ_INT(rm_mempool_free(pool, blocks[0]), RM_OK);
    TEST_ASSERT_EQ_U64(rm_mempool_free_bytes(pool), 64u);
    TEST_ASSERT_EQ_U64(rm_mempool_ever_free_bytes(pool), 0u);
    TEST_ASSERT_EQ_INT(rm_mempool_free(pool, blocks[0]), RM_ERR_PARAM);
    TEST_ASSERT_EQ_INT(rm_mempool_free(pool, (void *)((char *)blocks[1] + 1)),
                       RM_ERR_PARAM);
    TEST_ASSERT_EQ_INT(rm_mempool_free(pool, NULL), RM_ERR_PARAM);

    for (i = 1; i < 8; i++) {
        TEST_ASSERT_EQ_INT(rm_mempool_free(pool, blocks[i]), RM_OK);
    }
    TEST_ASSERT_EQ_U64(rm_mempool_free_bytes(pool), 512u);
    rm_mempool_get_stats(pool, &stats);
    TEST_ASSERT_EQ_U64(stats.used_blocks, 0u);
    TEST_ASSERT_EQ_U64(stats.free_blocks, 8u);
    TEST_ASSERT_EQ_U64(stats.ever_free_bytes, 0u);
    rm_mempool_destroy(pool);

    /* Small block sizes are aligned up. */
    pool = rm_mempool_create(1u, 4u);
    TEST_ASSERT(pool != NULL);
    TEST_ASSERT_EQ_U64(rm_mempool_block_size(pool), 8u);
    TEST_ASSERT_EQ_U64(rm_mempool_capacity(pool), 32u);
    rm_mempool_destroy(pool);
}

typedef struct mp_stress {
    rm_mempool_t *pool;
    unsigned id;
} mp_stress_t;

static void *mp_thread(void *arg)
{
    mp_stress_t *stress = (mp_stress_t *)arg;
    unsigned i;

    for (i = 0; i < 4000u; i++) {
        void *block = rm_mempool_alloc(stress->pool);

        if (block == NULL) {
            rm_sleep_us(10u);
            continue;
        }
        memset(block, (int)stress->id, rm_mempool_block_size(stress->pool));
        (void)rm_mempool_free(stress->pool, block);
    }
    return NULL;
}

static void test_mempool_threads(void)
{
    rm_mempool_t *pool = rm_mempool_create(32u, 16u);
    rm_thread_t threads[4];
    mp_stress_t args[4];
    unsigned i;

    TEST_ASSERT(pool != NULL);
    for (i = 0; i < 4u; i++) {
        args[i].pool = pool;
        args[i].id = i;
        TEST_ASSERT_EQ_INT(rm_thread_start(&threads[i], mp_thread, &args[i],
                                           "mp_thread"),
                           RM_OK);
    }
    for (i = 0; i < 4u; i++) {
        TEST_ASSERT_EQ_INT(rm_thread_join(&threads[i], NULL), RM_OK);
    }
    TEST_ASSERT_EQ_U64(rm_mempool_free_bytes(pool), 16u * 32u);
    {
        rm_mempool_stats_t stats;

        rm_mempool_get_stats(pool, &stats);
        TEST_ASSERT_EQ_U64(stats.used_blocks, 0u);
        TEST_ASSERT_EQ_U64(stats.free_blocks, 16u);
    }
    rm_mempool_destroy(pool);
}

int main(void)
{
    RUN_TEST(test_endian);
    RUN_TEST(test_ringbuf_basic);
    RUN_TEST(test_ringbuf_threads);
    RUN_TEST(test_mempool_basic);
    RUN_TEST(test_mempool_threads);
    return rm_test_summary("test_endian_ringbuf_mempool");
}
