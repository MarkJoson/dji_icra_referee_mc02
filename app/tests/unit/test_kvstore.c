/*
 * RM MC02 v2 - param.dat compatible key/value store tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "rm/core/endian.h"
#include "rm/core/kvstore.h"
#include "rm/osal/proc_exec.h"
#include "test_harness.h"

static char g_dir[64];
static char g_path[128];
static char g_backup[136];
static char g_path2[128];

static void setup_paths(void)
{
    (void)snprintf(g_dir, sizeof(g_dir), "/tmp/rm_kv_XXXXXX");
    TEST_ASSERT(mkdtemp(g_dir) != NULL);
    (void)snprintf(g_path, sizeof(g_path), "%s/param.dat", g_dir);
    (void)snprintf(g_backup, sizeof(g_backup), "%s~", g_path);
    (void)snprintf(g_path2, sizeof(g_path2), "%s/param2.dat", g_dir);
}

static void cleanup_paths(void)
{
    (void)unlink(g_backup);
    (void)unlink(g_path);
    (void)unlink(g_path2);
    (void)rmdir(g_dir);
}

static size_t read_raw(const char *path, uint8_t *buffer, size_t cap)
{
    size_t length = 0;

    TEST_ASSERT_EQ_INT(rm_file_read(path, buffer, cap, &length), RM_OK);
    return length;
}

static int verify_chain(const uint8_t *data, size_t len)
{
    uint32_t off = 0;

    while (off < len) {
        uint32_t next_off;
        uint32_t rec_size;

        if ((size_t)off + RM_CFG_PARAM_RECORD_SIZE > len) {
            return -1;
        }
        next_off = rm_get_be32(data + off);
        rec_size = rm_get_be32(data + off + 4u);
        if (rec_size < RM_CFG_PARAM_RECORD_SIZE ||
            (size_t)off + rec_size > len ||
            next_off != off + rec_size) {
            return -1;
        }
        off += rec_size;
    }
    return off == len ? 0 : -1;
}

static void test_kvstore_format(void)
{
    static const uint8_t expected[31] = {
        0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x0f,
        0x00, 0x00, 0x00, 0x01, 0x11, 0x22, 0x33,
        0x00, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x10,
        0x00, 0x00, 0x00, 0x02, 0xde, 0xad, 0xbe, 0xef
    };
    static const uint8_t payload1[3] = {0x11u, 0x22u, 0x33u};
    static const uint8_t payload2[4] = {0xdeu, 0xadu, 0xbeu, 0xefu};
    uint8_t raw[128];
    uint8_t readback[8];
    size_t length;
    rm_kv_t *kv;

    (void)unlink(g_path);
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_STR_EQ(rm_kv_path(kv), g_path);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, NULL, 0u), RM_ERR_NOENT);
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 1u, payload1, sizeof(payload1)), RM_OK);
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 2u, payload2, sizeof(payload2)), RM_OK);
    rm_kv_close(kv);

    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, sizeof(expected));
    TEST_ASSERT_MEM_EQ(raw, expected, sizeof(expected));

    /* Reopen and verify values (golden-format compatibility). */
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    memset(readback, 0, sizeof(readback));
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, readback, sizeof(readback)), 3);
    TEST_ASSERT_MEM_EQ(readback, payload1, sizeof(payload1));
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 2u, readback, sizeof(readback)), 4);
    TEST_ASSERT_MEM_EQ(readback, payload2, sizeof(payload2));
    rm_kv_close(kv);
}

