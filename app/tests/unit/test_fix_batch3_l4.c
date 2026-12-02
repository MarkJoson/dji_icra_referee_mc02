/*
 * RM MC02 v2 - Fix Batch 3 L4 regression tests.
 *
 * Covers:
 *   - 0x00EF executing all four autotest cases (temp, protocol_auto,
 *     attr_id_type, wifi_scan) and live 0x00E0 observables
 *   - 0x0030 -> 0x0031 reply sourced from the engine forward mode
 *   - 0x0103..0x0106 protocol link-test dispatch through the engine
 *   - 0x0102 retransmission hook mutating the owned wire frame
 *     (little-endian counter + refreshed CRC8/CRC16) via tx_scheduler
 *   - 0x1414 live Wi-Fi status/scan, sysparam apply and lifecycle hooks
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/app/autotest.h"
#include "rm/app/housekeep.h"
#include "rm/app/linktest.h"
#include "rm/core/endian.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "rm/proto/link_test.h"
#include "test_harness.h"

#define STREAM_CAP 262144u

typedef struct fixture {
    char dir[64];
    char param[128];
    char loader[128];
    rm_hal_t *hal;
    rm_proto_engine_t *engine;
    rm_event_bus_t *bus;
    rm_sysparam_t *sp;
    rm_robot_cfg_t *rc;
    rm_game_state_t *gs;
    rm_power_shooter_t *ps;
    rm_housekeep_t *hk;
    rm_autotest_t *at;
    rm_linktest_t *lt;
    uint8_t serial[STREAM_CAP];
    size_t serial_len;
    uint8_t udp[STREAM_CAP];
    size_t udp_len;
    int scan_start_count;
    int reboot_count;
    int exit_count;
    int sync_count;
    int camera_count;
} fixture_t;

static void write_loader(const char *path)
{
    uint8_t versions[10];
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    TEST_ASSERT(fd >= 0);
    rm_put_be32(versions, 1u);
    rm_put_be32(versions + 4u, 2u);
    if (fd >= 0) {
        TEST_ASSERT_EQ_INT((int)write(fd, versions, 10), 10);
        (void)close(fd);
    }
}

static int fixture_init(fixture_t *fx)
{
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_power_shooter_cfg_t pcfg;
    rm_proto_engine_cfg_t ecfg;
    rm_housekeep_cfg_t hcfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_b3l_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    write_loader(fx->loader);
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = fx->param;
    scfg.loader_param_path = fx->loader;
    fx->sp = rm_sysparam_create(&scfg);
    if (fx->sp == NULL) {
        return -1;
    }
    rm_sysparam_set_robot_id(fx->sp, 7u);
    rm_sysparam_set_robot_type(fx->sp, 1u);
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.param_path = fx->param;
    rcfg.sysparam = fx->sp;
    fx->rc = rm_robot_cfg_create(&rcfg);
    fx->gs = rm_game_state_create();
    fx->hal = rm_hal_create();
    if (fx->rc == NULL || fx->gs == NULL || fx->hal == NULL) {
        return -1;
    }
    rm_hal_mock_reset(fx->hal);
    memset(&ecfg, 0, sizeof(ecfg));
    ecfg.hal = fx->hal;
    ecfg.robot_type = 1u;
    ecfg.robot_id = 7u;
    ecfg.module_type = 1u;
    fx->engine = rm_proto_engine_create(&ecfg);
    if (fx->engine == NULL) {
        return -1;
    }
    fx->bus = rm_proto_engine_bus(fx->engine);
    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.engine = fx->engine;
    fx->ps = rm_power_shooter_create(&pcfg);
    if (fx->ps == NULL) {
        return -1;
    }
    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.hal = fx->hal;
    hcfg.bus = fx->bus;
    hcfg.engine = fx->engine;
    hcfg.sysparam = fx->sp;
    hcfg.robot_cfg = fx->rc;
    hcfg.game_state = fx->gs;
    hcfg.skip_ntp = 1;
    hcfg.skip_iwinfo = 1;
    fx->hk = rm_housekeep_create(&hcfg);
    if (fx->hk == NULL) {
        return -1;
    }
    if (rm_proto_engine_start(fx->engine) != RM_OK) {
        return -1;
    }
    {
        uint8_t tmp[4096];

        while (rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                       sizeof(tmp)) > 0u) {
        }
        while (rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER, tmp,
                                         sizeof(tmp)) > 0u) {
        }
    }
    return 0;
}

static void fixture_deinit(fixture_t *fx)
{
    if (fx->at != NULL) {
        rm_autotest_destroy(fx->at);
    }
    if (fx->lt != NULL) {
        rm_linktest_destroy(fx->lt);
    }
    if (fx->engine != NULL) {
        (void)rm_proto_engine_stop(fx->engine);
        rm_proto_engine_destroy(fx->engine);
    }
    if (fx->hk != NULL) {
        rm_housekeep_destroy(fx->hk);
    }
    if (fx->ps != NULL) {
        rm_power_shooter_destroy(fx->ps);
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
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)rmdir(fx->dir);
}

/* ------------------------------------------------------------------ */
/* Wire helpers                                                        */
/* ------------------------------------------------------------------ */

