/*
 * RM MC02 v2 - POSIX implementation of the L0 OSAL.
 */
#include "rm/osal/osal.h"

#include <errno.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#if defined(__GLIBC__) && !defined(__UCLIBC__)
#define RM_HAVE_PTHREAD_SETNAME 1
#else
#define RM_HAVE_PTHREAD_SETNAME 0
#endif

static uint64_t timespec_to_us(const struct timespec *ts)
{
    return (uint64_t)ts->tv_sec * 1000000u +
           (uint64_t)ts->tv_nsec / 1000u;
}

uint64_t rm_now_us(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return 0u;
    }
    return timespec_to_us(&ts);
}

uint64_t rm_now_ms(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return 0u;
    }
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

uint64_t rm_now_realtime_us(void)
{
    struct timeval tv;

    if (gettimeofday(&tv, NULL) != 0) {
        return 0u;
    }
    return (uint64_t)tv.tv_sec * 1000000u + (uint64_t)tv.tv_usec;
}

void rm_sleep_us(uint32_t us)
{
    struct timespec req;
    struct timespec rem;

    req.tv_sec = (time_t)(us / 1000000u);
    req.tv_nsec = (long)(us % 1000000u) * 1000L;
    while (nanosleep(&req, &rem) != 0) {
        if (errno != EINTR) {
            return;
        }
        req = rem;
    }
}

void rm_sleep_ms(uint32_t ms)
{
    /* Split large sleeps so ms * 1000 cannot overflow uint32_t. */
    while (ms > 1000000u) {
        rm_sleep_us(1000000000u);
        ms -= 1000000u;
    }
    if (ms > 0u) {
        rm_sleep_us(ms * 1000u);
    }
}

void rm_sleep_until_ms(uint64_t deadline_ms)
{
    for (;;) {
        uint64_t now = rm_now_ms();
        uint64_t remaining;

        if (now >= deadline_ms) {
            return;
        }
        remaining = deadline_ms - now;
        /* Sleep in bounded slices so a clock jump cannot over-sleep. */
        if (remaining > 1000u) {
            remaining = 1000u;
        }
        rm_sleep_ms((uint32_t)remaining);
    }
}

rm_err_t rm_thread_start(rm_thread_t *thread, rm_thread_fn_t fn, void *arg,
                         const char *name)
{
    int rc;

    if (thread == NULL || fn == NULL) {
        return RM_ERR_PARAM;
    }
    thread->started = 0;
    rc = pthread_create(&thread->handle, NULL, fn, arg);
    if (rc != 0) {
        return RM_ERR_IO;
    }
    thread->started = 1;
#if RM_HAVE_PTHREAD_SETNAME
    if (name != NULL && name[0] != '\0') {
        (void)pthread_setname_np(thread->handle, name);
    }
#else
    RM_UNUSED(name);
#endif
    return RM_OK;
}

rm_err_t rm_thread_join(rm_thread_t *thread, void **retval)
{
    if (thread == NULL || !thread->started) {
        return RM_ERR_PARAM;
    }
    if (pthread_join(thread->handle, retval) != 0) {
        return RM_ERR_IO;
    }
    thread->started = 0;
    return RM_OK;
}

rm_err_t rm_thread_detach(rm_thread_t *thread)
{
    if (thread == NULL || !thread->started) {
        return RM_ERR_PARAM;
    }
    if (pthread_detach(thread->handle) != 0) {
        return RM_ERR_IO;
    }
    thread->started = 0;
    return RM_OK;
}

rm_err_t rm_mutex_init(rm_mutex_t *mutex)
{
    if (mutex == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_mutex_init(&mutex->impl, NULL) == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_mutex_destroy(rm_mutex_t *mutex)
{
    if (mutex == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_mutex_destroy(&mutex->impl) == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_mutex_lock(rm_mutex_t *mutex)
{
    if (mutex == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_mutex_lock(&mutex->impl) == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_mutex_trylock(rm_mutex_t *mutex)
{
    int rc;

    if (mutex == NULL) {
        return RM_ERR_PARAM;
    }
    rc = pthread_mutex_trylock(&mutex->impl);
    if (rc == 0) {
        return RM_OK;
    }
    return rc == EBUSY ? RM_ERR_BUSY : RM_ERR_IO;
}

rm_err_t rm_mutex_unlock(rm_mutex_t *mutex)
{
    if (mutex == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_mutex_unlock(&mutex->impl) == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_cond_init(rm_cond_t *cond)
{
    pthread_condattr_t attr;
    int rc = -1;

    if (cond == NULL) {
        return RM_ERR_PARAM;
    }
    cond->monotonic = 0;
    if (pthread_condattr_init(&attr) == 0) {
        if (pthread_condattr_setclock(&attr, CLOCK_MONOTONIC) == 0) {
            cond->monotonic = 1;
        }
        rc = pthread_cond_init(&cond->impl, &attr);
        (void)pthread_condattr_destroy(&attr);
    }
    if (rc != 0) {
        cond->monotonic = 0;
        rc = pthread_cond_init(&cond->impl, NULL);
    }
    return rc == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_cond_destroy(rm_cond_t *cond)
{
    if (cond == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_cond_destroy(&cond->impl) == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_cond_wait(rm_cond_t *cond, rm_mutex_t *mutex)
{
    if (cond == NULL || mutex == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_cond_wait(&cond->impl, &mutex->impl) == 0 ? RM_OK
                                                            : RM_ERR_IO;
}

rm_err_t rm_cond_timedwait_ms(rm_cond_t *cond, rm_mutex_t *mutex,
                              uint32_t timeout_ms)
{
    struct timespec ts;
    int rc;

    if (cond == NULL || mutex == NULL) {
        return RM_ERR_PARAM;
    }

    if (cond->monotonic) {
        uint64_t deadline_us;

        if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
            return RM_ERR_IO;
        }
        deadline_us = timespec_to_us(&ts) + (uint64_t)timeout_ms * 1000u;
        ts.tv_sec = (time_t)(deadline_us / 1000000u);
        ts.tv_nsec = (long)(deadline_us % 1000000u) * 1000L;
    } else {
        struct timeval tv;
        uint64_t deadline_us;

        if (gettimeofday(&tv, NULL) != 0) {
            return RM_ERR_IO;
        }
        deadline_us = (uint64_t)tv.tv_sec * 1000000u +
                      (uint64_t)tv.tv_usec +
                      (uint64_t)timeout_ms * 1000u;
        ts.tv_sec = (time_t)(deadline_us / 1000000u);
        ts.tv_nsec = (long)(deadline_us % 1000000u) * 1000L;
    }

    rc = pthread_cond_timedwait(&cond->impl, &mutex->impl, &ts);
    if (rc == 0) {
        return RM_OK;
    }
    return rc == ETIMEDOUT ? RM_ERR_TIMEOUT : RM_ERR_IO;
}

rm_err_t rm_cond_signal(rm_cond_t *cond)
{
    if (cond == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_cond_signal(&cond->impl) == 0 ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_cond_broadcast(rm_cond_t *cond)
{
    if (cond == NULL) {
        return RM_ERR_PARAM;
    }
    return pthread_cond_broadcast(&cond->impl) == 0 ? RM_OK : RM_ERR_IO;
}