static void test_kvstore_crud(void)
{
    uint8_t payload[84];
    uint8_t replacement[10];
    uint8_t small[5] = {9u, 8u, 7u, 6u, 5u};
    uint8_t out[100];
    uint8_t raw[1024];
    uint32_t id = 0u;
    size_t len = 0u;
    size_t count = 0u;
    size_t length;
    unsigned i;
    rm_kv_t *kv;
    rm_kv_iter_t iter;

    for (i = 0; i < sizeof(payload); i++) {
        payload[i] = (uint8_t)(i * 3u + 1u);
    }
    for (i = 0; i < sizeof(replacement); i++) {
        replacement[i] = (uint8_t)(0x40u + i);
    }

    (void)unlink(g_path);
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 1u, payload, sizeof(payload)), RM_OK);
    {
        uint8_t factory[4] = {0x00u, 0x00u, 0x07u, 0xe5u};

        TEST_ASSERT_EQ_INT(rm_kv_put(kv, 13u, factory, sizeof(factory)),
                           RM_OK);
    }
    TEST_ASSERT_EQ_INT(rm_kv_count(kv, &count), RM_OK);
    TEST_ASSERT_EQ_U64(count, 2u);
    rm_kv_close(kv);

    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, 84u + 12u + 16u);
    TEST_ASSERT_EQ_INT(verify_chain(raw, length), 0);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw), 96u);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw + 4u), 96u);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw + 8u), 1u);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw + 96u), 112u);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw + 100u), 16u);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw + 104u), 13u);

    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    memset(out, 0, sizeof(out));
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, out, 10u), 84);
    TEST_ASSERT_MEM_EQ(out, payload, 10u);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, NULL, 0u), 84);

    /* Same-size update happens in place (file size is unchanged). */
    payload[0] ^= 0xffu;
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 1u, payload, sizeof(payload)), RM_OK);
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, 112u);
    TEST_ASSERT_EQ_INT(verify_chain(raw, length), 0);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, out, sizeof(out)), 84);
    TEST_ASSERT_MEM_EQ(out, payload, sizeof(payload));

    /* Size-changing update rebuilds the file. */
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 1u, replacement,
                                 sizeof(replacement)),
                       RM_OK);
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, 22u + 16u);
    TEST_ASSERT_EQ_INT(verify_chain(raw, length), 0);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, out, sizeof(out)), 10);
    TEST_ASSERT_MEM_EQ(out, replacement, sizeof(replacement));
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 13u, out, sizeof(out)), 4);
    TEST_ASSERT_EQ_U64(count, 2u);

    /* Append a new record. */
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 2u, small, sizeof(small)), RM_OK);
    TEST_ASSERT_EQ_INT(rm_kv_count(kv, &count), RM_OK);
    TEST_ASSERT_EQ_U64(count, 3u);
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_INT(verify_chain(raw, length), 0);

    /* Middle delete rewrites the chain. */
    TEST_ASSERT_EQ_INT(rm_kv_remove(kv, 13u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 13u, out, sizeof(out)), RM_ERR_NOENT);
    TEST_ASSERT_EQ_INT(rm_kv_count(kv, &count), RM_OK);
    TEST_ASSERT_EQ_U64(count, 2u);
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_INT(verify_chain(raw, length), 0);

    /* Iteration order follows file order (id 1 then id 2). */
    TEST_ASSERT_EQ_INT(rm_kv_iter_first(kv, &iter, &id, out, sizeof(out),
                                        &len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(id, 1u);
    TEST_ASSERT_EQ_U64(len, 10u);
    TEST_ASSERT_EQ_INT(rm_kv_iter_next(&iter, &id, out, sizeof(out), &len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(id, 2u);
    TEST_ASSERT_EQ_U64(len, 5u);
    TEST_ASSERT_EQ_INT(rm_kv_iter_next(&iter, &id, out, sizeof(out), &len),
                       RM_ERR_NOENT);

    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 0u, small, sizeof(small)), RM_ERR_PARAM);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 99u, NULL, 0u), RM_ERR_NOENT);

    TEST_ASSERT_EQ_INT(rm_kv_clear(kv), RM_OK);
    TEST_ASSERT_EQ_INT(rm_kv_count(kv, &count), RM_OK);
    TEST_ASSERT_EQ_U64(count, 0u);
    rm_kv_close(kv);
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, 0u);

    /* Delete of a missing key is a no-op. */
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_INT(rm_kv_remove(kv, 42u), RM_OK);
    rm_kv_close(kv);
}

