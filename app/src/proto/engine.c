/*
 * RM MC02 v2 - L2 protocol engine lifecycle and transmit API.
 */
#include <stdlib.h>
#include <string.h>

#include "rm/crypto/crc.h"

#include "proto_internal.h"

/* Payload cap of the registered link commands (cmd table 0x200). */
#define RM_LINK_CMD_PAYLOAD_MAX 0x200u

void rm_proto_sendcfg_init(rm_proto_sendcfg_t *cfg)
{
    if (cfg == NULL) {
        return;
    }
    memset(cfg, 0, sizeof(*cfg));
    cfg->version = RM_PROTO_VERSION_V1;
    cfg->retry = 1u; /* protocol_sendcfg_receiver() sets cfg byte 8 to 1 */
}

rm_proto_engine_t *rm_proto_engine_create(const rm_proto_engine_cfg_t *cfg)
{
    rm_proto_engine_t *engine;

    if (cfg == NULL || cfg->hal == NULL) {
        return NULL;
    }
    engine = (rm_proto_engine_t *)calloc(1u, sizeof(*engine));
    if (engine == NULL) {
        return NULL;
    }
    engine->cfg = *cfg;
    engine->hal = cfg->hal;
    if (engine->cfg.rx_chunk == 0u) {
        engine->cfg.rx_chunk = 4096u;
    }
    engine->robot_type = cfg->robot_type;
    engine->robot_id = cfg->robot_id;
    engine->module_type = cfg->module_type;
    engine->module_attr = cfg->module_attr;
    engine->server_port = cfg->server_port_on_usb;
    engine->forward_mode = RM_PROTO_FORWARD_NONE;

    engine->router = rm_proto_router_create();
    if (engine->router == NULL) {
        free(engine);
        return NULL;
    }
    if (cfg->bus != NULL) {
        engine->bus = cfg->bus;
        engine->owns_bus = 0;
    } else {
        engine->bus = rm_event_bus_create();
        if (engine->bus == NULL) {
            rm_proto_router_destroy(engine->router);
            free(engine);
            return NULL;
        }
        engine->owns_bus = 1;
    }
    if (rm_mutex_init(&engine->mutex) != RM_OK) {
        if (engine->owns_bus) {
            rm_event_bus_destroy(engine->bus);
        }
        rm_proto_router_destroy(engine->router);
        free(engine);
        return NULL;
    }
    if (rm_mutex_init(&engine->usb_io_mutex) != RM_OK) {
        (void)rm_mutex_destroy(&engine->mutex);
        if (engine->owns_bus) {
            rm_event_bus_destroy(engine->bus);
        }
        rm_proto_router_destroy(engine->router);
        free(engine);
        return NULL;
    }
    if (rm_cond_init(&engine->tx_cond) != RM_OK) {
        (void)rm_mutex_destroy(&engine->usb_io_mutex);
        (void)rm_mutex_destroy(&engine->mutex);
        if (engine->owns_bus) {
            rm_event_bus_destroy(engine->bus);
        }
        rm_proto_router_destroy(engine->router);
        free(engine);
        return NULL;
    }
    rm_proto_crypto_init(&engine->crypto);
    (void)rm_proto_crypto_enable(&engine->crypto);
    /*
     * Protocol link-test commands are handled inside the engine and are
     * not part of the golden 70-entry pro_cmd publisher table, so they
     * live in the dynamic command table.
     */
    {
        static const uint16_t k_link_cmds[4] = {RM_CMD_LINKTEST_PROBE, RM_CMD_LINKTEST_ECHO,
                                                RM_CMD_LINKTEST_PROBE_BIG, RM_CMD_LINKTEST_ECHO_BIG};
        unsigned i;

        for (i = 0u; i < 4u; i++) {
            if (rm_proto_reg_cmd(engine, k_link_cmds[i],
                            RM_LINK_CMD_PAYLOAD_MAX) != RM_OK) {
                rm_proto_rx_streams_deinit(engine);
                if (engine->owns_bus) {
                    rm_event_bus_destroy(engine->bus);
                }
                rm_proto_router_destroy(engine->router);
                (void)rm_cond_destroy(&engine->tx_cond);
                (void)rm_mutex_destroy(&engine->usb_io_mutex);
                (void)rm_mutex_destroy(&engine->mutex);
                free(engine);
                return NULL;
            }
        }
    }
    if (rm_proto_rx_streams_init(engine) != RM_OK) {
        rm_proto_rx_streams_deinit(engine);
        if (engine->owns_bus) {
            rm_event_bus_destroy(engine->bus);
        }
        rm_proto_router_destroy(engine->router);
        (void)rm_cond_destroy(&engine->tx_cond);
        (void)rm_mutex_destroy(&engine->usb_io_mutex);
        (void)rm_mutex_destroy(&engine->mutex);
        free(engine);
        return NULL;
    }
    engine->link_test = rm_proto_link_test_create(engine);
    if (engine->link_test == NULL) {
        rm_proto_rx_streams_deinit(engine);
        if (engine->owns_bus) {
            rm_event_bus_destroy(engine->bus);
        }
        rm_proto_router_destroy(engine->router);
        (void)rm_cond_destroy(&engine->tx_cond);
        (void)rm_mutex_destroy(&engine->usb_io_mutex);
        (void)rm_mutex_destroy(&engine->mutex);
        free(engine);
        return NULL;
    }
    return engine;
}

