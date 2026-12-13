/*
 * RM MC02 v2 - transport multiplexer (com_rcv + com_forword).
 *
 * One rx thread reads UART1, USB, server UDP, RMTool UDP and UNIX IPC,
 * feeds the 0x5A reassembler and applies the golden receive rules:
 *
 *   - robot identity / module identity matching
 *   - dynamic route learning (source module -> source port, 2 s TTL)
 *   - forwarding to the route resolved for the destination module
 *   - ACK request replies and ACK response processing
 *   - protocol layer decryption before command dispatch
 *
 * Forward mode reproduces com_forword():
 *   mode 1: USB <-> UART1 raw pass-through
 *   mode 2: server UDP -> UART1 raw, UART1 -> tiny protocol -> server UDP
 * A 16-byte magic sequence (rodata 0x004499d8) leaves forward mode.
 */
#include "rm/api/api_mode.h"
#include <poll.h>
#include <stdlib.h>
#include <string.h>

#include "rm/domain/module_bits.h"
#include "proto_internal.h"

#define USB_REOPEN_INITIAL_MS 1000u
#define USB_REOPEN_MAX_MS     5000u

/* Golden rodata at 0x004499d8 (k_protocol_forward_frame_magic). */
const uint8_t rm_proto_forward_magic[16] = {
    0xf7u, 0x54u, 0xe7u, 0x2bu, 0x1cu, 0x7fu, 0x96u, 0x58u,
    0xfau, 0x68u, 0x1cu, 0x9du, 0x6fu, 0x1fu, 0x57u, 0x2du
};

int rm_proto_engine_link_allowed(rm_proto_engine_t *engine, uint8_t port)
{
    if (engine == NULL) {
        return 0;
    }
    if (engine->cfg.link_policy == NULL) {
        return 1;
    }
    return engine->cfg.link_policy(engine->cfg.link_policy_user, port) != 0;
}

/* Returns 1 when the complete 16-byte escape sequence was matched. */
size_t rm_proto_forward_check_magic(const uint8_t *data, size_t len,
                                    uint32_t *match_index)
{
    size_t i;

    for (i = 0; i < len; i++) {
        if (data[i] == rm_proto_forward_magic[*match_index]) {
            (*match_index)++;
            if (*match_index == sizeof(rm_proto_forward_magic)) {
                *match_index = 0u;
                return 1u;
            }
        } else {
            *match_index = 0u;
        }
    }
    return 0u;
}

/* ------------------------------------------------------------------ */
/* Raw transport writes                                                */
/* ------------------------------------------------------------------ */

static void usb_write_locked(rm_proto_engine_t *engine, const void *data,
                             size_t len)
{
    (void)rm_mutex_lock(&engine->usb_io_mutex);
    if (engine->usb != NULL) {
        (void)engine->hal->ops->serial_write(engine->usb, data, len);
    }
    (void)rm_mutex_unlock(&engine->usb_io_mutex);
}

static void port_write(rm_proto_engine_t *engine, uint8_t port,
                       const void *data, size_t len)
{
    rm_hal_t *hal = engine->hal;

    switch (port) {
    case RM_PROTO_PORT_UART1:
        if (engine->uart != NULL) {
            (void)hal->ops->serial_write(engine->uart, data, len);
        }
        break;
    case RM_PROTO_PORT_USB:
        usb_write_locked(engine, data, len);
        break;
    case RM_PROTO_PORT_SERVER:
        if (rm_api_mode_enabled()) {
            break;
        }
        /*
         * server_if_tmp(): the physical server interface is temporarily
         * redirected to the USB gadget (com_server_write's fd swap).
         */
        if (rm_proto_engine_server_if_tmp(engine)) {
            usb_write_locked(engine, data, len);
        } else if (engine->server_udp != NULL &&
                   rm_proto_engine_link_allowed(engine, port)) {
            (void)hal->ops->udp_send(engine->server_udp, data, len);
        }
        break;
    case RM_PROTO_PORT_RMTOOL:
        if (engine->rmtool_udp != NULL &&
            rm_proto_engine_link_allowed(engine, port)) {
            (void)hal->ops->udp_send(engine->rmtool_udp, data, len);
        }
        break;
    case RM_PROTO_PORT_IPC:
        if (engine->ipc != NULL) {
            (void)hal->ops->ipc_send(engine->ipc, data, len);
        }
        break;
    case RM_PROTO_PORT_LOG:
        if (rm_proto_engine_link_allowed(engine, port)) {
            (void)hal->ops->log_remote_send(hal, 0, data, len);
        }
        break;
    case RM_PROTO_PORT_LOG_BINARY:
        if (rm_proto_engine_link_allowed(engine, port)) {
            (void)hal->ops->log_remote_send(hal, 1, data, len);
        }
        break;
    default:
        break;
    }
}

