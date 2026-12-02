/*
 * RM MC02 v2 - armor auto-ID / IR receiver and camera VTM tests.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/core/endian.h"
#include "rm/core/event_bus.h"
#include "rm/crypto/crc.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_state.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/cipher.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "test_harness.h"

typedef struct fixture {
    char dir[64];
    char param[128];
    char loader[128];
    char cpuid[160];
    rm_hal_t *hal;
    rm_proto_engine_t *engine;
    rm_event_bus_t *bus;
    rm_sysparam_t *sp;
    rm_robot_cfg_t *rc;
    rm_game_state_t *gs;
    rm_armor_ir_t *ai;
    rm_camera_vtm_t *cam;
    uint8_t stream[8192];
    size_t stream_len;
} fixture_t;

static void write_loader(const char *path)
{
    uint8_t versions[10];
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    TEST_ASSERT(fd >= 0);
    rm_put_be32(versions, 0x0500000au);
    rm_put_be32(versions + 4u, 0x07000012u);
    versions[8] = 0u;
    versions[9] = 0u;
    if (fd >= 0) {
        TEST_ASSERT_EQ_INT((int)write(fd, versions, sizeof(versions)), 10);
        (void)close(fd);
    }
}

static int fixture_init(fixture_t *fx)
{
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_proto_engine_cfg_t ecfg;
    rm_armor_ir_cfg_t acfg;
    rm_camera_vtm_cfg_t ccfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_armor_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    (void)snprintf(fx->cpuid, sizeof(fx->cpuid), "%s/armor_cpuid", fx->dir);
    write_loader(fx->loader);
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = fx->param;
    scfg.loader_param_path = fx->loader;
    fx->sp = rm_sysparam_create(&scfg);
    if (fx->sp == NULL || rm_sysparam_init(fx->sp) != RM_OK) {
        return -1;
    }
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.param_path = fx->param;
    rcfg.sysparam = fx->sp;
    fx->rc = rm_robot_cfg_create(&rcfg);
    if (fx->rc == NULL || rm_robot_cfg_load(fx->rc, 1u) != RM_OK) {
        return -1;
    }
    rm_robot_cfg_set_valid(fx->rc, 1u);
    fx->gs = rm_game_state_create();
    if (fx->gs == NULL) {
        return -1;
    }
    fx->hal = rm_hal_create();
    if (fx->hal == NULL) {
        return -1;
    }
    rm_hal_mock_reset(fx->hal);
    memset(&ecfg, 0, sizeof(ecfg));
    ecfg.hal = fx->hal;
    ecfg.robot_type = 1u;
    ecfg.robot_id = 1u;
    ecfg.module_type = 1u;
    fx->engine = rm_proto_engine_create(&ecfg);
    if (fx->engine == NULL) {
        return -1;
    }
    fx->bus = rm_proto_engine_bus(fx->engine);
    memset(&acfg, 0, sizeof(acfg));
    acfg.hal = fx->hal;
    acfg.bus = fx->bus;
    acfg.engine = fx->engine;
    acfg.sysparam = fx->sp;
    acfg.robot_cfg = fx->rc;
    acfg.game_state = fx->gs;
    acfg.cpuid_path = fx->cpuid;
    fx->ai = rm_armor_ir_create(&acfg);
    if (fx->ai == NULL) {
        return -1;
    }
    memset(&ccfg, 0, sizeof(ccfg));
    ccfg.engine = fx->engine;
    ccfg.sysparam = fx->sp;
    ccfg.robot_cfg = fx->rc;
    ccfg.game_state = fx->gs;
    fx->cam = rm_camera_vtm_create(&ccfg);
    if (fx->cam == NULL) {
        return -1;
    }
    if (rm_armor_ir_start(fx->ai) != RM_OK) {
        return -1;
    }
    if (rm_proto_engine_start(fx->engine) != RM_OK) {
        return -1;
    }
    return 0;
}

static void fixture_deinit(fixture_t *fx)
{
    if (fx->cam != NULL) {
        rm_camera_vtm_destroy(fx->cam);
    }
    if (fx->ai != NULL) {
        rm_armor_ir_destroy(fx->ai);
    }
    if (fx->engine != NULL) {
        (void)rm_proto_engine_stop(fx->engine);
        rm_proto_engine_destroy(fx->engine);
    }
    if (fx->hal != NULL) {
        rm_hal_destroy(fx->hal);
    }
    if (fx->gs != NULL) {
        rm_game_state_destroy(fx->gs);
    }
    if (fx->rc != NULL) {
        rm_robot_cfg_destroy(fx->rc);
    }
    if (fx->sp != NULL) {
        rm_sysparam_destroy(fx->sp);
    }
    (void)unlink(fx->cpuid);
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)rmdir(fx->dir);
}

/* Read frames from UART1 until one with the requested command appears. */
static int read_cmd(fixture_t *fx, uint16_t cmd, rm_proto_frame_t *out,
                    uint8_t *payload, size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    for (;;) {
        size_t off = 0u;

        while (off < fx->stream_len) {
            rm_proto_frame_t frame;
            size_t consumed = 0u;
            rm_err_t rc;

            if (fx->stream[off] != RM_PROTO_SOF) {
                off++;
                continue;
            }
            rc = rm_proto_frame_decode(fx->stream + off,
                                       fx->stream_len - off, &frame,
                                       &consumed);
            if (rc == RM_ERR_AGAIN) {
                break;
            }
            if (rc != RM_OK || consumed == 0u) {
                off++;
                continue;
            }
            if (frame.cmd_id == cmd) {
                size_t copy = frame.payload_len < cap ? frame.payload_len
                                                      : cap;

                if (out != NULL) {
                    *out = frame;
                }
                if (payload != NULL && copy > 0u) {
                    memcpy(payload, frame.payload, copy);
                }
                memmove(fx->stream, fx->stream + off + consumed,
                        fx->stream_len - off - consumed);
                fx->stream_len -= off + consumed;
                return (int)copy;
            }
            off += consumed;
        }
        if (off > 0u) {
            memmove(fx->stream, fx->stream + off, fx->stream_len - off);
            fx->stream_len -= off;
        }
        if (rm_now_ms() >= deadline) {
            return -1;
        }
        {
            uint8_t tmp[1024];
            size_t got = rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1,
                                                 tmp, sizeof(tmp));

            if (got == 0u) {
                rm_sleep_ms(2u);
                continue;
            }
            if (fx->stream_len + got > sizeof(fx->stream)) {
                return -1;
            }
            memcpy(fx->stream + fx->stream_len, tmp, got);
            fx->stream_len += got;
        }
    }
}

