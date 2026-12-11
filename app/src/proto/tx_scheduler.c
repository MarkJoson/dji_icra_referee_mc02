/*
 * RM MC02 v2 - transmit scheduler.
 *
 * Mirrors protocol_send / protocol_send_v0 / protocol_send_ack /
 * protocol_broadcast / protocol_send_server plus protocol_flush_list and
 * protocol_remove_resend_node.  Each send object (transport index) has a
 * first-send list and a resend list; the tx thread is driven by a condition
 * variable instead of the golden 1 ms polling loop.
 */
#include <stdlib.h>
#include <string.h>

#include "proto_internal.h"

static void tx_node_free(rm_proto_tx_node_t *node)
{
    free(node->frame);
    free(node);
}

/* Caller holds engine->mutex. */
static void list_tail_fix(rm_proto_engine_t *engine, unsigned port,
                          int resend)
{
    rm_proto_tx_node_t *tail = resend ? engine->resend_head[port]
                                      : engine->send_head[port];

    while (tail != NULL && tail->next != NULL) {
        tail = tail->next;
    }
    if (resend) {
        engine->resend_tail[port] = tail;
    } else {
        engine->send_tail[port] = tail;
    }
}

/* Caller holds engine->mutex. */
static void send_list_append(rm_proto_engine_t *engine, uint8_t port,
                             rm_proto_tx_node_t *node)
{
    node->next = NULL;
    node->on_resend_list = 0;
    node->linked = 1;
    if (engine->send_tail[port] != NULL) {
        engine->send_tail[port]->next = node;
    } else {
        engine->send_head[port] = node;
    }
    engine->send_tail[port] = node;
    engine->send_count[port]++;
}

/* Caller holds engine->mutex. */
static void resend_list_append(rm_proto_engine_t *engine, uint8_t port,
                               rm_proto_tx_node_t *node)
{
    node->next = NULL;
    node->on_resend_list = 1;
    node->linked = 1;
    if (engine->resend_tail[port] != NULL) {
        engine->resend_tail[port]->next = node;
    } else {
        engine->resend_head[port] = node;
    }
    engine->resend_tail[port] = node;
    engine->resend_count[port]++;
}

/* Caller holds engine->mutex. */
static rm_proto_tx_node_t *send_list_pop(rm_proto_engine_t *engine,
                                         uint8_t port)
{
    rm_proto_tx_node_t *node = engine->send_head[port];

    if (node == NULL) {
        return NULL;
    }
    engine->send_head[port] = node->next;
    if (engine->send_head[port] == NULL) {
        engine->send_tail[port] = NULL;
    }
    engine->send_count[port]--;
    node->next = NULL;
    node->linked = 0;
    return node;
}

/* Caller holds engine->mutex. */
static void tx_node_unlink_locked(rm_proto_engine_t *engine,
                                  rm_proto_tx_node_t *node)
{
    uint8_t port = node->port;
    rm_proto_tx_node_t **link;

    if (!node->linked) {
        node->next = NULL;
        return;
    }
    link = node->on_resend_list ? &engine->resend_head[port]
                                : &engine->send_head[port];
    while (*link != NULL) {
        if (*link == node) {
            *link = node->next;
            break;
        }
        link = &(*link)->next;
    }
    if (node->on_resend_list) {
        if (engine->resend_tail[port] == node) {
            list_tail_fix(engine, port, 1);
        }
        if (engine->resend_count[port] > 0u) {
            engine->resend_count[port]--;
        }
    } else {
        if (engine->send_tail[port] == node) {
            list_tail_fix(engine, port, 0);
        }
        if (engine->send_count[port] > 0u) {
            engine->send_count[port]--;
        }
    }
    node->linked = 0;
    node->next = NULL;
}

/*
 * Unlink and return node when it may be freed: nobody references it and
 * it can no longer be transmitted.  Caller holds engine->mutex and frees
 * a non-NULL result after dropping the lock.
 */
static rm_proto_tx_node_t *tx_node_release_locked(rm_proto_engine_t *engine,
                                                  rm_proto_tx_node_t *node)
{
    if (node->in_flight != 0 || node->refs != 0) {
        return NULL;
    }
    if (!node->acked && !node->exhausted) {
        return NULL;
    }
    tx_node_unlink_locked(engine, node);
    return node;
}

/*
 * Find a node the resend worker may handle without unlinking it first.
 * ACKed and exhausted nodes are returned immediately for reclamation;
 * live nodes are returned only when their resend interval expired.  Nodes
 * currently in flight are skipped so the same node can never be sent by
 * two paths at once.  *next_due tracks the earliest future wakeup.
 */
