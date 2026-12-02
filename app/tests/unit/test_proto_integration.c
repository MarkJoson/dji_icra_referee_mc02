/*
 * RM MC02 v2 - protocol engine integration tests against the mock HAL.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/core/event_bus.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "test_harness.h"

typedef struct engine_fixture {
    rm_hal_t *hal;
    rm_proto_engine_t *engine;
} engine_fixture_t;

static int fixture_init(engine_fixture_t *fx)
{
    rm_proto_engine_cfg_t cfg;

    fx->hal = rm_hal_create();
    if (fx->hal == NULL) {
        return -1;
    }
    rm_hal_mock_reset(fx->hal);
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = fx->hal;
    cfg.robot_type = 0xffu;
    cfg.robot_id = 0xffu;
    cfg.module_type = 1u;
    cfg.module_attr = 0u;
    fx->engine = rm_proto_engine_create(&cfg);
    if (fx->engine == NULL) {
        rm_hal_destroy(fx->hal);
        return -1;
    }
    return 0;
}

static void fixture_deinit(engine_fixture_t *fx)
{
    (void)rm_proto_engine_stop(fx->engine);
    rm_proto_engine_destroy(fx->engine);
    rm_hal_destroy(fx->hal);
}

static size_t wait_serial(rm_hal_t *hal, rm_serial_id_t id, void *out,
                          size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    while (rm_now_ms() < deadline) {
        size_t got = rm_hal_mock_serial_take(hal, id, out, cap);

        if (got > 0u) {
            return got;
        }
        rm_sleep_ms(1u);
    }
    return 0u;
}

static size_t wait_udp(rm_hal_t *hal, rm_udp_role_t role, void *out,
                       size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    while (rm_now_ms() < deadline) {
        size_t got = rm_hal_mock_udp_take_sent(hal, role, out, cap);

        if (got > 0u) {
            return got;
        }
        rm_sleep_ms(1u);
    }
    return 0u;
}

static size_t encode_frame(rm_proto_frame_params_t *params, uint8_t *out,
                           size_t cap)
{
    size_t len = 0u;

    if (rm_proto_frame_encode(params, out, cap, &len) != RM_OK) {
        return 0u;
    }
    return len;
}

/* ------------------------------------------------------------------ */
/* RX -> dynamic handler -> TX reply                                   */
/* ------------------------------------------------------------------ */

typedef struct reply_ctx {
    rm_proto_engine_t *engine;
    unsigned calls;
} reply_ctx_t;

static void reply_handler(void *user, const rm_proto_cmd_req_t *req)
{
    reply_ctx_t *ctx = (reply_ctx_t *)user;
    rm_proto_sendcfg_t cfg;
    uint8_t payload[4] = {1u, 2u, 3u, 4u};

    ctx->calls++;
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V0;
    cfg.receiver_robot_type = req->sender_module_type;
    cfg.receiver_module_type = (uint8_t)(req->sender_module_attr >> 5);
    cfg.receiver_module_attr = (uint8_t)(req->sender_module_attr & 0x1fu);
    cfg.retry = 1u;
    (void)rm_proto_send_v0(ctx->engine, &cfg, RM_CMD_1408, payload,
                           sizeof(payload));
}