static void drain_serial(fixture_t *fx)
{
    uint8_t tmp[4096];

    rm_sleep_ms(10u);
    while (rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                   sizeof(tmp)) > 0u) {
    }
}

/* Read the next complete CRC-valid wire frame (may be encrypted). */
static int read_wire_frame(fixture_t *fx, uint8_t *out, size_t cap,
                           uint32_t timeout_ms)
{
    uint8_t stream[4096];
    size_t stream_len = 0u;
    uint64_t deadline = rm_now_ms() + timeout_ms;

    while (rm_now_ms() < deadline) {
        uint8_t tmp[1024];
        size_t got = rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                             sizeof(tmp));

        if (got == 0u) {
            rm_sleep_ms(2u);
            continue;
        }
        if (stream_len + got > sizeof(stream)) {
            return -1;
        }
        memcpy(stream + stream_len, tmp, got);
        stream_len += got;
        while (stream_len > 0u) {
            rm_proto_frame_t frame;
            size_t consumed = 0u;
            rm_err_t rc;

            if (stream[0] != RM_PROTO_SOF) {
                memmove(stream, stream + 1, stream_len - 1u);
                stream_len--;
                continue;
            }
            rc = rm_proto_frame_decode(stream, stream_len, &frame, &consumed);
            if (rc == RM_ERR_AGAIN) {
                break;
            }
            if (rc != RM_OK || consumed == 0u) {
                memmove(stream, stream + 1, stream_len - 1u);
                stream_len--;
                continue;
            }
            if (consumed > cap) {
                return -1;
            }
            memcpy(out, stream, consumed);
            return (int)consumed;
        }
    }
    return -1;
}