static void test_kvstore_repair(void)
{
    static const uint8_t broken[31] = {
        0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x0f,
        0x00, 0x00, 0x00, 0x07, 0x11, 0x22, 0x33,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10,
        0x00, 0x00, 0x00, 0x08, 0xde, 0xad, 0xbe, 0xef
    };
    uint8_t raw[128];
    uint8_t out[8];
    size_t length;
    rm_kv_t *kv;

    TEST_ASSERT_EQ_INT(rm_file_write(g_path, broken, sizeof(broken)), RM_OK);
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 7u, out, sizeof(out)), 3);
    TEST_ASSERT_MEM_EQ(out, "\x11\x22\x33", 3u);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 8u, out, sizeof(out)), 4);
    TEST_ASSERT_MEM_EQ(out, "\xde\xad\xbe\xef", 4u);
    rm_kv_close(kv);

    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, sizeof(broken));
    TEST_ASSERT_EQ_INT(verify_chain(raw, length), 0);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw), 15u);
    TEST_ASSERT_EQ_U64(rm_get_be32(raw + 15u), 31u);

    /* A truncated tail is dropped by the repair pass. */
    {
        uint8_t tail[36];
        static const uint8_t junk[5] = {1u, 2u, 3u, 4u, 5u};

        memcpy(tail, broken, sizeof(broken));
        memcpy(tail + sizeof(broken), junk, sizeof(junk));
        TEST_ASSERT_EQ_INT(rm_file_write(g_path, tail, sizeof(tail)),
                           RM_OK);
    }
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    rm_kv_close(kv);
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, sizeof(broken));

    /* A record with an impossible size truncates the file at that point. */
    {
        static const uint8_t bad_header[12] = {
            0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x04,
            0x00, 0x00, 0x00, 0x09
        };

        TEST_ASSERT_EQ_INT(rm_file_write(g_path, bad_header,
                                         sizeof(bad_header)),
                           RM_OK);
    }
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    rm_kv_close(kv);
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, 0u);

    /* Opening a path in a missing directory fails cleanly. */
    (void)snprintf(g_path2, sizeof(g_path2), "%s/missing/param.dat", g_dir);
    TEST_ASSERT(rm_kv_open(g_path2) == NULL);
    (void)snprintf(g_path2, sizeof(g_path2), "%s/param2.dat", g_dir);
}

