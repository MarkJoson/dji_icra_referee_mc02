/*
 * RM MC02 v2 - leveled text and binary logging.
 *
 * Sinks are pluggable and called synchronously.  By default log lines are
 * written to stdout (levels < ERROR) or stderr (ERROR/FATAL).  A remote
 * transport callback can additionally forward text lines and structured
 * binary records (for the golden app's UDP text/binary log sockets).
 */
#ifndef RM_CORE_LOG_H
#define RM_CORE_LOG_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum rm_log_level {
    RM_LOG_TRACE = 0,
    RM_LOG_DEBUG = 1,
    RM_LOG_INFO = 2,
    RM_LOG_WARN = 3,
    RM_LOG_ERROR = 4,
    RM_LOG_FATAL = 5,
    RM_LOG_OFF = 6
} rm_log_level_t;

typedef void (*rm_log_sink_fn)(void *ctx, rm_log_level_t level,
                               const char *line, size_t len);

typedef struct rm_log_sink {
    rm_log_sink_fn fn;
    void *ctx;
} rm_log_sink_t;

/*
 * Source metadata delivered with every remote text record.  The golden
 * debug_log() prefixes each UDP 0x002C payload with a semicolon-delimited
 * header ("%s;%d;%s;%d;%08x;%08x;%d;") built from the startup
 * debug_log_init() configuration -- module name, source id, source name,
 * flags, 0x00010001 and the byte-swapped APP version -- not from the
 * call site.  file/line/func are kept as optional local diagnostics;
 * severity is the golden debug_log() call argument (clamped to the 0..4
 * range accepted by debug_log()).  Values may be NULL/0 when the caller
 * used the plain rm_log_* helpers.
 */
typedef struct rm_log_meta {
    const char *file;
    int line;
    const char *func;
    rm_log_level_t severity;
} rm_log_meta_t;

/*
 * Remote transport: binary == 0 for text (meta + raw formatted message),
 * 1 for binary blobs (the caller's payload verbatim, no local record
 * header).  Local sinks keep receiving the formatted "[L] time msg\n"
 * line / tagged binary record.
 */
typedef rm_err_t (*rm_log_remote_fn)(void *ctx, int binary,
                                     const rm_log_meta_t *meta,
                                     const void *data, size_t len);

#define RM_LOG_MAX_SINKS 4

void rm_log_set_level(rm_log_level_t level);
rm_log_level_t rm_log_get_level(void);

/* Replaces the current sink table; entries with fn == NULL are ignored. */
rm_err_t rm_log_set_sinks(const rm_log_sink_t *sinks, size_t count);
void rm_log_clear_sinks(void);

/* Register (or clear with remote == NULL) the remote transport. */
void rm_log_set_remote(rm_log_remote_fn remote, void *ctx);

/* Formatted text log. */
void rm_log_text(rm_log_level_t level, const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 2, 3)))
#endif
    ;

void rm_log_vtext(rm_log_level_t level, const char *fmt, va_list ap);

/*
 * Metadata-aware text log.  The plain helpers above pass no source
 * metadata; call sites that want byte-exact golden 0x002C remote
 * payloads use this entry point (file/line/func are copied into the
 * remote header, never into the local stdout line).
 */
void rm_log_vtext_meta(rm_log_level_t level, const char *file, int line,
                       const char *func, const char *fmt, va_list ap);
void rm_log_text_meta(rm_log_level_t level, const char *file, int line,
                      const char *func, const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 5, 6)))
#endif
    ;

/*
 * Local binary log record layout (big-endian):
 *   u32 tag; u32 len; u64 timestamp_ms; payload[len]
 * Local sinks receive the complete record.  The remote transport
 * receives the caller's payload verbatim (golden debug_log_binary()
 * forwards the raw blob as the 0x002D body).
 */
typedef struct rm_log_bin_hdr {
    uint32_t tag;
    uint32_t len;
    uint64_t timestamp_ms;
} rm_log_bin_hdr_t;

void rm_log_binary(rm_log_level_t level, uint32_t tag, const void *payload,
                   size_t len);

/*
 * Convenience wrappers.  These are macros so every call site captures
 * its source metadata; the remote text transport therefore always sees a
 * fully populated golden 0x002C semicolon header.
 */
#define RM_LOG_AT(level_, fmt_, ...)                                       \
    rm_log_text_meta((level_), __FILE__, __LINE__, __func__, (fmt_),       \
                     ##__VA_ARGS__)
#define rm_log_debug(fmt_, ...) RM_LOG_AT(RM_LOG_DEBUG, fmt_, ##__VA_ARGS__)
#define rm_log_info(fmt_, ...) RM_LOG_AT(RM_LOG_INFO, fmt_, ##__VA_ARGS__)
#define rm_log_warn(fmt_, ...) RM_LOG_AT(RM_LOG_WARN, fmt_, ##__VA_ARGS__)
#define rm_log_error(fmt_, ...) RM_LOG_AT(RM_LOG_ERROR, fmt_, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif /* RM_CORE_LOG_H */