/* Decrypt protocol-crypto payloads (camera 0x1304 uses TEA CFB). */
static int decrypt_cmd(const uint8_t *wire, size_t wire_len, uint16_t *cmd,
                       uint8_t *payload, size_t cap, size_t *payload_len)
{
    rm_proto_crypto_t crypto;
    uint8_t buf[512];
    unsigned mode;

    if (wire_len < 17u || wire_len > sizeof(buf)) {
        return -1;
    }
    memcpy(buf, wire, wire_len);
    mode = buf[12] & RM_PROTO_FLAG_CRYPTO_MASK;
    if (mode != 0u) {
        rm_proto_crypto_init(&crypto);
        (void)rm_proto_crypto_enable(&crypto);
        (void)rm_proto_decrypt(&crypto, buf + 13u, wire + 13u,
                               wire_len - 15u, mode);
    }
    *cmd = (uint16_t)(buf[13] | ((uint16_t)buf[14] << 8));
    *payload_len = wire_len - 17u;
    if (*payload_len > cap) {
        return -1;
    }
    memcpy(payload, buf + 15u, *payload_len);
    return 0;
}

/* ------------------------------------------------------------------ */
/* IR receiver                                                         */
/* ------------------------------------------------------------------ */

typedef struct ir_probe {
    unsigned count;
    uint32_t code;
} ir_probe_t;

static void ir_probe_cb(rm_event_sub_t *sub, uint32_t topic,
                        const void *payload, size_t len, void *user)
{
    ir_probe_t *probe = (ir_probe_t *)user;

    (void)sub;
    (void)topic;
    if (payload != NULL && len >= sizeof(uint32_t)) {
        probe->count++;
        memcpy(&probe->code, payload, sizeof(uint32_t));
    }
}

static void test_ir_decode_and_crc(void)
{
    fixture_t fx;
    ir_probe_t probe;
    rm_event_sub_t *sub = NULL;
    uint8_t le[3];
    uint8_t crc;
    uint32_t code = 0x123456u;
    uint32_t raw;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&probe, 0, sizeof(probe));
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(fx.bus, RM_EVT_IR_COMMAND, 4u,
                                              4u, ir_probe_cb, &probe, &sub),
                       RM_OK);
    le[0] = (uint8_t)code;
    le[1] = (uint8_t)(code >> 8);
    le[2] = (uint8_t)(code >> 16);
    crc = rm_crc8(le, sizeof(le), 0x77u);
    raw = ((uint32_t)crc << 24) | code;
    TEST_ASSERT_EQ_INT(rm_hal_mock_ir_inject(fx.hal, 1u, raw), RM_OK);
    rm_armor_ir_step(fx.ai, 1000u);
    TEST_ASSERT_EQ_U64(rm_ir_get_code_verify(fx.ai), code);
    TEST_ASSERT(rm_event_bus_dispatch(sub, NULL, 0u, NULL, 0u) == RM_OK);
    TEST_ASSERT_EQ_INT(probe.count, 1);
    TEST_ASSERT_EQ_U64(probe.code, code);

    /*
     * A type-2 (repeat) record keeps the previous raw word; IR_GetCode()
     * re-verifies it and publishes the same code again.
     */
    TEST_ASSERT_EQ_INT(rm_hal_mock_ir_inject(fx.hal, 2u, raw), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ir_update(fx.ai), 2);
    TEST_ASSERT_EQ_U64(rm_ir_get_raw(fx.ai), raw);
    TEST_ASSERT_EQ_U64(rm_ir_get_code(fx.ai), code);
    TEST_ASSERT_EQ_U64(rm_ir_get_code_verify(fx.ai), code);
    TEST_ASSERT(rm_event_bus_dispatch(sub, NULL, 0u, NULL, 0u) == RM_OK);
    TEST_ASSERT_EQ_INT(probe.count, 2);
    TEST_ASSERT_EQ_U64(probe.code, code);

    /* An empty poll updates the verified code to zero (golden IR_GetCode). */
    TEST_ASSERT_EQ_INT(rm_ir_update(fx.ai), 0);
    TEST_ASSERT_EQ_U64(rm_ir_get_code(fx.ai), 0u);
    TEST_ASSERT_EQ_U64(rm_ir_get_code_verify(fx.ai), 0u);

    /* A bad CRC is rejected and publishes nothing. */
    TEST_ASSERT_EQ_INT(rm_hal_mock_ir_inject(fx.hal, 1u,
                                             raw ^ 0x00000100u),
                       RM_OK);
    rm_armor_ir_step(fx.ai, 1200u);
    TEST_ASSERT_EQ_U64(rm_ir_get_code_verify(fx.ai), 0u);
    TEST_ASSERT(rm_event_bus_dispatch(sub, NULL, 0u, NULL, 0u) != RM_OK);
    TEST_ASSERT_EQ_INT(probe.count, 2);

    (void)rm_event_bus_unsubscribe(sub);
    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Armor CPUID / auto-ID                                               */
