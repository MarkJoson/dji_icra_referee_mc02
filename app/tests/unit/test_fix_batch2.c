/*
 * RM MC02 v2 - Batch 2 regression tests.
 *
 * Covers the forensic-audit fixes:
 *   - cold-boot discovery state and the golden 0x0020 login predicate
 *   - 0x0020 / 0x0001 MAC suffix bytes 2..5
 *   - 0x1204 little-endian pose cache + dual-row telemetry selection
 *   - 0x0002 revive / 0x0023 armor_reset_cfg / 0x0085 update-screen hooks
 *   - kick-out subscription toggling, camera re-evaluation, developer menu
 *   - country-code LE wire format and supervisor HAL providers
 *   - coredump persistence and the production UDP remote log sinks
 *   - student 0x0202 shared scratch image
 *   - housekeeping USB latch hysteresis, 1 s NTP cadence, iw event codes
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/app/context.h"
#include "rm/app/housekeep.h"
#include "rm/app/student_if.h"
#include "rm/core/endian.h"
#include "rm/core/event_bus.h"
#include "rm/core/log.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_mon.h"
#include "rm/domain/game_state.h"
#include "rm/domain/module_mon.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "test_harness.h"

#define B2_STREAM_CAP 65536u

static void write_loader_param(const char *path)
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

static void build_cfg_update(rm_robot_cfg_t *rc, uint8_t out[0x15a])
{
    uint8_t raw[RM_ROBOT_CFG_WORK_SIZE];

    rm_robot_cfg_get_raw(rc, raw);
    memset(out, 0, 0x15au);
    out[0] = 0x5au;
    out[4] = 1u; /* sender robot type => param id 2 */
    rm_put_le32(out + 0x0fu, RM_ROBOT_CFG_UPDATE_MAGIC);
    encode_update_body(raw, out + 0x0fu + 4u);
}

/* ------------------------------------------------------------------ */
/* Stream helpers                                                      */
/* ------------------------------------------------------------------ */

typedef struct b2_stream {
    uint8_t data[B2_STREAM_CAP];
    size_t len;
} b2_stream_t;

static void b2_pump(rm_hal_t *hal, int usb, b2_stream_t *stream)
{
    uint8_t tmp[4096];
    size_t got;

    if (usb) {
        got = rm_hal_mock_serial_take(hal, RM_SERIAL_USB, tmp, sizeof(tmp));
    } else {
        got = rm_hal_mock_serial_take(hal, RM_SERIAL_UART1, tmp,
                                      sizeof(tmp));
    }
    if (got > 0u && stream->len + got <= sizeof(stream->data)) {
        memcpy(stream->data + stream->len, tmp, got);
        stream->len += got;
    }
}

/* Wait for cmd, returning payload length; found=0 when timed out. */
static size_t b2_wait_cmd(rm_hal_t *hal, int usb, b2_stream_t *stream,
                          uint16_t cmd, uint8_t *payload, size_t cap,
                          uint32_t timeout_ms, int *found)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    if (found != NULL) {
        *found = 0;
    }
    for (;;) {
        size_t off = 0u;

        while (off < stream->len) {
            rm_proto_frame_t frame;
            size_t consumed = 0u;

            if (stream->data[off] != RM_PROTO_SOF) {
                off++;
                continue;
            }
            if (rm_proto_frame_decode(stream->data + off,
                                      stream->len - off, &frame,
                                      &consumed) != RM_OK ||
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
                memmove(stream->data, stream->data + off + consumed,
                        stream->len - off - consumed);
                stream->len -= off + consumed;
                if (found != NULL) {
                    *found = 1;
                }
                return copy;
            }
            off += consumed;
        }
        if (off > 0u) {
            memmove(stream->data, stream->data + off,
                    stream->len - off);
            stream->len -= off;
        }
        if (rm_now_ms() >= deadline) {
            return 0u;
        }
        b2_pump(hal, usb, stream);
        rm_sleep_ms(1u);
    }
}

static void b2_drain(rm_hal_t *hal, int usb, b2_stream_t *stream)
{
    uint8_t tmp[4096];
    size_t got;

    for (;;) {
        if (usb) {
            got = rm_hal_mock_serial_take(hal, RM_SERIAL_USB, tmp,
                                          sizeof(tmp));
        } else {
            got = rm_hal_mock_serial_take(hal, RM_SERIAL_UART1, tmp,
                                          sizeof(tmp));
        }
        if (got == 0u) {
            break;
        }
    }
    stream->len = 0u;
}

/* Drain until the asynchronous engine tx thread has quiesced. */
static void b2_drain_settle(rm_hal_t *hal, int usb, b2_stream_t *stream)
{
    unsigned quiet = 0u;

    while (quiet < 4u) {
        uint8_t tmp[4096];
        size_t got = usb
                         ? rm_hal_mock_serial_take(hal, RM_SERIAL_USB, tmp,
                                                   sizeof(tmp))
                         : rm_hal_mock_serial_take(hal, RM_SERIAL_UART1,
                                                   tmp, sizeof(tmp));

        if (got == 0u) {
            quiet++;
            rm_sleep_ms(5u);
        } else {
            quiet = 0u;
        }
    }
    stream->len = 0u;
}

/* ------------------------------------------------------------------ */
/* Game monitor + module monitor fixture                               */
/* ------------------------------------------------------------------ */

typedef struct mon_fixture mon_fixture_t;

struct mon_fixture {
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
    rm_game_mon_t *mon;
    rm_module_mon_t *mm;
    b2_stream_t udp;
    b2_stream_t serial;
    b2_stream_t ipc;
    int wifi_cur;
    int wifi_setup;
    unsigned revive_count;
    uint16_t revive_value;
    unsigned armor_reset_count;
    unsigned update_count;
    unsigned camera_count;
};

static int mon_fx_wifi_cur(void *user)
{
    return ((mon_fixture_t *)user)->wifi_cur;
}

static int mon_fx_wifi_setup(void *user)
{
    return ((mon_fixture_t *)user)->wifi_setup;
}

static uint8_t mon_fx_rssi(void *user)
{
    RM_UNUSED(user);
    return 9u;
}

static void mon_fx_revive(void *user, uint16_t progress)
{
    mon_fixture_t *fx = (mon_fixture_t *)user;

    fx->revive_count++;
    fx->revive_value = progress;
}

static void mon_fx_armor_reset(void *user)
{
    ((mon_fixture_t *)user)->armor_reset_count++;
}

static void mon_fx_update(void *user)
{
    ((mon_fixture_t *)user)->update_count++;
}

static void mon_fx_camera(void *user)
{
    ((mon_fixture_t *)user)->camera_count++;
}

static void mon_fx_kick_out(void *user, int active)
{
    mon_fixture_t *fx = (mon_fixture_t *)user;

    if (fx->mm != NULL) {
        rm_module_mon_set_kick_out(fx->mm, active);
    }
}

