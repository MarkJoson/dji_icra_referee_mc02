/*
 * RM MC02 v2 - logging core.
 */
#include "rm/core/log.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"

#define RM_LOG_LINE_MAX 512u
#define RM_LOG_PREFIX_MAX 64u

static rm_mutex_t g_log_mutex = {PTHREAD_MUTEX_INITIALIZER};
static volatile int g_log_level = RM_LOG_INFO;
static rm_log_sink_t g_log_sinks[RM_LOG_MAX_SINKS];
static size_t g_log_sink_count;
static rm_log_remote_fn g_log_remote;
static void *g_log_remote_ctx;

static char level_char(rm_log_level_t level)
{
    switch (level) {
    case RM_LOG_TRACE:
        return 'T';
    case RM_LOG_DEBUG:
        return 'D';
    case RM_LOG_INFO:
        return 'I';
    case RM_LOG_WARN:
        return 'W';
    case RM_LOG_ERROR:
        return 'E';
    case RM_LOG_FATAL:
        return 'F';
    default:
        return '?';
    }
}

void rm_log_set_level(rm_log_level_t level)
{
    g_log_level = (int)level;
}

rm_log_level_t rm_log_get_level(void)
{
    return (rm_log_level_t)g_log_level;
}

rm_err_t rm_log_set_sinks(const rm_log_sink_t *sinks, size_t count)
{
    size_t i;
    size_t stored = 0;

    if (count > 0u && sinks == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&g_log_mutex);
    g_log_sink_count = 0u;
    for (i = 0; i < count && stored < RM_LOG_MAX_SINKS; i++) {
        if (sinks[i].fn == NULL) {
            continue;
        }
        g_log_sinks[stored] = sinks[i];
        stored++;
    }
    g_log_sink_count = stored;
    (void)rm_mutex_unlock(&g_log_mutex);
    return RM_OK;
}

void rm_log_clear_sinks(void)
{
    (void)rm_mutex_lock(&g_log_mutex);
    g_log_sink_count = 0u;
    (void)rm_mutex_unlock(&g_log_mutex);
}

void rm_log_set_remote(rm_log_remote_fn remote, void *ctx)
{
    (void)rm_mutex_lock(&g_log_mutex);
    g_log_remote = remote;
    g_log_remote_ctx = ctx;
    (void)rm_mutex_unlock(&g_log_mutex);
}

static void log_snapshot(rm_log_sink_t *sinks, size_t *count,
                         rm_log_remote_fn *remote, void **remote_ctx)
{
    (void)rm_mutex_lock(&g_log_mutex);
    memcpy(sinks, g_log_sinks, sizeof(g_log_sinks));
    *count = g_log_sink_count;
    *remote = g_log_remote;
    *remote_ctx = g_log_remote_ctx;
    (void)rm_mutex_unlock(&g_log_mutex);
}

static void log_emit_text(rm_log_level_t level, const rm_log_meta_t *meta,
                          const char *message, size_t message_len,
                          const char *line, size_t line_len)
{
    rm_log_sink_t sinks[RM_LOG_MAX_SINKS];
    size_t count;
    rm_log_remote_fn remote;
    void *remote_ctx;
    size_t i;

    log_snapshot(sinks, &count, &remote, &remote_ctx);
    if (count == 0u) {
        FILE *stream = level >= RM_LOG_ERROR ? stderr : stdout;

        (void)fwrite(line, 1u, line_len, stream);
        (void)fflush(stream);
    } else {
        for (i = 0; i < count; i++) {
            sinks[i].fn(sinks[i].ctx, level, line, line_len);
        }
    }
    if (remote != NULL) {
        /*
         * P0-3: the UDP 0x002C body is the raw formatted message plus
         * source metadata -- never the local "[L] uptime ..." line.
         */
        (void)remote(remote_ctx, 0, meta, message, message_len);
    }
}

void rm_log_vtext_meta(rm_log_level_t level, const char *file, int line_no,
                       const char *func, const char *fmt, va_list ap)
{
    char message[RM_LOG_LINE_MAX];
    char line[RM_LOG_LINE_MAX + RM_LOG_PREFIX_MAX];
    rm_log_meta_t meta;
    int msg_len;
    int line_len;
    size_t message_len;

    if ((int)level < g_log_level || level == RM_LOG_OFF ||
        g_log_level == (int)RM_LOG_OFF) {
        return;
    }
    msg_len = vsnprintf(message, sizeof(message), fmt, ap);
    if (msg_len < 0) {
        (void)snprintf(message, sizeof(message), "(log format error)");
        msg_len = (int)strlen(message);
    }
    message_len = (size_t)msg_len < sizeof(message) ? (size_t)msg_len
                                                   : sizeof(message) - 1u;
    line_len = snprintf(line, sizeof(line), "[%c] %" PRIu64 " %s\n",
                        level_char(level), rm_now_ms(), message);
    if (line_len <= 0) {
        return;
    }
    if ((size_t)line_len >= sizeof(line)) {
        line_len = (int)sizeof(line) - 1;
    }
    meta.file = file;
    meta.line = line_no;
    meta.func = func;
    meta.severity = level;
    log_emit_text(level, &meta, message, message_len, line,
                  (size_t)line_len);
}

void rm_log_vtext(rm_log_level_t level, const char *fmt, va_list ap)
{
    rm_log_vtext_meta(level, NULL, 0, NULL, fmt, ap);
}

void rm_log_text_meta(rm_log_level_t level, const char *file, int line,
                      const char *func, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    rm_log_vtext_meta(level, file, line, func, fmt, ap);
    va_end(ap);
}

void rm_log_text(rm_log_level_t level, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    rm_log_vtext(level, fmt, ap);
    va_end(ap);
}

void rm_log_binary(rm_log_level_t level, uint32_t tag, const void *payload,
                   size_t len)
{
    rm_log_sink_t sinks[RM_LOG_MAX_SINKS];
    size_t count;
    rm_log_remote_fn remote;
    void *remote_ctx;
    rm_log_meta_t meta;
    uint8_t *record;
    size_t record_len;
    size_t i;

    if ((int)level < g_log_level || level == RM_LOG_OFF ||
        g_log_level == (int)RM_LOG_OFF) {
        return;
    }
    if (len > 0u && payload == NULL) {
        return;
    }
    if (len > 0xffffffffu) {
        return;
    }
    log_snapshot(sinks, &count, &remote, &remote_ctx);
    if (count == 0u && remote == NULL) {
        return;
    }
    record = NULL;
    record_len = sizeof(rm_log_bin_hdr_t) + len;
    if (count > 0u) {
        /* Local sinks keep the tagged record (tag/len/timestamp/blob). */
        record = (uint8_t *)malloc(record_len);
        if (record == NULL) {
            return;
        }
        rm_put_be32(record, tag);
        rm_put_be32(record + 4u, (uint32_t)len);
        rm_put_be64(record + 8u, rm_now_ms());
        if (len > 0u) {
            memcpy(record + sizeof(rm_log_bin_hdr_t), payload, len);
        }
        for (i = 0; i < count; i++) {
            sinks[i].fn(sinks[i].ctx, level, (const char *)record,
                        record_len);
        }
        free(record);
    }
    if (remote != NULL) {
        /*
         * P0-3: golden debug_log_binary() sends the caller's blob as the
         * 0x002D payload verbatim -- no tag/len/timestamp prefix.
         */
        meta.file = NULL;
        meta.line = 0;
        meta.func = NULL;
        meta.severity = level;
        (void)remote(remote_ctx, 1, &meta, payload, len);
    }
}