/* ------------------------------------------------------------------ */

static void test_armor_cpuid_hex_and_report(void)
{
    fixture_t fx;
    uint8_t frame[0x22];
    uint8_t cpuid[RM_ARMOR_CPUID_LEN] = {1u,  2u,  0xau, 0xbu, 0xcu, 0xdu,
                                         0xeu, 0xfu, 0x10u, 0x11u, 0x12u,
                                         0x13u};
    char hex[32];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_armor_cpuid_to_hex(cpuid, hex, sizeof(hex));
    TEST_ASSERT_STR_EQ(hex, "12abcdef10111213");

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[9] = 3u; /* sender module attr -> cpuid id 0x243 */
    memcpy(frame + 15u, cpuid, sizeof(cpuid));
    rm_armor_get_cpuid_handler(fx.ai, frame, 0x1du);
    TEST_ASSERT_EQ_U64(rm_armor_cpuid_count(fx.ai), 1u);
    TEST_ASSERT_EQ_U64(rm_armor_cpuid_id_at(fx.ai, 0u), 0x243u);
    TEST_ASSERT_MEM_EQ(rm_armor_cpuid_at(fx.ai, 0u), cpuid,
                       sizeof(cpuid));

    /* Duplicate module id is ignored. */
    rm_armor_get_cpuid_handler(fx.ai, frame, 0x1du);
    TEST_ASSERT_EQ_U64(rm_armor_cpuid_count(fx.ai), 1u);

    /* Persisted layout: count, pad, 12-byte cpuid + be16 id. */
    rm_armor_save_cpuid(fx.ai);
    TEST_ASSERT_EQ_INT(rm_armor_load_cpuid(fx.ai), RM_OK);
    TEST_ASSERT_EQ_U64(rm_armor_cpuid_count(fx.ai), 1u);
    TEST_ASSERT_MEM_EQ(rm_armor_cpuid_at(fx.ai, 0u), cpuid,
                       sizeof(cpuid));
    TEST_ASSERT_EQ_U64(rm_armor_cpuid_id_at(fx.ai, 0u), 0x243u);
    fixture_deinit(&fx);
}