static rm_proto_tx_node_t *resend_find_ready_locked(
    rm_proto_engine_t *engine, uint8_t port, uint64_t now,
    uint64_t *next_due)
{
    rm_proto_tx_node_t *node;

    for (node = engine->resend_head[port]; node != NULL; node = node->next) {
        uint64_t due;

        if (node->in_flight != 0 || node->refs != 0) {
            continue;
        }
        if (node->acked || node->exhausted) {
            return node;
        }
        due = node->last_ms + (uint64_t)node->interval_ms;
        if (now - node->last_ms >= (uint64_t)node->interval_ms) {
            return node;
        }
        if (next_due != NULL && due < *next_due) {
            *next_due = due;
        }
    }
    return NULL;
}

/* Caller holds engine->mutex. */
static uint64_t resend_next_due_locked(rm_proto_engine_t *engine)
{
    uint64_t next_due = UINT64_MAX;
    unsigned port;

    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        rm_proto_tx_node_t *node;

        for (node = engine->resend_head[port]; node != NULL;
             node = node->next) {
            uint64_t due;

            if (node->in_flight != 0) {
                continue;
            }
            if (node->acked || node->exhausted) {
                due = 0u; /* reclaim promptly */
            } else {
                due = node->last_ms + (uint64_t)node->interval_ms;
            }
            if (due < next_due) {
                next_due = due;
            }
        }
    }
    return next_due;
}

/* Caller holds engine->mutex. */
static int engine_has_send_work(rm_proto_engine_t *engine)
{
    unsigned port;

    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        if (engine->send_head[port] != NULL) {
            return 1;
        }
    }
    return 0;
}

void rm_proto_tx_clear(rm_proto_engine_t *engine)
{
    unsigned port;

    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        rm_proto_tx_node_t *node = engine->send_head[port];

        while (node != NULL) {
            rm_proto_tx_node_t *next = node->next;

            tx_node_free(node);
            node = next;
        }
        engine->send_head[port] = NULL;
        engine->send_tail[port] = NULL;
        engine->send_count[port] = 0u;
        node = engine->resend_head[port];
        while (node != NULL) {
            rm_proto_tx_node_t *next = node->next;

            tx_node_free(node);
            node = next;
        }
        engine->resend_head[port] = NULL;
        engine->resend_tail[port] = NULL;
        engine->resend_count[port] = 0u;
    }
}

static void tx_transmit_node(rm_proto_engine_t *engine,
                             const rm_proto_tx_node_t *node)
{
    uint8_t module_type = 0u;
    uint8_t module_attr = 0u;

    if (node->frame_len > 7u) {
        uint8_t version = (uint8_t)(node->frame[2] >> 4);

        if (version == RM_PROTO_VERSION_V1) {
            module_type = node->frame[6];
            module_attr = node->frame[7];
        } else {
            module_type = node->frame[7];
            module_attr = node->frame[8];
        }
    }
    (void)rm_proto_transmit_raw(engine, node->port, node->frame,
                                node->frame_len, node->pkt_type,
                                module_type, module_attr);
    (void)rm_mutex_lock(&engine->mutex);
    engine->stats.tx_frames++;
    (void)rm_mutex_unlock(&engine->mutex);
}

/*
 * First transmission.  The node is relinked to the resend list BEFORE the
 * lock is dropped and stays there while in_flight; this is what lets a
 * concurrent ACK find it during the send (the old code unlinked first and
 * then used the node, so an ACK could miss it and the tx path could use a
 * node that the ACK worker had already freed).
 */
static void tx_process_send_lists(rm_proto_engine_t *engine)
{
    unsigned port;

    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        for (;;) {
            rm_proto_tx_node_t *node;
            rm_proto_tx_node_t *to_free;
            int delivered = 0;

            (void)rm_mutex_lock(&engine->mutex);
            node = send_list_pop(engine, (uint8_t)port);
            if (node == NULL) {
                (void)rm_mutex_unlock(&engine->mutex);
                break;
            }
            node->refs++;
            node->in_flight = 1;
            if (node->retry > 0u) {
                node->retry--;
            }
            if (node->retry == 0u && node->interval_ms == 0u) {
                /* No retransmission left: report success after this send
                 * and let the reclaimer release the node. */
                node->exhausted = 1;
                delivered = 1;
            }
            node->last_ms = rm_now_ms();
            resend_list_append(engine, (uint8_t)port, node);
            (void)rm_mutex_unlock(&engine->mutex);

            if (node->hook_cb != NULL) {
                node->hook_cb(node->user);
            }
            tx_transmit_node(engine, node);
            if (delivered) {
                if (node->done_cb != NULL) {
                    node->done_cb(node->user, 1);
                }
                node->delivered = 1;
            }

            (void)rm_mutex_lock(&engine->mutex);
            node->in_flight = 0;
            node->refs--;
            to_free = tx_node_release_locked(engine, node);
            (void)rm_mutex_unlock(&engine->mutex);
            if (to_free != NULL) {
                tx_node_free(to_free);
            }
        }
    }
}

