/*
 * RM MC02 v2 - OSAL, logging and process/file helper tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../src/hal/hal_sysparse.h"
#include "rm/core/endian.h"
#include "rm/core/log.h"
#include "rm/osal/osal.h"
#include "rm/osal/proc_exec.h"
#include "test_harness.h"

static void test_time(void)
{
    uint64_t first = rm_now_ms();
    uint64_t second;
    uint64_t micro = rm_now_us();
    uint64_t deadline;
    uint64_t after;

    TEST_ASSERT(micro > 0u);
    rm_sleep_ms(20u);
    second = rm_now_ms();
    TEST_ASSERT(second >= first);
    TEST_ASSERT(second - first >= 10u);

    deadline = rm_now_ms() + 30u;
    rm_sleep_until_ms(deadline);
    after = rm_now_ms();
    TEST_ASSERT(after >= deadline);
}

static void test_cond_timeout(void)
{
    rm_mutex_t mutex;
    rm_cond_t cond;
    uint64_t start;
    uint64_t elapsed;
    rm_err_t rc;

    TEST_ASSERT_EQ_INT(rm_mutex_init(&mutex), RM_OK);
    TEST_ASSERT_EQ_INT(rm_cond_init(&cond), RM_OK);
    TEST_ASSERT_EQ_INT(rm_mutex_lock(&mutex), RM_OK);
    start = rm_now_ms();
    rc = rm_cond_timedwait_ms(&cond, &mutex, 40u);
    elapsed = rm_now_ms() - start;
    TEST_ASSERT_EQ_INT(rc, RM_ERR_TIMEOUT);
    TEST_ASSERT(elapsed >= 30u);
    TEST_ASSERT(elapsed < 2000u);
    TEST_ASSERT_EQ_INT(rm_mutex_unlock(&mutex), RM_OK);
    TEST_ASSERT_EQ_INT(rm_cond_destroy(&cond), RM_OK);
    TEST_ASSERT_EQ_INT(rm_mutex_destroy(&mutex), RM_OK);
}

static char g_last_line[512];
static size_t g_last_len;
static rm_log_level_t g_last_level;
static int g_sink_calls;

static void capture_sink(void *ctx, rm_log_level_t level, const char *line,
                         size_t len)
{
    size_t copy;

    (void)ctx;
    g_last_level = level;
    g_last_len = len;
    copy = len < sizeof(g_last_line) - 1u ? len : sizeof(g_last_line) - 1u;
    memcpy(g_last_line, line, copy);
    g_last_line[copy] = '\0';
    g_sink_calls++;
}

static int g_remote_calls;
static int g_remote_binary;
static uint8_t g_remote_data[256];
static size_t g_remote_len;

static rm_log_meta_t g_remote_meta;
static int g_remote_has_meta;

static rm_err_t remote_sink(void *ctx, int binary,
                            const rm_log_meta_t *meta, const void *data,
                            size_t len)
{
    size_t copy;

    (void)ctx;
    g_remote_calls++;
    g_remote_binary = binary;
    g_remote_has_meta = meta != NULL;
    if (meta != NULL) {
        g_remote_meta = *meta;
    }
    copy = len < sizeof(g_remote_data) ? len : sizeof(g_remote_data);
    if (copy > 0u) {
        memcpy(g_remote_data, data, copy);
    }
    g_remote_len = copy;
    return RM_OK;
}

static void test_log(void)
{
    rm_log_sink_t sink;
    uint8_t payload[4] = {0xdeu, 0xadu, 0xbeu, 0xefu};
    uint32_t tag;
    uint32_t length;
    uint64_t timestamp;

    memset(g_last_line, 0, sizeof(g_last_line));
    g_sink_calls = 0;
    g_remote_calls = 0;
    sink.fn = capture_sink;
    sink.ctx = NULL;

    rm_log_clear_sinks();
    rm_log_set_remote(NULL, NULL);
    rm_log_set_level(RM_LOG_TRACE);
    TEST_ASSERT_EQ_INT(rm_log_set_sinks(&sink, 1u), RM_OK);
    rm_log_info("value=%d", 42);
    TEST_ASSERT_EQ_INT(g_sink_calls, 1);
    TEST_ASSERT_EQ_INT(g_last_level, RM_LOG_INFO);
    TEST_ASSERT(strstr(g_last_line, "value=42") != NULL);
    TEST_ASSERT_EQ_U64(g_last_len, strlen(g_last_line));

    rm_log_debug("debug");
    TEST_ASSERT_EQ_INT(g_sink_calls, 2);
    TEST_ASSERT_EQ_INT(g_last_level, RM_LOG_DEBUG);

    rm_log_binary(RM_LOG_INFO, 0x12345678u, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(g_sink_calls, 3);
    {
        const uint8_t *record = (const uint8_t *)g_last_line;

        tag = rm_get_be32(record);
        length = rm_get_be32(record + 4u);
        timestamp = rm_get_be64(record + 8u);
        TEST_ASSERT_EQ_U64(g_last_len, 16u + sizeof(payload));
        TEST_ASSERT_EQ_U64(tag, 0x12345678u);
        TEST_ASSERT_EQ_U64(length, sizeof(payload));
        TEST_ASSERT(timestamp > 0u);
        TEST_ASSERT_MEM_EQ(record + 16, payload, sizeof(payload));
    }

    rm_log_set_remote(remote_sink, NULL);
    rm_log_info("remote");
    TEST_ASSERT_EQ_INT(g_remote_calls, 1);
    TEST_ASSERT_EQ_INT(g_remote_binary, 0);
    TEST_ASSERT_EQ_INT(g_last_level, RM_LOG_INFO);
    /* P0-3: the remote text body is the raw message, not the stdout line. */
    TEST_ASSERT_EQ_U64(g_remote_len, 6u);
    TEST_ASSERT_MEM_EQ(g_remote_data, "remote", 6u);
    TEST_ASSERT_EQ_INT(g_remote_has_meta, 1);
    TEST_ASSERT_EQ_INT(g_remote_meta.severity, RM_LOG_INFO);

    /* Metadata-aware call: file/line/func reach the remote sink. */
    g_remote_calls = 0;
    rm_log_text_meta(RM_LOG_ERROR, "src/log.c", 42, "emit", "boom %d", 7);
    TEST_ASSERT_EQ_INT(g_remote_calls, 1);
    TEST_ASSERT_EQ_INT(g_remote_meta.severity, RM_LOG_ERROR);
    TEST_ASSERT_STR_EQ(g_remote_meta.file, "src/log.c");
    TEST_ASSERT_EQ_INT(g_remote_meta.line, 42);
    TEST_ASSERT_STR_EQ(g_remote_meta.func, "emit");
    TEST_ASSERT_EQ_U64(g_remote_len, strlen("boom 7"));
    TEST_ASSERT_MEM_EQ(g_remote_data, "boom 7", 6u);

    /* Binary remote data is the caller's blob with no local record header. */
    g_remote_calls = 0;
    rm_log_binary(RM_LOG_INFO, 0x11223344u, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(g_remote_calls, 1);
    TEST_ASSERT_EQ_INT(g_remote_binary, 1);
    TEST_ASSERT_EQ_U64(g_remote_len, sizeof(payload));
    TEST_ASSERT_MEM_EQ(g_remote_data, payload, sizeof(payload));

    rm_log_set_level(RM_LOG_ERROR);
    g_sink_calls = 0;
    rm_log_warn("suppressed");
    TEST_ASSERT_EQ_INT(g_sink_calls, 0);
    rm_log_error("visible");
    TEST_ASSERT_EQ_INT(g_sink_calls, 1);
    TEST_ASSERT_EQ_INT(g_last_level, RM_LOG_ERROR);

    rm_log_set_level(RM_LOG_INFO);
    rm_log_clear_sinks();
    rm_log_set_remote(NULL, NULL);
}

