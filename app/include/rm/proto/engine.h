/*
 * RM MC02 v2 - L2 protocol engine.
 *
 * A single engine owns one rm_event_bus_t, one router, the five HAL
 * transports (UART1, USB, server UDP, RMTool UDP, UNIX IPC) and two
 * threads:
 *
 *   rx_thread  poll()/read all transports, reassemble 0x5A frames, apply
 *              the golden route/forward/decrypt rules and publish command
 *              events on the bus.
 *   tx_thread  condition-variable driven; transmits queued frames and
 *              retries them according to the send configuration.
 *
 * Functionally mirrors cluster_03_protocol_core.c + cluster_07_comm.c +
 * cluster_22_misc_2.c (com_rcv, com_forword, rcv_unpack_thread,
 * send_thread, set_forword_mode, get_forword_mode).
 */
#ifndef RM_PROTO_ENGINE_H
#define RM_PROTO_ENGINE_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/hal/hal.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/frame.h"
#include "rm/proto/router.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_proto_engine rm_proto_engine_t;
typedef struct rm_proto_link_test rm_proto_link_test_t;

/* Forward mode values (com_forword_mode). */
#define RM_PROTO_FORWARD_NONE   0u
#define RM_PROTO_FORWARD_USB    1u /* USB <-> UART1 raw pass-through     */
#define RM_PROTO_FORWARD_SERVER 2u /* server UDP <-> UART1 (tiny proto)  */

/*
 * Link policy hook: return non-zero when traffic may be sent on the port.
 * This is where WIFI_GetCurConnSsidType() gating belongs; the L2 layer
 * itself never touches Wi-Fi globals.  Golden gating applies to the
 * server/rmtool/log sockets (ports 2, 3, 5, 6).
 */
typedef int (*rm_proto_link_policy_cb_t)(void *user, uint8_t port);

typedef struct rm_proto_engine_cfg {
    rm_hal_t *hal;              /* required */
    rm_event_bus_t *bus;        /* optional; NULL creates a private bus */
    rm_proto_link_policy_cb_t link_policy; /* optional */
    void *link_policy_user;
    uint8_t robot_type;   /* protocol_local_init() */
    uint8_t robot_id;
    uint8_t module_type;
    uint8_t module_attr;
    uint8_t server_port_on_usb; /* g_protocol_server_port */
    uint32_t rx_chunk;          /* default 4096 */
} rm_proto_engine_cfg_t;

/* ------------------------------------------------------------------ */
/* Send configuration (protocol_sendcfg_*)                             */
/* ------------------------------------------------------------------ */

typedef void (*rm_proto_send_done_cb_t)(void *user, int delivered);
typedef void (*rm_proto_send_hook_cb_t)(void *user);
typedef void (*rm_proto_send_ack_cb_t)(void *user);
/*
 * ServerTestDownlinkRetryHook()/protocol_link_test_resend_flush_hook():
 * invoked immediately before every retransmission with the mutable,
 * engine-owned wire frame.  `attempt` is the 1-based retransmission
 * counter (the golden tx node's +0x11 byte, incremented before the
 * hook).  The hook may rewrite the frame in place and, when it changes
 * CRC-covered bytes, must refresh the header CRC8 and frame CRC16
 * (golden cluster_22_misc_2.c:608-615).
 */
typedef void (*rm_proto_retry_hook_t)(void *user, uint8_t *frame,
                                      size_t frame_len, uint8_t attempt);

typedef struct rm_proto_sendcfg {
    uint8_t version;              /* 0 or 1 */
    uint8_t receiver_robot_type;  /* route key byte 0 (cfg byte 2) */
    uint8_t receiver_module_type; /* 3 bits (cfg byte 3 bits 5..7) */
    uint8_t receiver_module_attr; /* 5 bits (cfg byte 3 bits 0..4) */
    uint16_t period_ms;           /* resend interval (cfg bytes 6..7) */
    uint8_t retry;                /* total transmissions (cfg byte 8) */
    uint8_t band;                 /* flags bits 5..6 (cfg byte 9) */
    uint8_t crypto;               /* flags bits 0..2 */
    uint8_t flags;                /* full override; 0 = derive from band/crypto */
    rm_proto_send_done_cb_t done_cb;
    rm_proto_send_hook_cb_t hook_cb;
    rm_proto_send_ack_cb_t ack_cb;
    rm_proto_retry_hook_t retry_hook; /* retransmission-only hook */
    void *user;
} rm_proto_sendcfg_t;

