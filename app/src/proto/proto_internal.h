/*
 * RM MC02 v2 - L2 protocol engine private definitions.
 */
#ifndef RM_PROTO_INTERNAL_H
#define RM_PROTO_INTERNAL_H

#include <stddef.h>
#include <stdint.h>

#include "rm/osal/osal.h"
#include "rm/proto/cipher.h"
#include "rm/proto/engine.h"
#include "rm/proto/link_test.h"

/* Address of the 16-byte forward-mode escape sequence, golden rodata 0x4499d8. */
extern const uint8_t rm_proto_forward_magic[16];

typedef struct rm_proto_tx_node {
    struct rm_proto_tx_node *next;
    uint8_t *frame;
    size_t frame_len;
    uint32_t route_key;
    uint16_t seq;
    uint8_t port;     /* send object / transport index */
    uint8_t pkt_type; /* protocol_port_transmit() pkt_type */
    uint8_t retry;    /* remaining transmissions */
    uint8_t resend_count;
    uint16_t interval_ms;
    uint64_t last_ms;
    uint8_t route_info[RM_PROTO_ROUTE_INFO_LEN];
    rm_proto_send_done_cb_t done_cb;
    rm_proto_send_hook_cb_t hook_cb;
    rm_proto_send_ack_cb_t ack_cb;
    rm_proto_retry_hook_t retry_hook;
    void *user;
    /*
     * Lifetime/state, all protected by engine->mutex:
     *   linked       node is reachable from the send or resend list
     *   on_resend_list  which of the two lists holds it
     *   in_flight    the tx thread is transmitting/holding the node
     *   refs         transient users about to call a callback outside lock
     *   acked        an ACK response was received
     *   ack_notified ack_cb was already invoked
     *   exhausted    no further transmission is possible
     *   delivered    done_cb(delivered = 1) was already invoked
     *
     * A node stays linked while a retry is in flight so an incoming ACK
     * can always find it; it is freed only when in_flight == 0, refs == 0
     * and (acked || exhausted).  See cluster_03_protocol_core.c:1233-1242.
     */
    int linked;
    int on_resend_list;
    int in_flight;
    int refs;
    int acked;
    int ack_notified;
    int exhausted;
    int delivered;
} rm_proto_tx_node_t;

typedef struct rm_cmd_dyn {
    rm_cmd_spec_t spec;
    int disabled;
    rm_proto_cmd_handler_t handler;
    void *user;
    struct rm_cmd_dyn *next;
} rm_cmd_dyn_t;

typedef struct rm_proto_rx_ctx {
    rm_proto_engine_t *engine;
    uint8_t port;
} rm_proto_rx_ctx_t;

struct rm_proto_engine {
    rm_proto_engine_cfg_t cfg;
    rm_hal_t *hal;
    rm_proto_router_t *router;
    rm_event_bus_t *bus;
    int owns_bus;
    rm_proto_crypto_t crypto;

    rm_mutex_t mutex; /* tx lists, seq, dynamic commands, identity */
    /*
     * Guards every read/write/close/reopen of engine->usb.  The rx thread
     * may close+reopen the USB transport on TD-pool recovery while the tx
     * thread (or the rx forwarding path) is writing to it; without this
     * dedicated leaf lock the handle could be freed under the writer.
     */
    rm_mutex_t usb_io_mutex;
    rm_cond_t tx_cond;
    rm_thread_t rx_thread;
    rm_thread_t tx_thread;
    int running;

    uint8_t robot_type;
    uint8_t robot_id;
    uint8_t module_type;
    uint8_t module_attr;
    uint8_t server_port;
    /*
     * server_if_tmp(): g_com_server_if_fd is physically redirected to the
     * USB gadget for 1500 ms, independently of the protocol-level
     * g_protocol_server_port override.
     */
    int server_if_tmp_active;
    uint8_t forward_mode;
    /*
     * One latched USB recovery flag.  Housekeeping sets it on the TD-pool
     * high-water hysteresis; the rx loop consumes it and clears it only
     * after a successful USB reopen (failed reopens stay latched).
     */
    int usb_reset_pending;
    uint32_t forward_match[2]; /* 0: USB/server side, 1: UART side */