static int tx_process_resend_lists(rm_proto_engine_t *engine,
                                   uint64_t *next_due)
{
    unsigned port;
    int processed = 0;

    *next_due = UINT64_MAX;
    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        for (;;) {
            rm_proto_tx_node_t *node;
            rm_proto_tx_node_t *to_free = NULL;
            uint64_t now = rm_now_ms();
            int call_done = 0;

            (void)rm_mutex_lock(&engine->mutex);
            node = resend_find_ready_locked(engine, (uint8_t)port, now,
                                            next_due);
            if (node == NULL) {
                (void)rm_mutex_unlock(&engine->mutex);
                break;
            }
            processed = 1;
            if (node->acked || node->exhausted || node->retry == 0u) {
                /*
                 * Terminal.  The ACK path may have marked acked while the
                 * node was in flight; reclaim it now that in_flight is 0.
                 * An exhausted-but-unacked node reports failure once.
                 */
                tx_node_unlink_locked(engine, node);
                node->exhausted = 1;
                if (!node->acked && !node->delivered) {
                    call_done = 1;
                    node->delivered = 1;
                }
                (void)rm_mutex_unlock(&engine->mutex);
                if (call_done && node->done_cb != NULL) {
                    node->done_cb(node->user, 0);
                }
                tx_node_free(node);
                continue;
            }
            node->refs++;
            node->in_flight = 1;
            if (node->retry > 0u) {
                node->retry--;
            }
            /*
             * Do not mark exhausted here: the node stays linked and
             * ACK-able until the retry interval after this last
             * transmission elapses, matching the golden resend sweep.
             */
            node->resend_count++;
            node->last_ms = now;
            (void)rm_mutex_unlock(&engine->mutex);

            if (node->hook_cb != NULL) {
                node->hook_cb(node->user);
            }
            /*
             * The golden ServerTestDownlinkRetryHook() runs immediately
             * before a retransmission so it can rewrite the downlink retry
             * counter in the owned wire frame and refresh both CRCs.
             */
            if (node->retry_hook != NULL) {
                node->retry_hook(node->user, node->frame, node->frame_len,
                                 node->resend_count);
            }
            tx_transmit_node(engine, node);

            (void)rm_mutex_lock(&engine->mutex);
            engine->stats.tx_retries++;
            node->in_flight = 0;
            node->refs--;
            to_free = tx_node_release_locked(engine, node);
            (void)rm_mutex_unlock(&engine->mutex);
            if (to_free != NULL) {
                tx_node_free(to_free);
            }
        }
    }
    return processed;
}

static void *tx_thread_main(void *arg)
{
    rm_proto_engine_t *engine = (rm_proto_engine_t *)arg;

    for (;;) {
        uint64_t now;
        uint64_t next_due;
        uint32_t wait_ms;
        int pending;

        (void)rm_mutex_lock(&engine->mutex);
        if (!engine->running) {
            (void)rm_mutex_unlock(&engine->mutex);
            break;
        }
        pending = engine_has_send_work(engine);
        (void)rm_mutex_unlock(&engine->mutex);

        protocol_link_test_step(engine->link_test, rm_now_ms());
        if (pending) {
            tx_process_send_lists(engine);
        }
        (void)tx_process_resend_lists(engine, &next_due);

        (void)rm_mutex_lock(&engine->mutex);
        if (!engine->running) {
            (void)rm_mutex_unlock(&engine->mutex);
            break;
        }
        if (engine_has_send_work(engine)) {
            (void)rm_mutex_unlock(&engine->mutex);
            continue;
        }
        next_due = resend_next_due_locked(engine);
        now = rm_now_ms();
        if (next_due == UINT64_MAX) {
            /*
             * Wake at least every 100 ms so the protocol link-test manager
             * (0x0103..0x0106), which lives on this thread, is stepped even
             * when no frame traffic is pending.
             */
            (void)rm_cond_timedwait_ms(&engine->tx_cond, &engine->mutex,
                                       100u);
            (void)rm_mutex_unlock(&engine->mutex);
            continue;
        }
        wait_ms = next_due > now ? (uint32_t)(next_due - now) : 0u;
        if (wait_ms > 1000u) {
            wait_ms = 1000u;
        }
        if (wait_ms == 0u) {
            (void)rm_mutex_unlock(&engine->mutex);
            continue;
        }
        (void)rm_cond_timedwait_ms(&engine->tx_cond, &engine->mutex,
                                   wait_ms);
        (void)rm_mutex_unlock(&engine->mutex);
    }
    return NULL;
}

rm_err_t rm_proto_tx_start(rm_proto_engine_t *engine)
{
    if (engine == NULL) {
        return RM_ERR_PARAM;
    }
    return rm_thread_start(&engine->tx_thread, tx_thread_main, engine,
                           "rm_proto_tx");
}

