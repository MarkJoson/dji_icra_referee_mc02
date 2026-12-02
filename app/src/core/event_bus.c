/*
 * RM MC02 v2 - publish/subscribe event bus with per-subscriber queues.
 */
#include "rm/core/event_bus.h"

#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#include "rm/core/endian.h"
#include "rm/core/ringbuf.h"
#include "rm/osal/osal.h"

/*
 * Inbox record layout (all fields big-endian): {u32 topic; u32 len;
 * u64 pub_ts_us; u8 payload[max_payload]}.
 */
#define RM_INBOX_RECORD_HDR 16u
/* Subscription queue record: {u32 len; u64 pub_ts_us; payload}. */
#define RM_SUB_RECORD_HDR 12u

typedef struct rm_event_attach {
    uint32_t topic;
    size_t payload_size;
    size_t max_queued;
    size_t queued;
    int latest;
    int has_latest;
    uint8_t *latest_payload;
    uint64_t latest_ts_us;
    rm_event_inbox_cb_t callback;
    rm_event_inbox_cb_ex_t callback_ex;
    int has_ex;
    void *user;
    struct rm_event_attach *next;
} rm_event_attach_t;

struct rm_event_inbox {
    rm_event_bus_t *bus;
    size_t depth;
    size_t max_payload;
    size_t record_size;
    size_t head;
    size_t tail;
    size_t count;
    uint8_t *records;
    rm_event_attach_t *attach;
    rm_cond_t cond;
    uint8_t *drain_scratch;
    rm_mutex_t drain_lock;
    uint64_t dropped;
    int active;
    rm_event_inbox_t *next;
    rm_event_inbox_t *prev;
};

struct rm_event_bus {
    rm_mutex_t mutex;
    rm_event_sub_t *head;
    rm_event_inbox_t *inbox_head;
};

struct rm_event_sub {
    rm_event_bus_t *bus;
    uint32_t topic;
    size_t payload_size;
    size_t depth;
    rm_event_cb_t callback;
    rm_event_cb_ex_t callback_ex;
    int has_ex;
    void *user;
    rm_ringbuf_t *queue; /* NULL for latest-value subscriptions */
    uint8_t *publish_scratch;
    uint8_t *dispatch_scratch;
    rm_cond_t cond;
    uint64_t dropped;
    int active;
    int latest;
    int has_latest;
    uint8_t *latest_payload;
    uint64_t latest_ts_us;
    rm_event_sub_t *next;
    rm_event_sub_t *prev;
};

static size_t event_record_size(const rm_event_sub_t *sub)
{
    return RM_SUB_RECORD_HDR + sub->payload_size;
}

static void event_meta_from_us(uint64_t ts_us, rm_event_meta_t *meta)
{
    if (meta != NULL) {
        meta->pub_ts_us = ts_us;
        meta->pub_ts_ms = ts_us / 1000u;
    }
}

static void sub_free(rm_event_sub_t *sub)
{
    rm_ringbuf_destroy(sub->queue);
    (void)rm_cond_destroy(&sub->cond);
    free(sub->publish_scratch);
    free(sub->dispatch_scratch);
    free(sub->latest_payload);
    free(sub);
}

static void sub_unlink(rm_event_sub_t *sub)
{
    rm_event_bus_t *bus = sub->bus;

    if (sub->prev != NULL) {
        sub->prev->next = sub->next;
    } else {
        bus->head = sub->next;
    }
    if (sub->next != NULL) {
        sub->next->prev = sub->prev;
    }
    sub->next = NULL;
    sub->prev = NULL;
}

rm_event_bus_t *rm_event_bus_create(void)
{
    rm_event_bus_t *bus = (rm_event_bus_t *)calloc(1u, sizeof(*bus));

    if (bus == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&bus->mutex) != RM_OK) {
        free(bus);
        return NULL;
    }
    return bus;
}

static void inbox_free(rm_event_inbox_t *inbox)
{
    rm_event_attach_t *attach = inbox->attach;

    while (attach != NULL) {
        rm_event_attach_t *next = attach->next;

        free(attach->latest_payload);
        free(attach);
        attach = next;
    }
    free(inbox->records);
    free(inbox->drain_scratch);
    (void)rm_cond_destroy(&inbox->cond);
    (void)rm_mutex_destroy(&inbox->drain_lock);
    free(inbox);
}