static void test_armor_autoid_1807(void)
{
    fixture_t fx;
    uint8_t frame[0x22];
    uint8_t old_cpuid[8] = {0x11u, 0x22u, 0x33u, 0x44u,
                            0x55u, 0x66u, 0x77u, 0x88u};
    uint8_t new4[4] = {0x99u, 0xaau, 0xbbu, 0xccu};
    uint8_t window[12];
    uint8_t crc;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[9] = 4u;
    frame[15 + 4] = 0u;  /* direction 0: report */
    frame[15 + 6] = 7u << 2; /* module id 7 */
    frame[15 + 7] = 0u;
    frame[15 + 8] = 8u;
    memcpy(frame + 15 + 9, old_cpuid, sizeof(old_cpuid));
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_mon_count(fx.ai), 1u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 0u);

    memcpy(window, old_cpuid, 8u);
    memcpy(window + 8u, new4, 4u);
    crc = rm_crc8(window, sizeof(window), 0x77u);

    frame[15 + 4] = 1u; /* direction 1: CRC commit */
    frame[15 + 8] = 4u;
    memcpy(frame + 15 + 9, new4, sizeof(new4));
    frame[15 + 9 + 4] = (uint8_t)(crc + 1u); /* wrong CRC */
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 0u);

    frame[15 + 9 + 4] = crc;
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 1u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_id_at(fx.ai, 0u), 7u);
    TEST_ASSERT_MEM_EQ(rm_armor_acq_at(fx.ai, 0u), window, sizeof(window));

    /* The same candidate is not added twice. */
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 1u);
    rm_armon_set_autoid_state(fx.ai, RM_ARMOR_AUTOID_WAIT);
    TEST_ASSERT_EQ_U64(rm_armon_get_autoid_state(fx.ai),
                       RM_ARMOR_AUTOID_WAIT);
    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Armor config commands                                               */
/* ------------------------------------------------------------------ */