static void test_proc_capture(void)
{
    const char *echo_argv[] = {"/bin/echo", "hello", "world", NULL};
    const char *false_argv[] = {"/bin/sh", "-c", "exit 7", NULL};
    char output[128];
    size_t length = 0u;
    rm_proc_status_t status;

    memset(output, 0, sizeof(output));
    memset(&status, 0, sizeof(status));
    TEST_ASSERT_EQ_INT(rm_proc_capture(echo_argv, output, sizeof(output),
                                       &length, 1, 5000u, &status),
                       RM_OK);
    TEST_ASSERT_EQ_U64(length, 12u);
    TEST_ASSERT_STR_EQ(output, "hello world\n");
    TEST_ASSERT_EQ_INT(status.exit_code, 0);
    TEST_ASSERT_EQ_INT(status.signaled, 0);

    TEST_ASSERT_EQ_INT(rm_proc_run(false_argv, 5000u, &status), RM_OK);
    TEST_ASSERT_EQ_INT(status.exit_code, 7);
}

/*
 * P0-1: the fw_printenv reader must stream the pipe line by line.
 * Reproduce a 200-variable environment (>20 KiB) with the wanted key at
 * the very end; a fixed 4 KiB capture would miss it.  A near-miss key
 * prefix ("firmware_version_extra") must not match.
 */