static void build_event_frame(uint8_t *frame, uint16_t cmd,
                              uint8_t sender_type, uint8_t sender_attr,
                              const void *payload, size_t len)
{
    memset(frame, 0, 0x400u);
    frame[0] = RM_PROTO_SOF;
    frame[1] = (uint8_t)((RM_PROTO_VERSION_V1 << 4) |
                         ((len >> 8) & 0x0fu));
    frame[2] = (uint8_t)(len & 0xffu);
    frame[4] = 0x01u;
    frame[5] = 0x01u;
    frame[6] = 0x80u;
    frame[8] = sender_type;
    frame[9] = sender_attr;
    frame[13] = (uint8_t)(cmd >> 8);
    frame[14] = (uint8_t)(cmd & 0xffu);
    if (len > 0u && payload != NULL) {
        memcpy(frame + 0x0fu, payload, len);
    }
}

static void publish_cmd(fixture_t *fx, uint16_t cmd, size_t max_len,
                        const void *payload, size_t len)
{
    uint8_t frame[0x400];

    build_event_frame(frame, cmd, 0x80u, 0u, payload, len);
    TEST_ASSERT(rm_event_bus_publish(fx->bus, cmd, frame, max_len) >= 1u);
}

static void inject_wire(fixture_t *fx, const uint8_t *wire, size_t len)
{
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx->hal, RM_SERIAL_UART1,
                                                 wire, len),
                       RM_OK);
}

static int wait_cmd(fixture_t *fx, int udp, uint16_t cmd, uint8_t *payload,
                    size_t cap, rm_proto_frame_t *out, uint32_t timeout_ms)
{
    uint8_t *stream = udp ? fx->udp : fx->serial;
    size_t *stream_len = udp ? &fx->udp_len : &fx->serial_len;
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
                size_t copy = frame.payload_len < cap ? frame.payload_len
                                                      : cap;

                if (payload != NULL && copy > 0u) {
                    memcpy(payload, frame.payload, copy);
                }
                if (out != NULL) {
                    *out = frame;
                }
                memmove(stream, stream + off + consumed,
                        *stream_len - off - consumed);
                *stream_len -= off + consumed;
                return (int)copy;
            }
            off += consumed;
        }
        if (off > 0u) {
            memmove(stream, stream + off, *stream_len - off);
            *stream_len -= off;
        }
        if (rm_now_ms() >= deadline) {
            return -1;
        }
        {
            uint8_t tmp[4096];
            size_t got =
                udp ? rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER,
                                                tmp, sizeof(tmp))
                    : rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                              sizeof(tmp));

            if (got == 0u) {
                rm_sleep_ms(1u);
                continue;
            }
            if (*stream_len + got > STREAM_CAP) {
                return -1;
            }
            memcpy(stream + *stream_len, tmp, got);
            *stream_len += got;
        }
    }
}