void rm_proto_engine_destroy(rm_proto_engine_t *engine)
{
    if (engine == NULL) {
        return;
    }
    if (engine->running) {
        (void)rm_proto_engine_stop(engine);
    }
    rm_proto_rx_streams_deinit(engine);
    rm_proto_link_test_destroy(engine->link_test);
    rm_proto_cmd_dyn_free(engine);
    rm_proto_router_destroy(engine->router);
    if (engine->owns_bus) {
        rm_event_bus_destroy(engine->bus);
    }
    (void)rm_cond_destroy(&engine->tx_cond);
    (void)rm_mutex_destroy(&engine->usb_io_mutex);
    (void)rm_mutex_destroy(&engine->mutex);
    free(engine);
}

rm_err_t rm_proto_engine_start(rm_proto_engine_t *engine)
{
    rm_err_t rc;

    if (engine == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&engine->mutex);
    if (engine->running) {
        (void)rm_mutex_unlock(&engine->mutex);
        return RM_ERR_STATE;
    }
    engine->running = 1;
    (void)rm_mutex_unlock(&engine->mutex);

    rc = rm_proto_transport_open(engine);
    if (rc != RM_OK) {
        (void)rm_mutex_lock(&engine->mutex);
        engine->running = 0;
        (void)rm_mutex_unlock(&engine->mutex);
        return rc;
    }
    rc = rm_proto_tx_start(engine);
    if (rc != RM_OK) {
        rm_proto_transport_close(engine);
        (void)rm_mutex_lock(&engine->mutex);
        engine->running = 0;
        (void)rm_mutex_unlock(&engine->mutex);
        return rc;
    }
    rc = rm_proto_rx_start(engine);
    if (rc != RM_OK) {
        rm_proto_tx_stop(engine);
        rm_proto_transport_close(engine);
        return rc;
    }
    return RM_OK;
}

rm_err_t rm_proto_engine_stop(rm_proto_engine_t *engine)
{
    if (engine == NULL) {
        return RM_ERR_PARAM;
    }
    rm_proto_rx_stop(engine);
    rm_proto_tx_stop(engine);
    rm_proto_transport_close(engine);
    (void)rm_mutex_lock(&engine->mutex);
    rm_proto_tx_clear(engine);
    (void)rm_mutex_unlock(&engine->mutex);
    return RM_OK;
}

int rm_proto_engine_is_running(rm_proto_engine_t *engine)
{
    int running;

    if (engine == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&engine->mutex);
    running = engine->running;
    (void)rm_mutex_unlock(&engine->mutex);
    return running;
}

rm_event_bus_t *rm_proto_engine_bus(rm_proto_engine_t *engine)
{
    return engine == NULL ? NULL : engine->bus;
}

rm_hal_t *rm_proto_engine_hal(rm_proto_engine_t *engine)
{
    return engine == NULL ? NULL : engine->hal;
}

rm_proto_router_t *rm_proto_engine_router(rm_proto_engine_t *engine)
{
    return engine == NULL ? NULL : engine->router;
}

rm_proto_link_test_t *rm_proto_engine_link_test(rm_proto_engine_t *engine)
{
    return engine == NULL ? NULL : engine->link_test;
}

void rm_proto_engine_set_local_info(rm_proto_engine_t *engine,
                                    uint8_t robot_type, uint8_t robot_id,
                                    uint8_t module_type, uint8_t module_attr)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->robot_type = robot_type;
    engine->robot_id = robot_id;
    engine->module_type = module_type;
    engine->module_attr = module_attr;
    (void)rm_mutex_unlock(&engine->mutex);
}