void rm_proto_tx_stop(rm_proto_engine_t *engine)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->running = 0;
    (void)rm_cond_broadcast(&engine->tx_cond);
    (void)rm_mutex_unlock(&engine->mutex);
    (void)rm_thread_join(&engine->tx_thread, NULL);
}

rm_err_t rm_proto_tx_enqueue(rm_proto_engine_t *engine, uint8_t port,
                             uint8_t *frame, size_t len, uint32_t route_key,
                             uint16_t seq, uint8_t pkt_type, uint8_t retry,
                             uint16_t interval_ms,
                             const uint8_t route_info[RM_PROTO_ROUTE_INFO_LEN],
                             const rm_proto_sendcfg_t *cfg)
{
    rm_proto_tx_node_t *node;

    if (engine == NULL || frame == NULL || port >= RM_PROTO_PORT_COUNT) {
        return RM_ERR_PARAM;
    }
    node = (rm_proto_tx_node_t *)calloc(1u, sizeof(*node));
    if (node == NULL) {
        return RM_ERR_NOMEM;
    }
    node->frame = frame;
    node->frame_len = len;
    node->route_key = route_key;
    node->seq = seq;
    node->port = port;
    node->pkt_type = pkt_type;
    node->retry = retry == 0u ? 1u : retry;
    node->interval_ms = interval_ms;
    node->last_ms = 0u;
    if (route_info != NULL) {
        memcpy(node->route_info, route_info, RM_PROTO_ROUTE_INFO_LEN);
    }
    if (cfg != NULL) {
        node->done_cb = cfg->done_cb;
        node->hook_cb = cfg->hook_cb;
        node->ack_cb = cfg->ack_cb;
        node->retry_hook = cfg->retry_hook;
        node->user = cfg->user;
    }

    (void)rm_mutex_lock(&engine->mutex);
    if (cfg == NULL) { /* Forwarded wire retains its sender sequence. */
        node->seq = engine->seq[port]++;
    }
    send_list_append(engine, port, node);
    (void)rm_cond_signal(&engine->tx_cond);
    (void)rm_mutex_unlock(&engine->mutex);
    return RM_OK;
}

/* Caller holds engine->mutex. */
static rm_proto_tx_node_t *tx_node_find_locked(rm_proto_engine_t *engine,
                                               uint8_t port,
                                               uint32_t route_key,
                                               uint16_t seq)
{
    unsigned li;

    for (li = 0u; li < 2u; li++) {
        rm_proto_tx_node_t *node =
            li == 0u ? engine->send_head[port] : engine->resend_head[port];

        while (node != NULL) {
            if ((node->route_key >> 16) == (route_key >> 16) &&
                node->seq == seq) {
                return node;
            }
            node = node->next;
        }
    }
    return NULL;
}

/*
 * ACK response processing (protocol_remove_resend_node).  The node stays
 * linked while in flight; once marked acked it is reclaimed only after
 * every user dropped its reference, so invoking ack_cb can never race a
 * concurrent tx-thread free.
 */
void rm_proto_tx_ack_remove(rm_proto_engine_t *engine, uint32_t route_key,
                            uint16_t seq)
{
    unsigned port;

    if (engine == NULL) {
        return;
    }
    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        for (;;) {
            rm_proto_tx_node_t *found;
            rm_proto_tx_node_t *to_free = NULL;
            rm_proto_send_ack_cb_t ack_cb = NULL;
            void *ack_user = NULL;
            int call_ack = 0;

            (void)rm_mutex_lock(&engine->mutex);
            found = tx_node_find_locked(engine, (uint8_t)port, route_key,
                                        seq);
            if (found == NULL || found->acked) {
                (void)rm_mutex_unlock(&engine->mutex);
                break;
            }
            found->acked = 1;
            engine->stats.tx_acks++;
            (void)rm_cond_broadcast(&engine->tx_cond);
            if (found->ack_cb != NULL && !found->ack_notified) {
                found->ack_notified = 1;
                found->refs++;
                ack_cb = found->ack_cb;
                ack_user = found->user;
                call_ack = 1;
            } else {
                to_free = tx_node_release_locked(engine, found);
            }
            (void)rm_mutex_unlock(&engine->mutex);

            if (call_ack) {
                ack_cb(ack_user);
                (void)rm_mutex_lock(&engine->mutex);
                found->refs--;
                to_free = tx_node_release_locked(engine, found);
                (void)rm_mutex_unlock(&engine->mutex);
            }
            if (to_free != NULL) {
                tx_node_free(to_free);
            }
        }
    }
}

void rm_proto_tx_flush_all(rm_proto_engine_t *engine)
{
    uint64_t due;

    if (engine == NULL) {
        return;
    }
    tx_process_send_lists(engine);
    (void)tx_process_resend_lists(engine, &due);
}