static void test_proc_capture_env_key(void)
{
    const char *long_env_argv[] = {
        "/bin/sh", "-c",
        "i=0; while [ $i -lt 200 ]; do "
        "echo \"env_var_$i="
        "0123456789abcdefghijklmnopqrstuvwxyz0123456789abcdefghijklmnopqrst"
        "uvwxyz0123456789abcdefghijklmnop\"; "
        "i=$((i+1)); done; "
        "echo firmware_version_extra=wrong; "
        "echo firmware_version=V1.2.3; "
        "echo country_code=388; "
        "echo trailing=payload",
        NULL
    };
    const char *missing_argv[] = {"/bin/echo", "other_key=1", NULL};
    char value[64];
    size_t length = 0u;
    char out[16];
    char long_out[64];
    unsigned i;

    memset(value, 0, sizeof(value));
    TEST_ASSERT_EQ_INT(rm_proc_capture_env_key(
                           long_env_argv, "firmware_version", value,
                           sizeof(value), &length, 0, 5000u, NULL),
                       RM_OK);
    TEST_ASSERT_STR_EQ(value, "V1.2.3");
    TEST_ASSERT_EQ_U64(length, 6u);

    memset(value, 0xaa, sizeof(value));
    TEST_ASSERT_EQ_INT(rm_proc_capture_env_key(
                           long_env_argv, "country_code", value,
                           sizeof(value), &length, 0, 5000u, NULL),
                       RM_OK);
    TEST_ASSERT_STR_EQ(value, "388");

    /* A key that never appears is reported as NOENT, not truncation. */
    TEST_ASSERT_EQ_INT(rm_proc_capture_env_key(
                           missing_argv, "firmware_version", value,
                           sizeof(value), &length, 0, 5000u, NULL),
                       RM_ERR_NOENT);
    TEST_ASSERT_EQ_U64(length, 0u);

    /* Destination truncation leaves a NUL-terminated prefix. */
    memset(value, 0xaa, sizeof(value));
    TEST_ASSERT_EQ_INT(rm_proc_capture_env_key(
                           long_env_argv, "firmware_version", value, 4u,
                           &length, 0, 5000u, NULL),
                       RM_OK);
    TEST_ASSERT_MEM_EQ(value, "V1.", 3u);
    TEST_ASSERT_EQ_INT(value[3], 0);
    TEST_ASSERT_EQ_U64(length, 3u);

    /* Golden awk/fread/strncpy formatting of the isolated value. */
    memset(out, 0xaa, sizeof(out));
    TEST_ASSERT_EQ_INT(rm_hal_format_rootfs_value("V1.0", 4u, out,
                                                  sizeof(out)),
                       0);
    TEST_ASSERT_MEM_EQ(out, "V1.0\n", 5u);
    for (i = 5u; i < sizeof(out); i++) {
        TEST_ASSERT_EQ_INT(out[i], 0);
    }
    TEST_ASSERT_EQ_INT(rm_hal_format_rootfs_value("1.2=3", 5u, out,
                                                  sizeof(out)),
                       0);
    TEST_ASSERT_MEM_EQ(out, "1.2\n", 4u);
    /* 32-byte fread cap: no ORS newline beyond it. */
    memset(long_out, 0xaa, sizeof(long_out));
    TEST_ASSERT_EQ_INT(
        rm_hal_format_rootfs_value(
            "0123456789abcdefghijklmnopqrstuvwxyz0123456789", 46u,
            long_out, sizeof(long_out)),
        0);
    TEST_ASSERT_MEM_EQ(long_out, "0123456789abcdefghijklmnopqrstuv", 32u);
    TEST_ASSERT_EQ_INT(long_out[32], 0);
}