static void test_armor_cfg_commands(void)
{
    fixture_t fx;
    uint8_t frame[0x30];
    uint8_t armor[12];
    uint8_t payload[64];
    rm_proto_frame_t decoded;
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(armor, 0, sizeof(armor));
    rm_robot_cfg_get_armor(fx.rc, 2u, armor);

    /* 0x1018: config read-back differs -> 0x1017 reply. */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 2u;
    frame[9] = 2u;
    memset(frame + 15, 0xaa, 12u);
    rm_armor_get_cfg_handler(fx.ai, frame, 0x1du);
    got = read_cmd(&fx, 0x1017u, &decoded, payload, sizeof(payload), 2000u);
    TEST_ASSERT_EQ_INT(got, 12);
    TEST_ASSERT_EQ_U64(decoded.receiver_robot_type, 2u);
    TEST_ASSERT_EQ_U64(decoded.receiver_module_type, 0u);
    TEST_ASSERT_EQ_U64(decoded.receiver_module_attr, 2u);
    TEST_ASSERT_EQ_U64(decoded.version, 1u);
    TEST_ASSERT_EQ_U64(decoded.flags, 0x20u); /* retry 2, band 1 */
    TEST_ASSERT_MEM_EQ(payload, armor, 12u);

    /* 0x1019 always re-sends; module type comes from the sender attr. */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 2u;
    frame[9] = 0x22u;
    rm_armor_req_cfg_handler(fx.ai, frame, 0x12u);
    got = read_cmd(&fx, 0x1017u, &decoded, payload, sizeof(payload), 2000u);
    TEST_ASSERT_EQ_INT(got, 12);
    TEST_ASSERT_EQ_U64(decoded.receiver_module_type, 1u);
    TEST_ASSERT_EQ_U64(decoded.receiver_module_attr, 2u);

    /* 0x1018 reset: one zero byte to module 0x1f. */
    rm_armor_reset_cfg(fx.ai);
    got = read_cmd(&fx, 0x1018u, &decoded, payload, sizeof(payload), 2000u);
    TEST_ASSERT_EQ_INT(got, 1);
    TEST_ASSERT_EQ_INT(payload[0], 0);
    TEST_ASSERT_EQ_U64(decoded.receiver_robot_type, 2u);
    TEST_ASSERT_EQ_U64(decoded.receiver_module_type, 7u);
    TEST_ASSERT_EQ_U64(decoded.receiver_module_attr, 0x1fu);
    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Camera VTM                                                          */
/* ------------------------------------------------------------------ */

static void test_camera_vtm_channels(void)
{
    fixture_t fx;
    uint8_t frame[0x30];
    uint8_t payload[64];
    rm_proto_frame_t decoded;
    uint8_t expected;
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_sysparam_set_robot_id(fx.sp, 1u);
    rm_game_state_set_area(fx.gs, 0u);

    /* Version 0 auto channel: area 0 + robot id 1 -> 0x0d. */
    rm_camera_online_process(fx.cam);
    TEST_ASSERT_EQ_INT(rm_camera_loop_handle(fx.cam, 1000u), 1);
    TEST_ASSERT_EQ_U64(rm_camera_get_state(fx.cam),
                       RM_CAMERA_STATE_DETECT);
    got = read_cmd(&fx, 0x1303u, &decoded, payload, sizeof(payload), 2000u);
    TEST_ASSERT_EQ_INT(got, 0);
    TEST_ASSERT_EQ_INT(rm_camera_loop_handle(fx.cam, 3001u), 0);
    TEST_ASSERT_EQ_INT(rm_camera_get_version(fx.cam), 0);
    TEST_ASSERT_EQ_INT(rm_camera_get_state(fx.cam), RM_CAMERA_STATE_IDLE);
    TEST_ASSERT_EQ_U64(rm_camera_get_vtm_channel(fx.cam), 0x0du);
    TEST_ASSERT_EQ_INT(rm_camera_send_vtm_channel(fx.cam), 0);
    got = read_cmd(&fx, 0x1300u, &decoded, payload, sizeof(payload), 2000u);
    TEST_ASSERT_EQ_INT(got, 1);
    TEST_ASSERT_EQ_INT(payload[0], 0x0d);
    TEST_ASSERT_EQ_U64(decoded.version, 0u);

    /* Version 1 selection uses the persisted VTM channel table. */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[15] = 2u;
    rm_camera_country_handler(fx.cam, frame, 0x12u);
    TEST_ASSERT_EQ_INT(rm_camera_get_version(fx.cam), 1);
    expected = rm_robot_cfg_vtm_ch_get(fx.rc, 2u, 1u);
    TEST_ASSERT_EQ_U64(rm_camera_get_vtm_channel(fx.cam), expected);
    drain_serial(&fx);
    TEST_ASSERT_EQ_INT(rm_camera_send_vtm_channel(fx.cam), 1);
    {
        uint8_t wire[512];
        uint16_t cmd = 0u;
        size_t plen = 0u;
        int wire_len = read_wire_frame(&fx, wire, sizeof(wire), 2000u);

        TEST_ASSERT(wire_len > 0);
        if (wire_len > 0) {
            TEST_ASSERT_EQ_INT(decrypt_cmd(wire, (size_t)wire_len, &cmd,
                                           payload, sizeof(payload), &plen),
                               0);
            TEST_ASSERT_EQ_U64(cmd, 0x1304u);
            TEST_ASSERT_EQ_INT(plen, 1);
            TEST_ASSERT_EQ_INT(payload[0], expected);
            TEST_ASSERT_EQ_U64(wire[12], 0x22u); /* band 1, crypto 2 */
            TEST_ASSERT_EQ_U64((wire[2] >> 4) & 0x0fu, 1u); /* v1 */
        }
    }

    /* 0x1305 (2019) active channel at payload[0]. */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[15] = 7u;
    rm_camera_get_channel_2019_handler(fx.cam, frame, 0x12u);
    TEST_ASSERT_EQ_INT(rm_camera_get_cur_channel(fx.cam), 7);
    /* 0x1301 (2018) active channel at payload[1]. */
    frame[16] = 9u;
    rm_camera_get_channel_2018_handler(fx.cam, frame, 0x14u);
    TEST_ASSERT_EQ_INT(rm_camera_get_cur_channel(fx.cam), 9);

    /* Forced channel overrides the automatic selection. */
    rm_camera_force_set_channel(fx.cam, 0x0au);
    TEST_ASSERT_EQ_U64(rm_camera_get_force_channel(fx.cam), 0x0au);
    TEST_ASSERT_EQ_U64(rm_camera_get_vtm_channel(fx.cam), 0x0au);
    TEST_ASSERT_EQ_U64(rm_camera_get_setted_channel(fx.cam), 0x0au);
    rm_camera_offline_process(fx.cam);
    TEST_ASSERT_EQ_U64(rm_camera_get_state(fx.cam), RM_CAMERA_STATE_OFF);
    fixture_deinit(&fx);
}

static void armor_autoid_report(uint8_t frame[0x22], uint8_t module_id,
                                const uint8_t prefix[8])
{
    memset(frame, 0, 0x22u);
    frame[0] = RM_PROTO_SOF;
    frame[9] = 4u;
    frame[15 + 4] = 0u; /* direction 0 */
    frame[15 + 6] = (uint8_t)(module_id << 2);
    frame[15 + 7] = 0u;
    frame[15 + 8] = 8u;
    memcpy(frame + 15 + 9, prefix, 8u);
}

static void armor_autoid_commit(uint8_t frame[0x22], uint8_t module_id,
                                const uint8_t chunk[4], uint8_t crc)
{
    memset(frame, 0, 0x22u);
    frame[0] = RM_PROTO_SOF;
    frame[9] = 4u;
    frame[15 + 4] = 1u; /* direction 1: CRC commit */
    frame[15 + 6] = (uint8_t)(module_id << 2);
    frame[15 + 7] = 0u;
    frame[15 + 8] = 4u;
    memcpy(frame + 15 + 9, chunk, 4u);
    frame[15 + 9 + 4] = crc;
}

static void test_armor_colliding_provisional_ids(void)
{
    fixture_t fx;
    uint8_t frame[0x22];
    uint8_t prefix_a[8] = {0x11u, 0x22u, 0x33u, 0x44u,
                           0x55u, 0x66u, 0x77u, 0x88u};
    uint8_t prefix_b[8] = {0x21u, 0x22u, 0x23u, 0x24u,
                           0x25u, 0x26u, 0x27u, 0x28u};
    uint8_t chunk_a[4] = {0x99u, 0xaau, 0xbbu, 0xccu};
    uint8_t chunk_b[4] = {0xdeu, 0xadu, 0xbeu, 0xefu};
    uint8_t window_a[12];
    uint8_t window_b[12];
    uint8_t crc_a;
    uint8_t crc_b;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    /*
     * Two devices share provisional module id 7.  Their first 8 CPU-ID
     * bytes differ, so the golden list keeps two candidate nodes instead
     * of overwriting the first one.
     */
    armor_autoid_report(frame, 7u, prefix_a);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_mon_count(fx.ai), 1u);
    armor_autoid_report(frame, 7u, prefix_b);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_mon_count(fx.ai), 2u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 0u);

    memcpy(window_a, prefix_a, 8u);
    memcpy(window_a + 8u, chunk_a, 4u);
    crc_a = rm_crc8(window_a, sizeof(window_a), 0x77u);
    armor_autoid_commit(frame, 7u, chunk_a, crc_a);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 1u);
    TEST_ASSERT_MEM_EQ(rm_armor_acq_at(fx.ai, 0u), window_a,
                       sizeof(window_a));

    memcpy(window_b, prefix_b, 8u);
    memcpy(window_b + 8u, chunk_b, 4u);
    crc_b = rm_crc8(window_b, sizeof(window_b), 0x77u);
    armor_autoid_commit(frame, 7u, chunk_b, crc_b);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 2u);
    TEST_ASSERT_MEM_EQ(rm_armor_acq_at(fx.ai, 1u), window_b,
                       sizeof(window_b));
    TEST_ASSERT_EQ_U64(rm_armor_acq_id_at(fx.ai, 1u), 7u);
    fixture_deinit(&fx);
}