void rm_event_bus_destroy(rm_event_bus_t *bus)
{
    rm_event_sub_t *sub;
    rm_event_inbox_t *inbox;

    if (bus == NULL) {
        return;
    }
    sub = bus->head;
    while (sub != NULL) {
        rm_event_sub_t *next = sub->next;

        sub_free(sub);
        sub = next;
    }
    inbox = bus->inbox_head;
    while (inbox != NULL) {
        rm_event_inbox_t *next = inbox->next;

        inbox_free(inbox);
        inbox = next;
    }
    bus->head = NULL;
    bus->inbox_head = NULL;
    (void)rm_mutex_destroy(&bus->mutex);
    free(bus);
}

static rm_err_t subscribe_common(rm_event_bus_t *bus, uint32_t topic,
                                 size_t payload_size, size_t queue_depth,
                                 rm_event_cb_t cb, rm_event_cb_ex_t cb_ex,
                                 int latest, void *user,
                                 rm_event_sub_t **out)
{
    rm_event_sub_t *sub;
    size_t record_size;
    size_t queue_capacity;

    if (bus == NULL || out == NULL ||
        (!latest && queue_depth == 0u) || payload_size > 0xffffffffu) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    sub = (rm_event_sub_t *)calloc(1u, sizeof(*sub));
    if (sub == NULL) {
        return RM_ERR_NOMEM;
    }
    if (rm_cond_init(&sub->cond) != RM_OK) {
        free(sub);
        return RM_ERR_IO;
    }
    sub->bus = bus;
    sub->topic = topic;
    sub->payload_size = payload_size;
    sub->depth = queue_depth;
    sub->callback = cb;
    sub->callback_ex = cb_ex;
    sub->has_ex = cb_ex != NULL;
    sub->user = user;
    sub->active = 1;
    sub->latest = latest;
    if (latest) {
        sub->latest_payload =
            (uint8_t *)malloc(payload_size > 0u ? payload_size : 1u);
        sub->dispatch_scratch =
            (uint8_t *)malloc(payload_size > 0u ? payload_size : 1u);
        if (sub->latest_payload == NULL || sub->dispatch_scratch == NULL) {
            sub_free(sub);
            return RM_ERR_NOMEM;
        }
    } else {
        record_size = event_record_size(sub);
        if (record_size == 0u || queue_depth > SIZE_MAX / record_size) {
            sub_free(sub);
            return RM_ERR_PARAM;
        }
        queue_capacity = record_size * queue_depth;
        sub->queue = rm_ringbuf_create(queue_capacity);
        sub->publish_scratch = (uint8_t *)malloc(record_size);
        sub->dispatch_scratch = (uint8_t *)malloc(payload_size > 0u
                                                      ? payload_size
                                                      : 1u);
        if (sub->queue == NULL || sub->publish_scratch == NULL ||
            sub->dispatch_scratch == NULL) {
            sub_free(sub);
            return RM_ERR_NOMEM;
        }
    }

    (void)rm_mutex_lock(&bus->mutex);
    sub->next = bus->head;
    if (bus->head != NULL) {
        bus->head->prev = sub;
    }
    bus->head = sub;
    (void)rm_mutex_unlock(&bus->mutex);

    *out = sub;
    return RM_OK;
}

rm_err_t rm_event_bus_subscribe(rm_event_bus_t *bus, uint32_t topic,
                                size_t payload_size, size_t queue_depth,
                                rm_event_cb_t cb, void *user,
                                rm_event_sub_t **out)
{
    return subscribe_common(bus, topic, payload_size, queue_depth, cb, NULL,
                            0, user, out);
}

rm_err_t rm_event_bus_subscribe_ex(rm_event_bus_t *bus, uint32_t topic,
                                   size_t payload_size, size_t queue_depth,
                                   rm_event_cb_ex_t cb, void *user,
                                   rm_event_sub_t **out)
{
    return subscribe_common(bus, topic, payload_size, queue_depth, NULL, cb,
                            0, user, out);
}

