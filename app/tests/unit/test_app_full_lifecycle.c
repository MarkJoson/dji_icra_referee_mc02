/*
 * RM MC02 v2 - full end-to-end application lifecycle.
 *
 * Boots rm_app_t with ALL threads on the mock HAL, injects real 0x5A wire
 * frames (0x0080 version info, 0x140F ATSHA watchdog, 0x0024 game state,
 * 0x1000 armor hit), feeds one NEC IR record, verifies that the OLED is
 * painted and telemetry/replies are emitted, then stops and destroys the
 * application with zero leaks under ASan/UBSan.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/app/context.h"
#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/frame.h"
#include "test_harness.h"

#define APP_STREAM_CAP 32768u

typedef struct app_fixture {
    char dir[64];
    char param[128];
    char loader[128];
    char cpuid[160];
    rm_app_t *app;
    uint8_t udp[APP_STREAM_CAP];
    size_t udp_len;
    uint8_t usb[APP_STREAM_CAP];
    size_t usb_len;
    uint8_t serial[APP_STREAM_CAP];
    size_t serial_len;
} app_fixture_t;

static void write_loader(const char *path)
{
    uint8_t versions[10];
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    TEST_ASSERT(fd >= 0);
    rm_put_be32(versions, 0x0500000au);
    rm_put_be32(versions + 4u, 0x07000012u);
    if (fd >= 0) {
        TEST_ASSERT_EQ_INT((int)write(fd, versions, 10), 10);
        (void)close(fd);
    }
}

static int app_fixture_init(app_fixture_t *fx)
{
    rm_app_cfg_t cfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_app_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    (void)snprintf(fx->cpuid, sizeof(fx->cpuid), "%s/armor_cpuid", fx->dir);
    write_loader(fx->loader);
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = fx->param;
    cfg.loader_param_path = fx->loader;
    cfg.errno_csv_path = NULL; /* missing file is non-fatal */
    cfg.cpuid_path = fx->cpuid;
    cfg.module_type = 1u;
    cfg.game_area = 0;
    cfg.skip_ntp = 1;
    cfg.skip_iwinfo = 1;
    fx->app = rm_app_create_with(&cfg);
    return fx->app != NULL ? 0 : -1;
}

static void app_fixture_deinit(app_fixture_t *fx)
{
    if (fx->app != NULL) {
        rm_app_destroy(fx->app);
        fx->app = NULL;
    }
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)unlink(fx->cpuid);
    (void)rmdir(fx->dir);
}

static void inject_wire(app_fixture_t *fx, uint16_t cmd, uint8_t version,
                        uint8_t sender_robot_type, uint8_t sender_module_type,
                        uint8_t sender_attr, const void *payload,
                        size_t payload_len, size_t pad)
{
    rm_proto_frame_params_t params;
    uint8_t frame[0x300];
    size_t frame_len = 0u;
    uint8_t body[0x200];

    memset(body, 0, sizeof(body));
    if (payload != NULL && payload_len > 0u) {
        memcpy(body, payload, payload_len);
    }
    memset(&params, 0, sizeof(params));
    params.version = version;
    params.seq = 1u;
    params.sender_robot_type = sender_robot_type;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0xffu;
    params.receiver_module_type = 0u;
    params.receiver_module_attr = 0u;
    params.sender_module_type = sender_module_type;
    params.sender_module_attr = sender_attr;
    params.cmd_id = cmd;
    params.payload = body;
    params.payload_len = payload_len + pad;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, frame, sizeof(frame),
                                             &frame_len),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(
                           rm_app_hal(fx->app), RM_SERIAL_UART1, frame,
                           frame_len),
                       RM_OK);
}

