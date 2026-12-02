/*
 * RM MC02 v2 - software timer manager.
 */
#include "rm/core/stimer.h"

#include <stdlib.h>

#include "rm/osal/osal.h"

struct rm_stimer {
    rm_stimer_mgr_t *manager;
    rm_stimer_cb_t callback;
    void *user;
    uint32_t period_ms;
    uint64_t deadline_ms;
    int active;
    int deleted;
    int firing;
    int in_active;
    int in_all;
    rm_stimer_t *active_next;
    rm_stimer_t *active_prev;
    rm_stimer_t *all_next;
};

struct rm_stimer_mgr {
    rm_mutex_t mutex;
    rm_cond_t cond;
    rm_thread_t thread;
    int running;
    rm_stimer_t *active_head;
    rm_stimer_t *all_head;
};

static void active_insert(rm_stimer_mgr_t *mgr, rm_stimer_t *timer)
{
    if (timer->in_active) {
        return;
    }
    timer->active_prev = NULL;
    timer->active_next = mgr->active_head;
    if (mgr->active_head != NULL) {
        mgr->active_head->active_prev = timer;
    }
    mgr->active_head = timer;
    timer->in_active = 1;
}

static void active_remove(rm_stimer_mgr_t *mgr, rm_stimer_t *timer)
{
    if (!timer->in_active) {
        return;
    }
    if (timer->active_prev != NULL) {
        timer->active_prev->active_next = timer->active_next;
    } else {
        mgr->active_head = timer->active_next;
    }
    if (timer->active_next != NULL) {
        timer->active_next->active_prev = timer->active_prev;
    }
    timer->active_next = NULL;
    timer->active_prev = NULL;
    timer->in_active = 0;
}

static void all_insert(rm_stimer_mgr_t *mgr, rm_stimer_t *timer)
{
    timer->all_next = mgr->all_head;
    mgr->all_head = timer;
    timer->in_all = 1;
}

static void all_remove(rm_stimer_mgr_t *mgr, rm_stimer_t *timer)
{
    rm_stimer_t **slot = &mgr->all_head;

    while (*slot != NULL) {
        if (*slot == timer) {
            *slot = timer->all_next;
            timer->all_next = NULL;
            timer->in_all = 0;
            return;
        }
        slot = &(*slot)->all_next;
    }
}

static rm_stimer_t *earliest_timer(rm_stimer_mgr_t *mgr)
{
    rm_stimer_t *timer = mgr->active_head;
    rm_stimer_t *best = NULL;

    while (timer != NULL) {
        if (best == NULL || timer->deadline_ms < best->deadline_ms) {
            best = timer;
        }
        timer = timer->active_next;
    }
    return best;
}

static void *stimer_thread(void *arg)
{
    rm_stimer_mgr_t *mgr = (rm_stimer_mgr_t *)arg;

    (void)rm_mutex_lock(&mgr->mutex);
    while (mgr->running) {
        uint64_t now = rm_now_ms();
        rm_stimer_t *timer = earliest_timer(mgr);

        if (timer == NULL) {
            (void)rm_cond_wait(&mgr->cond, &mgr->mutex);
            continue;
        }
        if (timer->deadline_ms > now) {
            uint64_t remaining = timer->deadline_ms - now;

            if (remaining > 0xffffffffu) {
                remaining = 0xffffffffu;
            }
            (void)rm_cond_timedwait_ms(&mgr->cond, &mgr->mutex,
                                       (uint32_t)remaining);
            continue;
        }

        timer->firing++;
        if (timer->period_ms > 0u) {
            timer->deadline_ms = now + timer->period_ms;
        } else {
            timer->active = 0;
            active_remove(mgr, timer);
        }
        (void)rm_mutex_unlock(&mgr->mutex);

        if (timer->callback != NULL) {
            timer->callback(timer, timer->user);
        }

        (void)rm_mutex_lock(&mgr->mutex);
        timer->firing--;
        if (timer->deleted && timer->firing == 0) {
            (void)rm_mutex_unlock(&mgr->mutex);
            free(timer);
            (void)rm_mutex_lock(&mgr->mutex);
        }
    }
    (void)rm_mutex_unlock(&mgr->mutex);
    return NULL;
}

rm_stimer_mgr_t *rm_stimer_mgr_create(void)
{
    rm_stimer_mgr_t *mgr = (rm_stimer_mgr_t *)calloc(1u, sizeof(*mgr));

    if (mgr == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&mgr->mutex) != RM_OK) {
        free(mgr);
        return NULL;
    }
    if (rm_cond_init(&mgr->cond) != RM_OK) {
        (void)rm_mutex_destroy(&mgr->mutex);
        free(mgr);
        return NULL;
    }
    mgr->running = 1;
    if (rm_thread_start(&mgr->thread, stimer_thread, mgr, "rm_stimer") !=
        RM_OK) {
        (void)rm_cond_destroy(&mgr->cond);
        (void)rm_mutex_destroy(&mgr->mutex);
        free(mgr);
        return NULL;
    }
    return mgr;
}

void rm_stimer_mgr_destroy(rm_stimer_mgr_t *mgr)
{
    rm_stimer_t *timer;

    if (mgr == NULL) {
        return;
    }
    (void)rm_mutex_lock(&mgr->mutex);
    mgr->running = 0;
    (void)rm_cond_broadcast(&mgr->cond);
    (void)rm_mutex_unlock(&mgr->mutex);
    (void)rm_thread_join(&mgr->thread, NULL);

    timer = mgr->all_head;
    while (timer != NULL) {
        rm_stimer_t *next = timer->all_next;

        free(timer);
        timer = next;
    }
    mgr->all_head = NULL;
    mgr->active_head = NULL;
    (void)rm_cond_destroy(&mgr->cond);
    (void)rm_mutex_destroy(&mgr->mutex);
    free(mgr);
}