rm_err_t rm_event_bus_subscribe_latest(rm_event_bus_t *bus, uint32_t topic,
                                       size_t payload_size,
                                       rm_event_cb_ex_t cb, void *user,
                                       rm_event_sub_t **out)
{
    return subscribe_common(bus, topic, payload_size, 1u, NULL, cb, 1, user,
                            out);
}

rm_err_t rm_event_bus_unsubscribe(rm_event_sub_t *sub)
{
    rm_event_bus_t *bus;

    if (sub == NULL || sub->bus == NULL) {
        return RM_ERR_PARAM;
    }
    bus = sub->bus;
    (void)rm_mutex_lock(&bus->mutex);
    if (!sub->active) {
        (void)rm_mutex_unlock(&bus->mutex);
        return RM_ERR_STATE;
    }
    sub->active = 0;
    sub_unlink(sub);
    (void)rm_cond_broadcast(&sub->cond);
    (void)rm_mutex_unlock(&bus->mutex);

    sub_free(sub);
    return RM_OK;
}

static size_t publish_with_ts(rm_event_bus_t *bus, uint32_t topic,
                              const void *payload, size_t len,
                              uint64_t ts_us)
{
    rm_event_sub_t *sub;
    rm_event_inbox_t *inbox;
    size_t enqueued = 0;

    (void)rm_mutex_lock(&bus->mutex);
    for (sub = bus->head; sub != NULL; sub = sub->next) {
        if (!sub->active || sub->topic != topic ||
            len != sub->payload_size) {
            if (sub->active && sub->topic == topic) {
                sub->dropped++;
            }
            continue;
        }
        if (sub->latest) {
            if (len > 0u) {
                memcpy(sub->latest_payload, payload, len);
            }
            sub->latest_ts_us = ts_us;
            sub->has_latest = 1;
            enqueued++;
            continue;
        }
        if (rm_ringbuf_space(sub->queue) < event_record_size(sub)) {
            sub->dropped++;
            continue;
        }
        rm_put_be32(sub->publish_scratch, (uint32_t)len);
        rm_put_be64(sub->publish_scratch + sizeof(uint32_t), ts_us);
        if (len > 0u) {
            memcpy(sub->publish_scratch + RM_SUB_RECORD_HDR, payload, len);
        }
        if (rm_ringbuf_write_exact(sub->queue, sub->publish_scratch,
                                   event_record_size(sub)) == RM_OK) {
            enqueued++;
            (void)rm_cond_signal(&sub->cond);
        } else {
            sub->dropped++;
        }
    }
    for (inbox = bus->inbox_head; inbox != NULL; inbox = inbox->next) {
        rm_event_attach_t *attach;
        uint8_t *record;

        if (!inbox->active) {
            continue;
        }
        for (attach = inbox->attach; attach != NULL; attach = attach->next) {
            if (attach->topic == topic) {
                break;
            }
        }
        if (attach == NULL || len != attach->payload_size) {
            if (attach != NULL) {
                inbox->dropped++;
            }
            continue;
        }
        if (attach->latest) {
            if (len > 0u) {
                memcpy(attach->latest_payload, payload, len);
            }
            attach->latest_ts_us = ts_us;
            attach->has_latest = 1;
            enqueued++;
            continue;
        }
        if ((attach->max_queued != 0u && attach->queued >= attach->max_queued) ||
            inbox->count >= inbox->depth) {
            inbox->dropped++;
            continue;
        }
        record = inbox->records + (inbox->tail * inbox->record_size);
        rm_put_be32(record, topic);
        rm_put_be32(record + sizeof(uint32_t), (uint32_t)len);
        rm_put_be64(record + 2u * sizeof(uint32_t), ts_us);
        if (len > 0u) {
            memcpy(record + RM_INBOX_RECORD_HDR, payload, len);
        }
        inbox->tail = (inbox->tail + 1u) % inbox->depth;
        inbox->count++;
        attach->queued++;
        enqueued++;
        (void)rm_cond_signal(&inbox->cond);
    }
    (void)rm_mutex_unlock(&bus->mutex);
    return enqueued;
}

size_t rm_event_bus_publish(rm_event_bus_t *bus, uint32_t topic,
                            const void *payload, size_t len)
{
    struct timeval tv;
    uint64_t ts_us;

    if (bus == NULL || (len > 0u && payload == NULL)) {
        return 0u;
    }
    /* One timestamp per publication, sampled like event_publish(). */
    (void)gettimeofday(&tv, NULL);
    ts_us = (uint64_t)tv.tv_sec * 1000000u + (uint64_t)tv.tv_usec;
    return publish_with_ts(bus, topic, payload, len, ts_us);
}