rm_err_t rm_proto_transmit_raw(rm_proto_engine_t *engine, uint8_t port,
                               const void *data, size_t len, uint8_t pkt_type,
                               uint16_t receiver_module_type,
                               uint8_t receiver_module_attr)
{
    if (engine == NULL || data == NULL) {
        return RM_ERR_PARAM;
    }

    if (receiver_module_type == 0x80u && rm_api_mode_enabled()) {
        return RM_OK;
    }

    /* protocol_port_transmit(): independent checks, exactly as golden. */
    if (receiver_module_type == 0x81u && engine->rmtool_udp != NULL &&
        rm_proto_engine_link_allowed(engine, RM_PROTO_PORT_RMTOOL)) {
        (void)engine->hal->ops->udp_send(engine->rmtool_udp, data, len);
    }
    if (receiver_module_type == 0xffu ||
        (receiver_module_attr & 0x1fu) == 0x1fu) {
        if (pkt_type != 0u) {
            port_write(engine, RM_PROTO_PORT_UART1, data, len);
        }
    } else if (receiver_module_type == 0x80u &&
               rm_proto_engine_server_port(engine) == 1u) {
        port_write(engine, RM_PROTO_PORT_USB, data, len);
    } else {
        port_write(engine, port, data, len);
    }
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* Receive path                                                        */
/* ------------------------------------------------------------------ */

static void rx_forward_frame(rm_proto_engine_t *engine, uint8_t source_port,
                             const rm_proto_frame_t *frame)
{
    rm_proto_route_ctx_t ctx;
    rm_proto_route_t route;
    uint8_t *copy;
    uint8_t pkt_type = source_port;
    rm_err_t rc;

    memset(&ctx, 0, sizeof(ctx));
    ctx.cmd_id = frame->cmd_id;
    ctx.route_key = ((uint32_t)frame->receiver_robot_type << 24) |
                    ((uint32_t)((frame->receiver_module_type << 5) |
                                frame->receiver_module_attr) << 16);
    ctx.route_key_hi = ((uint32_t)frame->sender_module_type << 24) |
                       ((uint32_t)frame->sender_module_attr << 16) |
                       (uint32_t)frame->seq;
    ctx.allow_dynamic = 1u;
    rc = rm_proto_router_lookup_ctx(engine->router, &ctx, &route);
    if (rc != RM_OK || route.port == source_port) {
        return;
    }
    if (frame->receiver_robot_type != 0xffu &&
        (((frame->receiver_module_type << 5) |
          frame->receiver_module_attr) &
         0x1fu) != 0x1fu) {
        pkt_type = 7u;
    }
    copy = (uint8_t *)malloc(frame->wire_len);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, frame->wire, frame->wire_len);
    rc = rm_proto_tx_enqueue(engine, route.port, copy, frame->wire_len,
                             ctx.route_key, frame->seq, pkt_type, 1u, 0u,
                             route.info, NULL);
    if (rc != RM_OK) {
        free(copy);
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->stats.forward_frames++;
    (void)rm_mutex_unlock(&engine->mutex);
}

static void rx_handle_frame(rm_proto_engine_t *engine, uint8_t source_port,
                            const uint8_t *wire, size_t wire_len)
{
    rm_proto_frame_t frame;
    rm_proto_frame_t decrypted;
    uint8_t work[RM_PROTO_MAX_FRAME];
    uint8_t internal[RM_PROTO_MAX_FRAME];
    uint16_t module_info;
    uint16_t local_info;
    uint8_t module_byte;
    uint8_t robot_type;
    uint8_t robot_id;
    uint8_t module_type;
    uint8_t module_attr;
    uint8_t rc;
    size_t consumed = 0u;
    size_t internal_len;

    if (rm_proto_frame_decode(wire, wire_len, &frame, &consumed) != RM_OK) {
        (void)rm_mutex_lock(&engine->mutex);
        engine->stats.rx_bad++;
        (void)rm_mutex_unlock(&engine->mutex);
        return;
    }
    (void)consumed;
    (void)rm_mutex_lock(&engine->mutex);
    engine->stats.rx_frames++;
    (void)rm_mutex_unlock(&engine->mutex);

    /* Central traffic can also arrive over a local forwarding link. */
    if (rm_api_mode_enabled() &&
        (source_port == RM_PROTO_PORT_SERVER || source_port == RM_PROTO_PORT_RMTOOL ||
         frame.sender_module_type == RM_WIRE_MOD_SERVER ||
         frame.cmd_id == RM_CMD_GAME_STATE_SYNC || frame.cmd_id == RM_CMD_CFG_TAB)) {
        return;
    }

    /* protocol_extract(): robot identity must match (0xff wildcard). */
    rm_proto_engine_get_local_info(engine, &robot_type, &robot_id, &module_type, &module_attr);
    if (!(frame.sender_robot_type == robot_type ||
          frame.sender_robot_type == 0xffu) ||
        !(frame.sender_robot_id == robot_id ||
          frame.sender_robot_id == 0xffu)) {
        (void)rm_mutex_lock(&engine->mutex);
        engine->stats.rx_dropped++;
        (void)rm_mutex_unlock(&engine->mutex);
        return;
    }

    /* Learn the source port for this module type / attribute.
     * value = [module_type 8b][module_attr 8b][seq 8b]; the mask keeps the
     * module bytes and lets the update overwrite only the seq byte. */
    (void)rm_proto_router_update_dynamic(
        engine->router,
        ((uint32_t)frame.sender_module_type << 24) |
            ((uint32_t)frame.sender_module_attr << 16) |
            (uint32_t)frame.seq,
        ((uint32_t)source_port << 24) | 0x00ffffffu, 0xffffff00u,
        frame.cmd_id);

    /*
     * protocol_extract(): wire[6] is the destination module type and wire[7]
     * packs the 3-bit sub-module type with the 5-bit attribute; compare the
     * pair against the local module info.
     */
    module_byte = (uint8_t)((frame.receiver_module_type << 5) |
                            frame.receiver_module_attr);
    module_info = (uint16_t)(((uint16_t)frame.receiver_robot_type << 8) |
                             module_byte);
    local_info = (uint16_t)(((uint16_t)module_type << 8) | module_attr);
    rc = 0u;
    if (module_info != local_info) {
        rc = 12u;
        if (frame.receiver_robot_type == 0xffu ||
            frame.receiver_robot_type == module_type) {
            if ((module_byte & 0xe0u) == 0xe0u ||
                ((module_byte ^ module_attr) & 0xe0u) == 0u) {
                /*
                 * Golden protocol_extract(): the 0x1f attribute means
                 * "broadcast to the module group", so the frame must be
                 * forwarded AND delivered locally (rc = 0xb).  Only a
                 * non-broadcast attribute falls back to the local-attr
                 * equality check (rc = 11 or 12).
                 */
                rc = 11u;
                if ((module_byte & 0x1fu) != 0x1fu) {
                    rc = ((module_byte ^ module_attr) & 0x1fu) == 0u
                             ? 11u
                             : 12u;
                }
            }
        }
    }

    if (rc == 11u || rc == 12u) {
        rx_forward_frame(engine, source_port, &frame);
    }
    if (rc == 12u) {
        return;
    }

    /* Work on a private copy so decryption can run in place. */
    memcpy(work, wire, wire_len);
    decrypted = frame;
    decrypted.wire = work;

    /* ACK request (band 1) is answered from the pre-decryption frame,
     * exactly like protocol_pack_ack_send(). */
    if ((frame.flags & RM_PROTO_FLAG_BAND_MASK) == RM_PROTO_FLAG_ACK_REQ) {
        (void)rm_proto_send_ack(engine, &frame);
    }

    if (frame.version == RM_PROTO_VERSION_V1 &&
        (frame.flags & RM_PROTO_FLAG_CRYPTO_MASK) != 0u) {
        (void)rm_proto_decrypt(&engine->crypto, work + 13, work + 13,
                               frame.payload_len + 2u,
                               (unsigned)(frame.flags &
                                          RM_PROTO_FLAG_CRYPTO_MASK));
        decrypted.cmd_id =
            (uint16_t)((uint16_t)work[13] | ((uint16_t)work[14] << 8));
        decrypted.payload = work + RM_PROTO_V1_HEADER_LEN;
    }

    if ((frame.flags & RM_PROTO_FLAG_ACK_RESP) != 0u) {
        uint16_t seq;
        uint32_t route_key;

        if (decrypted.payload_len >= 2u) {
            seq = (uint16_t)(((uint16_t)decrypted.payload[1] << 8) |
                             decrypted.payload[0]);
            route_key =
                ((uint32_t)work[8] << 24) | ((uint32_t)work[9] << 16);
            rm_proto_tx_ack_remove(engine, route_key, seq);
        }
        return;
    }

    internal_len = rm_proto_frame_normalize(work, wire_len, internal,
                                            sizeof(internal));
    if (internal_len == 0u) {
        return;
    }
    rm_proto_dispatch_frame(engine, &decrypted, internal, internal_len);
}

static void rx_frame_cb(void *user, const uint8_t *wire, size_t len)
{
    rm_proto_rx_ctx_t *ctx = (rm_proto_rx_ctx_t *)user;

    if (ctx == NULL || ctx->engine == NULL) {
        return;
    }
    rx_handle_frame(ctx->engine, ctx->port, wire, len);
}

static void tiny_forward_cb(void *user, const uint8_t *frame, size_t len)
{
    rm_proto_engine_t *engine = (rm_proto_engine_t *)user;

    if (engine == NULL || engine->server_udp == NULL) {
        return;
    }
    if (!rm_proto_engine_link_allowed(engine, RM_PROTO_PORT_SERVER)) {
        return;
    }
    (void)engine->hal->ops->udp_send(engine->server_udp, frame, len);
}

static int engine_get_forward_mode(rm_proto_engine_t *engine)
{
    int mode;

    (void)rm_mutex_lock(&engine->mutex);
    mode = engine->forward_mode;
    (void)rm_mutex_unlock(&engine->mutex);
    return mode;
}

static void engine_magic_check(rm_proto_engine_t *engine, unsigned side,
                               const uint8_t *data, size_t len)
{
    int matched;

    (void)rm_mutex_lock(&engine->mutex);
    matched = (int)rm_proto_forward_check_magic(
        data, len, &engine->forward_match[side]);
    if (matched) {
        engine->forward_mode = RM_PROTO_FORWARD_NONE;
        engine->forward_match[0] = 0u;
        engine->forward_match[1] = 0u;
    }
    (void)rm_mutex_unlock(&engine->mutex);
}

/* ------------------------------------------------------------------ */
/* Transport lifecycle                                                 */
/* ------------------------------------------------------------------ */

rm_err_t rm_proto_transport_open(rm_proto_engine_t *engine)
{
    rm_hal_t *hal;
    rm_err_t rc = RM_OK;

    if (engine == NULL || engine->hal == NULL) {
        return RM_ERR_PARAM;
    }
    hal = engine->hal;
    rc = hal->ops->serial_open(hal, RM_SERIAL_UART1, RM_CFG_SERIAL_BAUD,
                                RM_CFG_SERIAL_DATA_BITS, RM_CFG_SERIAL_PARITY,
                                RM_CFG_SERIAL_STOP_BITS, &engine->uart);
    if (rc != RM_OK || engine->uart == NULL) {
        return rc == RM_OK ? RM_ERR_IO : rc;
    }
    (void)rm_mutex_lock(&engine->usb_io_mutex);
    rc = hal->ops->serial_open(hal, RM_SERIAL_USB, RM_CFG_SERIAL_BAUD,
                                RM_CFG_SERIAL_DATA_BITS, RM_CFG_SERIAL_PARITY,
                                RM_CFG_SERIAL_STOP_BITS, &engine->usb);
    (void)rm_mutex_unlock(&engine->usb_io_mutex);
    (void)rm_mutex_lock(&engine->mutex);
    engine->usb_reopen_delay_ms = rc == RM_OK ? 0u : USB_REOPEN_INITIAL_MS;
    engine->usb_reopen_at_ms = rc == RM_OK ? 0u : rm_now_ms() + USB_REOPEN_INITIAL_MS;
    (void)rm_mutex_unlock(&engine->mutex);
    if (!rm_api_mode_enabled()) {
        (void)hal->ops->udp_open(hal, RM_UDP_ROLE_SERVER, &engine->server_udp);
        (void)hal->ops->udp_open(hal, RM_UDP_ROLE_RMTOOL, &engine->rmtool_udp);
    }
    (void)hal->ops->ipc_open(hal, &engine->ipc);
    return RM_OK;
}

void rm_proto_transport_close(rm_proto_engine_t *engine)
{
    rm_hal_ops_t *ops;

    if (engine == NULL || engine->hal == NULL) {
        return;
    }
    ops = (rm_hal_ops_t *)engine->hal->ops;
    if (engine->uart != NULL) {
        (void)ops->serial_close(engine->uart);
        engine->uart = NULL;
    }
    (void)rm_mutex_lock(&engine->usb_io_mutex);
    if (engine->usb != NULL) {
        (void)ops->serial_close(engine->usb);
        engine->usb = NULL;
    }
    (void)rm_mutex_unlock(&engine->usb_io_mutex);
    if (engine->server_udp != NULL) {
        (void)ops->udp_close(engine->server_udp);
        engine->server_udp = NULL;
    }
    if (engine->rmtool_udp != NULL) {
        (void)ops->udp_close(engine->rmtool_udp);
        engine->rmtool_udp = NULL;
    }
    if (engine->ipc != NULL) {
        (void)ops->ipc_close(engine->ipc);
        engine->ipc = NULL;
    }
}

static int port_fd(rm_proto_engine_t *engine, unsigned port)
{
    rm_hal_ops_t *ops = (rm_hal_ops_t *)engine->hal->ops;

    switch (port) {
    case RM_PROTO_PORT_UART1:
        return engine->uart != NULL ? ops->serial_fd(engine->uart) : -1;
    case RM_PROTO_PORT_USB: {
        int fd;

        (void)rm_mutex_lock(&engine->usb_io_mutex);
        fd = engine->usb != NULL ? ops->serial_fd(engine->usb) : -1;
        (void)rm_mutex_unlock(&engine->usb_io_mutex);
        return fd;
    }
    case RM_PROTO_PORT_SERVER:
        return !rm_api_mode_enabled() && engine->server_udp != NULL ? ops->udp_fd(engine->server_udp)
                                          : -1;
    case RM_PROTO_PORT_RMTOOL:
        return !rm_api_mode_enabled() && engine->rmtool_udp != NULL ? ops->udp_fd(engine->rmtool_udp)
                                          : -1;
    case RM_PROTO_PORT_IPC:
        return engine->ipc != NULL ? ops->ipc_fd(engine->ipc) : -1;
    default:
        return -1;
    }
}

static ssize_t port_read(rm_proto_engine_t *engine, unsigned port,
                         void *buf, size_t len)
{
    rm_hal_ops_t *ops = (rm_hal_ops_t *)engine->hal->ops;

    switch (port) {
    case RM_PROTO_PORT_UART1:
        return engine->uart != NULL ? ops->serial_read(engine->uart, buf, len)
                                    : -1;
    case RM_PROTO_PORT_USB: {
        ssize_t got;

        (void)rm_mutex_lock(&engine->usb_io_mutex);
        got = engine->usb != NULL ? ops->serial_read(engine->usb, buf, len)
                                  : -1;
        (void)rm_mutex_unlock(&engine->usb_io_mutex);
        return got;
    }
    case RM_PROTO_PORT_SERVER:
        return engine->server_udp != NULL
                   ? ops->udp_recv(engine->server_udp, buf, len)
                   : -1;
    case RM_PROTO_PORT_RMTOOL:
        return engine->rmtool_udp != NULL
                   ? ops->udp_recv(engine->rmtool_udp, buf, len)
                   : -1;
    case RM_PROTO_PORT_IPC:
        return engine->ipc != NULL ? ops->ipc_recv(engine->ipc, buf, len)
                                   : -1;
    default:
        return -1;
    }
}

void rm_proto_engine_set_usb_reset_pending(rm_proto_engine_t *engine,
                                           int pending)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->usb_reset_pending = pending != 0 ? 1 : 0;
    if (!pending) {
        engine->usb_reopen_at_ms = 0u;
        engine->usb_reopen_delay_ms = 0u;
    }
    (void)rm_mutex_unlock(&engine->mutex);
}