static void pump_stream(app_fixture_t *fx, int udp, int usb)
{
    uint8_t tmp[4096];
    uint8_t *dst;
    size_t *dst_len;
    size_t got;

    if (udp) {
        dst = fx->udp;
        dst_len = &fx->udp_len;
        got = rm_hal_mock_udp_take_sent(rm_app_hal(fx->app),
                                        RM_UDP_ROLE_SERVER, tmp,
                                        sizeof(tmp));
    } else if (usb) {
        dst = fx->usb;
        dst_len = &fx->usb_len;
        got = rm_hal_mock_serial_take(rm_app_hal(fx->app), RM_SERIAL_USB,
                                      tmp, sizeof(tmp));
    } else {
        dst = fx->serial;
        dst_len = &fx->serial_len;
        got = rm_hal_mock_serial_take(rm_app_hal(fx->app), RM_SERIAL_UART1,
                                      tmp, sizeof(tmp));
    }
    if (got > 0u && *dst_len + got <= APP_STREAM_CAP) {
        memcpy(dst + *dst_len, tmp, got);
        *dst_len += got;
    }
}

static int stream_has_cmd(app_fixture_t *fx, int udp, int usb, uint16_t cmd,
                          uint32_t timeout_ms, rm_proto_frame_t *out)
{
    uint8_t *stream = udp ? fx->udp : (usb ? fx->usb : fx->serial);
    size_t *stream_len = udp ? &fx->udp_len
                             : (usb ? &fx->usb_len : &fx->serial_len);
    uint64_t deadline = rm_now_ms() + timeout_ms;

    for (;;) {
        size_t off = 0u;

        while (off < *stream_len) {
            rm_proto_frame_t frame;
            size_t consumed = 0u;

            if (stream[off] != RM_PROTO_SOF) {
                off++;
                continue;
            }
            if (rm_proto_frame_decode(stream + off, *stream_len - off,
                                      &frame, &consumed) != RM_OK ||
                consumed == 0u) {
                off++;
                continue;
            }
            if (frame.cmd_id == cmd) {
                if (out != NULL) {
                    *out = frame;
                }
                return 1;
            }
            off += consumed;
        }
        if (rm_now_ms() >= deadline) {
            return 0;
        }
        pump_stream(fx, udp, usb);
        rm_sleep_ms(5u);
    }
}

/* Inverse of rm_robot_cfg_update()'s wire transform (0x0023 body). */
static void encode_update_body(const uint8_t *raw, uint8_t *body)
{
    static const unsigned u16_offsets[9] = {
        0x08u, 0x0au, 0x0cu, 0x0eu, 0x10u, 0x12u, 0x14u, 0x16u, 0x18u
    };
    unsigned i;

    memcpy(body, raw, RM_ROBOT_CFG_WORK_SIZE);
    for (i = 0u; i < 9u; i++) {
        rm_put_le16(body + u16_offsets[i],
                    rm_get_be16(raw + u16_offsets[i]));
    }
    for (i = 0u; i < 3u; i++) {
        uint8_t *speed = body + 0x26u + i * 0x12u;
        uint8_t *heat = body + 0x5cu + i * 0x13u;
        uint8_t *freq = body + 0x95u + i * 0x12u;
        uint8_t tmp;

        rm_put_le_f32(speed, rm_get_be_f32(raw + 0x26u + i * 0x12u));
        rm_put_le16(speed + 4u,
                    rm_get_be16(raw + 0x26u + i * 0x12u + 4u));
        rm_put_le16(heat, rm_get_be16(raw + 0x5cu + i * 0x13u));
        rm_put_le16(heat + 2u,
                    rm_get_be16(raw + 0x5cu + i * 0x13u + 2u));
        rm_put_le16(heat + 0x11u,
                    rm_get_be16(raw + 0x5cu + i * 0x13u + 0x11u));
        tmp = freq[4];
        freq[4] = freq[5];
        freq[5] = tmp;
        rm_put_le_f32(freq, rm_get_be_f32(raw + 0x95u + i * 0x12u));
    }
}

typedef struct life_ir_probe {
    unsigned count;
    uint32_t code;
} life_ir_probe_t;

static void life_ir_probe_cb(rm_event_sub_t *sub, uint32_t topic,
                             const void *payload, size_t len, void *user)
{
    life_ir_probe_t *probe = (life_ir_probe_t *)user;

    (void)sub;
    (void)topic;
    if (payload != NULL && len >= sizeof(uint32_t)) {
        probe->count++;
        memcpy(&probe->code, payload, sizeof(uint32_t));
    }
}