size_t rm_event_bus_publish_at(rm_event_bus_t *bus, uint32_t topic,
                               const void *payload, size_t len,
                               uint64_t pub_ts_us)
{
    if (bus == NULL || (len > 0u && payload == NULL)) {
        return 0u;
    }
    return publish_with_ts(bus, topic, payload, len, pub_ts_us);
}

rm_err_t rm_event_bus_dispatch(rm_event_sub_t *sub, void *out,
                               size_t capacity, size_t *out_len,
                               uint32_t timeout_ms)
{
    return rm_event_bus_dispatch_ex(sub, out, capacity, out_len, NULL,
                                    timeout_ms);
}

rm_err_t rm_event_bus_dispatch_ex(rm_event_sub_t *sub, void *out,
                                  size_t capacity, size_t *out_len,
                                  rm_event_meta_t *meta,
                                  uint32_t timeout_ms)
{
    rm_event_bus_t *bus;
    uint64_t deadline = 0;
    int infinite;

    if (sub == NULL || sub->bus == NULL || sub->latest) {
        return RM_ERR_PARAM;
    }
    if (out_len != NULL) {
        *out_len = 0u;
    }
    if (meta != NULL) {
        memset(meta, 0, sizeof(*meta));
    }
    bus = sub->bus;
    infinite = (timeout_ms == RM_EVENT_WAIT_FOREVER);
    if (!infinite) {
        deadline = rm_now_ms() + (uint64_t)timeout_ms;
    }

    (void)rm_mutex_lock(&bus->mutex);
    for (;;) {
        if (rm_ringbuf_available(sub->queue) >= RM_SUB_RECORD_HDR) {
            uint8_t header[RM_SUB_RECORD_HDR];
            uint32_t len;
            uint64_t ts_us;
            size_t record_size = event_record_size(sub);
            rm_event_meta_t event_meta;

            if (rm_ringbuf_read_exact(sub->queue, header, sizeof(header)) !=
                    RM_OK ||
                rm_ringbuf_available(sub->queue) + sizeof(header) <
                    record_size) {
                rm_ringbuf_clear(sub->queue);
                (void)rm_mutex_unlock(&bus->mutex);
                return RM_ERR_PROTOCOL;
            }
            len = rm_get_be32(header);
            ts_us = rm_get_be64(header + sizeof(uint32_t));
            if ((size_t)len != sub->payload_size ||
                rm_ringbuf_read_exact(sub->queue, sub->dispatch_scratch,
                                      sub->payload_size) != RM_OK) {
                rm_ringbuf_clear(sub->queue);
                (void)rm_mutex_unlock(&bus->mutex);
                return RM_ERR_PROTOCOL;
            }
            if (out_len != NULL) {
                *out_len = sub->payload_size;
            }
            if (out != NULL && capacity > 0u) {
                size_t copy = capacity < sub->payload_size
                                  ? capacity
                                  : sub->payload_size;
                memcpy(out, sub->dispatch_scratch, copy);
            }
            event_meta_from_us(ts_us, &event_meta);
            if (meta != NULL) {
                *meta = event_meta;
            }
            (void)rm_mutex_unlock(&bus->mutex);

            if (sub->has_ex && sub->callback_ex != NULL) {
                sub->callback_ex(sub, sub->topic, sub->dispatch_scratch,
                                 sub->payload_size, &event_meta, sub->user);
            } else if (sub->callback != NULL) {
                sub->callback(sub, sub->topic, sub->dispatch_scratch,
                              sub->payload_size, sub->user);
            }
            return RM_OK;
        }

        if (!sub->active) {
            (void)rm_mutex_unlock(&bus->mutex);
            return RM_ERR_STATE;
        }
        if (!infinite && timeout_ms == 0u) {
            (void)rm_mutex_unlock(&bus->mutex);
            return RM_ERR_AGAIN;
        }

        if (infinite) {
            (void)rm_cond_wait(&sub->cond, &bus->mutex);
        } else {
            uint64_t now = rm_now_ms();
            uint32_t remaining;

            if (now >= deadline) {
                (void)rm_mutex_unlock(&bus->mutex);
                return RM_ERR_AGAIN;
            }
            remaining = (uint32_t)(deadline - now);
            if (rm_cond_timedwait_ms(&sub->cond, &bus->mutex, remaining) ==
                RM_ERR_TIMEOUT) {
                (void)rm_mutex_unlock(&bus->mutex);
                return RM_ERR_AGAIN;
            }
        }
    }
}