static void test_armor_commit_crc_offset(void)
{
    fixture_t fx;
    uint8_t frame[0x22];
    uint8_t prefix[8] = {0x31u, 0x32u, 0x33u, 0x34u,
                         0x35u, 0x36u, 0x37u, 0x38u};
    uint8_t chunk3[3] = {0x01u, 0x02u, 0x03u};
    uint8_t window[12];
    uint8_t crc;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    armor_autoid_report(frame, 9u, prefix);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_mon_count(fx.ai), 1u);

    /*
     * The golden CRC byte is the 5th continuation byte (payload offset
     * 13), not the byte right after the declared chunk.  Assemble the
     * stored 8 bytes with a 3-byte continuation and zero fill.
     */
    memcpy(window, prefix, 8u);
    memset(window + 8u, 0, 4u);
    memcpy(window + 8u, chunk3, 3u);
    crc = rm_crc8(window, sizeof(window), 0x77u);
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[9] = 4u;
    frame[15 + 4] = 1u;
    frame[15 + 6] = (uint8_t)(9u << 2);
    frame[15 + 8] = 3u;
    memcpy(frame + 15 + 9, chunk3, 3u);
    frame[15 + 9 + 3] = crc;  /* old v2 offset: must be rejected */
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 0u);
    frame[15 + 9 + 3] = 0u;
    frame[15 + 9 + 4] = crc;  /* golden 5th-byte offset */
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 1u);
    TEST_ASSERT_MEM_EQ(rm_armor_acq_at(fx.ai, 0u), window,
                       sizeof(window));
    fixture_deinit(&fx);
}