static int mon_fixture_init(mon_fixture_t *fx)
{
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_power_shooter_cfg_t pcfg;
    rm_proto_engine_cfg_t ecfg;
    rm_game_mon_cfg_t gcfg;
    rm_module_mon_cfg_t mcfg;
    rm_game_ctx_t hooks;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_b2mon_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    write_loader_param(fx->loader);
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = fx->param;
    scfg.loader_param_path = fx->loader;
    fx->sp = rm_sysparam_create(&scfg);
    if (fx->sp == NULL) {
        return -1;
    }
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.param_path = fx->param;
    rcfg.sysparam = fx->sp;
    fx->rc = rm_robot_cfg_create(&rcfg);
    fx->gs = rm_game_state_create();
    if (fx->rc == NULL || fx->gs == NULL) {
        return -1;
    }
    if (rm_robot_cfg_load(fx->rc, 1u) != RM_OK) {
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
    if (fx->engine == NULL || rm_proto_engine_start(fx->engine) != RM_OK) {
        return -1;
    }
    fx->bus = rm_proto_engine_bus(fx->engine);
    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.engine = fx->engine;
    fx->ps = rm_power_shooter_create(&pcfg);
    if (fx->ps == NULL) {
        return -1;
    }
    memset(&hooks, 0, sizeof(hooks));
    hooks.user = fx;
    hooks.revive_progress = mon_fx_revive;
    hooks.armor_reset_cfg = mon_fx_armor_reset;
    hooks.app_update_mode = mon_fx_update;
    hooks.camera_update = mon_fx_camera;
    hooks.kick_out_active = mon_fx_kick_out;

    memset(&gcfg, 0, sizeof(gcfg));
    gcfg.bus = fx->bus;
    gcfg.engine = fx->engine;
    gcfg.hal = fx->hal;
    gcfg.state = fx->gs;
    gcfg.robot_cfg = fx->rc;
    gcfg.sysparam = fx->sp;
    gcfg.power = fx->ps;
    gcfg.hooks = hooks;
    gcfg.wifi_rssi = mon_fx_rssi;
    gcfg.wifi_cur_type = mon_fx_wifi_cur;
    gcfg.wifi_setup_type = mon_fx_wifi_setup;
    fx->mon = rm_game_mon_create(&gcfg);

    memset(&mcfg, 0, sizeof(mcfg));
    mcfg.bus = fx->bus;
    mcfg.engine = fx->engine;
    mcfg.hal = fx->hal;
    mcfg.sysparam = fx->sp;
    mcfg.robot_cfg = fx->rc;
    mcfg.game_state = fx->gs;
    mcfg.power = fx->ps;
    mcfg.game_ctx = hooks;
    fx->mm = rm_module_mon_create(&mcfg);
    if (fx->mon == NULL || fx->mm == NULL) {
        return -1;
    }
    b2_drain(fx->hal, 0, &fx->serial);
    while (rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER,
                                     (uint8_t[4096]){0}, 4096u) > 0u) {
    }
    return 0;
}

static size_t mon_fx_read_serial(mon_fixture_t *fx, uint16_t cmd,
                                 uint8_t *payload, size_t cap, int *found)
{
    return b2_wait_cmd(fx->hal, 0, &fx->serial, cmd, payload, cap, 1500u,
                       found);
}

/* Scan/append a stream fed by the mock IPC queue. */
static size_t mon_fx_read_ipc(mon_fixture_t *fx, uint16_t cmd,
                              uint8_t *payload, size_t cap, int *found)
{
    uint64_t deadline = rm_now_ms() + 1500u;

    if (found != NULL) {
        *found = 0;
    }
    for (;;) {
        size_t off = 0u;

        while (off < fx->ipc.len) {
            rm_proto_frame_t frame;
            size_t consumed = 0u;

            if (fx->ipc.data[off] != RM_PROTO_SOF) {
                off++;
                continue;
            }
            if (rm_proto_frame_decode(fx->ipc.data + off,
                                      fx->ipc.len - off, &frame,
                                      &consumed) != RM_OK ||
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
                memmove(fx->ipc.data, fx->ipc.data + off + consumed,
                        fx->ipc.len - off - consumed);
                fx->ipc.len -= off + consumed;
                if (found != NULL) {
                    *found = 1;
                }
                return copy;
            }
            off += consumed;
        }
        if (off > 0u) {
            memmove(fx->ipc.data, fx->ipc.data + off,
                    fx->ipc.len - off);
            fx->ipc.len -= off;
        }
        if (rm_now_ms() >= deadline) {
            return 0u;
        }
        {
            uint8_t tmp[4096];
            size_t got = rm_hal_mock_ipc_take_server(fx->hal, tmp,
                                                     sizeof(tmp));

            if (got > 0u && fx->ipc.len + got <= sizeof(fx->ipc.data)) {
                memcpy(fx->ipc.data + fx->ipc.len, tmp, got);
                fx->ipc.len += got;
            }
        }
        rm_sleep_ms(1u);
    }
}

static void mon_fixture_deinit(mon_fixture_t *fx)
{
    char backup[136];

    if (fx->mm != NULL) {
        rm_module_mon_destroy(fx->mm);
    }
    if (fx->mon != NULL) {
        rm_game_mon_destroy(fx->mon);
    }
    if (fx->ps != NULL) {
        rm_power_shooter_destroy(fx->ps);
    }
    if (fx->engine != NULL) {
        (void)rm_proto_engine_stop(fx->engine);
        rm_proto_engine_destroy(fx->engine);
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
    if (fx->hal != NULL) {
        rm_hal_destroy(fx->hal);
    }
    (void)snprintf(backup, sizeof(backup), "%s~", fx->param);
    (void)unlink(backup);
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)rmdir(fx->dir);
}

static void mon_fx_publish(mon_fixture_t *fx, uint32_t topic,
                           const void *payload, size_t len)
{
    TEST_ASSERT(rm_event_bus_publish(fx->bus, topic, payload, len) > 0u);
}

static void mon_fx_pump_udp(mon_fixture_t *fx)
{
    uint8_t tmp[4096];
    size_t got;

    got = rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER, tmp,
                                    sizeof(tmp));
    if (got > 0u && fx->udp.len + got <= sizeof(fx->udp.data)) {
        memcpy(fx->udp.data + fx->udp.len, tmp, got);
        fx->udp.len += got;
    }
}

static size_t mon_fx_read_udp(mon_fixture_t *fx, uint16_t cmd,
                              uint8_t *payload, size_t cap, int *found)
{
    uint64_t deadline = rm_now_ms() + 1500u;

    if (found != NULL) {
        *found = 0;
    }
    for (;;) {
        size_t off = 0u;

        while (off < fx->udp.len) {
            rm_proto_frame_t frame;
            size_t consumed = 0u;

            if (fx->udp.data[off] != RM_PROTO_SOF) {
                off++;
                continue;
            }
            if (rm_proto_frame_decode(fx->udp.data + off,
                                      fx->udp.len - off, &frame,
                                      &consumed) != RM_OK ||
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
                memmove(fx->udp.data, fx->udp.data + off + consumed,
                        fx->udp.len - off - consumed);
                fx->udp.len -= off + consumed;
                if (found != NULL) {
                    *found = 1;
                }
                return copy;
            }
            off += consumed;
        }
        if (off > 0u) {
            memmove(fx->udp.data, fx->udp.data + off,
                    fx->udp.len - off);
            fx->udp.len -= off;
        }
        if (rm_now_ms() >= deadline) {
            return 0u;
        }
        mon_fx_pump_udp(fx);
        rm_sleep_ms(1u);
    }
}

static void mon_fx_take_udp(mon_fixture_t *fx)
{
    uint8_t tmp[4096];

    while (rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER, tmp,
                                     sizeof(tmp)) > 0u) {
    }
}

/* ------------------------------------------------------------------ */
/* Cold boot discovery, 0x0020 login, MAC suffix, pose telemetry       */
/* ------------------------------------------------------------------ */