static void test_engine_rx_handler_reply(void)
{
    engine_fixture_t fx;
    reply_ctx_t ctx;
    rm_proto_frame_params_t params;
    uint8_t frame[64];
    uint8_t reply[128];
    size_t frame_len;
    size_t taken;
    rm_proto_frame_t decoded;
    size_t consumed = 0u;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    memset(&ctx, 0, sizeof(ctx));
    ctx.engine = fx.engine;
    TEST_ASSERT_EQ_INT(rm_proto_reg_handler(fx.engine, RM_CMD_1408,
                                            reply_handler, &ctx),
                       RM_OK);

    /* Historic frame from UART (source module 0x81). */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V0;
    params.seq = 1u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0xffu;
    params.receiver_module_type = 0u;
    params.receiver_module_attr = 0u;
    params.sender_module_type = 0x81u;
    params.sender_module_attr = 0u;
    params.cmd_id = RM_CMD_1408;
    frame_len = encode_frame(&params, frame, sizeof(frame));
    TEST_ASSERT(frame_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 frame, frame_len),
                       RM_OK);

    taken = wait_serial(fx.hal, RM_SERIAL_UART1, reply, sizeof(reply), 3000u);
    TEST_ASSERT(taken > 0u);
    TEST_ASSERT_EQ_INT(ctx.calls, 1);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(reply, taken, &decoded,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(decoded.version, RM_PROTO_VERSION_V0);
    TEST_ASSERT_EQ_U64(decoded.cmd_id, RM_CMD_1408);
    TEST_ASSERT_EQ_U64(decoded.payload_len, 4u);
    TEST_ASSERT_MEM_EQ(decoded.payload, "\x01\x02\x03\x04", 4u);
    TEST_ASSERT_EQ_U64(decoded.sender_module_type, 0x01u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Send retry / ACK                                                    */
/* ------------------------------------------------------------------ */

typedef struct ack_probe {
    unsigned done_ok;
    unsigned done_fail;
    unsigned acks;
} ack_probe_t;

static void probe_done(void *user, int delivered)
{
    ack_probe_t *probe = (ack_probe_t *)user;

    if (delivered) {
        probe->done_ok++;
    } else {
        probe->done_fail++;
    }
}

static void probe_ack(void *user)
{
    ((ack_probe_t *)user)->acks++;
}

/*
 * P1-5: the transmit_mux server-port branch reads the mutex-locked
 * getter.  Observable behaviour: with server_port == 1 a receiver type
 * 0x80 frame leaves over USB; with 0 it uses the Server UDP socket.
 */
static void test_transmit_server_port_selector(void)
{
    engine_fixture_t fx;
    rm_proto_sendcfg_t cfg;
    rm_proto_frame_t sent;
    uint8_t buf[128];
    size_t taken;
    size_t consumed = 0u;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);

    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = 0x80u;
    cfg.retry = 1u;
    cfg.band = 1u;
    rm_proto_engine_set_server_port(fx.engine, 1u);
    TEST_ASSERT_EQ_INT(rm_proto_send(fx.engine, &cfg, 0x0099u, "AB", 2u),
                       RM_OK);
    taken = wait_serial(fx.hal, RM_SERIAL_USB, buf, sizeof(buf), 3000u);
    TEST_ASSERT(taken > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(buf, taken, &sent, &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(sent.cmd_id, 0x0099u);
    TEST_ASSERT_EQ_U64(rm_hal_mock_udp_take_sent(fx.hal,
                                                 RM_UDP_ROLE_SERVER, buf,
                                                 sizeof(buf)),
                       0u);

    rm_proto_engine_set_server_port(fx.engine, 0u);
    TEST_ASSERT_EQ_INT(rm_proto_send(fx.engine, &cfg, 0x0099u, "CD", 2u),
                       RM_OK);
    taken = wait_udp(fx.hal, RM_UDP_ROLE_SERVER, buf, sizeof(buf), 3000u);
    TEST_ASSERT(taken > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(buf, taken, &sent, &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(sent.cmd_id, 0x0099u);
    TEST_ASSERT_EQ_U64(rm_hal_mock_serial_take(fx.hal, RM_SERIAL_USB, buf,
                                               sizeof(buf)),
                       0u);

    fixture_deinit(&fx);
}

static void test_engine_send_retry_then_ack(void)
{
    engine_fixture_t fx;
    ack_probe_t probe;
    rm_proto_sendcfg_t cfg;
    rm_proto_frame_t sent;
    uint8_t buf[128];
    size_t taken;
    size_t consumed = 0u;
    rm_proto_frame_params_t ack_params;
    uint8_t ack[64];
    size_t ack_len;
    uint64_t deadline;
    size_t extra;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    memset(&probe, 0, sizeof(probe));
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = 0x80u;
    cfg.retry = 3u;
    cfg.period_ms = 80u;
    cfg.band = 1u;
    cfg.done_cb = probe_done;
    cfg.ack_cb = probe_ack;
    cfg.user = &probe;
    TEST_ASSERT_EQ_INT(rm_proto_send(fx.engine, &cfg, 0x0080u, "xy", 2u),
                       RM_OK);

    taken = wait_udp(fx.hal, RM_UDP_ROLE_SERVER, buf, sizeof(buf), 3000u);
    TEST_ASSERT(taken > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(buf, taken, &sent, &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(sent.cmd_id, 0x0080u);
    TEST_ASSERT_EQ_U64(sent.flags & RM_PROTO_FLAG_ACK_REQ,
                       RM_PROTO_FLAG_ACK_REQ);
    TEST_ASSERT_MEM_EQ(sent.payload, "xy", 2u);

    /* Acknowledge the sequence; the node must be removed. */
    memset(&ack_params, 0, sizeof(ack_params));
    ack_params.version = RM_PROTO_VERSION_V1;
    ack_params.seq = sent.seq;
    ack_params.sender_robot_type = 0xffu;
    ack_params.sender_robot_id = 0xffu;
    ack_params.receiver_robot_type = 0xffu;
    ack_params.receiver_module_type = 0u;
    ack_params.receiver_module_attr = 0x00u;
    ack_params.sender_module_type = 0x80u;
    ack_params.sender_module_attr = 0x00u;
    ack_params.flags = RM_PROTO_FLAG_ACK_RESP;
    ack_params.cmd_id = 0x0080u;
    ack_params.payload = (const uint8_t[]){
        (uint8_t)(sent.seq & 0xffu), (uint8_t)(sent.seq >> 8)
    };
    ack_params.payload_len = 2u;
    ack_len = encode_frame(&ack_params, ack, sizeof(ack));
    TEST_ASSERT(ack_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_udp_inject(fx.hal, RM_UDP_ROLE_SERVER,
                                              ack, ack_len),
                       RM_OK);

    deadline = rm_now_ms() + 2000u;
    while (probe.acks == 0u && rm_now_ms() < deadline) {
        rm_sleep_ms(2u);
    }
    TEST_ASSERT_EQ_U64(probe.acks, 1u);
    rm_sleep_ms(250u);
    extra = rm_hal_mock_udp_take_sent(fx.hal, RM_UDP_ROLE_SERVER, buf,
                                      sizeof(buf));
    TEST_ASSERT_EQ_U64(extra, 0u);
    TEST_ASSERT_EQ_U64(probe.done_ok, 0u);
    TEST_ASSERT_EQ_U64(probe.done_fail, 0u);

    fixture_deinit(&fx);
}

static void test_engine_send_retry_failure(void)
{
    engine_fixture_t fx;
    ack_probe_t probe;
    rm_proto_sendcfg_t cfg;
    uint8_t buf[128];
    unsigned transmissions = 0u;
    uint64_t deadline;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    memset(&probe, 0, sizeof(probe));
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = 0x80u;
    cfg.retry = 2u;
    cfg.period_ms = 40u;
    cfg.done_cb = probe_done;
    cfg.user = &probe;
    TEST_ASSERT_EQ_INT(rm_proto_send(fx.engine, &cfg, 0x0080u, "z", 1u),
                       RM_OK);

    deadline = rm_now_ms() + 3000u;
    while (probe.done_fail == 0u && rm_now_ms() < deadline) {
        size_t got = rm_hal_mock_udp_take_sent(fx.hal, RM_UDP_ROLE_SERVER,
                                               buf, sizeof(buf));

        if (got > 0u) {
            transmissions++;
        }
        rm_sleep_ms(2u);
    }
    TEST_ASSERT_EQ_U64(transmissions, 2u);
    TEST_ASSERT_EQ_U64(probe.done_fail, 1u);
    TEST_ASSERT_EQ_U64(probe.done_ok, 0u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* ACK request reply                                                   */
/* ------------------------------------------------------------------ */

static void test_engine_ack_request(void)
{
    engine_fixture_t fx;
    rm_proto_frame_params_t params;
    rm_proto_frame_t ack;
    uint8_t frame[64];
    uint8_t buf[128];
    size_t frame_len;
    size_t taken;
    size_t consumed = 0u;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 0x0042u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0xffu;
    params.receiver_module_type = 0u;
    params.receiver_module_attr = 0u;
    params.sender_module_type = 0x80u;
    params.flags = RM_PROTO_FLAG_ACK_REQ;
    params.cmd_id = 0x0101u;
    frame_len = encode_frame(&params, frame, sizeof(frame));
    TEST_ASSERT(frame_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 frame, frame_len),
                       RM_OK);

    taken = wait_serial(fx.hal, RM_SERIAL_UART1, buf, sizeof(buf), 3000u);
    TEST_ASSERT(taken > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(buf, taken, &ack, &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(ack.version, RM_PROTO_VERSION_V1);
    TEST_ASSERT_EQ_U64(ack.flags & RM_PROTO_FLAG_ACK_RESP,
                       RM_PROTO_FLAG_ACK_RESP);
    TEST_ASSERT_EQ_U64(ack.cmd_id, 0x0101u);
    TEST_ASSERT_EQ_U64(ack.payload_len, 2u);
    TEST_ASSERT_EQ_U64(ack.payload[0], 0x42u);
    TEST_ASSERT_EQ_U64(ack.payload[1], 0x00u);
    /* ACK header sequence == acknowledged request sequence. */
    TEST_ASSERT_EQ_U64(ack.seq, 0x0042u);

    /*
     * The ACK must not advance the port's outgoing sequence counter: the
     * next normal send on the same route starts at 0.
     */
    TEST_ASSERT_EQ_INT(rm_proto_send_server(fx.engine, 1u, 0u, 0u, 0u,
                                            0x0080u, "q", 1u),
                       RM_OK);
    taken = wait_serial(fx.hal, RM_SERIAL_UART1, buf, sizeof(buf), 3000u);
    TEST_ASSERT(taken > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(buf, taken, &ack, &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(ack.seq, 0u);
    TEST_ASSERT_EQ_U64(ack.cmd_id, 0x0080u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Forward modes                                                       */
/* ------------------------------------------------------------------ */

static void test_engine_forward_modes(void)
{
    engine_fixture_t fx;
    uint8_t buf[128];
    size_t got;
    static const uint8_t raw[3] = {0x11u, 0x22u, 0x33u};
    static const uint8_t magic[16] = {
        0xf7u, 0x54u, 0xe7u, 0x2bu, 0x1cu, 0x7fu, 0x96u, 0x58u,
        0xfau, 0x68u, 0x1cu, 0x9du, 0x6fu, 0x1fu, 0x57u, 0x2du
    };
    rm_proto_frame_params_t params;
    uint8_t frame[64];
    size_t frame_len;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);

    /* Mode 1: USB -> UART raw pass-through. */
    rm_proto_engine_set_forward_mode(fx.engine, RM_PROTO_FORWARD_USB);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_USB, raw,
                                                 sizeof(raw)),
                       RM_OK);
    got = wait_serial(fx.hal, RM_SERIAL_UART1, buf, sizeof(buf), 3000u);
    TEST_ASSERT_EQ_U64(got, sizeof(raw));
    TEST_ASSERT_MEM_EQ(buf, raw, sizeof(raw));

    /* The escape magic leaves forward mode. */
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_USB,
                                                 magic, sizeof(magic)),
                       RM_OK);
    {
        uint64_t deadline = rm_now_ms() + 3000u;

        while (rm_proto_engine_get_forward_mode(fx.engine) !=
                   RM_PROTO_FORWARD_NONE &&
               rm_now_ms() < deadline) {
            rm_sleep_ms(1u);
        }
    }
    TEST_ASSERT_EQ_U64(rm_proto_engine_get_forward_mode(fx.engine),
                       RM_PROTO_FORWARD_NONE);
    /* Drain the magic bytes that were passed through to the UART. */
    (void)rm_hal_mock_serial_take(fx.hal, RM_SERIAL_UART1, buf, sizeof(buf));

    /* Mode 2: server -> UART raw, UART tiny frames -> server. */
    rm_proto_engine_set_forward_mode(fx.engine, RM_PROTO_FORWARD_SERVER);
    TEST_ASSERT_EQ_INT(rm_hal_mock_udp_inject(fx.hal, RM_UDP_ROLE_SERVER,
                                              raw, sizeof(raw)),
                       RM_OK);
    got = wait_serial(fx.hal, RM_SERIAL_UART1, buf, sizeof(buf), 3000u);
    TEST_ASSERT_EQ_U64(got, sizeof(raw));
    TEST_ASSERT_MEM_EQ(buf, raw, sizeof(raw));

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 5u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0xffu;
    params.sender_module_type = 0x81u;
    params.cmd_id = 0x0080u;
    params.payload = "\x55\x66";
    params.payload_len = 2u;
    frame_len = encode_frame(&params, frame, sizeof(frame));
    TEST_ASSERT(frame_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 frame, frame_len),
                       RM_OK);
    got = wait_udp(fx.hal, RM_UDP_ROLE_SERVER, buf, sizeof(buf), 3000u);
    TEST_ASSERT_EQ_U64(got, frame_len);
    TEST_ASSERT_MEM_EQ(buf, frame, frame_len);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Forwarding through the route table                                  */
/* ------------------------------------------------------------------ */

static int veto_dynamic(void *user, uint32_t route_key, uint32_t target_key,
                        uint32_t route_info, uint16_t cmd_id)
{
    (void)user;
    (void)route_key;
    (void)target_key;
    (void)route_info;
    (void)cmd_id;
    return 0; /* do not learn: keep the static route visible */
}

static void test_engine_forward_route(void)
{
    engine_fixture_t fx;
    rm_proto_frame_params_t params;
    uint8_t frame[64];
    uint8_t buf[128];
    size_t frame_len;
    size_t got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_proto_router_set_hooks(rm_proto_engine_router(fx.engine), NULL, NULL,
                              veto_dynamic, NULL);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 3u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0x05u;
    params.receiver_module_type = 0u;
    params.receiver_module_attr = 0u;
    params.sender_module_type = 0x80u;
    params.cmd_id = 0x0085u;
    frame_len = encode_frame(&params, frame, sizeof(frame));
    TEST_ASSERT(frame_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 frame, frame_len),
                       RM_OK);

    got = wait_udp(fx.hal, RM_UDP_ROLE_SERVER, buf, sizeof(buf), 3000u);
    TEST_ASSERT_EQ_U64(got, frame_len);
    TEST_ASSERT_MEM_EQ(buf, frame, frame_len);

    fixture_deinit(&fx);
}


static void test_engine_usb_recovery(void)
{
    engine_fixture_t fx;
    uint64_t deadline;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    /* Housekeeping latches the flag; transport_mux consumes it. */
    rm_proto_engine_set_usb_reset_pending(fx.engine, 1);
    deadline = rm_now_ms() + 3000u;
    while (rm_hal_mock_usb_reset_count(fx.hal) == 0u &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(1u);
    }
    TEST_ASSERT(rm_hal_mock_usb_reset_count(fx.hal) >= 1u);
    TEST_ASSERT_EQ_INT(rm_proto_engine_usb_reset_pending(fx.engine), 0);
    rm_hal_mock_usb_set_pool_count(fx.hal, 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_is_running(fx.engine), 1);

    /* Failed reopen keeps the latch set so the next pass retries. */
    rm_hal_mock_usb_set_open_fail(fx.hal, 1);
    rm_proto_engine_set_usb_reset_pending(fx.engine, 1);
    rm_sleep_ms(150u);
    TEST_ASSERT_EQ_INT(rm_proto_engine_usb_reset_pending(fx.engine), 1);
    rm_hal_mock_usb_set_open_fail(fx.hal, 0);
    deadline = rm_now_ms() + 3000u;
    while (rm_proto_engine_usb_reset_pending(fx.engine) != 0 &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(1u);
    }
    TEST_ASSERT_EQ_INT(rm_proto_engine_usb_reset_pending(fx.engine), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_is_running(fx.engine), 1);
    fixture_deinit(&fx);
}

/*
 * Golden protocol_extract() returns rc == 0xb (forward AND deliver
 * locally) for a broadcast module attribute 0x1f, even when the receiver
 * module pair differs from the local module info.  This is what makes
 * the server's 0x0080 query and the 0x140f ATSHA check work when they
 * arrive from 0x81 addressed to receiver 0xff/module 0xff.
 */
static void test_engine_broadcast_local_delivery(void)
{
    static const struct {
        uint16_t cmd_id;
        uint8_t module_type;
        uint8_t module_attr;
    } broadcasts[] = {
        {RM_CMD_0080, 0u, 0x1fu},          /* receiver module byte 0x1f */
        {RM_CMD_140F, 0u, 0x1fu},          /* ATSHA check, module 0x1f */
        {RM_CMD_140F, 7u, 0x1fu}           /* receiver module byte 0xff */
    };
    engine_fixture_t fx;
    reply_ctx_t ctx;
    rm_proto_frame_params_t params;
    uint8_t frame[64];
    uint8_t reply[128];
    rm_proto_frame_t decoded;
    size_t consumed = 0u;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    memset(&ctx, 0, sizeof(ctx));
    ctx.engine = fx.engine;
    TEST_ASSERT_EQ_INT(rm_proto_reg_handler(fx.engine, RM_CMD_0080,
                                            reply_handler, &ctx),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_proto_reg_handler(fx.engine, RM_CMD_140F,
                                            reply_handler, &ctx),
                       RM_OK);

    for (i = 0u; i < RM_ARRAY_SIZE(broadcasts); i++) {
        size_t frame_len;
        size_t taken;

        memset(&params, 0, sizeof(params));
        params.version = RM_PROTO_VERSION_V1;
        params.seq = (uint16_t)(0x20u + i);
        params.sender_robot_type = 0xffu;
        params.sender_robot_id = 0xffu;
        params.receiver_robot_type = 0xffu;
        params.receiver_module_type = broadcasts[i].module_type;
        params.receiver_module_attr = broadcasts[i].module_attr;
        params.sender_module_type = 0x81u;
        params.cmd_id = broadcasts[i].cmd_id;
        params.payload = "\x01\x02";
        params.payload_len = 2u;
        frame_len = encode_frame(&params, frame, sizeof(frame));
        TEST_ASSERT(frame_len > 0u);
        TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                     frame, frame_len),
                           RM_OK);

        /* Local dispatch must run the handler and emit its reply. */
        taken = wait_serial(fx.hal, RM_SERIAL_UART1, reply, sizeof(reply),
                            3000u);
        TEST_ASSERT(taken > 0u);
        TEST_ASSERT_EQ_INT(ctx.calls, (int)(i + 1u));
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(reply, taken, &decoded,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(decoded.cmd_id, RM_CMD_1408);
    }

    /*
     * A non-broadcast attribute that does not match the local module
     * attribute remains forward-only (golden rc == 0xc).
     */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 0x40u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0xffu;
    params.receiver_module_type = 0u;
    params.receiver_module_attr = 0x1eu;
    params.sender_module_type = 0x81u;
    params.cmd_id = RM_CMD_140F;
    params.payload = "\x01\x02";
    params.payload_len = 2u;
    {
        size_t frame_len = encode_frame(&params, frame, sizeof(frame));

        TEST_ASSERT(frame_len > 0u);
        TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                     frame, frame_len),
                           RM_OK);
    }
    rm_sleep_ms(150u);
    TEST_ASSERT_EQ_INT(ctx.calls, (int)RM_ARRAY_SIZE(broadcasts));

    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_engine_rx_handler_reply);
    RUN_TEST(test_transmit_server_port_selector);
    RUN_TEST(test_engine_send_retry_then_ack);
    RUN_TEST(test_engine_send_retry_failure);
    RUN_TEST(test_engine_ack_request);
    RUN_TEST(test_engine_forward_modes);
    RUN_TEST(test_engine_forward_route);
    RUN_TEST(test_engine_usb_recovery);
    RUN_TEST(test_engine_broadcast_local_delivery);
    return rm_test_summary("test_proto_integration");
}