void rm_proto_engine_get_local_info(rm_proto_engine_t *engine,
                                    uint8_t *robot_type, uint8_t *robot_id,
                                    uint8_t *module_type,
                                    uint8_t *module_attr)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    if (robot_type != NULL) {
        *robot_type = engine->robot_type;
    }
    if (robot_id != NULL) {
        *robot_id = engine->robot_id;
    }
    if (module_type != NULL) {
        *module_type = engine->module_type;
    }
    if (module_attr != NULL) {
        *module_attr = engine->module_attr;
    }
    (void)rm_mutex_unlock(&engine->mutex);
}

void rm_proto_engine_set_local_identity(rm_proto_engine_t *engine,
                                        uint8_t robot_type,
                                        uint8_t robot_id)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->robot_type = robot_type;
    engine->robot_id = robot_id;
    (void)rm_mutex_unlock(&engine->mutex);
}

void rm_proto_engine_set_server_port(rm_proto_engine_t *engine,
                                     uint8_t on_usb)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->server_port = on_usb;
    (void)rm_mutex_unlock(&engine->mutex);
}

uint8_t rm_proto_engine_server_port(rm_proto_engine_t *engine)
{
    uint8_t value;

    if (engine == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&engine->mutex);
    value = engine->server_port;
    (void)rm_mutex_unlock(&engine->mutex);
    return value;
}

/*
 * server_if_tmp()/server_if_timer_cb(): the physical server interface is
 * redirected to USB for 1500 ms.  This is deliberately independent of
 * server_port (g_protocol_server_port), so clearing the timer can never
 * clobber an explicit 0x1414[12] override.
 */
void rm_proto_engine_set_server_if_tmp(rm_proto_engine_t *engine, int active)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    engine->server_if_tmp_active = active != 0 ? 1 : 0;
    (void)rm_mutex_unlock(&engine->mutex);
}

int rm_proto_engine_server_if_tmp(rm_proto_engine_t *engine)
{
    int active;

    if (engine == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&engine->mutex);
    active = engine->server_if_tmp_active;
    (void)rm_mutex_unlock(&engine->mutex);
    return active;
}

int rm_proto_engine_port_fd(rm_proto_engine_t *engine, uint8_t port)
{
    rm_hal_ops_t *ops;

    if (engine == NULL || engine->hal == NULL) {
        return -1;
    }
    ops = (rm_hal_ops_t *)engine->hal->ops;
    switch (port) {
    case RM_PROTO_PORT_UART1:
        return engine->uart != NULL && ops->serial_fd != NULL
                   ? ops->serial_fd(engine->uart)
                   : -1;
    case RM_PROTO_PORT_USB: {
        int fd = -1;

        (void)rm_mutex_lock(&engine->usb_io_mutex);
        if (engine->usb != NULL && ops->serial_fd != NULL) {
            fd = ops->serial_fd(engine->usb);
        }
        (void)rm_mutex_unlock(&engine->usb_io_mutex);
        return fd;
    }
    case RM_PROTO_PORT_SERVER:
        return engine->server_udp != NULL && ops->udp_fd != NULL
                   ? ops->udp_fd(engine->server_udp)
                   : -1;
    case RM_PROTO_PORT_RMTOOL:
        return engine->rmtool_udp != NULL && ops->udp_fd != NULL
                   ? ops->udp_fd(engine->rmtool_udp)
                   : -1;
    case RM_PROTO_PORT_IPC:
        return engine->ipc != NULL && ops->ipc_fd != NULL
                   ? ops->ipc_fd(engine->ipc)
                   : -1;
    default:
        return -1;
    }
}