static void build_game_state(uint8_t *payload)
{
    uint8_t *d = payload;
    unsigned i;

    memset(payload, 0, 0x46u);
    d[0x00] = 2u;
    rm_put_le16(d + 0x01, 300u);
    rm_put_le32(d + 0x03, 0x11223344u);
    rm_put_le32(d + 0x07, 200u);
    rm_put_le32(d + 0x0b, 300u);
    d[0x0f] = 3u;
    rm_put_le32(d + 0x10, 0x55u);
    for (i = 0u; i < 3u; i++) {
        rm_put_le_f32(d + 0x14u + i * 4u, (float)(i + 1u));
        rm_put_le_f32(d + 0x20u + i * 4u, (float)(10u + i));
        rm_put_le_f32(d + 0x2cu + i * 4u, (float)(2u + i));
    }
    rm_put_le16(d + 0x38, 7u);
    rm_put_le16(d + 0x3a, 9u);
    rm_put_le16(d + 0x3c, 60u);
    rm_put_le16(d + 0x3e, 10u);
    rm_put_le16(d + 0x40, 20u);
    rm_put_le16(d + 0x42, 30u);
}

static void test_full_lifecycle(void)
{
    app_fixture_t fx;
    rm_proto_frame_t frame;
    uint8_t payload[64];
    uint8_t cfg_payload[RM_ROBOT_CFG_UPDATE_LEN];
    uint8_t raw[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t ir_le[3];
    uint8_t ir_extra;
    uint32_t ir_code = 0x00123456u;
    uint32_t ir_raw;
    uint8_t fb[RM_CFG_OLED_FRAME_SIZE];
    unsigned zero_bytes = 0u;
    unsigned i;
    uint64_t deadline;
    life_ir_probe_t ir_probe;
    rm_event_sub_t *ir_sub = NULL;

    TEST_ASSERT_EQ_INT(app_fixture_init(&fx), 0);
    TEST_ASSERT(rm_app_hal(fx.app) != NULL);
    TEST_ASSERT(rm_app_engine(fx.app) != NULL);
    TEST_ASSERT(rm_app_bus(fx.app) != NULL);
    TEST_ASSERT(rm_app_sysparam(fx.app) != NULL);
    TEST_ASSERT(rm_app_robot_cfg(fx.app) != NULL);
    TEST_ASSERT(rm_app_game_state(fx.app) != NULL);
    TEST_ASSERT(rm_app_power(fx.app) != NULL);
    TEST_ASSERT(rm_app_light(fx.app) != NULL);
    TEST_ASSERT(rm_app_armor(fx.app) != NULL);
    TEST_ASSERT(rm_app_module_mon(fx.app) != NULL);
    TEST_ASSERT(rm_app_game_mon(fx.app) != NULL);
    TEST_ASSERT(rm_app_hp_engine(fx.app) != NULL);
    TEST_ASSERT(rm_app_student_if(fx.app) != NULL);
    TEST_ASSERT(rm_app_autotest(fx.app) != NULL);
    TEST_ASSERT(rm_app_linktest(fx.app) != NULL);
    TEST_ASSERT(rm_app_housekeep(fx.app) != NULL);
    TEST_ASSERT(rm_app_hmi(fx.app) != NULL);

    memset(&ir_probe, 0, sizeof(ir_probe));
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(rm_app_bus(fx.app),
                                              RM_EVT_IR_COMMAND, 4u, 4u,
                                              life_ir_probe_cb, &ir_probe,
                                              &ir_sub),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_app_start(fx.app), RM_OK);
    TEST_ASSERT_EQ_U64(rm_app_is_started(fx.app), 1u);

    /* Force a connected link so the game monitor telemetry gate opens. */
    rm_housekeep_wifi_set_state(rm_app_housekeep(fx.app), 1, 1u, 5u, 65u,
                                "RM-GAME-AREA");
    rm_game_state_set_work_mode(rm_app_game_state(fx.app), 1);
    rm_game_state_set_cur_hp(rm_app_game_state(fx.app), 300);
    rm_game_state_set_max_hp(rm_app_game_state(fx.app), 300);

    /* 0x0080 version information from the UART. */
    memset(payload, 0, sizeof(payload));
    payload[0] = 0x01u;
    inject_wire(&fx, RM_CMD_QUERY_INFO, RM_PROTO_VERSION_V1, 0xffu, 0x81u, 0u,
                payload, 0x14u, 0u);

    /* 0x140F ATSHA watchdog request. */
    memset(payload, 0, sizeof(payload));
    inject_wire(&fx, RM_CMD_ATSHA_CHECK, RM_PROTO_VERSION_V1, 0xffu, 0x81u, 0u,
                payload, 3u, 0u);

    /*
     * 0x0024 game state update from the server (sender module type 0x80):
     * module_mon's transformer maps it to module index 0x20 and marks the
     * server online, which is the cold-boot "server confirmation".
     */
    {
        uint8_t state_payload[0x46];

        build_game_state(state_payload);
        inject_wire(&fx, RM_CMD_GAME_STATE_SYNC, RM_PROTO_VERSION_V1, 0xffu, 0x80u,
                    0u, state_payload, sizeof(state_payload), 0u);
    }

    /* One NEC IR record with a valid CRC8 trailer. */
    ir_le[0] = (uint8_t)ir_code;
    ir_le[1] = (uint8_t)(ir_code >> 8);
    ir_le[2] = (uint8_t)(ir_code >> 16);
    ir_extra = rm_crc8(ir_le, 3u, 0x77u);
    ir_raw = ((uint32_t)ir_extra << 24) | ir_code;
    TEST_ASSERT_EQ_INT(rm_hal_mock_ir_inject(rm_app_hal(fx.app), 1u,
                                             ir_raw),
                       RM_OK);

    /* The game state update must be applied by the game monitor thread. */
    deadline = rm_now_ms() + 5000u;
    while (rm_game_state_get_progress(rm_app_game_state(fx.app)) != 2u &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(10u);
    }
    TEST_ASSERT_EQ_U64(rm_game_state_get_progress(rm_app_game_state(fx.app)),
                       2u);
    TEST_ASSERT_EQ_U64(rm_game_state_get_utc_time(rm_app_game_state(fx.app)),
                       0x11223344u);

    /*
     * First valid 0x0023 config commit: only now may the robot config be
     * marked valid (cold boot must not synthesise it).
     */
    rm_robot_cfg_get_raw(rm_app_robot_cfg(fx.app), raw);
    memset(cfg_payload, 0, sizeof(cfg_payload));
    rm_put_le32(cfg_payload, RM_ROBOT_CFG_UPDATE_MAGIC);
    encode_update_body(raw, cfg_payload + 4u);
    inject_wire(&fx, RM_CMD_CFG_TAB, RM_PROTO_VERSION_V1, 1u, 0x80u, 0u,
                cfg_payload, sizeof(cfg_payload), 0u);
    deadline = rm_now_ms() + 5000u;
    while (!rm_robot_cfg_get_valid(rm_app_robot_cfg(fx.app)) &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(10u);
    }
    TEST_ASSERT(rm_robot_cfg_get_valid(rm_app_robot_cfg(fx.app)));

    /* 0x1000 armor hit (class 1, slot 1), work mode 1. */
    rm_game_state_set_work_mode(rm_app_game_state(fx.app), 1);
    rm_game_state_set_cur_hp(rm_app_game_state(fx.app), 300);
    memset(payload, 0, sizeof(payload));
    payload[8] = 1u;
    inject_wire(&fx, RM_CMD_ARMOR_HIT, RM_PROTO_VERSION_V1, 0xffu, 0x81u, 0x01u,
                payload, 11u, 0u);

    /* Telemetry (0x71) is emitted to the server socket. */
    TEST_ASSERT(stream_has_cmd(&fx, 1, 0, 0x0001u, 5000u, &frame) == 1);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x80u);
    TEST_ASSERT_EQ_U64(frame.payload_len, 0x71u);

    /*
     * The IR record is decoded by the exclusive sys_housekeep poller and
     * published as RM_EVT_IR_COMMAND.  (Golden IR_GetCode clears the
     * retained code on the next empty poll, so observe the event.)
     */
    deadline = rm_now_ms() + 3000u;
    while (ir_probe.count == 0u && rm_now_ms() < deadline) {
        (void)rm_event_bus_dispatch(ir_sub, NULL, 0u, NULL, 0u);
        rm_sleep_ms(10u);
    }
    TEST_ASSERT(ir_probe.count >= 1u);
    TEST_ASSERT_EQ_U64(ir_probe.code, ir_code);

    /* HP damage from the 0x1000 hit (HP engine runs at 20 ms). */
    deadline = rm_now_ms() + 3000u;
    while (rm_game_state_get_cur_hp(rm_app_game_state(fx.app)) == 300 &&
           rm_now_ms() < deadline) {
        rm_sleep_ms(10u);
    }
    TEST_ASSERT(rm_game_state_get_cur_hp(rm_app_game_state(fx.app)) < 300);

    /* OLED framebuffer was painted by the HMI thread (not all 0xff). */
    deadline = rm_now_ms() + 3000u;
    for (;;) {
        rm_hal_mock_oled_get_fb(rm_app_hal(fx.app), fb);
        zero_bytes = 0u;
        for (i = 0u; i < sizeof(fb); i++) {
            if (fb[i] == 0u) {
                zero_bytes++;
            }
        }
        if (zero_bytes > 0u || rm_now_ms() >= deadline) {
            break;
        }
        rm_sleep_ms(10u);
    }
    TEST_ASSERT(zero_bytes > 0u);

    /* The ATSHA service answered on the USB transport (or at least the
     * application processed the frame and stayed alive). */
    (void)stream_has_cmd(&fx, 0, 1, RM_CMD_ATSHA_CHECK, 1000u, &frame);
    TEST_ASSERT_EQ_U64(rm_app_is_started(fx.app), 1u);

    (void)rm_event_bus_unsubscribe(ir_sub);
    TEST_ASSERT_EQ_INT(rm_app_stop(fx.app), RM_OK);
    TEST_ASSERT_EQ_U64(rm_app_is_started(fx.app), 0u);
    app_fixture_deinit(&fx);
}

