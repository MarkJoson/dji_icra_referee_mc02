/*
 * RM MC02 v2 - protocol engine integration tests against the mock HAL.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/app/student_if.h"
#include "rm/core/event_bus.h"
#include "rm/crypto/crc.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/cipher.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "test_harness.h"
#include "../../src/proto/proto_internal.h"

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
    (void)rm_proto_send_v0(ctx->engine, &cfg, RM_CMD_ATSHA_GET_CONFIG, payload,
                           sizeof(payload));
}

static void echo_rfid_record(void *user, const rm_proto_cmd_req_t *req)
{
    rm_proto_engine_t *engine = (rm_proto_engine_t *)user;
    rm_proto_sendcfg_t cfg;

    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = req->sender_module_type;
    (void)rm_proto_send_v0(engine, &cfg, RM_CMD_GAME_STATUS, req->payload, 8u);
}

static void test_engine_rfid_mode1(void)
{
    static const uint8_t record[] = {1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u};
    engine_fixture_t fx;
    rm_proto_crypto_t crypto;
    rm_proto_frame_params_t params = {
        .version = RM_PROTO_VERSION_V1, .sender_robot_type = 0xffu,
        .sender_robot_id = 0xffu, .receiver_robot_type = 1u,
        .sender_module_type = 4u, .cmd_id = RM_CMD_GAME_STATUS,
        .flags = RM_PROTO_CRYPTO_AES, .payload = record,
        .payload_len = sizeof(record)
    };
    unsigned sample;

    rm_proto_crypto_init(&crypto);
    TEST_ASSERT_EQ_INT(rm_proto_crypto_enable(&crypto), RM_PROTO_ENC_OK);
    for (sample = 0u; sample < 3u; ++sample) {
        uint8_t wire[64];
        uint8_t expected[2u + sizeof(record)] = {0x00u, 0x16u};
        uint16_t dispatch_cmd = RM_CMD_GAME_STATUS;
        size_t consumed = 0u;
        rm_proto_frame_t echoed;
        size_t len;

        TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
        if (sample == 2u) {
            rm_proto_crypto_init(&fx.engine->crypto);
        }
        len = encode_frame(&params, wire, sizeof(wire));
        TEST_ASSERT(len > 0u);
        memcpy(expected + 2u, record, sizeof(record));
        if (sample == 0u) {
            TEST_ASSERT_EQ_INT(rm_proto_encrypt(&crypto, wire + 13u, wire + 13u,
                                                sizeof(expected),
                                                RM_PROTO_CRYPTO_AES),
                               RM_PROTO_ENC_OK);
            rm_crc16_append(wire, len);
        } else if (sample == 1u) {
            TEST_ASSERT_EQ_INT(rm_proto_decrypt(&crypto, expected, expected,
                                                sizeof(expected),
                                                RM_PROTO_CRYPTO_AES),
                               RM_PROTO_ENC_OK);
            dispatch_cmd = (uint16_t)((uint16_t)expected[0] |
                                      ((uint16_t)expected[1] << 8));
            TEST_ASSERT(dispatch_cmd != RM_CMD_GAME_STATUS);
            TEST_ASSERT_EQ_INT(rm_proto_reg_cmd(fx.engine, dispatch_cmd, 0x19u),
                               RM_OK);
        }
        TEST_ASSERT_EQ_INT(rm_proto_reg_handler(fx.engine, dispatch_cmd,
                                                echo_rfid_record, fx.engine),
                           RM_OK);
        TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
        TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                     wire, len), RM_OK);
        len = wait_serial(fx.hal, RM_SERIAL_UART1, wire, sizeof(wire), 1000u);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(wire, len, &echoed, &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(echoed.cmd_id, RM_CMD_GAME_STATUS);
        TEST_ASSERT_EQ_U64(echoed.payload_len, sizeof(record));
        TEST_ASSERT_MEM_EQ(echoed.payload, expected + 2u, sizeof(record));
        fixture_deinit(&fx);
    }
}

static void test_engine_pm_student_uplink(void)
{
    /* Captured from the PM 0x1800 UART packer, sequence 4. */
    static const uint8_t wire[] = {
        0x5a, 0x03, 0x10, 0x4c, 0x03, 0x07, 0x01, 0x00, 0x0f, 0x00,
        0x04, 0x00, 0x20, 0x00, 0x18, 0x34, 0x12, 0x42, 0x7d, 0x33
    };
    engine_fixture_t fx;
    rm_student_if_t *student;
    uint8_t out[64];
    rm_proto_frame_t frame;
    size_t len;
    size_t consumed;
    uint64_t deadline;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_proto_engine_set_local_info(fx.engine, 3u, 7u, 1u, 0u);
    const rm_student_if_cfg_t cfg = {.engine = fx.engine,
                                     .bus = rm_proto_engine_bus(fx.engine)};
    student = rm_student_if_create(&cfg);
    TEST_ASSERT(student != NULL);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 wire, sizeof(wire)), RM_OK);

    len = wait_serial(fx.hal, RM_SERIAL_UART1, out, sizeof(out), 1000u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(out, len, &frame, &consumed), RM_OK);
    TEST_ASSERT_EQ_U64(consumed, len);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x0fu);
    TEST_ASSERT_EQ_U64(frame.flags, RM_PROTO_FLAG_ACK_RESP);
    TEST_ASSERT_EQ_U64(frame.cmd_id, 0x1800u);
    TEST_ASSERT_EQ_U64(frame.seq, 4u);
    TEST_ASSERT_EQ_U64(frame.payload_len, 2u);
    TEST_ASSERT_MEM_EQ(frame.payload, wire + 10u, 2u);

    deadline = rm_now_ms() + 1000u;
    while (rm_student_1800_count(student) == 0u && rm_now_ms() < deadline) {
        (void)rm_student_if_step(student, rm_now_ms());
        rm_sleep_ms(1u);
    }
    len = wait_udp(fx.hal, RM_UDP_ROLE_SERVER, out, sizeof(out), 1000u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(out, len, &frame, &consumed), RM_OK);
    TEST_ASSERT_EQ_U64(consumed, len);
    TEST_ASSERT_EQ_U64(frame.cmd_id, 0x0029u);
    TEST_ASSERT_EQ_U64(frame.payload_len, 3u);
    TEST_ASSERT_MEM_EQ(frame.payload, wire + 15u, 3u);
    TEST_ASSERT_EQ_U64(rm_student_1800_count(student), 1u);
    rm_student_if_destroy(student);
    fixture_deinit(&fx);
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
    TEST_ASSERT_EQ_INT(rm_proto_reg_handler(fx.engine, RM_CMD_ATSHA_GET_CONFIG,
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
    params.cmd_id = RM_CMD_ATSHA_GET_CONFIG;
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
    TEST_ASSERT_EQ_U64(decoded.cmd_id, RM_CMD_ATSHA_GET_CONFIG);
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

static void test_engine_forward_route(void)
{
    engine_fixture_t fx;
    uint8_t status[] = {0u};
    rm_proto_frame_params_t params = {
        .version = RM_PROTO_VERSION_V0, .seq = 3u,
        .sender_robot_type = 0xffu, .sender_robot_id = 0xffu,
        .receiver_robot_type = 0x80u, .sender_module_type = 2u,
        .cmd_id = 0x1101u, .payload = status, .payload_len = sizeof(status)
    };
    uint8_t frame[64];
    uint8_t buf[128];
    size_t frame_len;
    size_t got;
    rm_proto_engine_stats_t stats;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);

    frame_len = encode_frame(&params, frame, sizeof(frame));
    TEST_ASSERT(frame_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 frame, frame_len),
                       RM_OK);
    got = wait_udp(fx.hal, RM_UDP_ROLE_SERVER, buf, sizeof(buf), 1000u);
    TEST_ASSERT_EQ_U64(got, frame_len);
    TEST_ASSERT_MEM_EQ(buf, frame, frame_len);

    params.receiver_robot_type = 0x0fu;
    ++params.seq;
    frame_len = encode_frame(&params, frame, sizeof(frame));
    TEST_ASSERT(frame_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 frame, frame_len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(wait_serial(fx.hal, RM_SERIAL_UART1, buf, sizeof(buf),
                                    100u), 0u);
    TEST_ASSERT_EQ_U64(rm_hal_mock_udp_take_sent(fx.hal, RM_UDP_ROLE_SERVER,
                                                 buf, sizeof(buf)), 0u);
    rm_proto_engine_get_stats(fx.engine, &stats);
    TEST_ASSERT_EQ_U64(stats.rx_frames, 2u);
    TEST_ASSERT_EQ_U64(stats.forward_frames, 1u);
    fixture_deinit(&fx);
}

static int usb_is_open(rm_proto_engine_t *engine)
{
    int open;

    (void)rm_mutex_lock(&engine->usb_io_mutex);
    open = engine->usb != NULL;
    (void)rm_mutex_unlock(&engine->usb_io_mutex);
    return open;
}

static void test_engine_usb_recovery(void)
{
    engine_fixture_t fx;
    uint64_t deadline;
    uint32_t resets;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    /* Housekeeping latches the flag; transport_mux consumes it. */
    rm_proto_engine_set_usb_reset_pending(fx.engine, 1);
    deadline = rm_now_ms() + 3000u;
    while ((rm_hal_mock_usb_reset_count(fx.hal) == 0u ||
            rm_proto_engine_usb_reset_pending(fx.engine)) &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(1u);
    }
    TEST_ASSERT(rm_hal_mock_usb_reset_count(fx.hal) >= 1u);
    TEST_ASSERT_EQ_INT(rm_proto_engine_usb_reset_pending(fx.engine), 0);
    rm_hal_mock_usb_set_pool_count(fx.hal, 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_is_running(fx.engine), 1);

    resets = rm_hal_mock_usb_reset_count(fx.hal);
    /* A transient failure schedules another open without another hardware reset. */
    rm_hal_mock_usb_set_open_fail(fx.hal, 1);
    rm_proto_engine_set_usb_reset_pending(fx.engine, 1);
    deadline = rm_now_ms() + 3000u;
    while ((usb_is_open(fx.engine) || !rm_proto_engine_usb_reset_pending(fx.engine)) &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(1u);
    }
    TEST_ASSERT(!usb_is_open(fx.engine));
    TEST_ASSERT(rm_proto_engine_usb_reset_pending(fx.engine));
    rm_hal_mock_usb_set_open_fail(fx.hal, 0);
    deadline = rm_now_ms() + 3000u;
    while (!usb_is_open(fx.engine) && rm_now_ms() < deadline) {
        rm_sleep_ms(1u);
    }
    TEST_ASSERT(usb_is_open(fx.engine));
    TEST_ASSERT_EQ_U64(rm_hal_mock_usb_reset_count(fx.hal), resets + 1u);
    TEST_ASSERT_EQ_INT(rm_proto_engine_usb_reset_pending(fx.engine), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_is_running(fx.engine), 1);
    fixture_deinit(&fx);
}

static void test_usb_reappears_after_absent_at_startup(void)
{
    engine_fixture_t fx;
    uint64_t deadline;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_hal_mock_usb_set_open_error(fx.hal, RM_ERR_NOENT);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    TEST_ASSERT(!usb_is_open(fx.engine));
    TEST_ASSERT(rm_proto_engine_usb_reset_pending(fx.engine));
    /* The first retry also sees ENOENT. Allow the next one to reopen. */
    rm_sleep_ms(1200u);
    TEST_ASSERT(!usb_is_open(fx.engine));
    TEST_ASSERT(rm_proto_engine_usb_reset_pending(fx.engine));
    rm_hal_mock_usb_set_open_error(fx.hal, RM_OK);
    deadline = rm_now_ms() + 3500u;
    while (!usb_is_open(fx.engine) && rm_now_ms() < deadline) {
        rm_sleep_ms(5u);
    }
    TEST_ASSERT(usb_is_open(fx.engine));
    TEST_ASSERT_EQ_U64(rm_hal_mock_usb_reset_count(fx.hal), 0u);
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
        {RM_CMD_QUERY_INFO, 0u, 0x1fu},          /* receiver module byte 0x1f */
        {RM_CMD_ATSHA_CHECK, 0u, 0x1fu},          /* ATSHA check, module 0x1f */
        {RM_CMD_ATSHA_CHECK, 7u, 0x1fu}           /* receiver module byte 0xff */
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
    TEST_ASSERT_EQ_INT(rm_proto_reg_handler(fx.engine, RM_CMD_QUERY_INFO,
                                            reply_handler, &ctx),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_proto_reg_handler(fx.engine, RM_CMD_ATSHA_CHECK,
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
        TEST_ASSERT_EQ_U64(decoded.cmd_id, RM_CMD_ATSHA_GET_CONFIG);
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
    params.cmd_id = RM_CMD_ATSHA_CHECK;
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

static rm_err_t fail_uart_open(rm_hal_t *hal, rm_serial_id_t id, uint32_t baud,
                               uint8_t bits, char parity, uint8_t stop,
                               rm_hal_serial_t **out)
{
    (void)hal; (void)baud; (void)bits; (void)parity; (void)stop;
    *out = NULL;
    return id == RM_SERIAL_UART1 ? RM_ERR_IO : RM_ERR_NOTSUP;
}

static void test_required_uart(void)
{
    engine_fixture_t fx;
    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    const rm_hal_ops_t *original = fx.hal->ops;
    rm_hal_ops_t ops = *original;
    ops.serial_open = fail_uart_open;
    fx.hal->ops = &ops;
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_ERR_IO);
    TEST_ASSERT(!rm_proto_engine_is_running(fx.engine));
    fx.hal->ops = original;
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    fixture_deinit(&fx);
}

static void test_forward_consumes_sequence(void)
{
    engine_fixture_t fx;
    rm_proto_frame_params_t p = {.version = RM_PROTO_VERSION_V0, .seq = 65,
        .sender_robot_type = 0xff, .sender_robot_id = 0xff, .sender_module_type = 2,
        .receiver_robot_type = 0x80, .cmd_id = 0x1101};
    uint8_t wire[64], out[64];
    rm_proto_sendcfg_t cfg;
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = 0x80;
    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(fx.engine), RM_OK);
    const uint16_t expected[] = {0, 65, 2};
    for (unsigned i = 0; i < 3; ++i) {
        if (i == 1) {
            size_t n = encode_frame(&p, wire, sizeof(wire));
            TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1, wire, n), RM_OK);
        } else {
            TEST_ASSERT_EQ_INT(rm_proto_send_v0(fx.engine, &cfg, 0x29, NULL, 0), RM_OK);
        }
        size_t len = wait_udp(fx.hal, RM_UDP_ROLE_SERVER, out, sizeof(out), 1000);
        size_t used;
        rm_proto_frame_t frame;
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(out, len, &frame, &used), RM_OK);
        TEST_ASSERT_EQ_INT(frame.seq, expected[i]);
    }
    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_required_uart);
    RUN_TEST(test_forward_consumes_sequence);
    RUN_TEST(test_engine_rx_handler_reply);
    RUN_TEST(test_engine_rfid_mode1);
    RUN_TEST(test_engine_pm_student_uplink);
    RUN_TEST(test_transmit_server_port_selector);
    RUN_TEST(test_engine_send_retry_then_ack);
    RUN_TEST(test_engine_send_retry_failure);
    RUN_TEST(test_engine_ack_request);
    RUN_TEST(test_engine_forward_modes);
    RUN_TEST(test_engine_forward_route);
    RUN_TEST(test_engine_usb_recovery);
    RUN_TEST(test_usb_reappears_after_absent_at_startup);
    RUN_TEST(test_engine_broadcast_local_delivery);
    return rm_test_summary("test_proto_integration");
}