rm_err_t rm_event_sub_get_last(rm_event_sub_t *sub, void *out,
                               size_t capacity, size_t *out_len,
                               rm_event_meta_t *meta)
{
    size_t copy;

    if (sub == NULL || sub->bus == NULL || !sub->latest ||
        (capacity > 0u && out == NULL)) {
        return RM_ERR_PARAM;
    }
    if (out_len != NULL) {
        *out_len = 0u;
    }
    if (meta != NULL) {
        memset(meta, 0, sizeof(*meta));
    }
    (void)rm_mutex_lock(&sub->bus->mutex);
    if (!sub->has_latest) {
        (void)rm_mutex_unlock(&sub->bus->mutex);
        return RM_ERR_NOENT;
    }
    copy = capacity < sub->payload_size ? capacity : sub->payload_size;
    if (copy > 0u) {
        memcpy(out, sub->latest_payload, copy);
    }
    if (out_len != NULL) {
        *out_len = sub->payload_size;
    }
    event_meta_from_us(sub->latest_ts_us, meta);
    (void)rm_mutex_unlock(&sub->bus->mutex);
    return RM_OK;
}

size_t rm_event_bus_pending(rm_event_sub_t *sub)
{
    size_t bytes;
    size_t record_size;

    if (sub == NULL || sub->latest) {
        return 0u;
    }
    (void)rm_mutex_lock(&sub->bus->mutex);
    record_size = event_record_size(sub);
    bytes = rm_ringbuf_available(sub->queue);
    (void)rm_mutex_unlock(&sub->bus->mutex);
    return record_size == 0u ? 0u : bytes / record_size;
}

uint64_t rm_event_bus_dropped(rm_event_sub_t *sub)
{
    uint64_t value;

    if (sub == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sub->bus->mutex);
    value = sub->dropped;
    (void)rm_mutex_unlock(&sub->bus->mutex);
    return value;
}

uint32_t rm_event_bus_topic(const rm_event_sub_t *sub)
{
    return sub == NULL ? 0u : sub->topic;
}

size_t rm_event_bus_payload_size(const rm_event_sub_t *sub)
{
    return sub == NULL ? 0u : sub->payload_size;
}

int rm_event_bus_is_active(rm_event_sub_t *sub)
{
    int value;

    if (sub == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&sub->bus->mutex);
    value = sub->active;
    (void)rm_mutex_unlock(&sub->bus->mutex);
    return value;
}

/* ------------------------------------------------------------------ */
/* Multi-topic event inbox                                             */
/* ------------------------------------------------------------------ */

static rm_event_attach_t *inbox_find_attach(const rm_event_inbox_t *inbox,
                                            uint32_t topic)
{
    rm_event_attach_t *attach;

    for (attach = inbox->attach; attach != NULL; attach = attach->next) {
        if (attach->topic == topic) {
            return attach;
        }
    }
    return NULL;
}

rm_event_inbox_t *rm_event_inbox_create(rm_event_bus_t *bus,
                                        size_t queue_depth,
                                        size_t max_payload_size)
{
    rm_event_inbox_t *inbox;

    if (bus == NULL || queue_depth == 0u || max_payload_size > 0xffffffffu) {
        return NULL;
    }
    inbox = (rm_event_inbox_t *)calloc(1u, sizeof(*inbox));
    if (inbox == NULL) {
        return NULL;
    }
    inbox->bus = bus;
    inbox->depth = queue_depth;
    inbox->max_payload = max_payload_size;
    inbox->record_size = RM_INBOX_RECORD_HDR + max_payload_size;
    if (queue_depth > SIZE_MAX / inbox->record_size) {
        free(inbox);
        return NULL;
    }
    inbox->records = (uint8_t *)calloc(queue_depth, inbox->record_size);
    inbox->drain_scratch = (uint8_t *)malloc(max_payload_size > 0u
                                                 ? max_payload_size
                                                 : 1u);
    if (inbox->records == NULL || inbox->drain_scratch == NULL ||
        rm_cond_init(&inbox->cond) != RM_OK ||
        rm_mutex_init(&inbox->drain_lock) != RM_OK) {
        free(inbox->records);
        free(inbox->drain_scratch);
        free(inbox);
        return NULL;
    }
    (void)rm_mutex_lock(&bus->mutex);
    inbox->next = bus->inbox_head;
    if (bus->inbox_head != NULL) {
        bus->inbox_head->prev = inbox;
    }
    bus->inbox_head = inbox;
    inbox->active = 1;
    (void)rm_mutex_unlock(&bus->mutex);
    return inbox;
}