static void test_cold_boot_and_telemetry(void)
{
    mon_fixture_t fx;
    static const uint8_t mac[6] = {0x11u, 0x22u, 0x33u, 0x44u, 0x55u,
                                   0x66u};
    static const uint8_t mac_suffix[4] = {0x33u, 0x44u, 0x55u, 0x66u};
    uint8_t frame[0x15a];
    uint8_t payload[0x100];
    uint8_t wire[12];
    uint8_t tele[RM_GAME_MON_TELEMETRY_SIZE];
    size_t got;
    int found = 0;

    TEST_ASSERT_EQ_INT(mon_fixture_init(&fx), 0);
    rm_hal_mock_wifi_set_mac(fx.hal, mac);

    /* Golden cold boot: no valid config and no server online. */
    TEST_ASSERT(!rm_robot_cfg_get_valid(fx.rc));
    TEST_ASSERT_EQ_INT(rm_game_state_module_is_online(fx.gs, 0x20u), 0);

    (void)rm_game_mon_step(fx.mon, 10000u);
    memset(&payload, 0, sizeof(payload));
    mon_fx_take_udp(&fx);
    /* Wi-Fi not associated: neither 0x0020 nor 0x0022/0x0001 go out. */
    (void)mon_fx_read_udp(&fx, 0x0020u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 0);

    /* cur SSID type set but setup type zero => predicate stays false. */
    fx.wifi_cur = 5;
    fx.wifi_setup = 0;
    (void)rm_game_mon_step(fx.mon, 11000u);
    (void)mon_fx_read_udp(&fx, 0x0020u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 0);

    /* Both types non-zero: golden 0x0020 login report with MAC bytes 2..5. */
    fx.wifi_setup = 1;
    (void)rm_game_mon_step(fx.mon, 12000u);
    got = mon_fx_read_udp(&fx, 0x0020u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 8u);
    TEST_ASSERT_MEM_EQ(payload, mac_suffix, 4u);

    /* First heartbeat is accepted (sender module 0x80). */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[8] = 0x80u;
    mon_fx_publish(&fx, RM_CMD_WILDCARD, frame, 0x12u);
    (void)rm_game_mon_step(fx.mon, 12001u);
    TEST_ASSERT_EQ_U64(rm_game_mon_last_heartbeat(fx.mon), 12001u);
    TEST_ASSERT_EQ_INT(rm_game_state_module_is_online(fx.gs, 0x20u), 0);
    mon_fx_take_udp(&fx);
    (void)rm_game_mon_step(fx.mon, 12002u);
    (void)mon_fx_read_udp(&fx, 0x0022u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 0);

    /* Server confirmation: a 0x1500 status from sender module 0x80. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[8] = 0x80u;
    frame[9] = 0u;
    mon_fx_publish(&fx, RM_CMD_ENV_HEARTBEAT, frame, 0x12u);
    (void)rm_module_mon_step(fx.mm, 12003u);
    TEST_ASSERT_EQ_INT(rm_game_state_module_is_online(fx.gs, 0x20u), 1);

    mon_fx_take_udp(&fx);
    (void)rm_game_mon_step(fx.mon, 13000u);
    got = mon_fx_read_udp(&fx, 0x0022u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 12u);
    TEST_ASSERT(rm_game_mon_cfg_query_count(fx.mon) >= 1u);
    /* Still no telemetry before the first valid config commit. */
    (void)mon_fx_read_udp(&fx, 0x0001u, tele, sizeof(tele), &found);
    TEST_ASSERT_EQ_INT(found, 0);

    /* Two distinct pose rows: slot 0 = (1,2,3), slot 1 = (10,20,30). */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 0u;
    rm_put_le_f32(wire, 1.0f);
    rm_put_le_f32(wire + 4u, 2.0f);
    rm_put_le_f32(wire + 8u, 3.0f);
    memcpy(frame + 0x0fu, wire, 12u);
    mon_fx_publish(&fx, RM_CMD_ROBOT_POSE, frame, 0x1du);
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 1u;
    rm_put_le_f32(wire, 10.0f);
    rm_put_le_f32(wire + 4u, 20.0f);
    rm_put_le_f32(wire + 8u, 30.0f);
    memcpy(frame + 0x0fu, wire, 12u);
    mon_fx_publish(&fx, RM_CMD_ROBOT_POSE, frame, 0x1du);

    /* First valid 0x0023 commit. */
    build_cfg_update(fx.rc, frame);
    mon_fx_publish(&fx, RM_CMD_CFG_TAB, frame, 0x15au);
    mon_fx_take_udp(&fx);
    (void)rm_game_mon_step(fx.mon, 13100u);
    TEST_ASSERT(rm_robot_cfg_get_valid(fx.rc));
    got = mon_fx_read_udp(&fx, 0x0001u, tele, sizeof(tele), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, RM_GAME_MON_TELEMETRY_SIZE);
    /* 0x0001 offsets 35..38 carry MAC bytes 2..5. */
    TEST_ASSERT_MEM_EQ(tele + 35u, mac_suffix, 4u);
    /* Module 0x0C offline: row 0 packed bytes and raw X. */
    TEST_ASSERT_MEM_EQ(tele + 39u, "\x02\x00\x03\x00\x01\x00", 6u);
    TEST_ASSERT_MEM_EQ(tele + 94u, "\x00\x00\x80\x3f", 4u);

    /* Module 0x0C online: telemetry reads row 1 instead. */
    rm_game_state_module_online_add(fx.gs, 0x0cu);
    (void)rm_game_mon_step(fx.mon, 13200u);
    got = mon_fx_read_udp(&fx, 0x0001u, tele, sizeof(tele), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, RM_GAME_MON_TELEMETRY_SIZE);
    TEST_ASSERT_MEM_EQ(tele + 39u, "\x14\x00\x1e\x00\x0a\x00", 6u);
    TEST_ASSERT_MEM_EQ(tele + 94u, "\x00\x00\x20\x41", 4u);
    mon_fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* 0x0002 / 0x0023 / 0x0085 hooks and kick-out subscriptions           */
/* ------------------------------------------------------------------ */

static void test_side_effect_hooks(void)
{
    mon_fixture_t fx;
    uint8_t frame[0x15a];
    uint8_t payload[0x40];
    size_t got;
    int found = 0;

    TEST_ASSERT_EQ_INT(mon_fixture_init(&fx), 0);
    TEST_ASSERT_EQ_INT(rm_module_mon_topic_attached(fx.mm, RM_CMD_GAME_STATUS),
                       1);
    TEST_ASSERT_EQ_INT(
        rm_module_mon_topic_attached(fx.mm, RM_EVT_IR_COMMAND), 1);

    /* 0x0002 command 5 => light_manager_set_revive_progress(param). */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    rm_put_le16(frame + 0x0fu, 5u);
    rm_put_le16(frame + 0x11u, 50u);
    mon_fx_publish(&fx, RM_CMD_GAME_CONTROL, frame, 0x15u);
    (void)rm_game_mon_step(fx.mon, 1000u);
    TEST_ASSERT_EQ_INT(fx.revive_count, 1);
    TEST_ASSERT_EQ_INT(fx.revive_value, 50);

    /* A successful 0x0023 commit calls armor_reset_cfg(). */
    build_cfg_update(fx.rc, frame);
    mon_fx_publish(&fx, RM_CMD_CFG_TAB, frame, 0x15au);
    (void)rm_game_mon_step(fx.mon, 1100u);
    TEST_ASSERT(rm_robot_cfg_get_valid(fx.rc));
    TEST_ASSERT_EQ_INT(fx.armor_reset_count, 1);

    /* 0x0085 paints the update screen and still sends the v0 0x008F. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    mon_fx_publish(&fx, RM_CMD_APP_UPDATE_MODE, frame, 0x11u);
    mon_fx_take_udp(&fx);
    (void)rm_game_mon_step(fx.mon, 1200u);
    TEST_ASSERT_EQ_INT(fx.update_count, 1);
    got = mon_fx_read_ipc(&fx, 0x008fu, payload, sizeof(payload), &found);
    if (found == 0) {
        got = mon_fx_read_udp(&fx, 0x008fu, payload, sizeof(payload),
                              &found);
    }
    if (found == 0) {
        got = mon_fx_read_serial(&fx, 0x008fu, payload, sizeof(payload),
                                 &found);
    }
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 0u);

    /* Kick-out entry drops 0x1600 + IR command and re-evaluates camera. */
    rm_sysparam_set_fun_en(fx.sp, 1u, 1u);
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    rm_put_le16(frame + 0x0fu, 6u);
    rm_put_le16(frame + 0x11u, 1u); /* 1 s timeout */
    mon_fx_publish(&fx, RM_CMD_GAME_CONTROL, frame, 0x15u);
    (void)rm_game_mon_step(fx.mon, 1400u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_area(fx.gs), 8);
    TEST_ASSERT_EQ_INT(rm_module_mon_kick_out_active(fx.mm), 1);
    TEST_ASSERT_EQ_INT(rm_module_mon_topic_attached(fx.mm, RM_CMD_GAME_STATUS),
                       0);
    TEST_ASSERT_EQ_INT(
        rm_module_mon_topic_attached(fx.mm, RM_EVT_IR_COMMAND), 0);
    TEST_ASSERT_EQ_INT(fx.camera_count, 1);

    /* Timeout leaves kick-out and restores both subscriptions. */
    (void)rm_game_mon_step(fx.mon, 2401u);
    TEST_ASSERT_EQ_INT(rm_module_mon_kick_out_active(fx.mm), 0);
    TEST_ASSERT_EQ_INT(rm_module_mon_topic_attached(fx.mm, RM_CMD_GAME_STATUS),
                       1);
    TEST_ASSERT_EQ_INT(
        rm_module_mon_topic_attached(fx.mm, RM_EVT_IR_COMMAND), 1);
    /* Leaving to area 0 does not re-evaluate the camera channel. */
    TEST_ASSERT_EQ_INT(fx.camera_count, 1);
    mon_fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Housekeeping: USB latch, NTP 1 s cadence, iw event diagnostics      */
/* ------------------------------------------------------------------ */

typedef struct hk_fixture {
    char dir[64];
    char param[128];
    char loader[128];
    rm_hal_t *hal;
    rm_proto_engine_t *engine;
    rm_sysparam_t *sp;
    rm_housekeep_t *hk;
} hk_fixture_t;

static int hk_fixture_init(hk_fixture_t *fx)
{
    rm_sysparam_cfg_t scfg;
    rm_proto_engine_cfg_t ecfg;
    rm_housekeep_cfg_t hcfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_b2hk_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    write_loader_param(fx->loader);
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = fx->param;
    scfg.loader_param_path = fx->loader;
    fx->sp = rm_sysparam_create(&scfg);
    if (fx->sp == NULL) {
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
    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.hal = fx->hal;
    hcfg.engine = fx->engine;
    hcfg.sysparam = fx->sp;
    hcfg.skip_iwinfo = 1;
    hcfg.skip_ntp = 0;
    fx->hk = rm_housekeep_create(&hcfg);
    return fx->hk != NULL ? 0 : -1;
}

static void hk_fixture_deinit(hk_fixture_t *fx)
{
    char backup[136];

    if (fx->hk != NULL) {
        rm_housekeep_destroy(fx->hk);
    }
    if (fx->engine != NULL) {
        rm_proto_engine_destroy(fx->engine);
    }
    if (fx->hal != NULL) {
        rm_hal_destroy(fx->hal);
    }
    if (fx->sp != NULL) {
        rm_sysparam_destroy(fx->sp);
    }
    (void)snprintf(backup, sizeof(backup), "%s~", fx->param);
    (void)unlink(backup);
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)rmdir(fx->dir);
}

static void test_housekeep_usb_ntp_events(void)
{
    hk_fixture_t fx;
    unsigned i;
    uint32_t baseline;

    TEST_ASSERT_EQ_INT(hk_fixture_init(&fx), 0);

    /*
     * NTP monitor cadence is one second: with the mock process stopped,
     * the 11 s grace must not expire during 10.9 s of 100 ms ticks.
     */
    rm_housekeep_ntp_init(fx.hk);
    rm_hal_mock_ntp_set_running(fx.hal, 0);
    baseline = rm_housekeep_ntp_restarts(fx.hk);
    for (i = 0u; i < 109u; i++) {
        (void)rm_housekeep_step(fx.hk, 1000u + i * 100u);
    }
    TEST_ASSERT_EQ_U64(rm_housekeep_ntp_restarts(fx.hk), baseline);
    for (i = 109u; i < 130u; i++) {
        (void)rm_housekeep_step(fx.hk, 1000u + i * 100u);
    }
    TEST_ASSERT(rm_housekeep_ntp_restarts(fx.hk) > baseline);

    /*
     * USB latch: >= high latches one pending flag, staying high keeps it,
     * dropping below the low mark releases it.
     */
    rm_hal_mock_usb_set_pool_count(fx.hal, RM_CFG_USB_POOL_HIGH + 4);
    rm_housekeep_usb_tick(fx.hk);
    TEST_ASSERT_EQ_INT(
        rm_proto_engine_usb_reset_pending(fx.engine), 1);
    TEST_ASSERT_EQ_INT(rm_housekeep_usb_latched(fx.hk), 1);
    rm_housekeep_usb_tick(fx.hk);
    TEST_ASSERT_EQ_INT(
        rm_proto_engine_usb_reset_pending(fx.engine), 1);
    rm_hal_mock_usb_set_pool_count(fx.hal, 0);
    rm_housekeep_usb_tick(fx.hk);
    /* Low water releases only the local latch; transport_mux still owns
     * the pending flag until a successful reopen clears it. */
    TEST_ASSERT_EQ_INT(rm_housekeep_usb_latched(fx.hk), 0);
    TEST_ASSERT_EQ_INT(
        rm_proto_engine_usb_reset_pending(fx.engine), 1);
    rm_proto_engine_set_usb_reset_pending(fx.engine, 0);

    /*
     * P1-6: the golden latch is strict -- count 34 (the high mark itself)
     * does nothing; 35 latches; 35 stays latched; 34 releases.
     */
    rm_hal_mock_usb_set_pool_count(fx.hal, RM_CFG_USB_POOL_HIGH);
    rm_housekeep_usb_tick(fx.hk);
    TEST_ASSERT_EQ_INT(rm_housekeep_usb_latched(fx.hk), 0);
    TEST_ASSERT_EQ_INT(
        rm_proto_engine_usb_reset_pending(fx.engine), 0);
    rm_hal_mock_usb_set_pool_count(fx.hal, RM_CFG_USB_POOL_HIGH + 1);
    rm_housekeep_usb_tick(fx.hk);
    TEST_ASSERT_EQ_INT(rm_housekeep_usb_latched(fx.hk), 1);
    TEST_ASSERT_EQ_INT(
        rm_proto_engine_usb_reset_pending(fx.engine), 1);
    rm_housekeep_usb_tick(fx.hk);
    TEST_ASSERT_EQ_INT(rm_housekeep_usb_latched(fx.hk), 1);
    /* Release is strictly below 35. */
    rm_hal_mock_usb_set_pool_count(fx.hal, RM_CFG_USB_POOL_HIGH);
    rm_housekeep_usb_tick(fx.hk);
    TEST_ASSERT_EQ_INT(rm_housekeep_usb_latched(fx.hk), 0);
    rm_proto_engine_set_usb_reset_pending(fx.engine, 0);

    /* iw event diagnostics: reason/status codes are retained. */
    TEST_ASSERT_EQ_INT(fx.hal->ops->wifi_event_start(fx.hal), RM_OK);
    rm_hal_mock_wifi_event_inject(
        fx.hal, "wlan0: deauthenticated (Reason: 15)");
    rm_hal_mock_wifi_event_inject(fx.hal,
                                  "wlan0: associated (status=0)");
    (void)rm_housekeep_step(fx.hk, 20000u);
    TEST_ASSERT_EQ_U64(rm_housekeep_wifi_event_reason(fx.hk), 15u);
    TEST_ASSERT_EQ_U64(rm_housekeep_wifi_event_status(fx.hk), 0u);
    TEST_ASSERT_EQ_U64(rm_housekeep_wifi_event_reason_count(fx.hk), 1u);
    TEST_ASSERT_EQ_U64(rm_housekeep_wifi_event_status_count(fx.hk), 1u);

    /*
     * P1-7: the 1 s NTP monitor deadline is phase-preserving.  A late
     * tick advances the previous deadline by exactly 1000 ms instead of
     * re-phasing it from the late arrival.
     */
    rm_housekeep_ntp_init(fx.hk);
    TEST_ASSERT_EQ_U64(rm_housekeep_ntp_next_ms(fx.hk), 0u);
    (void)rm_housekeep_step(fx.hk, 50000u);
    TEST_ASSERT_EQ_U64(rm_housekeep_ntp_next_ms(fx.hk), 51000u);
    (void)rm_housekeep_step(fx.hk, 51500u); /* 500 ms late */
    TEST_ASSERT_EQ_U64(rm_housekeep_ntp_next_ms(fx.hk), 52000u);

    /*
     * P2-2: whole-period advance from the old deadline keeps the grid.
     * A 2000 ms deadline serviced at 3250 schedules 4000, not 4250.
     */
    rm_housekeep_ntp_init(fx.hk);
    (void)rm_housekeep_step(fx.hk, 2000u);
    TEST_ASSERT_EQ_U64(rm_housekeep_ntp_next_ms(fx.hk), 3000u);
    (void)rm_housekeep_step(fx.hk, 3250u);
    TEST_ASSERT_EQ_U64(rm_housekeep_ntp_next_ms(fx.hk), 4000u);
    (void)rm_housekeep_step(fx.hk, 4250u);
    TEST_ASSERT_EQ_U64(rm_housekeep_ntp_next_ms(fx.hk), 5000u);

    /* P1-7: a failed initial ntp_start is retried on the next 1 s tick. */
    rm_hal_mock_ntp_set_start_fail(fx.hal, 1);
    rm_housekeep_ntp_init(fx.hk);
    TEST_ASSERT_EQ_INT(rm_housekeep_ntp_running(fx.hk), 0);
    (void)rm_housekeep_step(fx.hk, 60000u);
    TEST_ASSERT_EQ_INT(rm_housekeep_ntp_running(fx.hk), 0);
    rm_hal_mock_ntp_set_start_fail(fx.hal, 0);
    (void)rm_housekeep_step(fx.hk, 61000u);
    TEST_ASSERT_EQ_INT(rm_housekeep_ntp_running(fx.hk), 1);

    hk_fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Supervisor wiring: country code, coredump, remote log, developer    */
/* ------------------------------------------------------------------ */

typedef struct appx_fixture {
    char dir[64];
    char param[128];
    char loader[128];
    char cpuid[160];
    rm_app_t *app;
    b2_stream_t serial;
} appx_fixture_t;

static int appx_fixture_init(appx_fixture_t *fx)
{
    rm_app_cfg_t cfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_b2app_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    (void)snprintf(fx->cpuid, sizeof(fx->cpuid), "%s/armor_cpuid", fx->dir);
    write_loader_param(fx->loader);
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = fx->param;
    cfg.loader_param_path = fx->loader;
    cfg.errno_csv_path = NULL;
    cfg.cpuid_path = fx->cpuid;
    cfg.module_type = 1u;
    cfg.game_area = 0;
    cfg.skip_ntp = 1;
    cfg.skip_iwinfo = 1;
    cfg.no_threads = 1;
    fx->app = rm_app_create_with(&cfg);
    if (fx->app == NULL) {
        return -1;
    }
    if (rm_proto_engine_start(rm_app_engine(fx->app)) != RM_OK) {
        return -1;
    }
    b2_drain(rm_app_hal(fx->app), 0, &fx->serial);
    return 0;
}

static void appx_fixture_deinit(appx_fixture_t *fx)
{
    char backup[136];

    if (fx->app != NULL) {
        /* The fixture starts the engine directly; stop it before the
         * supervisor tears the link-policy owners down. */
        (void)rm_proto_engine_stop(rm_app_engine(fx->app));
        rm_app_destroy(fx->app);
    }
    (void)snprintf(backup, sizeof(backup), "%s~", fx->param);
    (void)unlink(backup);
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)unlink(fx->cpuid);
    (void)rmdir(fx->dir);
}

static void appx_publish(appx_fixture_t *fx, uint32_t topic,
                         const void *payload, size_t len)
{
    TEST_ASSERT(rm_event_bus_publish(rm_app_bus(fx->app), topic, payload,
                                     len) > 0u);
}

static size_t appx_read_cmd(appx_fixture_t *fx, uint16_t cmd,
                            uint8_t *payload, size_t cap, int *found)
{
    return b2_wait_cmd(rm_app_hal(fx->app), 0, &fx->serial, cmd, payload,
                       cap, 1500u, found);
}

static int g_b2_local_log_calls;
static rm_log_level_t g_b2_local_log_level;
static char g_b2_local_log_line[512];

static void b2_capture_log_sink(void *ctx, rm_log_level_t level,
                                const char *line, size_t len)
{
    size_t copy;

    (void)ctx;
    g_b2_local_log_calls++;
    g_b2_local_log_level = level;
    copy = len < sizeof(g_b2_local_log_line) - 1u
               ? len
               : sizeof(g_b2_local_log_line) - 1u;
    memcpy(g_b2_local_log_line, line, copy);
    g_b2_local_log_line[copy] = '\0';
}

static void test_supervisor_country_coredump_log(void)
{
    appx_fixture_t fx;
    rm_hal_t *hal;
    uint8_t frame[0x20];
    uint8_t cmd_frame[0x40];
    uint8_t payload[0x40];
    size_t got;
    int found = 0;

    TEST_ASSERT_EQ_INT(appx_fixture_init(&fx), 0);
    hal = rm_app_hal(fx.app);

    /* Country get: LE reply from the wired HAL provider. */
    rm_hal_mock_env_inject(hal, "country_code", "388");
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[8] = 5u;
    appx_publish(&fx, RM_CMD_GET_COUNTRY_CODE, frame, 0x15u);
    (void)rm_module_mon_step(rm_app_module_mon(fx.app), 1000u);
    got = appx_read_cmd(&fx, 0x1407u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 4u);
    TEST_ASSERT_MEM_EQ(payload, "\x84\x01\x00\x00", 4u);

    /*
     * Country set: LE request, successful env apply + read-back.  Golden
     * 0x1406 never reloads the Wi-Fi radio inside the reply callback.
     */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[8] = 5u;
    rm_put_le32(frame + 15u, 0x184u);
    appx_publish(&fx, RM_CMD_SET_COUNTRY_CODE, frame, 0x15u);
    (void)rm_module_mon_step(rm_app_module_mon(fx.app), 1100u);
    got = appx_read_cmd(&fx, 0x1406u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 1u);
    TEST_ASSERT_EQ_INT(payload[0], 0);
    TEST_ASSERT_EQ_U64(rm_hal_mock_country_switch_count(hal), 0u);
    TEST_ASSERT_EQ_INT(hal->ops->sys_get_country_code(hal), 0x184u);
    TEST_ASSERT_EQ_INT(rm_hal_sys_get_country_code(hal), 0x184u);

    /* A failed apply is reported as result = 1 and does not switch. */
    rm_hal_mock_country_set_fail(hal, 1);
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[8] = 5u;
    rm_put_le32(frame + 15u, 0x188u);
    appx_publish(&fx, RM_CMD_SET_COUNTRY_CODE, frame, 0x15u);
    (void)rm_module_mon_step(rm_app_module_mon(fx.app), 1200u);
    got = appx_read_cmd(&fx, 0x1406u, payload, sizeof(payload), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 1u);
    TEST_ASSERT_EQ_INT(payload[0], 1);
    TEST_ASSERT_EQ_U64(rm_hal_mock_country_switch_count(hal), 0u);
    rm_hal_mock_country_set_fail(hal, 0);

    /* Coredump persist != 0 updates the sysparam block. */
    TEST_ASSERT_EQ_INT(hal->ops->coredump_enable(hal, 1, 1), RM_OK);
    TEST_ASSERT_EQ_INT(
        rm_sysparam_get_coredump_enable(rm_app_sysparam(fx.app)), 1);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_enable(hal, 0, 0), RM_OK);
    TEST_ASSERT_EQ_INT(
        rm_sysparam_get_coredump_enable(rm_app_sysparam(fx.app)), 1);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_enable(hal, 0, 1), RM_OK);
    TEST_ASSERT_EQ_INT(
        rm_sysparam_get_coredump_enable(rm_app_sysparam(fx.app)), 0);

    /*
     * Production remote log sinks: golden v0 0x002C text frames on role 2
     * and v0 0x002D binary frames on role 3 (receiver 0x82/0x83).
     */
    rm_log_set_level(RM_LOG_DEBUG);
    rm_log_info("batch2 remote %d", 7);
    {
        uint8_t udp_text[256];
        rm_proto_frame_t f;
        size_t text_len;
        size_t consumed = 0u;
        char line[256];
        size_t copy;

        text_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_TEXT,
                                            udp_text,
                                            sizeof(udp_text));
        TEST_ASSERT(text_len > 0u);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(udp_text, text_len, &f,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(f.version, RM_PROTO_VERSION_V0);
        TEST_ASSERT_EQ_U64(f.cmd_id, 0x002cu);
        TEST_ASSERT_EQ_U64(f.receiver_robot_type, 0x82u);
        copy = f.payload_len < sizeof(line) - 1u ? f.payload_len
                                                 : sizeof(line) - 1u;
        memcpy(line, f.payload, copy);
        line[copy] = '\0';
        TEST_ASSERT(strstr(line, "batch2 remote 7") != NULL);
        /* P0-3: golden debug_log_init/debug_log header, not the stdout
         * prefix and not the v2 call site. */
        TEST_ASSERT(strchr(line, ';') != NULL);
        TEST_ASSERT(line[0] != '[');
        TEST_ASSERT(strstr(line, "[I]") == NULL);
        TEST_ASSERT(strncmp(line, "Standard;1;MC02;0;00010001;12000007;2;",
                            strlen("Standard;1;MC02;0;00010001;12000007;"
                                   "2;")) == 0);
        TEST_ASSERT(strstr(line, "batch2 remote 7") ==
                    line + strlen(line) - strlen("batch2 remote 7"));
    }
    /*
     * P0-3 byte-exact golden 0x002C payload:
     *   "%s;%d;%s;%d;%08x;%08x;%d;" + raw message
     * built from the startup debug_log_init() configuration:
     *   module "Standard" (robot type 1), source id 1,
     *   source "MC02", flags 0, arg6 0x00010001,
     *   arg7 = byte-swapped APP version 0x07000012 -> 0x12000007,
     *   severity = 4 (RM_LOG_ERROR).
     * The local-only "[L] uptime " prefix and the v2 file/line/func
     * call-site fields must never be forwarded.
     */
    {
        uint8_t udp_text[256];
        rm_proto_frame_t f;
        size_t text_len;
        size_t consumed = 0u;
        static const char k_want[] =
            "Standard;1;MC02;0;00010001;12000007;4;boom 9";

        rm_log_text_meta(RM_LOG_ERROR, "src/ui.c", 42, "hmi_step",
                         "boom %d", 9);
        text_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_TEXT,
                                            udp_text,
                                            sizeof(udp_text));
        TEST_ASSERT(text_len > 0u);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(udp_text, text_len, &f,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(f.version, RM_PROTO_VERSION_V0);
        TEST_ASSERT_EQ_U64(f.cmd_id, 0x002cu);
        TEST_ASSERT_EQ_U64(f.receiver_robot_type, 0x82u);
        TEST_ASSERT_EQ_U64(f.payload_len, strlen(k_want));
        TEST_ASSERT_MEM_EQ(f.payload, k_want, strlen(k_want));
    }
    rm_log_binary(RM_LOG_INFO, 0x11223344u, "abc", 3u);
    {
        uint8_t udp_bin[256];
        rm_proto_frame_t f;
        size_t bin_len;
        size_t consumed = 0u;

        bin_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_BINARY,
                                            udp_bin,
                                            sizeof(udp_bin));
        TEST_ASSERT(bin_len > 0u);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(udp_bin, bin_len, &f,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(f.version, RM_PROTO_VERSION_V0);
        TEST_ASSERT_EQ_U64(f.cmd_id, 0x002du);
        TEST_ASSERT_EQ_U64(f.receiver_robot_type, 0x83u);
        /*
         * P0-3: golden debug_log_binary() forwards the caller's blob
         * verbatim; the local tag/len/timestamp record header must not
         * appear on the wire.
         */
        TEST_ASSERT_EQ_U64(f.payload_len, 3u);
        TEST_ASSERT_MEM_EQ(f.payload, "abc", 3u);
    }
    {
        static const uint8_t k_blob[7] = {0xdeu, 0xadu, 0xbeu, 0xefu,
                                          0x00u, 0x5au, 0x01u};
        uint8_t udp_bin[256];
        rm_proto_frame_t f;
        size_t bin_len;
        size_t consumed = 0u;

        rm_log_binary(RM_LOG_INFO, 0x55667788u, k_blob, sizeof(k_blob));
        bin_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_BINARY,
                                            udp_bin, sizeof(udp_bin));
        TEST_ASSERT(bin_len > 0u);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(udp_bin, bin_len, &f,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(f.cmd_id, 0x002du);
        TEST_ASSERT_EQ_U64(f.payload_len, sizeof(k_blob));
        TEST_ASSERT_MEM_EQ(f.payload, k_blob, sizeof(k_blob));
    }
    /* Severity filtering: DEBUG is below the INFO threshold. */
    rm_log_set_level(RM_LOG_INFO);
    {
        uint8_t before[256];
        rm_proto_frame_t f;
        size_t before_len;
        size_t consumed = 0u;
        char line[256];
        size_t copy;

        before_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_TEXT,
                                               before, sizeof(before));
        TEST_ASSERT_EQ_U64(before_len, 0u);
        rm_log_debug("filtered debug line");
        rm_log_error("forwarded error line");
        before_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_TEXT,
                                               before, sizeof(before));
        TEST_ASSERT(before_len > 0u);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(before, before_len, &f,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(f.cmd_id, 0x002cu);
        copy = f.payload_len < sizeof(line) - 1u ? f.payload_len
                                                 : sizeof(line) - 1u;
        memcpy(line, f.payload, copy);
        line[copy] = '\0';
        TEST_ASSERT(strstr(line, "forwarded error line") != NULL);
        TEST_ASSERT(strstr(line, "filtered debug line") == NULL);
    }

    /*
     * Golden debug_log() remote threshold (debug_log_severit_set(4)):
     * severity 4 keeps its exact original value on the wire, while
     * severity 5 (FATAL) is suppressed before the 0x002C encode/send.
     * Local sinks are called first and must still see the FATAL line.
     */
    {
        rm_log_sink_t sink;
        uint8_t udp_text[256];
        rm_proto_frame_t f;
        size_t text_len;
        size_t consumed = 0u;
        static const char k_want_sev4[] =
            "Standard;1;MC02;0;00010001;12000007;4;threshold 4";

        /* The severity-filter block above consumed its single frame. */
        TEST_ASSERT_EQ_U64(rm_hal_mock_udp_take_sent(hal,
                                                     RM_UDP_ROLE_LOG_TEXT,
                                                     udp_text,
                                                     sizeof(udp_text)),
                           0u);
        sink.fn = b2_capture_log_sink;
        sink.ctx = NULL;
        TEST_ASSERT_EQ_INT(rm_log_set_sinks(&sink, 1u), RM_OK);
        g_b2_local_log_calls = 0;
        g_b2_local_log_line[0] = '\0';

        /* severity 4 transmits byte-exact golden header with ";4;". */
        rm_log_text_meta(RM_LOG_ERROR, "src/log.c", 42, "emit",
                         "threshold %d", 4);
        TEST_ASSERT_EQ_INT(g_b2_local_log_calls, 1);
        TEST_ASSERT_EQ_INT(g_b2_local_log_level, RM_LOG_ERROR);
        TEST_ASSERT(strstr(g_b2_local_log_line, "threshold 4") != NULL);
        text_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_TEXT,
                                            udp_text, sizeof(udp_text));
        TEST_ASSERT(text_len > 0u);
        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(udp_text, text_len, &f,
                                                 &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(f.cmd_id, 0x002cu);
        TEST_ASSERT_EQ_U64(f.receiver_robot_type, 0x82u);
        TEST_ASSERT_EQ_U64(f.payload_len, strlen(k_want_sev4));
        TEST_ASSERT_MEM_EQ(f.payload, k_want_sev4, strlen(k_want_sev4));

        /* severity 5 logs locally but emits zero remote 0x002C frames. */
        g_b2_local_log_calls = 0;
        g_b2_local_log_line[0] = '\0';
        rm_log_text_meta(RM_LOG_FATAL, "src/log.c", 43, "emit", "fatal %d",
                         5);
        TEST_ASSERT_EQ_INT(g_b2_local_log_calls, 1);
        TEST_ASSERT_EQ_INT(g_b2_local_log_level, RM_LOG_FATAL);
        TEST_ASSERT(strstr(g_b2_local_log_line, "fatal 5") != NULL);
        text_len = rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_TEXT,
                                            udp_text, sizeof(udp_text));
        TEST_ASSERT_EQ_U64(text_len, 0u);

        rm_log_clear_sinks();
    }

    /*
     * P1-2: 0x1414[11] OLED fill runs through the shared HMI OLED guard
     * (late-bound by the supervisor) and reaches the physical panel.
     */
    {
        uint8_t oled_frame[RM_CFG_OLED_FRAME_SIZE];
        unsigned i;
        unsigned all_on = 1u;

        memset(cmd_frame, 0, sizeof(cmd_frame));
        cmd_frame[0] = RM_PROTO_SOF;
        cmd_frame[8] = 5u;
        rm_put_le32(cmd_frame + 15u, 11u); /* sub-command 11 */
        cmd_frame[15u + 4u] = 1u;          /* fill 0xff */
        appx_publish(&fx, RM_CMD_SERVER_TEST, cmd_frame, 0x3du);
        (void)rm_linktest_step(rm_app_linktest(fx.app), 2000u);
        rm_hal_mock_oled_get_fb(hal, oled_frame);
        for (i = 0u; i < sizeof(oled_frame); i++) {
            if (oled_frame[i] != 0xffu) {
                all_on = 0u;
                break;
            }
        }
        TEST_ASSERT(all_on != 0u);
    }
    appx_fixture_deinit(&fx);
}

