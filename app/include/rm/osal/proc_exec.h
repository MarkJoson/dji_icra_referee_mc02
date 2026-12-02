/*
 * RM MC02 v2 - safe process execution and direct file I/O.
 *
 * Replaces the golden app's fix_system()/get_popen_result() shell string
 * construction with fork/execvp argv vectors.  No shell is ever involved,
 * so SSID/PSK/interface values cannot be interpreted as commands.
 */
#ifndef RM_OSAL_PROC_EXEC_H
#define RM_OSAL_PROC_EXEC_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_proc_status {
    int exit_code; /* process exit status when exited normally */
    int signaled;  /* non-zero when killed by a signal */
    int signal;    /* signal number when signaled */
} rm_proc_status_t;

/*
 * Fork + execvp argv (argv[0] is the program, argv must be NULL
 * terminated), wait for completion with a bounded timeout.
 *
 * timeout_ms == 0 means "no timeout".  On timeout the child is sent
 * SIGKILL and RM_ERR_TIMEOUT is returned.  status may be NULL.
 */
rm_err_t rm_proc_run(const char *const argv[], uint32_t timeout_ms,
                     rm_proc_status_t *status);

/*
 * Same as rm_proc_run(), but captures the child's stdout into out.
 * stderr is left attached to the caller unless merge_stderr is non-zero.
 * The output is NUL terminated when cap > 0.  *out_len receives the
 * number of bytes stored (excluding the terminator).  Output beyond cap
 * is drained and discarded.
 */
rm_err_t rm_proc_capture(const char *const argv[], char *out, size_t cap,
                         size_t *out_len, int merge_stderr,
                         uint32_t timeout_ms, rm_proc_status_t *status);

/*
 * Stream the child's stdout and return the value of the first
 * "key=value" environment line.  Unlike rm_proc_capture(), the search is
 * not bounded by a fixed total capture size: the pipe is parsed line by
 * line while it is drained, so a key that appears after hundreds of
 * preceding entries (well beyond 16 KiB) is still found.  The whole pipe
 * is always drained before the child is reaped.
 *
 * out receives up to cap-1 value bytes plus a NUL terminator (a trailing
 * newline is not included).  *out_len receives the stored length.
 * Returns RM_OK when the key was found, RM_ERR_NOENT when the child
 * produced no matching line, RM_ERR_TIMEOUT on timeout and RM_ERR_IO on
 * pipe errors.
 */
rm_err_t rm_proc_capture_env_key(const char *const argv[], const char *key,
                                 char *out, size_t cap, size_t *out_len,
                                 int merge_stderr, uint32_t timeout_ms,
                                 rm_proc_status_t *status);

/*
 * Start argv with pipes attached to the child's stdin/stdout.  Returns
 * the pid and both parent-side file descriptors (blocking I/O; set
 * O_NONBLOCK yourself if needed).  On failure all outputs are -1.
 */
rm_err_t rm_proc_spawn(const char *const argv[], pid_t *pid_out,
                       int *write_fd, int *read_fd);

/* Send sig to pid, then reap it with a bounded wait. */
rm_err_t rm_proc_terminate(pid_t pid, int sig);

/* ------------------------------------------------------------------ */
/* Direct file helpers (for /proc, /sys and small config files)        */
/* ------------------------------------------------------------------ */

/* Read up to cap bytes.  Returns RM_OK with *out_len set. */
rm_err_t rm_file_read(const char *path, void *buf, size_t cap,
                      size_t *out_len);

/* Write exactly len bytes (O_WRONLY|O_CREAT|O_TRUNC, mode 0644). */
rm_err_t rm_file_write(const char *path, const void *data, size_t len);

/* Convenience wrapper for NUL terminated strings. */
rm_err_t rm_file_write_str(const char *path, const char *text);

#ifdef __cplusplus
}
#endif

#endif /* RM_OSAL_PROC_EXEC_H */