/* Caller must hold bus->mutex (or otherwise guarantee no publishers). */
void rm_event_inbox_destroy(rm_event_inbox_t *inbox)
{
    rm_event_bus_t *bus;

    if (inbox == NULL) {
        return;
    }
    bus = inbox->bus;
    if (bus != NULL) {
        (void)rm_mutex_lock(&bus->mutex);
        if (inbox->prev != NULL) {
            inbox->prev->next = inbox->next;
        } else if (bus->inbox_head == inbox) {
            bus->inbox_head = inbox->next;
        }
        if (inbox->next != NULL) {
            inbox->next->prev = inbox->prev;
        }
        inbox->active = 0;
        inbox->next = NULL;
        inbox->prev = NULL;
        (void)rm_cond_broadcast(&inbox->cond);
        (void)rm_mutex_unlock(&bus->mutex);
    }
    inbox_free(inbox);
}

static rm_err_t inbox_attach_common(rm_event_inbox_t *inbox,
                                    uint32_t topic, size_t payload_size,
                                    const rm_event_attach_opts_t *opts,
                                    rm_event_inbox_cb_t cb,
                                    rm_event_inbox_cb_ex_t cb_ex,
                                    void *user)
{
    rm_event_bus_t *bus;
    rm_event_attach_t *attach;
    uint8_t *latest_payload = NULL;
    size_t latest_size = payload_size > 0u ? payload_size : 1u;
    int latest = opts != NULL && opts->latest != 0;
    size_t max_queued = opts != NULL ? opts->max_queued : 0u;

    if (inbox == NULL || payload_size > inbox->max_payload ||
        payload_size > 0xffffffffu ||
        (opts != NULL && opts->max_queued > inbox->depth)) {
        return RM_ERR_PARAM;
    }
    bus = inbox->bus;
    if (bus == NULL) {
        return RM_ERR_PARAM;
    }
    if (latest) {
        latest_payload = (uint8_t *)malloc(latest_size);
        if (latest_payload == NULL) {
            return RM_ERR_NOMEM;
        }
    }
    (void)rm_mutex_lock(&bus->mutex);
    attach = inbox_find_attach(inbox, topic);
    if (attach != NULL) {
        if (attach->payload_size != payload_size) {
            (void)rm_mutex_unlock(&bus->mutex);
            free(latest_payload);
            return RM_ERR_PARAM;
        }
        if (opts != NULL) {
            attach->max_queued = max_queued;
            attach->latest = latest;
            attach->has_latest = 0;
            free(attach->latest_payload);
            attach->latest_payload = latest_payload;
            latest_payload = NULL;
        }
        attach->callback = cb;
        attach->callback_ex = cb_ex;
        attach->has_ex = cb_ex != NULL;
        attach->user = user;
        (void)rm_mutex_unlock(&bus->mutex);
        return RM_OK;
    }
    attach = (rm_event_attach_t *)calloc(1u, sizeof(*attach));
    if (attach == NULL) {
        (void)rm_mutex_unlock(&bus->mutex);
        free(latest_payload);
        return RM_ERR_NOMEM;
    }
    attach->topic = topic;
    attach->payload_size = payload_size;
    attach->max_queued = max_queued;
    attach->latest = latest;
    attach->latest_payload = latest_payload;
    attach->callback = cb;
    attach->callback_ex = cb_ex;
    attach->has_ex = cb_ex != NULL;
    attach->user = user;
    attach->next = inbox->attach;
    inbox->attach = attach;
    (void)rm_mutex_unlock(&bus->mutex);
    return RM_OK;
}