static void test_supervisor_developer_camera_update_screen(void)
{
    appx_fixture_t fx;
    rm_app_t *app;
    uint8_t frame[0x40];
    uint32_t code = 11u;

    TEST_ASSERT_EQ_INT(appx_fixture_init(&fx), 0);
    app = fx.app;

    /* IR developer "code 11" unhides the HMI developer menu. */
    TEST_ASSERT_EQ_INT(
        rm_ui_pages_developer_option_enabled(
            rm_hmi_pages(rm_app_hmi(app))),
        0);
    appx_publish(&fx, RM_EVT_IR_COMMAND, &code, sizeof(code));
    (void)rm_module_mon_step(rm_app_module_mon(app), 1000u);
    TEST_ASSERT_EQ_INT(
        rm_ui_pages_developer_option_enabled(
            rm_hmi_pages(rm_app_hmi(app))),
        1);

    /*
     * Work-mode transition re-evaluates the camera channel through the
     * supervisor's camera_update hook (fun_en(1) set, robot id 6 => 0x0b).
     */
    rm_sysparam_set_robot_id(rm_app_sysparam(app), 6u);
    rm_sysparam_set_fun_en(rm_app_sysparam(app), 1u, 1u);
    rm_game_prepare_work_mode(rm_app_game_ctx(app), 1u);
    TEST_ASSERT_EQ_INT(
        rm_camera_get_setted_channel(rm_app_camera(app)), 0x0bu);

    /* 0x0085 update screen: stopped refresh + painted "Updating..." tip. */
    TEST_ASSERT_EQ_INT(rm_hmi_start(rm_app_hmi(app)), RM_OK);
    rm_hmi_show_update_screen(rm_app_hmi(app));
    {
        rm_canvas_t *canvas = rm_hmi_canvas(rm_app_hmi(app));
        const uint8_t *fb = rm_canvas_data(canvas);
        size_t i;
        unsigned ones = 0u;

        TEST_ASSERT_EQ_INT(rm_canvas_refresh_stopped(canvas), 1);
        for (i = 0u; i < RM_UI_FB_SIZE; i++) {
            uint8_t byte = fb[i];
            while (byte != 0u) {
                ones += (unsigned)(byte & 1u);
                byte >>= 1;
            }
        }
        TEST_ASSERT(ones > 0u);
    }
    rm_hmi_stop(rm_app_hmi(app));

    /* The v0 0x008F reply still goes out through game_mon. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    appx_publish(&fx, RM_CMD_APP_UPDATE_MODE, frame, 0x11u);
    (void)rm_game_mon_step(rm_app_game_mon(app), 1200u);
    appx_fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Student 0x0202 shared scratch image                                 */
/* ------------------------------------------------------------------ */

typedef struct stu_fixture {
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
    rm_student_if_t *stu;
    b2_stream_t serial;
} stu_fixture_t;

static int stu_fixture_init(stu_fixture_t *fx)
{
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_power_shooter_cfg_t pcfg;
    rm_proto_engine_cfg_t ecfg;
    rm_student_if_cfg_t stcfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_b2stu_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    write_loader_param(fx->loader);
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
    if (fx->rc == NULL || fx->gs == NULL) {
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
    if (rm_proto_engine_start(fx->engine) != RM_OK) {
        return -1;
    }
    memset(&stcfg, 0, sizeof(stcfg));
    stcfg.bus = fx->bus;
    stcfg.engine = fx->engine;
    stcfg.game_state = fx->gs;
    stcfg.power = fx->ps;
    stcfg.sysparam = fx->sp;
    stcfg.robot_cfg = fx->rc;
    fx->stu = rm_student_if_create(&stcfg);
    if (fx->stu == NULL) {
        return -1;
    }
    b2_drain(fx->hal, 0, &fx->serial);
    return 0;
}

static void stu_fixture_deinit(stu_fixture_t *fx)
{
    char backup[136];

    if (fx->stu != NULL) {
        rm_student_if_destroy(fx->stu);
    }
    if (fx->ps != NULL) {
        rm_power_shooter_destroy(fx->ps);
    }
    if (fx->engine != NULL) {
        (void)rm_proto_engine_stop(fx->engine);
        rm_proto_engine_destroy(fx->engine);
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
    if (fx->hal != NULL) {
        rm_hal_destroy(fx->hal);
    }
    (void)snprintf(backup, sizeof(backup), "%s~", fx->param);
    (void)unlink(backup);
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)rmdir(fx->dir);
}

/* Wait for one 0x1801 message payload (msg id prefix + body). */
static size_t stu_wait_msg(stu_fixture_t *fx, uint16_t msg_id,
                           uint8_t *payload, size_t cap, int *found)
{
    uint8_t data[0x200];
    size_t got = b2_wait_cmd(fx->hal, 0, &fx->serial, 0x1801u, data,
                             sizeof(data), 1500u, found);

    if (found != NULL) {
        *found = 0;
    }
    if (got < 2u || rm_get_be16(data) != msg_id) {
        return 0u;
    }
    got -= 2u;
    if (got > cap) {
        got = cap;
    }
    if (payload != NULL) {
        memcpy(payload, data + 2u, got);
    }
    if (found != NULL) {
        *found = 1;
    }
    return got;
}

static void test_student_0202_shared_scratch(void)
{
    stu_fixture_t fx;
    uint8_t frame[0x25];
    uint8_t msg[0x40];
    uint8_t built[0x1b];
    size_t got;
    int found = 0;

    TEST_ASSERT_EQ_INT(stu_fixture_init(&fx), 0);
    rm_game_state_set_module_in_use(fx.gs, 2u, 0x3u);

    /* Loop 1: no 0x0202 (toggle starts true). */
    (void)rm_student_if_step(fx.stu, 0u);
    /* Loop 2: 0x0202 from the zero scratch image. */
    (void)rm_student_if_step(fx.stu, 10u);
    got = stu_wait_msg(&fx, 0x0202u, msg, sizeof(msg), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 0x10u);
    TEST_ASSERT_MEM_EQ(msg, "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00",
                       10u);

    /* UWB 0x1700 last-value fetch feeds the shared scratch image. */
    {
        unsigned i;

        for (i = 0u; i < 0x25u; i++) {
            frame[i] = (uint8_t)(0x80u + i);
        }
    }
    frame[0] = 0x5au;
    frame[1] = 0x25u;
    frame[8] = 0x80u;
    frame[9] = 0x12u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GAME_START, frame,
                                     sizeof(frame)) > 0u);
    (void)rm_student_if_step(fx.stu, 20u); /* loop 3 */
    (void)rm_student_if_step(fx.stu, 30u); /* loop 4: event -> scratch */
    (void)rm_student_if_step(fx.stu, 40u); /* loop 5 */
    b2_drain_settle(fx.hal, 0, &fx.serial);
    (void)rm_student_if_step(fx.stu, 50u); /* loop 6: 0x0202 residue */
    got = stu_wait_msg(&fx, 0x0202u, msg, sizeof(msg), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 0x10u);
    TEST_ASSERT_MEM_EQ(msg, frame, 10u);

    /* Local 0x0201 build replaces the first ten scratch bytes. */
    (void)rm_student_if_step(fx.stu, 60u);  /* loop 7 */
    (void)rm_student_if_step(fx.stu, 70u);  /* loop 8 */
    (void)rm_student_if_step(fx.stu, 80u);  /* loop 9 */
    (void)rm_student_if_step(fx.stu, 90u);  /* loop 10: 0x0201 build */
    (void)rm_student_if_step(fx.stu, 100u); /* loop 11 */
    b2_drain_settle(fx.hal, 0, &fx.serial);
    (void)rm_student_if_step(fx.stu, 110u); /* loop 12: 0x0202 */
    got = stu_wait_msg(&fx, 0x0202u, msg, sizeof(msg), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 0x10u);
    (void)rm_student_build_0201(fx.stu, built);
    TEST_ASSERT_MEM_EQ(msg, built, 10u);

    /*
     * Offline-mask fetch (every 100 loops) writes the count at byte 0 and
     * the masks at +8/+12 into the same scratch image.
     */
    {
        unsigned i;

        /* loops 13..101 */
        for (i = 12u; i < 101u; i++) {
            (void)rm_student_if_step(fx.stu, 110u + i * 10u);
        }
    }
    b2_drain_settle(fx.hal, 0, &fx.serial);
    /* loop 100 wrote the offline image after the 0x0201 build. */
    (void)rm_student_if_step(fx.stu, 1510u); /* loop 102: 0x0202 */
    got = stu_wait_msg(&fx, 0x0202u, msg, sizeof(msg), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 0x10u);
    TEST_ASSERT_EQ_INT(msg[0], 2); /* two in-use modules are offline */
    TEST_ASSERT_MEM_EQ(msg + 8u, "\x00\x00", 2u);
    /* Bytes 10..15 are the 0x0202 heat fields, not mask residue. */
    TEST_ASSERT_MEM_EQ(msg + 10u, "\x00\x00\x00\x00\x00\x00", 6u);

    /*
     * Power warning writes info_pkt = 0x40 before the 0x0206 send; the
     * next 0x0202 then carries 0x40 in byte 0.
     */
    {
        rm_robot_power_cfg_t power;
        uint8_t data[0x30];

        memset(&power, 0, sizeof(power));
        power.threshold = 100u;
        power.limit = 120u;
        power.level[0] = 0u;
        power.level[1] = 10u;
        power.level[2] = 20u;
        power.level[3] = 10u;
        power.level[4] = 40u;
        power.level[5] = 20u;
        rm_power_mgr_calc_init(fx.ps, &power);
        memset(data, 0, sizeof(data));
        rm_put_le_f32(data + 8u, 150.0f);  /* channel 0 power */
        rm_put_le_f32(data + 12u, 0.0f);   /* no power buffer */
        rm_power_mgr_data_update(fx.ps, data);
        (void)rm_power_mgr_calc_update(fx.ps);
    }
    {
        unsigned i;

        for (i = 103u; i <= 110u; i++) {
            (void)rm_student_if_step(fx.stu, 1500u + i * 10u);
        }
    }
    b2_drain_settle(fx.hal, 0, &fx.serial);
    (void)rm_student_if_step(fx.stu, 2700u); /* loop 111 */
    (void)rm_student_if_step(fx.stu, 2710u); /* loop 112: 0x0202 */
    got = stu_wait_msg(&fx, 0x0202u, msg, sizeof(msg), &found);
    TEST_ASSERT_EQ_INT(found, 1);
    TEST_ASSERT_EQ_U64(got, 0x10u);
    TEST_ASSERT_EQ_INT(msg[0], 0x40);
    TEST_ASSERT_MEM_EQ(msg + 1u, "\x00\x00\x00", 3u);
    stu_fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_cold_boot_and_telemetry);
    RUN_TEST(test_side_effect_hooks);
    RUN_TEST(test_housekeep_usb_ntp_events);
    RUN_TEST(test_supervisor_country_coredump_log);
    RUN_TEST(test_supervisor_developer_camera_update_screen);
    RUN_TEST(test_student_0202_shared_scratch);
    return rm_test_summary("test_fix_batch2");
}