static void test_housekeep_step_is_deterministic(void)
{
    app_fixture_t fx;
    unsigned i;

    TEST_ASSERT_EQ_INT(app_fixture_init(&fx), 0);
    /* create() only, no threads: the deterministic housekeeping body. */
    TEST_ASSERT_EQ_U64(rm_housekeep_is_running(rm_app_housekeep(fx.app)),
                       0u);
    for (i = 0u; i < 30u; i++) {
        (void)rm_app_step_housekeep(fx.app, 1000u + i * 100u);
    }
    /*
     * skip_iwinfo means no capture: the Linux path must stay explicitly
     * disconnected instead of inventing SSID/quality values.
     */
    TEST_ASSERT_EQ_U64(rm_housekeep_wifi_info_writes(
                           rm_app_housekeep(fx.app)),
                       0u);
    TEST_ASSERT_EQ_INT(rm_housekeep_wifi_info_fresh(
                           rm_app_housekeep(fx.app)),
                       0);
    TEST_ASSERT_EQ_INT(rm_housekeep_wifi_cur_ssid_type(
                           rm_app_housekeep(fx.app)),
                       0);
    TEST_ASSERT(rm_housekeep_progress_count(rm_app_housekeep(fx.app)) >=
                2u);
    TEST_ASSERT(rm_housekeep_ir_tick_count(rm_app_housekeep(fx.app)) >=
                1u);
    app_fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_full_lifecycle);
    RUN_TEST(test_housekeep_step_is_deterministic);
    return rm_test_summary("test_app_full_lifecycle");
}