    rm_hal_serial_t *uart;
    rm_hal_serial_t *usb;
    rm_hal_udp_t *server_udp;
    rm_hal_udp_t *rmtool_udp;
    rm_hal_ipc_t *ipc;

    rm_proto_stream_t rx_stream[RM_PROTO_PORT_COUNT];
    rm_proto_rx_ctx_t rx_ctx[RM_PROTO_PORT_COUNT];
    rm_tiny_proto_t tiny;

    rm_proto_tx_node_t *send_head[RM_PROTO_PORT_COUNT];
    rm_proto_tx_node_t *send_tail[RM_PROTO_PORT_COUNT];
    rm_proto_tx_node_t *resend_head[RM_PROTO_PORT_COUNT];
    rm_proto_tx_node_t *resend_tail[RM_PROTO_PORT_COUNT];
    size_t send_count[RM_PROTO_PORT_COUNT];
    size_t resend_count[RM_PROTO_PORT_COUNT];
    uint16_t seq[RM_PROTO_PORT_COUNT];

    rm_cmd_dyn_t *dyn_cmds;
    rm_proto_link_test_t *link_test;

    rm_proto_engine_stats_t stats;
};

/* tx_scheduler.c */
rm_err_t rm_proto_tx_start(rm_proto_engine_t *engine);
void rm_proto_tx_stop(rm_proto_engine_t *engine);
rm_err_t rm_proto_tx_enqueue(rm_proto_engine_t *engine, uint8_t port,
                             uint8_t *frame, size_t len, uint32_t route_key,
                             uint16_t seq, uint8_t pkt_type, uint8_t retry,
                             uint16_t interval_ms,
                             const uint8_t route_info[RM_PROTO_ROUTE_INFO_LEN],
                             const rm_proto_sendcfg_t *cfg);
void rm_proto_tx_ack_remove(rm_proto_engine_t *engine, uint32_t route_key,
                            uint16_t seq);
void rm_proto_tx_flush_all(rm_proto_engine_t *engine);
void rm_proto_tx_clear(rm_proto_engine_t *engine);

/* transport_mux.c */
rm_err_t rm_proto_transport_open(rm_proto_engine_t *engine);
void rm_proto_transport_close(rm_proto_engine_t *engine);
rm_err_t rm_proto_rx_start(rm_proto_engine_t *engine);
void rm_proto_rx_stop(rm_proto_engine_t *engine);
rm_err_t rm_proto_rx_streams_init(rm_proto_engine_t *engine);
void rm_proto_rx_streams_deinit(rm_proto_engine_t *engine);
rm_err_t rm_proto_transmit_raw(rm_proto_engine_t *engine, uint8_t port,
                               const void *data, size_t len, uint8_t pkt_type,
                               uint16_t receiver_module_type,
                               uint8_t receiver_module_attr);
size_t rm_proto_forward_check_magic(const uint8_t *data, size_t len,
                                    uint32_t *match_index);

/* Encode one v0 frame for a fixed receiver (used by the remote log sink).
 * The engine's sender identity and the route's sequence counter are used;
 * the bytes are not queued for transmission. */
rm_err_t rm_proto_encode_v0(rm_proto_engine_t *engine,
                            uint8_t receiver_robot_type, uint16_t cmd_id,
                            const void *payload, size_t len, uint8_t *out,
                            size_t cap, size_t *out_len);

/* cmd_dispatch.c */
void rm_proto_dispatch_frame(rm_proto_engine_t *engine,
                             const rm_proto_frame_t *frame,
                             const uint8_t *internal_frame, size_t frame_cap);
void rm_proto_cmd_dyn_free(rm_proto_engine_t *engine);

#endif /* RM_PROTO_INTERNAL_H */