void rm_proto_engine_set_forward_mode(rm_proto_engine_t *engine,
                                      uint8_t mode)
{
    if (engine == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    /* set_forword_mode(): g_com_forword_mode = mode & -(mode < 3). */
    engine->forward_mode = mode < 3u ? mode : RM_PROTO_FORWARD_NONE;
    (void)rm_mutex_unlock(&engine->mutex);
}

uint8_t rm_proto_engine_get_forward_mode(rm_proto_engine_t *engine)
{
    uint8_t mode;

    if (engine == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&engine->mutex);
    mode = engine->forward_mode;
    (void)rm_mutex_unlock(&engine->mutex);
    return mode;
}

/*
 * use_fixed_seq selects protocol_send()'s ACK branch (golden
 * cluster_03_protocol_core.c:1008/1015): ACK responses reuse the
 * acknowledged packet's sequence number and do not advance the port's
 * outgoing counter.
 */
static rm_err_t send_common(rm_proto_engine_t *engine,
                            const rm_proto_sendcfg_t *cfg, uint16_t cmd_id,
                            const void *payload, size_t len,
                            uint8_t version, int use_fixed_seq,
                            uint16_t fixed_seq)
{
    rm_proto_route_ctx_t ctx;
    rm_proto_route_t route;
    rm_proto_frame_params_t params;
    uint8_t flags;
    uint8_t *frame;
    size_t total = 0u;
    uint16_t seq;
    uint8_t retry;
    uint16_t interval;
    int enc_rc;
    rm_err_t rc;

    if (engine == NULL || cfg == NULL ||
        (len > 0u && payload == NULL) || len > RM_PROTO_MAX_PAYLOAD) {
        return RM_ERR_PARAM;
    }
    if (version != RM_PROTO_VERSION_V0) {
        version = RM_PROTO_VERSION_V1;
    }
    if (cfg->receiver_module_type > 7u || cfg->receiver_module_attr > 0x1fu) {
        return RM_ERR_PARAM;
    }
    flags = cfg->flags != 0u
                ? cfg->flags
                : (uint8_t)(((cfg->band & 0x03u) << 5) |
                            (cfg->crypto & RM_PROTO_FLAG_CRYPTO_MASK));

    memset(&ctx, 0, sizeof(ctx));
    ctx.cmd_id = cmd_id;
    ctx.route_key =
        ((uint32_t)cfg->receiver_robot_type << 24) |
        ((uint32_t)(((cfg->receiver_module_type & 0x07u) << 5) |
                    (cfg->receiver_module_attr & 0x1fu))
         << 16);
    ctx.route_key_hi =
        ((uint32_t)engine->module_type << 24) |
        ((uint32_t)engine->module_attr << 16);
    ctx.allow_dynamic = 1u;
    rc = rm_proto_router_lookup_ctx(engine->router, &ctx, &route);
    if (rc != RM_OK) {
        return rc;
    }

    (void)rm_mutex_lock(&engine->mutex);
    if (use_fixed_seq) {
        seq = fixed_seq;
    } else {
        seq = engine->seq[route.port]++;
    }
    (void)rm_mutex_unlock(&engine->mutex);

    frame = (uint8_t *)malloc((size_t)len + RM_PROTO_V1_OVERHEAD);
    if (frame == NULL) {
        return RM_ERR_NOMEM;
    }
    memset(&params, 0, sizeof(params));
    params.version = version;
    params.seq = seq;
    params.sender_robot_type = engine->robot_type;
    params.sender_robot_id = engine->robot_id;
    params.receiver_robot_type = cfg->receiver_robot_type;
    params.receiver_module_type = cfg->receiver_module_type;
    params.receiver_module_attr = cfg->receiver_module_attr;
    params.sender_module_type = engine->module_type;
    params.sender_module_attr = engine->module_attr;
    params.flags = flags;
    params.cmd_id = cmd_id;
    params.payload = payload;
    params.payload_len = len;
    rc = rm_proto_frame_encode(&params, frame,
                               (size_t)len + RM_PROTO_V1_OVERHEAD, &total);
    if (rc != RM_OK) {
        free(frame);
        return rc;
    }

    if (version == RM_PROTO_VERSION_V1 &&
        (flags & RM_PROTO_FLAG_CRYPTO_MASK) != 0u) {
        enc_rc = rm_proto_encrypt(&engine->crypto, frame + 13, frame + 13,
                                  len + 2u,
                                  (unsigned)(flags &
                                             RM_PROTO_FLAG_CRYPTO_MASK));
        if (enc_rc == RM_PROTO_ENC_DISABLED) {
            frame[12] &= (uint8_t)~RM_PROTO_FLAG_CRYPTO_MASK;
        }
        if (enc_rc == RM_PROTO_ENC_OK || enc_rc == RM_PROTO_ENC_DISABLED) {
            frame[3] = rm_crc8_dji(frame, 3u);
            rm_crc16_append(frame, total);
        }
    }

    if (version == RM_PROTO_VERSION_V0) {
        retry = 1u;
        interval = 0u;
    } else {
        retry = cfg->retry == 0u ? 1u : cfg->retry;
        interval = cfg->period_ms;
    }
    rc = rm_proto_tx_enqueue(engine, route.port, frame, total, ctx.route_key,
                             seq, 7u, retry, interval, route.info, cfg);
    if (rc != RM_OK) {
        free(frame);
    }
    return rc;
}

rm_err_t rm_proto_send(rm_proto_engine_t *engine,
                       const rm_proto_sendcfg_t *cfg, uint16_t cmd_id,
                       const void *payload, size_t len)
{
    if (cfg == NULL || cfg->version > RM_PROTO_VERSION_V1) {
        return RM_ERR_PARAM;
    }
    return send_common(engine, cfg, cmd_id, payload, len, cfg->version, 0,
                       0u);
}

rm_err_t rm_proto_send_v0(rm_proto_engine_t *engine,
                          const rm_proto_sendcfg_t *cfg, uint16_t cmd_id,
                          const void *payload, size_t len)
{
    return send_common(engine, cfg, cmd_id, payload, len,
                       RM_PROTO_VERSION_V0, 0, 0u);
}

/*
 * Encode a standalone v0 frame with the engine's sender identity and the
 * log route's sequence counter (golden debug_log()/debug_log_binary()
 * protocol_sendcfg_receiver + protocol_send_v0 pair).  The caller sends
 * the returned bytes through the matching remote-log transport.
 */
rm_err_t rm_proto_encode_v0(rm_proto_engine_t *engine,
                            uint8_t receiver_robot_type, uint16_t cmd_id,
                            const void *payload, size_t len, uint8_t *out,
                            size_t cap, size_t *out_len)
{
    rm_proto_route_ctx_t ctx;
    rm_proto_route_t route;
    rm_proto_frame_params_t params;
    uint16_t seq;
    rm_err_t rc;

    if (engine == NULL || out == NULL || out_len == NULL ||
        (len > 0u && payload == NULL) || len > RM_PROTO_MAX_PAYLOAD) {
        return RM_ERR_PARAM;
    }
    memset(&ctx, 0, sizeof(ctx));
    ctx.cmd_id = cmd_id;
    ctx.route_key = (uint32_t)receiver_robot_type << 24;
    ctx.allow_dynamic = 1u;
    rc = rm_proto_router_lookup_ctx(engine->router, &ctx, &route);
    if (rc != RM_OK) {
        return rc;
    }
    (void)rm_mutex_lock(&engine->mutex);
    seq = engine->seq[route.port]++;
    (void)rm_mutex_unlock(&engine->mutex);
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V0;
    params.seq = seq;
    params.sender_robot_type = engine->robot_type;
    params.sender_robot_id = engine->robot_id;
    params.receiver_robot_type = receiver_robot_type;
    params.sender_module_type = engine->module_type;
    params.sender_module_attr = engine->module_attr;
    params.cmd_id = cmd_id;
    params.payload = payload;
    params.payload_len = len;
    return rm_proto_frame_encode(&params, out, cap, out_len);
}

rm_err_t rm_proto_send_ack(rm_proto_engine_t *engine,
                           const rm_proto_frame_t *request)
{
    rm_proto_sendcfg_t cfg;
    uint8_t payload[2];

    if (engine == NULL || request == NULL) {
        return RM_ERR_PARAM;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = request->sender_module_type;
    cfg.receiver_module_type = (uint8_t)(request->sender_module_attr >> 5);
    cfg.receiver_module_attr = (uint8_t)(request->sender_module_attr & 0x1fu);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.flags = RM_PROTO_FLAG_ACK_RESP;
    payload[0] = (uint8_t)(request->seq & 0xffu);
    payload[1] = (uint8_t)(request->seq >> 8);
    /* ACK: header seq == acknowledged request seq; counter untouched. */
    return send_common(engine, &cfg, request->cmd_id, payload,
                       sizeof(payload), RM_PROTO_VERSION_V1, 1,
                       request->seq);
}

rm_err_t rm_proto_broadcast(rm_proto_engine_t *engine, int enable,
                            const void *data, size_t len)
{
    if (engine == NULL || (len > 0u && data == NULL)) {
        return RM_ERR_PARAM;
    }
    if (!enable) {
        return RM_OK;
    }
    if (engine->uart == NULL) {
        return RM_ERR_IO;
    }
    (void)engine->hal->ops->serial_write(engine->uart, data, len);
    return RM_OK;
}

rm_err_t rm_proto_send_server(rm_proto_engine_t *engine, uint8_t retry,
                              uint16_t period_ms, uint8_t band,
                              uint8_t crypto, uint16_t cmd_id,
                              const void *payload, size_t len)
{
    rm_proto_sendcfg_t cfg;

    if (engine == NULL || (len > 0u && payload == NULL)) {
        return RM_ERR_PARAM;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = 0x80u;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.retry = retry;
    cfg.period_ms = period_ms;
    cfg.band = band;
    cfg.crypto = crypto;
    return send_common(engine, &cfg, cmd_id, payload, len,
                       RM_PROTO_VERSION_V1, 0, 0u);
}

void rm_proto_engine_get_stats(rm_proto_engine_t *engine,
                               rm_proto_engine_stats_t *stats)
{
    if (engine == NULL || stats == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    *stats = engine->stats;
    (void)rm_mutex_unlock(&engine->mutex);
}
