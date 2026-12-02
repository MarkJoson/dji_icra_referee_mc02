/*
 * RM MC02 v2 - thread-safe publish/subscribe event bus.
 *
 * Design notes:
 *   - Each subscription owns its own bounded queue (copy semantics).
 *     There is no shared "event node", so publishing to N subscribers can
 *     never double-free or corrupt a common node.
 *   - publish() copies the payload into every matching subscriber queue.
 *     A full queue drops the new event and increments that subscriber's
 *     drop counter; it never blocks the publisher.
 *   - dispatch() pops one event, optionally copies it to the caller and
 *     invokes the subscription callback outside the bus lock.
 *   - Every event carries the gettimeofday() timestamp sampled at
 *     publication; dispatch_ex() / meta-aware callbacks expose it.
 *   - A latest-value subscription keeps only the newest payload
 *     (event_msg_get_last semantics) instead of queueing.
 */
#ifndef RM_CORE_EVENT_BUS_H
#define RM_CORE_EVENT_BUS_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_event_bus rm_event_bus_t;
typedef struct rm_event_sub rm_event_sub_t;

/*
 * Publication metadata.  The golden event_publish() samples
 * gettimeofday() once per publication and stores {tv_sec, tv_usec} in the
 * packet; handlers such as rfid_push_forward_handle() and
 * armor_hit_forward_handle() convert it to microseconds with
 * sec*1000000 + usec (cluster_04_event_fifo.c:1035-1064).
 */
typedef struct rm_event_meta {
    uint64_t pub_ts_us; /* gettimeofday() at publish time */
    uint64_t pub_ts_ms; /* pub_ts_us / 1000 */
} rm_event_meta_t;

typedef void (*rm_event_cb_t)(rm_event_sub_t *sub, uint32_t topic,
                              const void *payload, size_t len, void *user);
typedef void (*rm_event_cb_ex_t)(rm_event_sub_t *sub, uint32_t topic,
                                 const void *payload, size_t len,
                                 const rm_event_meta_t *meta, void *user);

struct rm_event_bus;
struct rm_event_sub;

rm_event_bus_t *rm_event_bus_create(void);
void rm_event_bus_destroy(rm_event_bus_t *bus);

/*
 * Subscribe to topic.  payload_size fixes the event size for this
 * subscription (0 is allowed for signal-only events).  queue_depth is the
 * number of events the subscription may buffer.  cb may be NULL when the
 * caller intends to poll with rm_event_bus_dispatch().
 */
rm_err_t rm_event_bus_subscribe(rm_event_bus_t *bus, uint32_t topic,
                                size_t payload_size, size_t queue_depth,
                                rm_event_cb_t cb, void *user,
                                rm_event_sub_t **out);

/* Meta-aware variant: cb receives each event's publication timestamp. */
rm_err_t rm_event_bus_subscribe_ex(rm_event_bus_t *bus, uint32_t topic,
                                   size_t payload_size, size_t queue_depth,
                                   rm_event_cb_ex_t cb, void *user,
                                   rm_event_sub_t **out);

/*
 * Latest-value subscription (golden event_msg_get_last): every publish
 * replaces the stored value in place; nothing is queued.  Read it with
 * rm_event_sub_get_last().
 */
rm_err_t rm_event_bus_subscribe_latest(rm_event_bus_t *bus, uint32_t topic,
                                       size_t payload_size,
                                       rm_event_cb_ex_t cb, void *user,
                                       rm_event_sub_t **out);

/*
 * Copy the most recent event of a latest-value subscription.
 * Returns RM_ERR_NOENT when nothing was published yet.  out may be NULL
 * when capacity is 0; meta may be NULL.
 */
rm_err_t rm_event_sub_get_last(rm_event_sub_t *sub, void *out,
                               size_t capacity, size_t *out_len,
                               rm_event_meta_t *meta);

/*
 * Remove and free a subscription.  The caller must guarantee that no
 * thread is currently dispatching this subscription (join dispatcher
 * threads first).  The call is serialized against publishers.
 */
rm_err_t rm_event_bus_unsubscribe(rm_event_sub_t *sub);

/* Publish one event.  Returns the number of subscribers that enqueued it. */
size_t rm_event_bus_publish(rm_event_bus_t *bus, uint32_t topic,
                            const void *payload, size_t len);

/*
 * Same as rm_event_bus_publish() but with an explicit publication
 * timestamp in microseconds (event replay / byte-exact wire tests).
 */
size_t rm_event_bus_publish_at(rm_event_bus_t *bus, uint32_t topic,
                               const void *payload, size_t len,
                               uint64_t pub_ts_us);

/*
 * Pop one event.
 *   out/capacity        optional copy destination (truncated to capacity)
 *   out_len             optional actual payload length
 *   timeout_ms          RM_EVENT_WAIT_FOREVER, 0 for non-blocking, or a
 *                       relative timeout
 * Returns RM_OK when an event was consumed, RM_ERR_AGAIN when none is
 * available / the timeout expired, RM_ERR_STATE when unsubscribed.
 */