int rm_proto_engine_usb_reset_pending(rm_proto_engine_t *engine)
{
    int pending;

    if (engine == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&engine->mutex);
    pending = engine->usb_reset_pending || engine->usb_reopen_at_ms != 0u;
    (void)rm_mutex_unlock(&engine->mutex);
    return pending;
}

static void engine_usb_recover(rm_proto_engine_t *engine)
{
    const rm_hal_ops_t *ops;
    const uint64_t now = rm_now_ms();
    rm_err_t result;
    unsigned delay;
    int reset;

    if (engine->hal == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    reset = engine->usb_reset_pending;
    if (reset) {
        engine->usb_reset_pending = 0;
        delay = USB_REOPEN_INITIAL_MS;
    } else if (engine->usb_reopen_at_ms == 0u || now < engine->usb_reopen_at_ms) {
        (void)rm_mutex_unlock(&engine->mutex);
        return;
    } else {
        delay = engine->usb_reopen_delay_ms * 2u;
        if (delay > USB_REOPEN_MAX_MS) {
            delay = USB_REOPEN_MAX_MS;
        }
    }
    engine->usb_reopen_at_ms = 0u;
    engine->usb_reopen_delay_ms = delay;
    (void)rm_mutex_unlock(&engine->mutex);

    ops = engine->hal->ops;
    if (ops->serial_open == NULL || ops->serial_close == NULL) {
        return;
    }
    /*
     * usb_io_mutex makes the close/free/reopen atomic with respect to any
     * concurrent TX write or fd query: a writer either sees the old live
     * handle (and finishes before the close) or the new one/NULL.
     */
    (void)rm_mutex_lock(&engine->usb_io_mutex);
    if (engine->usb != NULL) {
        (void)ops->serial_close(engine->usb);
        engine->usb = NULL;
    }
    if (reset && ops->usb_reset != NULL) {
        (void)ops->usb_reset(engine->hal);
    }
    result = ops->serial_open(engine->hal, RM_SERIAL_USB, RM_CFG_SERIAL_BAUD,
                             RM_CFG_SERIAL_DATA_BITS, RM_CFG_SERIAL_PARITY,
                             RM_CFG_SERIAL_STOP_BITS, &engine->usb);
    (void)rm_mutex_unlock(&engine->usb_io_mutex);

    if (result != RM_OK) {
        (void)rm_mutex_lock(&engine->mutex);
        if (engine->usb_reopen_delay_ms != 0u) {
            engine->usb_reopen_at_ms = rm_now_ms() + delay;
        }
        (void)rm_mutex_unlock(&engine->mutex);
    }
}

static void forward_process_uart(rm_proto_engine_t *engine, const uint8_t *buf,
                                 size_t len)
{
    engine_magic_check(engine, 1u, buf, len);
    if (engine_get_forward_mode(engine) == (int)RM_PROTO_FORWARD_USB) {
        port_write(engine, RM_PROTO_PORT_USB, buf, len);
    } else if (engine_get_forward_mode(engine) ==
               (int)RM_PROTO_FORWARD_SERVER) {
        (void)rm_tiny_proto_feed(&engine->tiny, buf, len);
    }
}

static void rx_loop_once(rm_proto_engine_t *engine, uint8_t *buf,
                         size_t chunk)
{
    struct pollfd fds[5];
    unsigned map[5];
    unsigned nfds = 0u;
    unsigned i;
    int poll_rc;
    int mode;

    for (i = 0u; i < 5u; i++) {
        int fd = port_fd(engine, i);

        if (fd >= 0) {
            fds[nfds].fd = fd;
            fds[nfds].events = POLLIN;
            fds[nfds].revents = 0;
            map[nfds] = i;
            nfds++;
        }
    }
    poll_rc = nfds > 0u ? poll(fds, (nfds_t)nfds, 20) : 0;
    if (nfds == 0u) {
        rm_sleep_ms(1u);
    }
    (void)poll_rc;

    mode = engine_get_forward_mode(engine);
    if (mode == (int)RM_PROTO_FORWARD_NONE) {
        for (i = 0u; i < 5u; i++) {
            ssize_t n;
            int ready = 1;

            if (nfds > 0u) {
                unsigned j;

                ready = 0;
                for (j = 0u; j < nfds; j++) {
                    if (map[j] == i &&
                        (fds[j].revents & (POLLIN | POLLHUP)) != 0) {
                        ready = 1;
                        break;
                    }
                }
                if (!ready) {
                    continue;
                }
            }
            if (i == RM_PROTO_PORT_SERVER || i == RM_PROTO_PORT_RMTOOL) {
                if (!rm_proto_engine_link_allowed(engine, (uint8_t)i)) {
                    continue;
                }
            }
            n = port_read(engine, i, buf, chunk);
            if (n > 0) {
                (void)rm_proto_stream_feed(&engine->rx_stream[i], buf,
                                           (size_t)n);
            }
        }
        return;
    }

    /* com_forword(): forward raw traffic until the magic is seen. */
    if (mode == (int)RM_PROTO_FORWARD_USB) {
        ssize_t n = port_read(engine, RM_PROTO_PORT_USB, buf, chunk);

        if (n > 0) {
            engine_magic_check(engine, 0u, buf, (size_t)n);
            port_write(engine, RM_PROTO_PORT_UART1, buf, (size_t)n);
        }
    } else if (mode == (int)RM_PROTO_FORWARD_SERVER) {
        ssize_t n;

        if (rm_proto_engine_link_allowed(engine, RM_PROTO_PORT_SERVER)) {
            n = port_read(engine, RM_PROTO_PORT_SERVER, buf, chunk);
            if (n > 0) {
                engine_magic_check(engine, 0u, buf, (size_t)n);
                port_write(engine, RM_PROTO_PORT_UART1, buf, (size_t)n);
            }
        }
    }
    {
        ssize_t n = port_read(engine, RM_PROTO_PORT_UART1, buf, chunk);

        if (n > 0) {
            forward_process_uart(engine, buf, (size_t)n);
        }
    }
}

static void *rx_thread_main(void *arg)
{
    rm_proto_engine_t *engine = (rm_proto_engine_t *)arg;
    uint8_t *buf;
    size_t chunk = engine->cfg.rx_chunk;

    if (chunk == 0u) {
        chunk = 4096u;
    }
    buf = (uint8_t *)malloc(chunk);
    if (buf == NULL) {
        return NULL;
    }
    for (;;) {
        int running;

        (void)rm_mutex_lock(&engine->mutex);
        running = engine->running;
        (void)rm_mutex_unlock(&engine->mutex);
        if (!running) {
            break;
        }
        engine_usb_recover(engine);
        rx_loop_once(engine, buf, chunk);
    }
    free(buf);
    return NULL;
}

rm_err_t rm_proto_rx_start(rm_proto_engine_t *engine)
{
    if (engine == NULL) {
        return RM_ERR_PARAM;
    }
    return rm_thread_start(&engine->rx_thread, rx_thread_main, engine,
                           "rm_proto_rx");
}

void rm_proto_rx_stop(rm_proto_engine_t *engine)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->running = 0;
    (void)rm_cond_broadcast(&engine->tx_cond);
    (void)rm_mutex_unlock(&engine->mutex);
    (void)rm_thread_join(&engine->rx_thread, NULL);
}

/* Used by the engine to wire per-port stream callbacks. */
rm_err_t rm_proto_rx_streams_init(rm_proto_engine_t *engine)
{
    unsigned port;

    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        rm_err_t rc;

        engine->rx_ctx[port].engine = engine;
        engine->rx_ctx[port].port = (uint8_t)port;
        rc = rm_proto_stream_init(&engine->rx_stream[port], 4096u,
                                  rx_frame_cb, &engine->rx_ctx[port]);
        if (rc != RM_OK) {
            return rc;
        }
    }
    return rm_tiny_proto_init(&engine->tiny, 4096u, tiny_forward_cb, engine);
}

void rm_proto_rx_streams_deinit(rm_proto_engine_t *engine)
{
    unsigned port;

    for (port = 0; port < RM_PROTO_PORT_COUNT; port++) {
        rm_proto_stream_deinit(&engine->rx_stream[port]);
    }
    rm_tiny_proto_deinit(&engine->tiny);
}