static void test_kvstore_real_fixture(void)
{
    uint8_t raw[2048];
    uint8_t original[2048];
    uint8_t out[400];
    size_t fixture_len;
    size_t reread_len;
    size_t count = 0u;
    uint32_t id = 0u;
    size_t len = 0u;
    rm_kv_t *kv;
    rm_kv_iter_t iter;
    char fixture_path[256];

    (void)snprintf(fixture_path, sizeof(fixture_path), "%s/param_real.dat",
                   RM_TEST_FIXTURE_DIR);
    fixture_len = read_raw(fixture_path, original, sizeof(original));
    TEST_ASSERT_EQ_U64(fixture_len, 529u);
    TEST_ASSERT_EQ_INT(verify_chain(original, fixture_len), 0);
    TEST_ASSERT_EQ_INT(rm_file_write(g_path, original, fixture_len), RM_OK);

    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_INT(rm_kv_count(kv, &count), RM_OK);
    TEST_ASSERT_EQ_U64(count, 4u);

    memset(out, 0, sizeof(out));
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, out, sizeof(out)), 84);
    TEST_ASSERT_MEM_EQ(out, "\x00\x00\x00\x18\x05\x00\x00\x0a", 8u);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 13u, out, sizeof(out)), 4);
    TEST_ASSERT_MEM_EQ(out, "\x07\xe5\x02\x00", 4u);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 12u, out, sizeof(out)), 68);
    TEST_ASSERT_EQ_INT(out[0], 0x13);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 2u, out, sizeof(out)), 325);
    TEST_ASSERT_EQ_INT(out[0], 0x02);

    TEST_ASSERT_EQ_INT(rm_kv_iter_first(kv, &iter, &id, out, sizeof(out),
                                        &len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(id, 1u);
    TEST_ASSERT_EQ_U64(len, 84u);
    TEST_ASSERT_EQ_INT(rm_kv_iter_next(&iter, &id, out, sizeof(out), &len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(id, 13u);
    TEST_ASSERT_EQ_U64(len, 4u);
    TEST_ASSERT_EQ_INT(rm_kv_iter_next(&iter, &id, out, sizeof(out), &len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(id, 12u);
    TEST_ASSERT_EQ_U64(len, 68u);
    TEST_ASSERT_EQ_INT(rm_kv_iter_next(&iter, &id, out, sizeof(out), &len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(id, 2u);
    TEST_ASSERT_EQ_U64(len, 325u);
    TEST_ASSERT_EQ_INT(rm_kv_iter_next(&iter, &id, out, sizeof(out), &len),
                       RM_ERR_NOENT);
    rm_kv_close(kv);

    /* A valid real-world file must pass through open/repair unchanged. */
    reread_len = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(reread_len, fixture_len);
    TEST_ASSERT_MEM_EQ(raw, original, fixture_len);
}

/*
 * A read-only store must not abort the boot, and must behave exactly like
 * golden param_init(): the handle survives with fd == -1, so reads fail
 * (the app uses compiled-in defaults) and writes report RM_ERR_IO.  A
 * missing file on an unwritable directory still yields a usable handle.
 */
static void test_kvstore_readonly_fallback(void)
{
    static const uint8_t payload[4] = {0x11u, 0x22u, 0x33u, 0x44u};
    uint8_t out[8];
    uint8_t raw[64];
    uint8_t original[64];
    size_t length;
    size_t original_len;
    size_t count = 0u;
    rm_kv_t *kv;

    if (geteuid() == 0u) {
        /* Permission bits do not restrict root; nothing to simulate. */
        (void)printf("test_kvstore: read-only fallback skipped as root\n");
        return;
    }

    (void)unlink(g_backup);
    (void)unlink(g_path);
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 1u, payload, sizeof(payload)), RM_OK);
    rm_kv_close(kv);
    original_len = read_raw(g_path, original, sizeof(original));
    TEST_ASSERT_EQ_U64(original_len, 16u);

    /* chmod-based EACCES is the non-root stand-in for a read-only mount. */
    TEST_ASSERT_EQ_INT(chmod(g_path, 0444), 0);
    kv = rm_kv_open(g_path);
    TEST_ASSERT(kv != NULL);
    /* Golden keeps fd == -1: every read fails, even for existing data. */
    memset(out, 0, sizeof(out));
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, out, sizeof(out)), RM_ERR_NOENT);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 99u, NULL, 0u), RM_ERR_NOENT);

    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 1u, payload, sizeof(payload)),
                       RM_ERR_IO);
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 2u, payload, sizeof(payload)),
                       RM_ERR_IO);
    TEST_ASSERT_EQ_INT(rm_kv_remove(kv, 1u), RM_ERR_IO);
    TEST_ASSERT_EQ_INT(rm_kv_clear(kv), RM_ERR_IO);
    /* Repair is a no-op on an immutable handle. */
    TEST_ASSERT_EQ_INT(rm_kv_repair(kv), RM_OK);
    TEST_ASSERT_EQ_INT(rm_kv_count(kv, &count), RM_ERR_NOENT);
    TEST_ASSERT_EQ_U64(count, 0u);
    rm_kv_close(kv);

    /* The backing file is untouched by any of the rejected writes. */
    length = read_raw(g_path, raw, sizeof(raw));
    TEST_ASSERT_EQ_U64(length, original_len);
    TEST_ASSERT_MEM_EQ(raw, original, original_len);
    TEST_ASSERT_EQ_INT(chmod(g_path, 0644), 0);

    /*
     * Missing file in an unwritable directory: open(O_RDWR|O_CREAT) and
     * open(O_RDONLY) both fail, yet the handle survives with fd == -1 so
     * the application can still boot with default parameters.
     */
    (void)unlink(g_path2);
    TEST_ASSERT_EQ_INT(chmod(g_dir, 0555), 0);
    kv = rm_kv_open(g_path2);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, 1u, NULL, 0u), RM_ERR_NOENT);
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 1u, payload, sizeof(payload)),
                       RM_ERR_IO);
    TEST_ASSERT_EQ_INT(rm_kv_count(kv, &count), RM_ERR_NOENT);
    rm_kv_close(kv);
    TEST_ASSERT_EQ_INT(chmod(g_dir, 0700), 0);
    (void)unlink(g_path);
    (void)unlink(g_path2);
}

int main(void)
{
    setup_paths();
    RUN_TEST(test_kvstore_format);
    RUN_TEST(test_kvstore_crud);
    RUN_TEST(test_kvstore_repair);
    RUN_TEST(test_kvstore_real_fixture);
    RUN_TEST(test_kvstore_readonly_fallback);
    cleanup_paths();
    return rm_test_summary("test_kvstore");
}