#define RM_EVENT_WAIT_FOREVER ((uint32_t)0xffffffffu)
rm_err_t rm_event_bus_dispatch(rm_event_sub_t *sub, void *out,
                               size_t capacity, size_t *out_len,
                               uint32_t timeout_ms);

/* Same as dispatch() but also returns the event's publication time. */
rm_err_t rm_event_bus_dispatch_ex(rm_event_sub_t *sub, void *out,
                                  size_t capacity, size_t *out_len,
                                  rm_event_meta_t *meta,
                                  uint32_t timeout_ms);

/* Number of queued events / dropped events / topic and payload size. */
size_t rm_event_bus_pending(rm_event_sub_t *sub);
uint64_t rm_event_bus_dropped(rm_event_sub_t *sub);
uint32_t rm_event_bus_topic(const rm_event_sub_t *sub);
size_t rm_event_bus_payload_size(const rm_event_sub_t *sub);
int rm_event_bus_is_active(rm_event_sub_t *sub);

/* ------------------------------------------------------------------ */
/* Multi-topic event inbox                                             */
/* ------------------------------------------------------------------ */

/*
 * A consumer that watches many topics creates a single inbox instead of
 * one rm_event_sub_t per topic.  Attaching a topic registers its payload
 * size and callback.  Publishing a topic copies the event into every
 * matching inbox exactly once.  drain() waits for at least one event,
 * pops up to max_events and invokes each event's callback outside the
 * bus lock.
 */
typedef struct rm_event_inbox rm_event_inbox_t;

typedef void (*rm_event_inbox_cb_t)(rm_event_inbox_t *inbox, uint32_t topic,
                                    const void *payload, size_t len,
                                    void *user);
typedef void (*rm_event_inbox_cb_ex_t)(rm_event_inbox_t *inbox,
                                       uint32_t topic, const void *payload,
                                       size_t len,
                                       const rm_event_meta_t *meta,
                                       void *user);

/*
 * Per-topic attachment options.
 *   max_queued  maximum events this topic may occupy in the shared inbox
 *               FIFO (0 = only the global queue_depth bound applies).  A
 *               burst on one topic can therefore never starve another.
 *   latest      keep only the newest value (replace-in-place); never
 *               enqueues.  Read with rm_event_inbox_get_last().
 */
typedef struct rm_event_attach_opts {
    size_t max_queued;
    int latest;
} rm_event_attach_opts_t;

/*
 * bus              event bus the inbox is registered with
 * queue_depth      number of events the inbox may buffer (>= 1)
 * max_payload_size storage reserved for each event payload
 */
rm_event_inbox_t *rm_event_inbox_create(rm_event_bus_t *bus,
                                        size_t queue_depth,
                                        size_t max_payload_size);
void rm_event_inbox_destroy(rm_event_inbox_t *inbox);

/*
 * Attach a topic.  payload_size fixes the event size for this topic;
 * only publishes with exactly that length are accepted (as with
 * rm_event_bus_subscribe()).  re-attaching a topic replaces the old
 * callback.  A topic may not be attached with two different sizes.
 */
rm_err_t rm_event_inbox_attach(rm_event_inbox_t *inbox, uint32_t topic,
                               size_t payload_size, rm_event_inbox_cb_t cb,
                               void *user);

/*
 * Meta-aware / bounded attachment.  opts may be NULL (same defaults as
 * rm_event_inbox_attach).  max_queued is capped by the inbox depth.
 */
rm_err_t rm_event_inbox_attach_ex(rm_event_inbox_t *inbox, uint32_t topic,
                                  size_t payload_size,
                                  const rm_event_attach_opts_t *opts,
                                  rm_event_inbox_cb_ex_t cb, void *user);

/* Newest value of a topic attached with opts->latest == 1. */
rm_err_t rm_event_inbox_get_last(rm_event_inbox_t *inbox, uint32_t topic,
                                 void *out, size_t capacity,
                                 size_t *out_len, rm_event_meta_t *meta);

/* Number of queued (not latest-slot) events currently held for topic. */
size_t rm_event_inbox_topic_queued(rm_event_inbox_t *inbox, uint32_t topic);

rm_err_t rm_event_inbox_detach(rm_event_inbox_t *inbox, uint32_t topic);
int rm_event_inbox_is_attached(rm_event_inbox_t *inbox, uint32_t topic);

/*
 * Block until at least one event arrives (or timeout_ms expires), then
 * drain up to max_events and invoke their callbacks outside the lock.
 * timeout_ms may be 0 (non-blocking) or RM_EVENT_WAIT_FOREVER.
 * Returns the number of events drained.
 */
size_t rm_event_inbox_drain(rm_event_inbox_t *inbox, size_t max_events,
                            uint32_t timeout_ms);

size_t rm_event_inbox_pending(rm_event_inbox_t *inbox);
uint64_t rm_event_inbox_dropped(rm_event_inbox_t *inbox);

#ifdef __cplusplus
}
#endif

#endif /* RM_CORE_EVENT_BUS_H */