static void test_proc_timeout(void)
{
    const char *sleep_argv[] = {"/bin/sleep", "5", NULL};
    uint64_t start = rm_now_ms();
    rm_err_t rc = rm_proc_run(sleep_argv, 120u, NULL);

    TEST_ASSERT_EQ_INT(rc, RM_ERR_TIMEOUT);
    TEST_ASSERT(rm_now_ms() - start < 3000u);
}

static void test_proc_spawn(void)
{
    const char *cat_argv[] = {"/bin/cat", NULL};
    pid_t pid = -1;
    int write_fd = -1;
    int read_fd = -1;
    char output[16];
    ssize_t nread;

    TEST_ASSERT_EQ_INT(rm_proc_spawn(cat_argv, &pid, &write_fd, &read_fd),
                       RM_OK);
    TEST_ASSERT(pid > 0);
    TEST_ASSERT(write_fd >= 0);
    TEST_ASSERT(read_fd >= 0);
    TEST_ASSERT_EQ_INT(write(write_fd, "pipe", 4u), 4);
    close(write_fd);
    memset(output, 0, sizeof(output));
    nread = read(read_fd, output, sizeof(output));
    TEST_ASSERT_EQ_INT(nread, 4);
    TEST_ASSERT_MEM_EQ(output, "pipe", 4u);
    close(read_fd);
    TEST_ASSERT_EQ_INT(rm_proc_terminate(pid, 0), RM_OK);
}

static void test_file_helpers(void)
{
    char dir[] = "/tmp/rm_proc_XXXXXX";
    char path[128];
    uint8_t buffer[64];
    size_t length = 0u;

    TEST_ASSERT(mkdtemp(dir) != NULL);
    (void)snprintf(path, sizeof(path), "%s/io.bin", dir);
    TEST_ASSERT_EQ_INT(rm_file_write(path, "file-data", 9u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_file_read(path, buffer, sizeof(buffer), &length),
                       RM_OK);
    TEST_ASSERT_EQ_U64(length, 9u);
    TEST_ASSERT_MEM_EQ(buffer, "file-data", 9u);
    TEST_ASSERT_EQ_INT(rm_file_write_str(path, "text"), RM_OK);
    TEST_ASSERT_EQ_INT(rm_file_read(path, buffer, sizeof(buffer), &length),
                       RM_OK);
    TEST_ASSERT_EQ_U64(length, 4u);
    TEST_ASSERT_MEM_EQ(buffer, "text", 4u);

    TEST_ASSERT_EQ_INT(rm_file_read("/tmp/definitely-missing-rm-file",
                                    buffer, sizeof(buffer), &length),
                       RM_ERR_IO);
    (void)unlink(path);
    (void)rmdir(dir);
}

int main(void)
{
    RUN_TEST(test_time);
    RUN_TEST(test_cond_timeout);
    RUN_TEST(test_log);
    RUN_TEST(test_proc_capture);
    RUN_TEST(test_proc_capture_env_key);
    RUN_TEST(test_proc_timeout);
    RUN_TEST(test_proc_spawn);
    RUN_TEST(test_file_helpers);
    return rm_test_summary("test_osal_log_proc");
}
