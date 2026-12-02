/*
 * RM MC02 v2 - software timer manager (single timer thread).
 *
 * All timers are monotonic-clock based.  Callbacks run on the manager
 * thread and may stop/reset/delete timers, including themselves.
 */
#ifndef RM_CORE_STIMER_H
#define RM_CORE_STIMER_H

#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_stimer_mgr rm_stimer_mgr_t;
typedef struct rm_stimer rm_stimer_t;

typedef void (*rm_stimer_cb_t)(rm_stimer_t *timer, void *user);

rm_stimer_mgr_t *rm_stimer_mgr_create(void);
void rm_stimer_mgr_destroy(rm_stimer_mgr_t *mgr);

/* A new timer starts inactive.  period_ms == 0 means one-shot. */
rm_stimer_t *rm_stimer_create(rm_stimer_mgr_t *mgr, rm_stimer_cb_t cb,
                              void *user);

/* Fire once after delay_ms. */
rm_err_t rm_stimer_start(rm_stimer_t *timer, uint32_t delay_ms);

/* Periodically fire every period_ms (first fire after period_ms). */
rm_err_t rm_stimer_start_periodic(rm_stimer_t *timer, uint32_t period_ms);

/* Change the period of a timer (does not restart it). */
rm_err_t rm_stimer_set_period(rm_stimer_t *timer, uint32_t period_ms);

/* Stop, then schedule a one-shot delay_ms from now. */
rm_err_t rm_stimer_reset(rm_stimer_t *timer, uint32_t delay_ms);

rm_err_t rm_stimer_stop(rm_stimer_t *timer);

/*
 * Free the timer.  Safe to call from its own callback (the manager frees
 * it after the callback returns).
 */
rm_err_t rm_stimer_delete(rm_stimer_t *timer);

int rm_stimer_is_active(rm_stimer_t *timer);
uint32_t rm_stimer_period(rm_stimer_t *timer);
uint32_t rm_stimer_remaining_ms(rm_stimer_t *timer);

#ifdef __cplusplus
}
#endif

#endif /* RM_CORE_STIMER_H */