rm_err_t rm_event_inbox_attach(rm_event_inbox_t *inbox, uint32_t topic,
                               size_t payload_size, rm_event_inbox_cb_t cb,
                               void *user)
{
    return inbox_attach_common(inbox, topic, payload_size, NULL, cb, NULL,
                               user);
}

rm_err_t rm_event_inbox_attach_ex(rm_event_inbox_t *inbox, uint32_t topic,
                                  size_t payload_size,
                                  const rm_event_attach_opts_t *opts,
                                  rm_event_inbox_cb_ex_t cb, void *user)
{
    return inbox_attach_common(inbox, topic, payload_size, opts, NULL, cb,
                               user);
}

rm_err_t rm_event_inbox_detach(rm_event_inbox_t *inbox, uint32_t topic)
{
    rm_event_bus_t *bus;
    rm_event_attach_t *attach;
    rm_event_attach_t *prev = NULL;

    if (inbox == NULL) {
        return RM_ERR_PARAM;
    }
    bus = inbox->bus;
    if (bus == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&bus->mutex);
    attach = inbox->attach;
    while (attach != NULL && attach->topic != topic) {
        prev = attach;
        attach = attach->next;
    }
    if (attach == NULL) {
        (void)rm_mutex_unlock(&bus->mutex);
        return RM_ERR_NOENT;
    }
    if (prev != NULL) {
        prev->next = attach->next;
    } else {
        inbox->attach = attach->next;
    }
    (void)rm_mutex_unlock(&bus->mutex);
    free(attach->latest_payload);
    free(attach);
    return RM_OK;
}

int rm_event_inbox_is_attached(rm_event_inbox_t *inbox, uint32_t topic)
{
    int found;

    if (inbox == NULL) {
        return 0;
    }
    if (inbox->bus != NULL) {
        (void)rm_mutex_lock(&inbox->bus->mutex);
    }
    found = inbox_find_attach(inbox, topic) != NULL;
    if (inbox->bus != NULL) {
        (void)rm_mutex_unlock(&inbox->bus->mutex);
    }
    return found;
}

size_t rm_event_inbox_drain(rm_event_inbox_t *inbox, size_t max_events,
                            uint32_t timeout_ms)
{
    rm_event_bus_t *bus;
    uint64_t deadline = 0;
    int infinite;
    size_t drained = 0;

    if (inbox == NULL) {
        return 0u;
    }
    bus = inbox->bus;
    if (bus == NULL) {
        return 0u;
    }
    /*
     * drain() is a single-consumer operation; the drain mutex serializes
     * concurrent callers and protects drain_scratch.
     */
    (void)rm_mutex_lock(&inbox->drain_lock);
    infinite = (timeout_ms == RM_EVENT_WAIT_FOREVER);
    if (!infinite) {
        deadline = rm_now_ms() + (uint64_t)timeout_ms;
    }
    (void)rm_mutex_lock(&bus->mutex);
    while (inbox->count == 0u) {
        if (!inbox->active) {
            (void)rm_mutex_unlock(&bus->mutex);
            (void)rm_mutex_unlock(&inbox->drain_lock);
            return drained;
        }
        if (!infinite && timeout_ms == 0u) {
            (void)rm_mutex_unlock(&bus->mutex);
            (void)rm_mutex_unlock(&inbox->drain_lock);
            return drained;
        }
        if (infinite) {
            (void)rm_cond_wait(&inbox->cond, &bus->mutex);
        } else {
            uint64_t now = rm_now_ms();
            uint32_t remaining;

            if (now >= deadline) {
                (void)rm_mutex_unlock(&bus->mutex);
                (void)rm_mutex_unlock(&inbox->drain_lock);
                return drained;
            }
            remaining = (uint32_t)(deadline - now);
            if (rm_cond_timedwait_ms(&inbox->cond, &bus->mutex, remaining) ==
                RM_ERR_TIMEOUT) {
                (void)rm_mutex_unlock(&bus->mutex);
                (void)rm_mutex_unlock(&inbox->drain_lock);
                return drained;
            }
        }
    }

    while (inbox->count > 0u && drained < max_events) {
        uint8_t *record = inbox->records + (inbox->head * inbox->record_size);
        uint32_t topic = rm_get_be32(record);
        uint32_t len = rm_get_be32(record + sizeof(uint32_t));
        uint64_t ts_us = rm_get_be64(record + 2u * sizeof(uint32_t));
        size_t copy = len < inbox->max_payload ? len : inbox->max_payload;
        rm_event_attach_t *attach = inbox_find_attach(inbox, topic);
        rm_event_inbox_cb_t callback = NULL;
        rm_event_inbox_cb_ex_t callback_ex = NULL;
        rm_event_meta_t meta;
        void *user = NULL;

        if (len > inbox->max_payload || attach == NULL ||
            attach->payload_size != len) {
            /* Attachment changed after the event was queued: discard. */
            inbox->head = (inbox->head + 1u) % inbox->depth;
            inbox->count--;
            continue;
        }
        if (copy > 0u) {
            memcpy(inbox->drain_scratch, record + RM_INBOX_RECORD_HDR, copy);
        }
        callback = attach->callback;
        callback_ex = attach->has_ex ? attach->callback_ex : NULL;
        user = attach->user;
        event_meta_from_us(ts_us, &meta);
        if (attach->queued > 0u) {
            attach->queued--;
        }
        inbox->head = (inbox->head + 1u) % inbox->depth;
        inbox->count--;
        drained++;
        (void)rm_mutex_unlock(&bus->mutex);

        if (callback_ex != NULL) {
            callback_ex(inbox, topic, inbox->drain_scratch, len, &meta, user);
        } else if (callback != NULL) {
            callback(inbox, topic, inbox->drain_scratch, len, user);
        }

        (void)rm_mutex_lock(&bus->mutex);
    }
    (void)rm_mutex_unlock(&bus->mutex);
    (void)rm_mutex_unlock(&inbox->drain_lock);
    return drained;
}