rm_stimer_t *rm_stimer_create(rm_stimer_mgr_t *mgr, rm_stimer_cb_t cb,
                              void *user)
{
    rm_stimer_t *timer;

    if (mgr == NULL) {
        return NULL;
    }
    timer = (rm_stimer_t *)calloc(1u, sizeof(*timer));
    if (timer == NULL) {
        return NULL;
    }
    timer->manager = mgr;
    timer->callback = cb;
    timer->user = user;
    (void)rm_mutex_lock(&mgr->mutex);
    all_insert(mgr, timer);
    (void)rm_mutex_unlock(&mgr->mutex);
    return timer;
}

static rm_err_t timer_schedule(rm_stimer_t *timer, uint64_t delay_ms,
                               uint32_t period_ms)
{
    rm_stimer_mgr_t *mgr;

    if (timer == NULL) {
        return RM_ERR_PARAM;
    }
    mgr = timer->manager;
    (void)rm_mutex_lock(&mgr->mutex);
    if (timer->deleted) {
        (void)rm_mutex_unlock(&mgr->mutex);
        return RM_ERR_STATE;
    }
    timer->period_ms = period_ms;
    timer->active = 1;
    timer->deadline_ms = rm_now_ms() + delay_ms;
    active_insert(mgr, timer);
    (void)rm_cond_broadcast(&mgr->cond);
    (void)rm_mutex_unlock(&mgr->mutex);
    return RM_OK;
}

rm_err_t rm_stimer_start(rm_stimer_t *timer, uint32_t delay_ms)
{
    return timer_schedule(timer, (uint64_t)delay_ms, 0u);
}

rm_err_t rm_stimer_start_periodic(rm_stimer_t *timer, uint32_t period_ms)
{
    if (period_ms == 0u) {
        return RM_ERR_PARAM;
    }
    return timer_schedule(timer, (uint64_t)period_ms, period_ms);
}

rm_err_t rm_stimer_set_period(rm_stimer_t *timer, uint32_t period_ms)
{
    rm_stimer_mgr_t *mgr;

    if (timer == NULL) {
        return RM_ERR_PARAM;
    }
    mgr = timer->manager;
    (void)rm_mutex_lock(&mgr->mutex);
    if (timer->deleted) {
        (void)rm_mutex_unlock(&mgr->mutex);
        return RM_ERR_STATE;
    }
    timer->period_ms = period_ms;
    (void)rm_mutex_unlock(&mgr->mutex);
    return RM_OK;
}

rm_err_t rm_stimer_reset(rm_stimer_t *timer, uint32_t delay_ms)
{
    rm_stimer_mgr_t *mgr;

    if (timer == NULL) {
        return RM_ERR_PARAM;
    }
    mgr = timer->manager;
    (void)rm_mutex_lock(&mgr->mutex);
    if (timer->deleted) {
        (void)rm_mutex_unlock(&mgr->mutex);
        return RM_ERR_STATE;
    }
    timer->active = 1;
    timer->deadline_ms = rm_now_ms() + (uint64_t)delay_ms;
    active_insert(mgr, timer);
    (void)rm_cond_broadcast(&mgr->cond);
    (void)rm_mutex_unlock(&mgr->mutex);
    return RM_OK;
}

rm_err_t rm_stimer_stop(rm_stimer_t *timer)
{
    rm_stimer_mgr_t *mgr;

    if (timer == NULL) {
        return RM_ERR_PARAM;
    }
    mgr = timer->manager;
    (void)rm_mutex_lock(&mgr->mutex);
    if (timer->deleted) {
        (void)rm_mutex_unlock(&mgr->mutex);
        return RM_ERR_STATE;
    }
    timer->active = 0;
    active_remove(mgr, timer);
    (void)rm_mutex_unlock(&mgr->mutex);
    return RM_OK;
}

rm_err_t rm_stimer_delete(rm_stimer_t *timer)
{
    rm_stimer_mgr_t *mgr;
    int free_now;

    if (timer == NULL) {
        return RM_ERR_PARAM;
    }
    mgr = timer->manager;
    (void)rm_mutex_lock(&mgr->mutex);
    if (timer->deleted) {
        (void)rm_mutex_unlock(&mgr->mutex);
        return RM_ERR_STATE;
    }
    timer->deleted = 1;
    timer->active = 0;
    active_remove(mgr, timer);
    all_remove(mgr, timer);
    free_now = timer->firing == 0;
    (void)rm_mutex_unlock(&mgr->mutex);

    if (free_now) {
        free(timer);
    }
    return RM_OK;
}

int rm_stimer_is_active(rm_stimer_t *timer)
{
    int active;

    if (timer == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&timer->manager->mutex);
    active = timer->active;
    (void)rm_mutex_unlock(&timer->manager->mutex);
    return active;
}

uint32_t rm_stimer_period(rm_stimer_t *timer)
{
    uint32_t period;

    if (timer == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&timer->manager->mutex);
    period = timer->period_ms;
    (void)rm_mutex_unlock(&timer->manager->mutex);
    return period;
}

uint32_t rm_stimer_remaining_ms(rm_stimer_t *timer)
{
    uint64_t now;
    uint32_t remaining = 0u;

    if (timer == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&timer->manager->mutex);
    now = rm_now_ms();
    if (timer->active && timer->deadline_ms > now) {
        uint64_t diff = timer->deadline_ms - now;

        remaining = diff > 0xffffffffu ? 0xffffffffu : (uint32_t)diff;
    }
    (void)rm_mutex_unlock(&timer->manager->mutex);
    return remaining;
}