static void drain_all(fixture_t *fx)
{
    uint8_t tmp[4096];
    unsigned quiet = 0u;

    /* The tx thread is asynchronous: keep draining until both transports
     * have been quiet for a few milliseconds so no stale observable frame
     * can leak into the next sample. */
    while (quiet < 4u) {
        size_t got = 0u;

        got += rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                       sizeof(tmp));
        got += rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER, tmp,
                                         sizeof(tmp));
        if (got == 0u) {
            quiet++;
            rm_sleep_ms(2u);
        } else {
            quiet = 0u;
        }
    }
    fx->serial_len = 0u;
    fx->udp_len = 0u;
}

/* ------------------------------------------------------------------ */
/* 0x00E0 observable helpers                                           */
/* ------------------------------------------------------------------ */

static int find_observable(fixture_t *fx, uint16_t module, uint8_t *obs,
                           size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    while (rm_now_ms() < deadline) {
        size_t left =
            (size_t)(deadline - rm_now_ms());
        uint8_t payload[0x200];
        int got = wait_cmd(fx, 1, 0x00E0u, payload, sizeof(payload), NULL,
                           (uint32_t)left);

        if (got < 6) {
            return -1;
        }
        if (rm_get_be16(payload) == module) {
            size_t copy = (size_t)got - 6u;

            if (copy > cap) {
                copy = cap;
            }
            memcpy(obs, payload + 6u, copy);
            return (int)copy;
        }
    }
    return -1;
}

/* Force one at_update_values() pass, discard stale 0x00E0 frames, then
 * send freshly sampled observables. */
static int fresh_observable(fixture_t *fx, uint16_t module, uint8_t *obs,
                            size_t cap)
{
    unsigned i;

    for (i = 0u; i < 7u; i++) {
        (void)rm_autotest_step(fx->at, rm_now_ms() + i * 10u);
    }
    drain_all(fx);
    for (i = 0u; i < 2u; i++) {
        (void)rm_autotest_step(fx->at, rm_now_ms() + 100u + i * 10u);
    }
    return find_observable(fx, module, obs, cap, 3000u);
}

/* ------------------------------------------------------------------ */
/* Autotest case execution                                             */
/* ------------------------------------------------------------------ */

static void lt_scan_start(void *user);
static int lt_scan_status(void *user);
static int lt_signal(void *user);
static int lt_rssi(void *user);
static int lt_rate(void *user);
static int lt_ssid_type(void *user);
static const char *lt_ssid(void *user);

static uint32_t at_scan_count(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_scan_count(fx->hk);
}

static int at_rssi(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_rssi(fx->hk);
}

static void at_camera(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->camera_count++;
}

static rm_autotest_t *make_autotest(fixture_t *fx)
{
    rm_autotest_cfg_t cfg;

    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx->bus;
    cfg.engine = fx->engine;
    cfg.hal = fx->hal;
    cfg.game_state = fx->gs;
    cfg.power = fx->ps;
    cfg.sysparam = fx->sp;
    cfg.robot_cfg = fx->rc;
    cfg.wifi_scan_start = lt_scan_start;
    cfg.wifi_scan_status = lt_scan_status;
    cfg.wifi_scan_count = at_scan_count;
    cfg.wifi_rssi = at_rssi;
    cfg.camera_update = at_camera;
    cfg.user = fx;
    return rm_autotest_create(&cfg);
}

static void autotest_enter_mode(fixture_t *fx)
{
    uint8_t req[4];

    memset(req, 0, sizeof(req));
    req[0] = 1u;
    publish_cmd(fx, 0x00EBu, 0x75u, req, 1u);
    (void)rm_autotest_step(fx->at, rm_now_ms());
    TEST_ASSERT(rm_autotest_mode_active(fx->at) == 1);
    (void)wait_cmd(fx, 1, 0x00ECu, NULL, 0u, NULL, 1000u);
}

