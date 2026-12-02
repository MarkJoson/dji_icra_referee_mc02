/*
 * RM MC02 v2 - L0 OS abstraction layer (POSIX).
 *
 * Thin, checked wrappers around the monotonic clock and pthread
 * primitives.  uClibc 0.9.33.2 provides pthread mutex/cond and
 * clock_gettime(CLOCK_MONOTONIC), so no fallbacks are required.
 */
#ifndef RM_OSAL_OSAL_H
#define RM_OSAL_OSAL_H

#include <pthread.h>
#include <stdint.h>
#include <time.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Time                                                                */
/* ------------------------------------------------------------------ */

/* Monotonic milliseconds / microseconds since an unspecified epoch. */
uint64_t rm_now_ms(void);
uint64_t rm_now_us(void);
/*
 * Wall-clock microseconds (gettimeofday).  This is the same clock as
 * rm_event_meta_t.pub_ts_us, so consumers comparing an event's
 * publication time against a locally recorded deadline must use this
 * source (rm_now_us() is CLOCK_MONOTONIC and never comparable).
 */
uint64_t rm_now_realtime_us(void);

void rm_sleep_ms(uint32_t ms);
void rm_sleep_us(uint32_t us);

/* Sleep until an absolute rm_now_ms()-based deadline (returns early on
 * clock anomalies only). */
void rm_sleep_until_ms(uint64_t deadline_ms);

/* ------------------------------------------------------------------ */
/* Threads                                                             */
/* ------------------------------------------------------------------ */

typedef void *(*rm_thread_fn_t)(void *arg);

typedef struct rm_thread {
    pthread_t handle;
    int started;
} rm_thread_t;

rm_err_t rm_thread_start(rm_thread_t *thread, rm_thread_fn_t fn, void *arg,
                         const char *name);
rm_err_t rm_thread_join(rm_thread_t *thread, void **retval);
rm_err_t rm_thread_detach(rm_thread_t *thread);

/* ------------------------------------------------------------------ */
/* Mutexes                                                             */
/* ------------------------------------------------------------------ */

typedef struct rm_mutex {
    pthread_mutex_t impl;
} rm_mutex_t;

rm_err_t rm_mutex_init(rm_mutex_t *mutex);
rm_err_t rm_mutex_destroy(rm_mutex_t *mutex);
rm_err_t rm_mutex_lock(rm_mutex_t *mutex);
rm_err_t rm_mutex_trylock(rm_mutex_t *mutex);
rm_err_t rm_mutex_unlock(rm_mutex_t *mutex);

/* ------------------------------------------------------------------ */
/* Condition variables (CLOCK_MONOTONIC based)                         */
/* ------------------------------------------------------------------ */

typedef struct rm_cond {
    pthread_cond_t impl;
    int monotonic; /* 1 when the condition uses CLOCK_MONOTONIC */
} rm_cond_t;

rm_err_t rm_cond_init(rm_cond_t *cond);
rm_err_t rm_cond_destroy(rm_cond_t *cond);
rm_err_t rm_cond_wait(rm_cond_t *cond, rm_mutex_t *mutex);
/* Returns RM_ERR_TIMEOUT when the relative timeout expires. */
rm_err_t rm_cond_timedwait_ms(rm_cond_t *cond, rm_mutex_t *mutex,
                              uint32_t timeout_ms);
rm_err_t rm_cond_signal(rm_cond_t *cond);
rm_err_t rm_cond_broadcast(rm_cond_t *cond);

#ifdef __cplusplus
}
#endif

#endif /* RM_OSAL_OSAL_H */