/* protocol_sendcfg_receiver() defaults: version 1, no retry, no flags. */
void rm_proto_sendcfg_init(rm_proto_sendcfg_t *cfg);

/* ------------------------------------------------------------------ */
/* Command request delivered to dynamic handlers / event subscribers    */
/* ------------------------------------------------------------------ */

typedef struct rm_proto_cmd_req {
    uint16_t cmd_id;
    uint8_t version;
    uint16_t seq;
    uint8_t sender_robot_type;
    uint8_t sender_robot_id;
    uint8_t receiver_robot_type;
    uint8_t receiver_module_type;
    uint8_t receiver_module_attr;
    uint8_t sender_module_type;
    uint8_t sender_module_attr;
    uint8_t flags;
    uint8_t source_port;  /* RM_PROTO_PORT_* */
    const uint8_t *frame; /* canonical internal frame, padded to spec size */
    size_t frame_len;     /* command spec max_len */
    const uint8_t *payload; /* frame + 15 */
    size_t payload_len;   /* frame_len - 15 (may include padding)   */
} rm_proto_cmd_req_t;

typedef void (*rm_proto_cmd_handler_t)(void *user,
                                       const rm_proto_cmd_req_t *req);

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_proto_engine_t *rm_proto_engine_create(const rm_proto_engine_cfg_t *cfg);
void rm_proto_engine_destroy(rm_proto_engine_t *engine);

rm_err_t rm_proto_engine_start(rm_proto_engine_t *engine);
rm_err_t rm_proto_engine_stop(rm_proto_engine_t *engine);
int rm_proto_engine_is_running(rm_proto_engine_t *engine);

rm_event_bus_t *rm_proto_engine_bus(rm_proto_engine_t *engine);
rm_hal_t *rm_proto_engine_hal(rm_proto_engine_t *engine);
rm_proto_router_t *rm_proto_engine_router(rm_proto_engine_t *engine);

void rm_proto_engine_set_local_info(rm_proto_engine_t *engine,
                                    uint8_t robot_type, uint8_t robot_id,
                                    uint8_t module_type, uint8_t module_attr);
/* Identity-only update used after sysparam/robot-config changes. */
void rm_proto_engine_set_local_identity(rm_proto_engine_t *engine,
                                        uint8_t robot_type,
                                        uint8_t robot_id);
void rm_proto_engine_get_local_info(rm_proto_engine_t *engine,
                                    uint8_t *robot_type, uint8_t *robot_id,
                                    uint8_t *module_type,
                                    uint8_t *module_attr);
void rm_proto_engine_set_server_port(rm_proto_engine_t *engine,
                                     uint8_t on_usb);
uint8_t rm_proto_engine_server_port(rm_proto_engine_t *engine);
/*
 * server_if_tmp() physical selector: while active, writes to the server
 * socket are redirected to USB for the 1500 ms window.  Independent of
 * the rm_proto_engine_set_server_port() protocol override.
 */
void rm_proto_engine_set_server_if_tmp(rm_proto_engine_t *engine, int active);
int rm_proto_engine_server_if_tmp(rm_proto_engine_t *engine);

/*
 * Pollable descriptor backing a transport port (RM_PROTO_PORT_*), or -1
 * when the transport is closed / the backend has none.  Used by the
 * server_if fd accessors in module_mon.
 */
int rm_proto_engine_port_fd(rm_proto_engine_t *engine, uint8_t port);

/*
 * USB TD-pool recovery latch (com_usb_reset / g_com_usb_reset_pending).
 * usb_loop_handler() sets it on the pool high-water hysteresis; the rx
 * loop closes and reopens the USB transport and clears the latch only on
 * a successful reopen, so a failed attempt is retried on the next pass.
 */
void rm_proto_engine_set_usb_reset_pending(rm_proto_engine_t *engine,
                                           int pending);