rm_err_t rm_event_inbox_get_last(rm_event_inbox_t *inbox, uint32_t topic,
                                 void *out, size_t capacity,
                                 size_t *out_len, rm_event_meta_t *meta)
{
    rm_event_attach_t *attach;
    size_t copy;

    if (inbox == NULL || (capacity > 0u && out == NULL)) {
        return RM_ERR_PARAM;
    }
    if (out_len != NULL) {
        *out_len = 0u;
    }
    if (meta != NULL) {
        memset(meta, 0, sizeof(*meta));
    }
    if (inbox->bus == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&inbox->bus->mutex);
    attach = inbox_find_attach(inbox, topic);
    if (attach == NULL || !attach->latest || !attach->has_latest) {
        (void)rm_mutex_unlock(&inbox->bus->mutex);
        return RM_ERR_NOENT;
    }
    copy = capacity < attach->payload_size ? capacity : attach->payload_size;
    if (copy > 0u) {
        memcpy(out, attach->latest_payload, copy);
    }
    if (out_len != NULL) {
        *out_len = attach->payload_size;
    }
    event_meta_from_us(attach->latest_ts_us, meta);
    (void)rm_mutex_unlock(&inbox->bus->mutex);
    return RM_OK;
}

size_t rm_event_inbox_topic_queued(rm_event_inbox_t *inbox, uint32_t topic)
{
    rm_event_attach_t *attach;
    size_t queued = 0u;

    if (inbox == NULL || inbox->bus == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&inbox->bus->mutex);
    attach = inbox_find_attach(inbox, topic);
    if (attach != NULL) {
        queued = attach->queued;
    }
    (void)rm_mutex_unlock(&inbox->bus->mutex);
    return queued;
}

size_t rm_event_inbox_pending(rm_event_inbox_t *inbox)
{
    size_t count;

    if (inbox == NULL || inbox->bus == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&inbox->bus->mutex);
    count = inbox->count;
    (void)rm_mutex_unlock(&inbox->bus->mutex);
    return count;
}

uint64_t rm_event_inbox_dropped(rm_event_inbox_t *inbox)
{
    uint64_t dropped;

    if (inbox == NULL || inbox->bus == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&inbox->bus->mutex);
    dropped = inbox->dropped;
    (void)rm_mutex_unlock(&inbox->bus->mutex);
    return dropped;
}