static void send_case_data(fixture_t *fx, uint8_t module, uint16_t index,
                           const uint8_t *data, size_t len)
{
    uint8_t req[0x40];

    memset(req, 0, sizeof(req));
    rm_put_be16(req, module);
    rm_put_be16(req + 2u, index);
    if (len > 0u) {
        memcpy(req + 4u, data, len);
    }
    publish_cmd(fx, 0x00EFu, 0x75u, req, len + 4u);
    (void)rm_autotest_step(fx->at, rm_now_ms());
}

static void test_autotest_executes_cases(void)
{
    fixture_t fx;
    uint8_t obs[64];
    uint8_t data[16];
    uint8_t req[4];
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.at = make_autotest(&fx);
    TEST_ASSERT(fx.at != NULL);
    autotest_enter_mode(&fx);

    /* ---- temp: seed the live ramp from the executed case data. */
    data[0] = 10u;
    data[1] = 20u;
    data[2] = 30u;
    send_case_data(&fx, 0u, 0u, data, 3u);
    TEST_ASSERT_EQ_U64(rm_autotest_case_exec_count(fx.at), 1u);
    TEST_ASSERT_EQ_U64(rm_autotest_last_case_status(fx.at), 0u);
    rm_autotest_set_obse_frequency(fx.at, 0u, 20u);
    got = fresh_observable(&fx, 0u, obs, sizeof(obs));
    TEST_ASSERT(got >= 12);
    {
        float chassis = rm_get_be_f32(obs);
        float gimbal = rm_get_be_f32(obs + 4u);

        TEST_ASSERT(chassis >= 10.0f && chassis <= 12.0f);
        TEST_ASSERT(gimbal >= 21.0f && gimbal <= 23.0f);
    }

    /* ---- attr_id_type: applies and persists sysparam identity. */
    data[0] = 9u;
    data[1] = 2u;
    send_case_data(&fx, 2u, 0u, data, 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_last_case_module(fx.at), 2u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 9u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_type(fx.sp), 2u);
    rm_autotest_set_obse_frequency(fx.at, 2u, 20u);
    got = fresh_observable(&fx, 2u, obs, sizeof(obs));
    TEST_ASSERT(got >= 2);
    TEST_ASSERT_EQ_U64(obs[0], 9u);
    TEST_ASSERT_EQ_U64(obs[1], 2u);

    /* ---- wifi_scan: runs through the housekeeping HAL path. */
    rm_hal_mock_wifi_set_scan(fx.hal, "AP1\nAP2\nAP3\n");
    send_case_data(&fx, 3u, 0u, NULL, 0u);
    TEST_ASSERT_EQ_U64(rm_autotest_wifi_scan_count(fx.at), 3u);
    rm_autotest_set_obse_frequency(fx.at, 3u, 20u);
    got = fresh_observable(&fx, 3u, obs, sizeof(obs));
    TEST_ASSERT(got >= 1);
    TEST_ASSERT_EQ_U64(obs[0], 3u);

    /* ---- protocol_auto: starts the protocol-level link test. */
    memset(data, 0, sizeof(data));
    data[0] = 0x05u; /* receiver robot type -> UART1 route */
    data[1] = 0x02u; /* module type */
    data[2] = 0x01u; /* module id / attr */
    data[3] = 1u;    /* protocol type */
    data[4] = 1u;    /* is_retry (resend limit) */
    data[5] = 0u;    /* encrypt type */
    rm_put_be32(data + 6u, 50u);  /* send period */
    rm_put_be32(data + 10u, 2u);  /* test count */
    send_case_data(&fx, 1u, 0u, data, 14u);
    TEST_ASSERT_EQ_U64(rm_autotest_last_case_status(fx.at), 0u);
    {
        rm_proto_link_test_t *lt = rm_proto_engine_link_test(fx.engine);
        unsigned replies = 0u;
        uint32_t answered[4] = {0u, 0u, 0u, 0u};
        uint64_t deadline = rm_now_ms() + 4000u;

        TEST_ASSERT(lt != NULL);
        TEST_ASSERT(rm_proto_link_test_active_count(lt) >= 1u);
        while (replies < 2u && rm_now_ms() < deadline) {
            uint8_t probe[0x40];
            int got_probe = wait_cmd(&fx, 0, 0x0103u, probe,
                                     sizeof(probe), NULL, 1000u);
            uint32_t seq;
            unsigned i;
            int seen = 0;

            /* Retransmissions repeat the same sequence; answer each once. */
            if (got_probe < 13) {
                continue;
            }
            seq = rm_get_be32(probe + 1u);
            for (i = 0u; i < replies; i++) {
                if (answered[i] == seq) {
                    seen = 1;
                    break;
                }
            }
            if (seen) {
                continue;
            }
            answered[replies] = seq;
            {
                rm_proto_frame_t frame;
                uint8_t pkt[0x30];

                memset(&frame, 0, sizeof(frame));
                memset(pkt, 0, sizeof(pkt));
                frame.cmd_id = 0x0104u;
                frame.version = RM_PROTO_VERSION_V1;
                frame.sender_robot_type = 0x05u;
                frame.sender_module_type = 0x02u;
                memcpy(pkt + 0x0fu, probe, 13u);
                protocol_link_test_pack_handle(lt, &frame, pkt,
                                               0x0fu + 13u);
                replies++;
            }
        }
        TEST_ASSERT_EQ_U64(replies, 2u);
        deadline = rm_now_ms() + 3000u;
        while (rm_proto_link_test_active_count(lt) != 0u &&
               rm_now_ms() < deadline) {
            rm_sleep_ms(5u);
        }
        TEST_ASSERT_EQ_U64(rm_proto_link_test_active_count(lt), 0u);
        TEST_ASSERT_EQ_U64(rm_proto_link_test_sent(lt), 2u);
        TEST_ASSERT_EQ_U64(rm_proto_link_test_recv(lt), 2u);
    }
    rm_autotest_set_obse_frequency(fx.at, 1u, 20u);
    got = fresh_observable(&fx, 1u, obs, sizeof(obs));
    TEST_ASSERT(got >= 12);
    TEST_ASSERT_EQ_U64(rm_get_be32(obs), 2u);
    TEST_ASSERT_EQ_U64(rm_get_be32(obs + 4u), 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_link_sent(fx.at), 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_link_recv(fx.at), 2u);

    /* ---- 0x0030 forward mode is set without a spurious 0x0031. */
    req[0] = 2u;
    publish_cmd(&fx, 0x0030u, 0x12u, req, 1u);
    (void)rm_autotest_step(fx.at, rm_now_ms());
    got = wait_cmd(&fx, 1, 0x0031u, obs, sizeof(obs), NULL, 300u);
    TEST_ASSERT_EQ_INT(got, -1);
    TEST_ASSERT_EQ_U64(rm_proto_engine_get_forward_mode(fx.engine), 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_forward_switch_count(fx.at), 1u);
    (void)rm_proto_engine_set_forward_mode(fx.engine, 0u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* 0x0103..0x0106 protocol dispatch                                    */
/* ------------------------------------------------------------------ */

static void test_protocol_link_dispatch(void)
{
    fixture_t fx;
    rm_proto_frame_params_t params;
    uint8_t wire[0x80];
    uint8_t payload[0x40];
    size_t wire_len = 0u;
    uint8_t echo[0x40];
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);

    /* 0x0103 request is answered with a 0x0104 echo by the L2 manager. */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 0x1234u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 1u;
    params.receiver_module_type = 0u;
    params.receiver_module_attr = 0u;
    params.sender_module_type = 0x02u;
    params.sender_module_attr = 0u;
    params.cmd_id = 0x0103u;
    memset(payload, 0, sizeof(payload));
    rm_put_be32(payload, 0x11223344u);
    rm_put_be32(payload + 4u, 1u);
    rm_put_be32(payload + 8u, 0u);
    params.payload = payload;
    params.payload_len = 16u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    inject_wire(&fx, wire, wire_len);
    got = wait_cmd(&fx, 0, 0x0104u, echo, sizeof(echo), NULL, 3000u);
    TEST_ASSERT_EQ_INT(got, 16);
    TEST_ASSERT_MEM_EQ(echo, payload, 16u);

    /* 0x0105 request is answered with a 0x0106 echo. */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 0x2222u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 1u;
    params.sender_module_type = 0x02u;
    params.cmd_id = 0x0105u;
    memset(payload, 0, sizeof(payload));
    memcpy(payload, "LINKTEST", 8u);
    params.payload = payload;
    params.payload_len = 8u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    inject_wire(&fx, wire, wire_len);
    got = wait_cmd(&fx, 0, 0x0106u, echo, sizeof(echo), NULL, 3000u);
    TEST_ASSERT_EQ_INT(got, 8);
    TEST_ASSERT_MEM_EQ(echo, payload, 8u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* 0x0102 retransmission hook + 0x1414 providers                       */
/* ------------------------------------------------------------------ */

static void lt_scan_start(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->scan_start_count++;
    (void)rm_housekeep_wifi_scan_start(fx->hk);
}

static int lt_scan_status(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_scan_status(fx->hk);
}

static int lt_signal(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_signal(fx->hk);
}

static int lt_rssi(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_rssi(fx->hk);
}

static int lt_rate(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_rate(fx->hk);
}

static int lt_ssid_type(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_cur_ssid_type(fx->hk);
}

static const char *lt_ssid(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_ssid(fx->hk);
}

static void lt_sync(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->sync_count++;
}

static void lt_reboot(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->reboot_count++;
}

static void lt_exit(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->exit_count++;
}

static rm_linktest_t *make_linktest(fixture_t *fx)
{
    rm_linktest_cfg_t cfg;

    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx->bus;
    cfg.engine = fx->engine;
    cfg.hal = fx->hal;
    cfg.sysparam = fx->sp;
    cfg.wifi_scan_start = lt_scan_start;
    cfg.wifi_scan_status = lt_scan_status;
    cfg.wifi_signal = lt_signal;
    cfg.wifi_rssi = lt_rssi;
    cfg.wifi_rate = lt_rate;
    cfg.wifi_ssid_type = lt_ssid_type;
    cfg.wifi_ssid = lt_ssid;
    cfg.sync_identity = lt_sync;
    cfg.reboot = lt_reboot;
    cfg.exit_app = lt_exit;
    cfg.user = fx;
    return rm_linktest_create(&cfg);
}

static void test_linktest_retry_and_1414(void)
{
    fixture_t fx;
    rm_proto_frame_t frame;
    uint8_t req[0x40];
    uint8_t payload[0x100];
    int got;
    uint16_t counter;
    uint16_t counter2;
    size_t consumed;
    uint8_t wire[0x100];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    drain_all(&fx);
    fx.lt = make_linktest(&fx);
    TEST_ASSERT(fx.lt != NULL);

    /* 0x101 -> 0x102 with retry 5 and a 1000 ms period.  The downlink
     * retry hook must increment the LE16 counter at payload +0x0c and
     * refresh both CRCs on every retransmission. */
    memset(req, 0, sizeof(req));
    memcpy(req, "linktest-payload", 16u);
    rm_put_le16(req + 12u, 0u);
    publish_cmd(&fx, 0x0101u, 0x1fu, req, 16u);
    (void)rm_linktest_step(fx.lt, rm_now_ms());
    got = wait_cmd(&fx, 1, 0x0102u, payload, sizeof(payload), &frame,
                   3000u);
    TEST_ASSERT(got == 16);
    counter = rm_get_le16(payload + 12u);
    TEST_ASSERT_EQ_U64(counter, 0u);
    /* Wait for the first retransmission (period 1000 ms). */
    got = wait_cmd(&fx, 1, 0x0102u, payload, sizeof(payload), &frame,
                   4000u);
    TEST_ASSERT(got == 16);
    counter2 = rm_get_le16(payload + 12u);
    TEST_ASSERT_EQ_U64(counter2, 1u);
    {
        size_t copy = frame.wire_len < sizeof(wire) ? frame.wire_len
                                                    : sizeof(wire);

        memcpy(wire, frame.wire, copy);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(wire, copy, &frame,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(consumed, copy);
    }

    /* 0x1414 sub 7: wifi_scan_ssid_test_set() forwards the argument. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 7u);
    req[4] = 1u;
    publish_cmd(&fx, 0x1414u, 0x3du, req, 6u);
    (void)rm_linktest_step(fx.lt, rm_now_ms());
    TEST_ASSERT_EQ_U64(rm_linktest_scan_test_mode(fx.lt), 1u);
    req[4] = 0u;
    publish_cmd(&fx, 0x1414u, 0x3du, req, 6u);
    (void)rm_linktest_step(fx.lt, rm_now_ms());
    TEST_ASSERT_EQ_U64(rm_linktest_scan_test_mode(fx.lt), 0u);

    /* 0x1414 sub 8: live Wi-Fi status, not the remembered SSID. */
    rm_hal_mock_wifi_set_scan(fx.hal, "LiveAP\n");
    (void)rm_housekeep_wifi_scan_start(fx.hk);
    rm_housekeep_wifi_set_state(fx.hk, 1, 5u, 5u, 120u, "LiveAP");
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 8u);
    publish_cmd(&fx, 0x1414u, 0x3du, req, 6u);
    (void)rm_linktest_step(fx.lt, rm_now_ms());
    got = wait_cmd(&fx, 1, 0x1414u, payload, sizeof(payload), &frame,
                   3000u);
    TEST_ASSERT(got == 0x2c);
    TEST_ASSERT_EQ_U64(payload[0], 0x08u);
    TEST_ASSERT_EQ_U64(payload[4], 2u);   /* scan status complete */
    TEST_ASSERT_EQ_U64(payload[6], 120u); /* live RSSI */
    TEST_ASSERT_EQ_U64(payload[7], 5u);   /* live SSID type */
    TEST_ASSERT_MEM_EQ(payload + 8u, "LiveAP", 6u);

    /* 0x1414 sub 2: sysparam identity apply + protocol identity sync. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 2u);
    req[4] = 9u;
    req[5] = 2u;
    publish_cmd(&fx, 0x1414u, 0x3du, req, 6u);
    (void)rm_linktest_step(fx.lt, rm_now_ms());
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 9u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_type(fx.sp), 2u);
    TEST_ASSERT_EQ_INT(fx.sync_count, 1);

    /* 0x1414 sub 0/1: supervisor lifecycle callbacks. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 0u);
    publish_cmd(&fx, 0x1414u, 0x3du, req, 6u);
    (void)rm_linktest_step(fx.lt, rm_now_ms());
    TEST_ASSERT_EQ_INT(fx.reboot_count, 1);
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 1u);
    publish_cmd(&fx, 0x1414u, 0x3du, req, 6u);
    (void)rm_linktest_step(fx.lt, rm_now_ms());
    TEST_ASSERT_EQ_INT(fx.exit_count, 1);

    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_autotest_executes_cases);
    RUN_TEST(test_protocol_link_dispatch);
    RUN_TEST(test_linktest_retry_and_1414);
    return rm_test_summary("test_fix_batch3_l4");
}