int rm_proto_engine_usb_reset_pending(rm_proto_engine_t *engine);

/* ------------------------------------------------------------------ */
/* Transmit API (protocol_send / protocol_send_v0 / protocol_broadcast) */
/* ------------------------------------------------------------------ */

rm_err_t rm_proto_send(rm_proto_engine_t *engine,
                       const rm_proto_sendcfg_t *cfg, uint16_t cmd_id,
                       const void *payload, size_t len);
rm_err_t rm_proto_send_v0(rm_proto_engine_t *engine,
                          const rm_proto_sendcfg_t *cfg, uint16_t cmd_id,
                          const void *payload, size_t len);

/*
 * Encode a v0 frame without queueing it (sender identity and the log
 * route's sequence counter are taken from the engine).  Used by the
 * remote UDP log sink to emit golden 0x002C/0x002D frames.
 */
rm_err_t rm_proto_encode_v0(rm_proto_engine_t *engine,
                            uint8_t receiver_robot_type, uint16_t cmd_id,
                            const void *payload, size_t len, uint8_t *out,
                            size_t cap, size_t *out_len);

/*
 * Reply with an ACK frame for a received request (protocol_pack_ack_send):
 * a v1 frame carrying the request sequence and flags bit 7, addressed back
 * to the request's sender module.
 */
rm_err_t rm_proto_send_ack(rm_proto_engine_t *engine,
                           const rm_proto_frame_t *request);

/*
 * Raw UART1 broadcast (protocol_broadcast): when enable is non-zero the
 * bytes are written to the UART1 transport unchanged.
 */
rm_err_t rm_proto_broadcast(rm_proto_engine_t *engine, int enable,
                            const void *data, size_t len);

/* protocol_send_server(): always addressed to receiver module 0x80. */
rm_err_t rm_proto_send_server(rm_proto_engine_t *engine, uint8_t retry,
                              uint16_t period_ms, uint8_t band,
                              uint8_t crypto, uint16_t cmd_id,
                              const void *payload, size_t len);

/* ------------------------------------------------------------------ */
/* Forward mode                                                        */
/* ------------------------------------------------------------------ */

void rm_proto_engine_set_forward_mode(rm_proto_engine_t *engine,
                                      uint8_t mode);
uint8_t rm_proto_engine_get_forward_mode(rm_proto_engine_t *engine);

/* ------------------------------------------------------------------ */
/* Command table overrides                                             */
/* ------------------------------------------------------------------ */

rm_err_t rm_proto_reg_cmd(rm_proto_engine_t *engine, uint16_t cmd_id,
                          uint16_t max_len);
rm_err_t rm_proto_unreg_cmd(rm_proto_engine_t *engine, uint16_t cmd_id);
rm_err_t rm_proto_reg_handler(rm_proto_engine_t *engine, uint16_t cmd_id,
                              rm_proto_cmd_handler_t handler, void *user);

/* Resolve a command id honouring dynamic overrides. */
const rm_cmd_spec_t *rm_proto_engine_cmd_spec(rm_proto_engine_t *engine,
                                              uint16_t cmd_id);

/* Protocol-level link test manager (commands 0x0103..0x0106). */
rm_proto_link_test_t *rm_proto_engine_link_test(rm_proto_engine_t *engine);

/*
 * Link policy evaluation used by the transport layer (non-zero = allowed).
 * Exposed so higher layers can make the same decision.
 */
int rm_proto_engine_link_allowed(rm_proto_engine_t *engine, uint8_t port);

/* ------------------------------------------------------------------ */
/* Diagnostics                                                         */
/* ------------------------------------------------------------------ */

typedef struct rm_proto_engine_stats {
    uint64_t rx_frames;
    uint64_t rx_bad;
    uint64_t rx_dropped;
    uint64_t tx_frames;
    uint64_t tx_retries;
    uint64_t tx_acks;
    uint64_t forward_frames;
} rm_proto_engine_stats_t;

void rm_proto_engine_get_stats(rm_proto_engine_t *engine,
                               rm_proto_engine_stats_t *stats);

#ifdef __cplusplus
}
#endif

#endif /* RM_PROTO_ENGINE_H */