/*
 * P0-11: a continuation packet that arrives BEFORE the 8-byte prefix must
 * still allocate a provisional candidate node, and the provisional node
 * capacity is independent of the 10-entry acquired-ID table.
 */
static void test_armor_continuation_first_and_node_capacity(void)
{
    fixture_t fx;
    uint8_t frame[0x22];
    uint8_t prefix[8] = {0x11u, 0x22u, 0x33u, 0x44u,
                         0x55u, 0x66u, 0x77u, 0x88u};
    uint8_t chunk[4] = {0x99u, 0xaau, 0xbbu, 0xccu};
    uint8_t window[12];
    uint8_t crc;
    uint8_t i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memcpy(window, prefix, 8u);
    memcpy(window + 8u, chunk, 4u);
    crc = rm_crc8(window, sizeof(window), 0x77u);

    /* Continuation first for an unseen module id: node allocated, no acq. */
    armor_autoid_commit(frame, 7u, chunk, crc);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_mon_count(fx.ai), 1u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 0u);

    /* The later prefix does not match the provisional chunk -> new node. */
    armor_autoid_report(frame, 7u, prefix);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_mon_count(fx.ai), 2u);

    /* The matching continuation now commits the full 12-byte window. */
    armor_autoid_commit(frame, 7u, chunk, crc);
    rm_armor_acq_id(fx.ai, frame, 0x22u);
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 1u);
    TEST_ASSERT_MEM_EQ(rm_armor_acq_at(fx.ai, 0u), window,
                       sizeof(window));
    TEST_ASSERT_EQ_U64(rm_armor_acq_id_at(fx.ai, 0u), 7u);

    /*
     * 12 unseen continuation-first module ids allocate 12 provisional
     * nodes even though the acquired table caps at 10.
     */
    rm_armon_mon_init(fx.ai);
    for (i = 1u; i <= 12u; i++) {
        uint8_t unique[4] = {i, (uint8_t)(i + 1u), (uint8_t)(i + 2u),
                             (uint8_t)(i + 3u)};

        armor_autoid_commit(frame, (uint8_t)(0x20u + i), unique, 0x00u);
        rm_armor_acq_id(fx.ai, frame, 0x22u);
    }
    TEST_ASSERT_EQ_U64(rm_armor_mon_count(fx.ai), 12u);
    /* The 12 provisional nodes did not touch the acquired table. */
    TEST_ASSERT_EQ_U64(rm_armor_acq_count(fx.ai), 1u);

    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_ir_decode_and_crc);
    RUN_TEST(test_armor_cpuid_hex_and_report);
    RUN_TEST(test_armor_autoid_1807);
    RUN_TEST(test_armor_colliding_provisional_ids);
    RUN_TEST(test_armor_commit_crc_offset);
    RUN_TEST(test_armor_cfg_commands);
    RUN_TEST(test_armor_continuation_first_and_node_capacity);
    RUN_TEST(test_camera_vtm_channels);
    return rm_test_summary("test_armor_ir_camera");
}
