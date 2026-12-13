/*
 * RM MC02 v2 - event-driven game monitor + HP engine integration test.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

#include "../../src/proto/proto_internal.h"

#include "rm/api/api_mode.h"
#include "rm/core/endian.h"
#include "rm/core/event_bus.h"
#include "rm/core/kvstore.h"
#include "rm/crypto/crc.h"
#include "rm/domain/game_mon.h"
#include "rm/domain/game_state.h"
#include "rm/domain/hp_engine.h"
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
    rm_game_mon_t *mon;
    rm_hp_engine_t *hp;
    int wifi_connected;
    unsigned game_area_entries;
    int kick_out_detached;
} fixture_t;

static int fixture_wifi_connected(void *user)
{
    return ((fixture_t *)user)->wifi_connected;
}

static void fixture_enter_game_area(void *user)
{
    ((fixture_t *)user)->game_area_entries++;
}

static void fixture_kick_out_active(void *user, int active)
{
    ((fixture_t *)user)->kick_out_detached = active;
}

static uint8_t fixture_wifi_rssi(void *user)
{
    RM_UNUSED(user);
    return 7u;
}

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
    rm_power_shooter_cfg_t pcfg;
    rm_proto_engine_cfg_t ecfg;
    rm_game_mon_cfg_t mcfg;
    rm_hp_engine_cfg_t hcfg;
    rm_robot_health_cfg_t health;

    memset(fx, 0, sizeof(*fx));
    fx->wifi_connected = 1;
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_game_XXXXXX");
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
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.param_path = fx->param;
    rcfg.sysparam = fx->sp;
    fx->rc = rm_robot_cfg_create(&rcfg);
    if (fx->rc == NULL) {
        return -1;
    }
    if (rm_robot_cfg_load(fx->rc, 1u) != RM_OK) {
        return -1;
    }
    rm_robot_cfg_set_valid(fx->rc, 1u);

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
    if (rm_proto_engine_start(fx->engine) != RM_OK) {
        return -1;
    }
    fx->bus = rm_proto_engine_bus(fx->engine);

    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.engine = fx->engine;
    fx->ps = rm_power_shooter_create(&pcfg);
    fx->gs = rm_game_state_create();
    if (fx->ps == NULL || fx->gs == NULL) {
        return -1;
    }
    rm_robot_cfg_get_health(fx->rc, &health);
    rm_game_state_set_cur_hp(fx->gs, health.cur_hp);
    rm_game_state_set_max_hp(fx->gs, health.max_hp);
    rm_game_state_module_online_add(fx->gs, RM_MODULE_SERVER_ID);

    memset(&mcfg, 0, sizeof(mcfg));
    mcfg.bus = fx->bus;
    mcfg.engine = fx->engine;
    mcfg.hal = fx->hal;
    mcfg.state = fx->gs;
    mcfg.robot_cfg = fx->rc;
    mcfg.sysparam = fx->sp;
    mcfg.power = fx->ps;
    mcfg.hooks.user = fx;
    mcfg.hooks.ui_enter_game_area = fixture_enter_game_area;
    mcfg.hooks.kick_out_active = fixture_kick_out_active;
    mcfg.wifi_connected = fixture_wifi_connected;
    mcfg.wifi_rssi = fixture_wifi_rssi;
    fx->mon = rm_game_mon_create(&mcfg);
    if (fx->mon == NULL) {
        return -1;
    }
    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.bus = fx->bus;
    hcfg.state = fx->gs;
    hcfg.robot_cfg = fx->rc;
    hcfg.power = fx->ps;
    fx->hp = rm_hp_engine_create(&hcfg);
    if (fx->hp == NULL) {
        return -1;
    }
    return 0;
}

static void fixture_deinit(fixture_t *fx)
{
    char backup[136];

    if (fx->hp != NULL) {
        rm_hp_engine_destroy(fx->hp);
    }
    if (fx->mon != NULL) {
        rm_game_mon_destroy(fx->mon);
    }
    if (fx->gs != NULL) {
        rm_game_state_destroy(fx->gs);
    }
    if (fx->ps != NULL) {
        rm_power_shooter_destroy(fx->ps);
    }
    if (fx->engine != NULL) {
        (void)rm_proto_engine_stop(fx->engine);
        rm_proto_engine_destroy(fx->engine);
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

static size_t publish(fixture_t *fx, uint32_t topic, const void *frame,
                      size_t len)
{
    return rm_event_bus_publish(fx->bus, topic, frame, len);
}

static size_t read_command(fixture_t *fx, uint16_t cmd, uint8_t *payload,
                           size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;
    uint8_t wire[4096];

    while (rm_now_ms() < deadline) {
        size_t got = rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER,
                                               wire, sizeof(wire));
        size_t off = 0u;

        if (got > 0u) {
            while (off < got) {
                rm_proto_frame_t frame;
                size_t consumed = 0u;
                rm_err_t rc = rm_proto_frame_decode(wire + off, got - off,
                                                    &frame, &consumed);

                if (rc != RM_OK || consumed == 0u) {
                    break;
                }
                if (frame.cmd_id == cmd) {
                    size_t copy = frame.payload_len < cap
                                      ? frame.payload_len
                                      : cap;

                    if (payload != NULL) {
                        memcpy(payload, frame.payload, copy);
                    }
                    return copy;
                }
                off += consumed;
            }
        } else {
            rm_sleep_ms(1u);
        }
    }
    return 0u;
}

static void drain_udp(fixture_t *fx)
{
    uint8_t wire[4096];

    while (rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER, wire,
                                     sizeof(wire)) > 0u) {
    }
}

static void fill_power_data(fixture_t *fx)
{
    uint8_t data[0x30];

    memset(data, 0, sizeof(data));
    rm_put_le_f32(data + 0, 24.0f);
    rm_put_le_f32(data + 4, 1.5f);
    rm_put_le_f32(data + 8, 36.0f);
    rm_put_le_f32(data + 12, 0.0f);
    rm_put_le_f32(data + 16, 12.0f);
    rm_put_le_f32(data + 24, 5.5f);
    rm_put_le_f32(data + 32, 6.0f);
    rm_put_le_f32(data + 40, 2.25f);
    rm_power_mgr_data_update(fx->ps, data);
}

static int near_f(float a, float b);

static void test_telemetry_and_game_update(void)
{
    fixture_t fx;
    uint8_t frame[0x100];
    uint8_t *d;
    uint8_t udp_payload[0x200];
    size_t len;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fill_power_data(&fx);
    rm_power_mgr_set_switch_state_current(fx.ps, 1u, 0u, 2u);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    d = frame + 0x0fu;
    d[0x00] = 2u;                     /* progress */
    rm_put_le16(d + 0x01, 300u);      /* remain time */
    rm_put_le32(d + 0x03, 0x11223344u); /* utc */
    rm_put_le32(d + 0x07, 200u);      /* cur hp */
    rm_put_le32(d + 0x0b, 300u);      /* max hp */
    d[0x0f] = 3u;                     /* level */
    rm_put_le32(d + 0x10, 0x55u);     /* server light */
    for (i = 0; i < 3u; i++) {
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
    TEST_ASSERT(publish(&fx, RM_CMD_GAME_STATE_SYNC, frame, 0x55u) > 0u);

    /* UWB cached pose payload. */
    rm_game_state_module_errno_set(fx.gs, 0x11u, 0x91u);
    rm_game_state_module_errno_set(fx.gs, 0x0eu, 0x92u);
    rm_game_state_module_errno_set(fx.gs, 0x17u, 0x71u);
    rm_game_state_module_errno_set(fx.gs, 0x18u, 0x72u);
    rm_game_state_module_errno_set(fx.gs, 0x19u, 0x73u);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    d = frame + 0x0fu;
    for (i = 0; i < 20u; i++) {
        d[i] = (uint8_t)(0x40u + i);
    }
    TEST_ASSERT(publish(&fx, RM_CMD_GAME_START, frame, 0x25u) > 0u);

    /* Chassis pose event (slot 0, little-endian floats per golden 0x1204). */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 0u;
    d = frame + 0x0fu;
    rm_put_le_f32(d, 5.5f);
    rm_put_le_f32(d + 4u, 2.25f);
    rm_put_le_f32(d + 8u, 1.0f);
    TEST_ASSERT(publish(&fx, RM_CMD_ROBOT_POSE, frame, 0x1du) > 0u);

    /* 0x1700 is a latest-value attachment: it does not enqueue, so the
     * queued 0x0024 + 0x1204 pair is what step() drains. */
    TEST_ASSERT_EQ_INT(rm_game_mon_step(fx.mon, 1000u) >= 2u, 1);
    TEST_ASSERT_EQ_INT(rm_game_state_get_progress(fx.gs), 2);
    TEST_ASSERT_EQ_INT(rm_game_state_get_remain_time(fx.gs), 300);
    TEST_ASSERT_EQ_U64(rm_game_state_get_utc_time(fx.gs), 0x11223344u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_max_hp(fx.gs), 300);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 200);
    TEST_ASSERT_EQ_INT(rm_game_state_get_level(fx.gs), 3);
    TEST_ASSERT_EQ_INT(rm_game_state_get_alive_state(fx.gs), 7);
    TEST_ASSERT_EQ_INT(rm_game_state_get_base_inverted_shield(fx.gs), 9);
    TEST_ASSERT_EQ_U64(rm_game_state_get_server_light_effect(fx.gs), 0x55u);
    TEST_ASSERT(near_f(rm_game_state_get_shoot_heat(fx.gs, 2u), 3.0f));
    TEST_ASSERT_EQ_INT(rm_power_get_threshold(fx.ps), 60);

    len = read_command(&fx, 0x0001u, udp_payload, sizeof(udp_payload), 3000u);
    TEST_ASSERT_EQ_U64(len, RM_GAME_MON_TELEMETRY_SIZE);
    TEST_ASSERT_EQ_INT(udp_payload[0], 0xc8);
    TEST_ASSERT_EQ_INT(udp_payload[1], 0x00);
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 2u), 24.0f));
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 6u), 1.5f));
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 10u), 36.0f));
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 18u), 12.0f));
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 26u), 6.0f));
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 22u), 5.5f));
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 30u), 2.25f));
    TEST_ASSERT_EQ_INT(udp_payload[34], 7);
    TEST_ASSERT_EQ_INT(udp_payload[39], 2);
    TEST_ASSERT_EQ_INT(udp_payload[40], 0);
    TEST_ASSERT_EQ_INT(udp_payload[41], 1);
    TEST_ASSERT_EQ_INT(udp_payload[42], 0);
    TEST_ASSERT_EQ_INT(udp_payload[43], 6);
    TEST_ASSERT_EQ_INT(udp_payload[44], 0);
    TEST_ASSERT_EQ_INT(udp_payload[45], 0x91);
    TEST_ASSERT_EQ_INT(udp_payload[46], 0x92);
    TEST_ASSERT_EQ_INT(udp_payload[47], 0xff);
    TEST_ASSERT_EQ_INT(udp_payload[66], 0x73);
    TEST_ASSERT_EQ_INT(udp_payload[67], 0x71);
    TEST_ASSERT_EQ_INT(udp_payload[68], 0x72);
    TEST_ASSERT_EQ_INT(udp_payload[48], 0xff);
    TEST_ASSERT_EQ_INT(udp_payload[50], 0xff);
    TEST_ASSERT_EQ_INT(udp_payload[79], 0xff);
    TEST_ASSERT_EQ_INT(udp_payload[81], 0xff);
    TEST_ASSERT_EQ_INT(udp_payload[82], 0x40);
    TEST_ASSERT_EQ_INT(udp_payload[93], 0x4b);
    TEST_ASSERT(near_f(rm_get_le_f32(udp_payload + 94u), 5.5f));
    TEST_ASSERT_EQ_INT(udp_payload[98], 0x50);
    TEST_ASSERT_EQ_INT(udp_payload[101], 0x53);
    TEST_ASSERT_EQ_INT(udp_payload[102], 1);
    TEST_ASSERT_EQ_INT(udp_payload[103], 0);
    TEST_ASSERT_EQ_INT(udp_payload[104], 2);
    TEST_ASSERT(udp_payload[105] != 0u || udp_payload[106] != 0u ||
                udp_payload[107] != 0u || udp_payload[108] != 0u);

    fixture_deinit(&fx);
}

static void test_hp_damage_and_grace(void)
{
    fixture_t fx;
    uint8_t frame[0x40];
    uint8_t hurt[8];
    float percent;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_game_state_set_cur_hp(fx.gs, 200);
    rm_game_state_set_max_hp(fx.gs, 300);
    rm_game_state_set_work_mode(fx.gs, 1);
    (void)rm_hp_engine_step(fx.hp, 2000u);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 1u;
    frame[0x0fu + 8u] = 1u; /* armor type 1 */
    TEST_ASSERT(publish(&fx, RM_CMD_ARMOR_HIT, frame, 0x1au) > 0u);
    (void)rm_hp_engine_step(fx.hp, 2001u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 190);
    TEST_ASSERT(publish(&fx, RM_CMD_ARMOR_HIT, frame, 0x1au) > 0u);
    (void)rm_hp_engine_step(fx.hp, 2001u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 190);

    percent = 10.0f;
    memcpy(hurt, &percent, 4u);
    TEST_ASSERT(publish(&fx, RM_EVT_POWER_HURT, hurt, 4u) > 0u);
    (void)rm_hp_engine_step(fx.hp, 2002u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 160);

    memset(hurt, 0, sizeof(hurt));
    hurt[0] = 0u;
    percent = 5.0f;
    memcpy(hurt + 4, &percent, 4u);
    TEST_ASSERT(publish(&fx, RM_EVT_SHOOTER_HURT, hurt, 8u) > 0u);
    (void)rm_hp_engine_step(fx.hp, 2003u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 145);

    /* Clamp at zero. */
    percent = 1000.0f;
    memcpy(hurt, &percent, 4u);
    TEST_ASSERT(publish(&fx, RM_EVT_POWER_HURT, hurt, 4u) > 0u);
    (void)rm_hp_engine_step(fx.hp, 2004u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 0);

    /* Events are ignored outside work mode 1. */
    rm_game_state_set_cur_hp(fx.gs, 100);
    rm_game_state_set_work_mode(fx.gs, 2);
    percent = 50.0f;
    memcpy(hurt, &percent, 4u);
    TEST_ASSERT(publish(&fx, RM_EVT_POWER_HURT, hurt, 4u) > 0u);
    (void)rm_hp_engine_step(fx.hp, 2005u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 100);

    /* Mode 3 grace: 2000 ms then dead + all rails off. */
    rm_game_state_set_work_mode(fx.gs, 3);
    (void)rm_hp_engine_step(fx.hp, 3000u);
    (void)rm_hp_engine_step(fx.hp, 5000u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 100);
    (void)rm_hp_engine_step(fx.hp, 5001u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 0);
    {
        uint8_t target[3];

        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_EQ_INT(target[0], 1);
        TEST_ASSERT_EQ_INT(target[1], 1);
        TEST_ASSERT_EQ_INT(target[2], 1);
    }

    /* Invalid config + HP flag transitions drive live/dead rails. */
    rm_robot_cfg_set_valid(fx.rc, 0u);
    rm_game_state_set_cur_hp(fx.gs, 50);
    rm_game_state_set_work_mode(fx.gs, 1);
    (void)rm_hp_engine_step(fx.hp, 6000u);
    {
        uint8_t target[3];

        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_EQ_INT(target[0], 2);
    }
    rm_game_state_set_cur_hp(fx.gs, 0);
    (void)rm_hp_engine_step(fx.hp, 6001u);
    {
        uint8_t target[3];

        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_EQ_INT(target[0], 1);
        TEST_ASSERT_EQ_INT(target[1], 1);
        TEST_ASSERT_EQ_INT(target[2], 1);
    }
    fixture_deinit(&fx);
}

static void test_enter_local_referee_with_zero_hp(void)
{
    fixture_t fx;
    uint8_t rails[3];
    unsigned mode;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    for (mode = 1u; mode <= 2u; mode++) {
        rm_api_mode_set_enabled(mode == 2u);
        if (mode == 2u && !rm_api_mode_enabled()) {
            break;
        }
        rm_game_state_set_cur_hp(fx.gs, 50);
        rm_game_state_set_work_mode(fx.gs, 1);
        (void)rm_hp_engine_step(fx.hp, 1000u * mode);
        rm_power_mgr_get_switch_state_target(fx.ps, rails);
        TEST_ASSERT_MEM_EQ(rails, "\x02\x02\x02", sizeof(rails));
        rm_game_state_set_work_mode(fx.gs, 0);
        (void)rm_hp_engine_step(fx.hp, 1000u * mode + 10u);
        rm_game_state_set_cur_hp(fx.gs, 0);
        (void)rm_hp_engine_step(fx.hp, 1000u * mode + 20u);
        rm_game_state_set_work_mode(fx.gs, (int)mode);
        (void)rm_hp_engine_step(fx.hp, 1000u * mode + 30u);
        rm_power_mgr_get_switch_state_target(fx.ps, rails);
        TEST_ASSERT_MEM_EQ(rails, "\x01\x01\x01", sizeof(rails));
    }
    rm_api_mode_set_enabled(0);
    fixture_deinit(&fx);
}

static void test_heartbeat_and_control(void)
{
    fixture_t fx;
    uint8_t frame[0x80];
    uint8_t *d;
    uint8_t payload[0x100];
    size_t got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);

    /* Heartbeat accepted only from sender module 0x80. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[8] = 0x80u;
    TEST_ASSERT(publish(&fx, RM_CMD_WILDCARD, frame, 0x12u) > 0u);
    (void)rm_game_mon_step(fx.mon, 8000u);
    TEST_ASSERT_EQ_U64(rm_game_mon_last_heartbeat(fx.mon), 8000u);

    rm_game_state_module_online_dec(fx.gs, RM_MODULE_SERVER_ID);
    fx.wifi_connected = 0;
    rm_game_state_set_work_mode(fx.gs, 1);
    drain_udp(&fx);
    (void)rm_game_mon_step(fx.mon, 13001u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0020u, payload, sizeof(payload),
                                    100u), 0u);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[8] = 0x80u;
    TEST_ASSERT(publish(&fx, RM_CMD_WILDCARD, frame, 0x12u) > 0u);
    (void)rm_game_mon_step(fx.mon, 14000u);
    TEST_ASSERT_EQ_U64(rm_game_mon_last_heartbeat(fx.mon), 14000u);
    (void)rm_game_mon_step(fx.mon, 14001u);
    got = read_command(&fx, 0x0020u, payload, sizeof(payload), 3000u);
    TEST_ASSERT_EQ_U64(got, 8u);

    /* Restore the server link for the control test. */
    rm_game_state_module_online_add(fx.gs, RM_MODULE_SERVER_ID);
    rm_game_state_set_area(fx.gs, 0u);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    d = frame + 0x0fu;
    rm_put_le16(d, 6u);        /* kick out */
    rm_put_le16(d + 2u, 1u); /* 1 s */
    TEST_ASSERT(publish(&fx, RM_CMD_GAME_CONTROL, frame, 0x15u) > 0u);
    (void)rm_game_mon_step(fx.mon, 15000u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_area(fx.gs), 8);
    TEST_ASSERT_EQ_INT(rm_game_mon_kick_out_active(fx.mon), 1);
    TEST_ASSERT((rm_game_state_get_light_effect(fx.gs) &
                 RM_LIGHT_BIT_KICK_OUT) != 0u);
    (void)rm_game_mon_step(fx.mon, 16001u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_area(fx.gs), 0);
    TEST_ASSERT_EQ_INT(rm_game_mon_kick_out_active(fx.mon), 0);
    TEST_ASSERT((rm_game_state_get_light_effect(fx.gs) &
                 RM_LIGHT_BIT_KICK_OUT) == 0u);

    /* Chassis power-off command and the 500 ms off timer. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    d = frame + 0x0fu;
    rm_put_le16(d, 2u);
    rm_put_le16(d + 2u, 500u);
    TEST_ASSERT(publish(&fx, RM_CMD_GAME_CONTROL, frame, 0x15u) > 0u);
    (void)rm_game_mon_step(fx.mon, 17000u);
    {
        uint8_t target[3];

        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_EQ_INT(target[0], 1);
    }
    (void)rm_game_mon_step(fx.mon, 17501u);
    {
        uint8_t target[3];

        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_EQ_INT(target[0], 2);
    }
    fixture_deinit(&fx);
}

typedef struct hurt_probe {
    unsigned count;
    float value;
} hurt_probe_t;

static void hurt_probe_cb(rm_event_sub_t *sub, uint32_t topic,
                          const void *payload, size_t len, void *user)
{
    hurt_probe_t *probe = (hurt_probe_t *)user;

    (void)sub;
    (void)topic;
    if (payload != NULL && len >= sizeof(float)) {
        probe->count++;
        memcpy(&probe->value, payload, sizeof(float));
    }
}

static void test_power_event_chain(void)
{
    fixture_t fx;
    uint8_t frame[0x41];
    uint8_t *d;
    rm_robot_power_cfg_t power;
    rm_module_mon_cfg_t mcfg;
    rm_module_mon_t *mm;
    hurt_probe_t probe;
    rm_event_sub_t *sub = NULL;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&mcfg, 0, sizeof(mcfg));
    mcfg.bus = fx.bus;
    mcfg.engine = fx.engine;
    mcfg.hal = fx.hal;
    mcfg.sysparam = fx.sp;
    mcfg.robot_cfg = fx.rc;
    mcfg.game_state = fx.gs;
    mcfg.power = fx.ps;
    mcfg.game_ctx.user = &fx;
    mm = rm_module_mon_create(&mcfg);
    TEST_ASSERT(mm != NULL);
    memset(&probe, 0, sizeof(probe));
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(fx.bus, RM_EVT_POWER_HURT, 4u,
                                              4u, hurt_probe_cb, &probe,
                                              &sub),
                       RM_OK);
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
    rm_game_state_set_cur_hp(fx.gs, 100);
    rm_game_state_set_max_hp(fx.gs, 300);
    rm_game_state_set_work_mode(fx.gs, 1);
    (void)rm_hp_engine_step(fx.hp, 2500u);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    d = frame + 0x0fu;
    rm_put_le_f32(d + 8u, 150.0f); /* chassis power, no buffer */
    frame[2] = 0x30u;
    TEST_ASSERT(publish(&fx, RM_CMD_POWER_DATA, frame, 0x41u) > 0u);
    /* Only module_mon owns 0x1805 power accounting and the hurt event. */
    (void)rm_module_mon_step(mm, 2500u);
    (void)rm_game_mon_step(fx.mon, 2500u);
    TEST_ASSERT(rm_event_bus_dispatch(sub, NULL, 0u, NULL, 0u) == RM_OK);
    TEST_ASSERT_EQ_INT(probe.count, 1);
    TEST_ASSERT(near_f(probe.value, 2.0f));
    TEST_ASSERT(near_f(rm_power_get_hurt_percent(fx.ps), 0.0f));
    (void)rm_hp_engine_step(fx.hp, 2501u);
    /* 150 W against a 100 W threshold, level coef 20 => 2 % of 300 HP. */
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 94);
    (void)rm_event_bus_unsubscribe(sub);
    rm_module_mon_destroy(mm);
    fixture_deinit(&fx);
}

static void encode_update_body(const uint8_t *raw, uint8_t *body)
{
    static const unsigned u16_offsets[9] = {
        0x08u, 0x0au, 0x0cu, 0x0eu, 0x10u, 0x12u, 0x14u, 0x16u, 0x18u
    };
    unsigned i;

    memcpy(body, raw, RM_ROBOT_CFG_WORK_SIZE);
    for (i = 0; i < 9u; i++) {
        rm_put_le16(body + u16_offsets[i], rm_get_be16(raw + u16_offsets[i]));
    }
    for (i = 0; i < 3u; i++) {
        uint8_t *speed = body + 0x26u + i * 0x12u;
        uint8_t *heat = body + 0x5cu + i * 0x13u;
        uint8_t *freq = body + 0x95u + i * 0x12u;
        uint8_t tmp;

        rm_put_le_f32(speed, rm_get_be_f32(raw + 0x26u + i * 0x12u));
        rm_put_le16(speed + 4u, rm_get_be16(raw + 0x26u + i * 0x12u + 4u));
        rm_put_le16(heat, rm_get_be16(raw + 0x5cu + i * 0x13u));
        rm_put_le16(heat + 2u, rm_get_be16(raw + 0x5cu + i * 0x13u + 2u));
        rm_put_le16(heat + 0x11u,
                    rm_get_be16(raw + 0x5cu + i * 0x13u + 0x11u));
        tmp = freq[4];
        freq[4] = freq[5];
        freq[5] = tmp;
        rm_put_le_f32(freq, rm_get_be_f32(raw + 0x95u + i * 0x12u));
    }
}

static void test_cfg_update_and_login(void)
{
    fixture_t fx;
    uint8_t frame[0x15a];
    uint8_t raw[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t payload[0x100];
    uint8_t *d;
    rm_robot_health_cfg_t health;
    size_t got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_robot_cfg_get_raw(fx.rc, raw);
    raw[0x08] = 0x01u;
    raw[0x09] = 0x90u; /* 400 */
    raw[0x0a] = 0x01u;
    raw[0x0b] = 0xf4u; /* 500 */

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[4] = 1u; /* sender robot type => param id 2 */
    d = frame + 0x0fu;
    rm_put_le32(d, RM_ROBOT_CFG_UPDATE_MAGIC);
    encode_update_body(raw, frame + 0x0fu + 4u);
    frame[0x0fu + 4u + 0x08u] = 0x90u;
    frame[0x0fu + 4u + 0x09u] = 0x01u;
    frame[0x0fu + 4u + 0x0au] = 0xf4u;
    frame[0x0fu + 4u + 0x0bu] = 0x01u;
    TEST_ASSERT(publish(&fx, RM_CMD_CFG_TAB, frame, 0x15au) > 0u);
    (void)rm_game_mon_step(fx.mon, 18000u);
    TEST_ASSERT(rm_robot_cfg_get_valid(fx.rc));
    rm_robot_cfg_get_health(fx.rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 400);
    TEST_ASSERT_EQ_INT(health.max_hp, 500);
    TEST_ASSERT_EQ_INT(rm_sysparam_factory_pending(fx.sp), 2);

    /* Login status 0 invalidates the config and triggers 0x22 queries. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    d = frame + 0x0fu;
    rm_put_le32(d, 0u);
    TEST_ASSERT(publish(&fx, RM_CMD_ROBOT_LOGIN, frame, 0x15u) > 0u);
    (void)rm_game_mon_step(fx.mon, 18500u);
    TEST_ASSERT(!rm_robot_cfg_get_valid(fx.rc));
    TEST_ASSERT_EQ_INT(rm_game_state_get_last_login_status(fx.gs), 1);
    drain_udp(&fx);
    (void)rm_game_mon_step(fx.mon, 19000u);
    got = read_command(&fx, 0x0022u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(rm_game_mon_cfg_query_count(fx.mon) >= 1u);
    TEST_ASSERT_EQ_U64(got, 12u);
    TEST_ASSERT_EQ_INT(payload[0], 0);

    /* Login status 1 => logged-in state 3. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    d = frame + 0x0fu;
    rm_put_le32(d, 1u);
    TEST_ASSERT(publish(&fx, RM_CMD_ROBOT_LOGIN, frame, 0x15u) > 0u);
    (void)rm_game_mon_step(fx.mon, 19500u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_last_login_status(fx.gs), 3);
    fixture_deinit(&fx);
}

/*
 * Exact-wire-width 0x0023 dispatch: the real RMServer frame is
 * 0x0f + 0x147 bytes (header + magic + 0x143-byte payload).  Allocate
 * exactly that many bytes on the heap and push it through the protocol
 * dispatcher, which zero-pads to the 0x15a command spec exactly like the
 * engine receive path.  The game monitor must commit the config without
 * reading or writing past the 327-byte payload, and must leave the
 * caller's frame untouched.
 */
static void test_cfg_update_exact_wire_frame(void)
{
    fixture_t fx;
    uint8_t encoded[RM_ROBOT_CFG_UPDATE_LEN];
    uint8_t raw[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t record[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t *frame;
    uint8_t *frame_copy;
    size_t frame_len = 0x0fu + RM_ROBOT_CFG_UPDATE_WIRE_LEN;
    rm_proto_frame_t pframe;
    rm_robot_health_cfg_t health;
    rm_kv_t *kv;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_robot_cfg_get_raw(fx.rc, raw);
    raw[0x08] = 0x01u;
    raw[0x09] = 0x90u; /* initial HP 400 */
    raw[0x0a] = 0x01u;
    raw[0x0b] = 0xf4u; /* maximum HP 500 */

    memset(encoded, 0, sizeof(encoded));
    rm_put_le32(encoded, RM_ROBOT_CFG_UPDATE_MAGIC);
    encode_update_body(raw, encoded + RM_ROBOT_CFG_UPDATE_BODY);

    frame = (uint8_t *)malloc(frame_len);
    frame_copy = (uint8_t *)malloc(frame_len);
    TEST_ASSERT(frame != NULL && frame_copy != NULL);
    if (frame == NULL || frame_copy == NULL) {
        free(frame);
        free(frame_copy);
        fixture_deinit(&fx);
        return;
    }
    memset(frame, 0, frame_len);
    frame[0] = 0x5au;
    frame[4] = 1u; /* sender robot type => param id 2 */
    memcpy(frame + 0x0fu, encoded, RM_ROBOT_CFG_UPDATE_WIRE_LEN);
    memcpy(frame_copy, frame, frame_len);

    memset(&pframe, 0, sizeof(pframe));
    pframe.version = RM_PROTO_VERSION_V1;
    pframe.sender_robot_type = 1u;
    pframe.cmd_id = RM_CMD_CFG_TAB;
    pframe.payload = frame + 0x0fu;
    pframe.payload_len = RM_ROBOT_CFG_UPDATE_WIRE_LEN;
    pframe.wire = frame;
    pframe.wire_len = frame_len;
    rm_proto_dispatch_frame(fx.engine, &pframe, frame, frame_len);
    (void)rm_game_mon_step(fx.mon, 20000u);

    TEST_ASSERT(rm_robot_cfg_get_valid(fx.rc));
    rm_robot_cfg_get_health(fx.rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 400);
    TEST_ASSERT_EQ_INT(health.max_hp, 500);
    TEST_ASSERT_EQ_INT(rm_sysparam_factory_pending(fx.sp), 2);
    TEST_ASSERT_MEM_EQ(frame, frame_copy, frame_len);

    /* Commit persisted a 0x145-byte record with a valid CRC16 tail. */
    kv = rm_kv_open(fx.param);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_U64(rm_kv_get(kv, 2u, record, sizeof(record)),
                       RM_ROBOT_CFG_WORK_SIZE);
    TEST_ASSERT(rm_crc16_verify(record, RM_ROBOT_CFG_WORK_SIZE));
    TEST_ASSERT_EQ_INT(rm_get_be16(record + 0x08u), 400);
    rm_kv_close(kv);

    free(frame);
    free(frame_copy);
    fixture_deinit(&fx);
}

static uint64_t wall_us(void)
{
    struct timeval tv;

    (void)gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000000u + (uint64_t)tv.tv_usec;
}

/*
 * Golden report layout: each 32-bit half is bswapped before the store, so
 * the wire bytes are a little-endian 64-bit publication timestamp (LE64).
 */
static uint64_t report_ts(const uint8_t *p, size_t off)
{
    return rm_get_le64(p + off);
}

/*
 * 0x0027 RFID, 0x0025 armor hit and 0x0026 speed-mon forward must carry
 * the event's *publication* timestamp (one gettimeofday in
 * event_publish), not the time the worker happened to drain the inbox.
 */
static void test_forwarded_report_timestamps(void)
{
    fixture_t fx;
    uint8_t frame[0x100];
    uint8_t report[0x40];
    uint64_t pub_after;
    uint64_t step_before;
    uint64_t ts;
    size_t got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);

    /*
     * One event per step so the mock server queue contains exactly one
     * report and read_command() cannot discard its neighbours.
     */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    memcpy(frame + 15u, "RFID1234", 8u);
    TEST_ASSERT(publish(&fx, RM_CMD_GAME_STATUS, frame, 0x19u) > 0u);
    pub_after = wall_us();
    rm_sleep_ms(60u); /* publication is at least 60 ms in the past */
    step_before = wall_us();
    (void)rm_game_mon_step(fx.mon, 1000u);
    got = read_command(&fx, 0x0027u, report, sizeof(report), 3000u);
    TEST_ASSERT_EQ_U64(got, 16u);
    ts = report_ts(report, 8u);
    TEST_ASSERT(ts > 0u);
    TEST_ASSERT(ts <= pub_after);
    TEST_ASSERT(ts < step_before);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 0u;
    frame[15u + 8u] = 2u; /* 42mm armor type */
    rm_put_le_f32(frame + 15u + 4u, 25.0f);
    TEST_ASSERT(publish(&fx, RM_CMD_ARMOR_HIT, frame, 0x1au) > 0u);
    pub_after = wall_us();
    rm_sleep_ms(60u);
    step_before = wall_us();
    (void)rm_game_mon_step(fx.mon, 1100u);
    got = read_command(&fx, 0x0025u, report, sizeof(report), 3000u);
    TEST_ASSERT_EQ_U64(got, 16u);
    ts = report_ts(report, 8u);
    TEST_ASSERT(ts > 0u);
    TEST_ASSERT(ts <= pub_after);
    TEST_ASSERT(ts < step_before);

    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 1u;
    frame[15u] = 7u; /* sample number */
    TEST_ASSERT(publish(&fx, RM_CMD_SHOOTER_DETECT, frame, 0x26u) > 0u);
    pub_after = wall_us();
    rm_sleep_ms(60u);
    step_before = wall_us();
    (void)rm_game_mon_step(fx.mon, 1200u);
    got = read_command(&fx, 0x0026u, report, sizeof(report), 3000u);
    TEST_ASSERT_EQ_U64(got, 0x1eu);
    ts = report_ts(report, 22u);
    TEST_ASSERT(ts > 0u);
    TEST_ASSERT(ts <= pub_after);
    TEST_ASSERT(ts < step_before);

    fixture_deinit(&fx);
}

static int near_f(float a, float b)
{
    float d = a - b;

    if (d < 0.0f) {
        d = -d;
    }
    return d <= 1e-4f;
}

/* P0-13: byte-exact LE64 publication timestamp on the 0x0025 wire. */
static void test_forwarded_report_le64_bytes(void)
{
    fixture_t fx;
    uint8_t frame[0x40];
    uint8_t report[0x40];
    static const uint8_t expected[8] = {0x08u, 0x07u, 0x06u, 0x05u,
                                        0x04u, 0x03u, 0x02u, 0x01u};
    size_t got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 0u;
    frame[10] = 0x12u;
    frame[11] = 0x34u;
    frame[15u + 8u] = 1u; /* 17mm armor type */
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_ARMOR_HIT, frame, 0x1au,
                                        0x0102030405060708ULL) > 0u);
    (void)rm_game_mon_step(fx.mon, 1000u);
    got = read_command(&fx, 0x0025u, report, sizeof(report), 3000u);
    TEST_ASSERT_EQ_U64(got, 16u);
    TEST_ASSERT_MEM_EQ(report + 8u, expected, sizeof(expected));
    fixture_deinit(&fx);
}

/* P0-13: per-slot duplicate sample ids are suppressed for 0x0025/0x0026. */
static void test_forwarded_report_duplicate_suppression(void)
{
    fixture_t fx;
    uint8_t frame[0x40];
    uint8_t report[0x40];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    drain_udp(&fx);

    /* Armor slot 0, sample 0x1234: first report forwards. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 0u;
    frame[10] = 0x12u;
    frame[11] = 0x34u;
    frame[15u + 8u] = 1u;
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_ARMOR_HIT, frame, 0x1au,
                                        1000u) > 0u);
    (void)rm_game_mon_step(fx.mon, 1000u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0025u, report,
                                    sizeof(report), 3000u),
                       16u);

    /* Same sample id on the same slot: no second 0x0025. */
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_ARMOR_HIT, frame, 0x1au,
                                        2000u) > 0u);
    (void)rm_game_mon_step(fx.mon, 1100u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0025u, report,
                                    sizeof(report), 150u),
                       0u);

    /* A new sample id on the same slot forwards again. */
    frame[11] = 0x35u;
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_ARMOR_HIT, frame, 0x1au,
                                        3000u) > 0u);
    (void)rm_game_mon_step(fx.mon, 1200u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0025u, report,
                                    sizeof(report), 3000u),
                       16u);

    /* Speed slot 0, sample 0x2101: duplicate suppressed as well. */
    memset(frame, 0, sizeof(frame));
    frame[0] = 0x5au;
    frame[9] = 0u;
    frame[10] = 0x21u;
    frame[11] = 0x01u;
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_SHOOTER_DETECT, frame, 0x26u,
                                        4000u) > 0u);
    (void)rm_game_mon_step(fx.mon, 1300u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0026u, report,
                                    sizeof(report), 3000u),
                       0x1eu);
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_SHOOTER_DETECT, frame, 0x26u,
                                        5000u) > 0u);
    (void)rm_game_mon_step(fx.mon, 1400u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0026u, report,
                                    sizeof(report), 150u),
                       0u);
    frame[11] = 0x02u;
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_SHOOTER_DETECT, frame, 0x26u,
                                        6000u) > 0u);
    (void)rm_game_mon_step(fx.mon, 1500u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0026u, report,
                                    sizeof(report), 3000u),
                       0x1eu);

    fixture_deinit(&fx);
}

/*
 * P0-4: the 0x0001 telemetry MAC suffix is snapshotted at loop entry; a
 * later HAL MAC read failure must not zero bytes 35..38 (0x0020 still
 * reads live).
 */
static void test_telemetry_mac_suffix_cached(void)
{
    fixture_t fx;
    static const uint8_t mac[6] = {0x11u, 0x22u, 0x33u, 0x44u, 0x55u,
                                   0x66u};
    static const uint8_t suffix[4] = {0x33u, 0x44u, 0x55u, 0x66u};
    uint8_t tele[RM_GAME_MON_TELEMETRY_SIZE];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_hal_mock_wifi_set_mac(fx.hal, mac);
    /* First loop iteration snapshots the MAC suffix. */
    (void)rm_game_mon_step(fx.mon, 1000u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0001u, tele, sizeof(tele),
                                    3000u),
                       RM_GAME_MON_TELEMETRY_SIZE);
    TEST_ASSERT_MEM_EQ(tele + 35u, suffix, sizeof(suffix));

    /* The HAL read now fails; the cached suffix must survive. */
    rm_hal_mock_wifi_set_mac_fail(fx.hal, 1);
    (void)rm_game_mon_step(fx.mon, 1100u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0001u, tele, sizeof(tele),
                                    3000u),
                       RM_GAME_MON_TELEMETRY_SIZE);
    TEST_ASSERT_MEM_EQ(tele + 35u, suffix, sizeof(suffix));
    rm_hal_mock_wifi_set_mac_fail(fx.hal, 0);

    fixture_deinit(&fx);
}

/* P1-1: 0x1700 is latest-value; telemetry uses the newest pose payload. */
static void test_uwb_latest_value(void)
{
    fixture_t fx;
    uint8_t frame[0x40];
    uint8_t tele[RM_GAME_MON_TELEMETRY_SIZE];
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    for (i = 0u; i < 3u; i++) {
        memset(frame, 0, sizeof(frame));
        frame[0] = 0x5au;
        memset(frame + 15u, (int)(0x40u + i), 20u);
        TEST_ASSERT(rm_event_bus_publish_at(fx.bus, RM_CMD_GAME_START, frame,
                                            0x25u, 1000u + i) > 0u);
    }
    (void)rm_game_mon_step(fx.mon, 1000u);
    TEST_ASSERT_EQ_U64(read_command(&fx, 0x0001u, tele, sizeof(tele),
                                    3000u),
                       RM_GAME_MON_TELEMETRY_SIZE);
    TEST_ASSERT_EQ_INT(tele[82], 0x42);
    TEST_ASSERT_EQ_INT(tele[101], 0x42);
    fixture_deinit(&fx);
}

static void test_api_activation_reconciles_power(void)
{
    fixture_t fx;
    uint8_t target[3];
    unsigned live;

    rm_api_mode_set_enabled(1);
    if (!rm_api_mode_enabled()) {
        return;
    }
    rm_api_mode_set_enabled(0);
    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_game_state_set_work_mode(fx.gs, 2u);
    for (live = 0u; live <= 1u; live++) {
        rm_api_mode_set_enabled(0);
        rm_game_state_set_cur_hp(fx.gs, live ? 100 : 0);
        for (unsigned i = 0u; i < 3u; i++) {
            rm_power_mgr_config(fx.ps, i, live ? 1u : 2u);
        }
        (void)rm_hp_engine_step(fx.hp, 1000u + 20u * live);
        rm_api_mode_set_enabled(1);
        (void)rm_hp_engine_step(fx.hp, 1010u + 20u * live);
        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_MEM_EQ(target, live ? "\x02\x02\x02" : "\x01\x01\x01", sizeof(target));
    }
    rm_api_mode_set_enabled(0);
    fixture_deinit(&fx);
}

static void test_kick_out_expiry_in_api_mode(void)
{
    fixture_t fx;
    uint8_t frame[0x15] = {0};
    unsigned cancel;

    rm_api_mode_set_enabled(1);
    if (!rm_api_mode_enabled()) {
        return;
    }
    rm_api_mode_set_enabled(0);
    for (cancel = 0u; cancel <= 1u; cancel++) {
        TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
        rm_game_state_set_area(fx.gs, cancel ? 7u : 1u);
        rm_sysparam_set_remember_ssid(fx.sp, "Keep this SSID");
        rm_put_le16(frame + 15u, 6u);
        rm_put_le16(frame + 17u, 1u);
        TEST_ASSERT(publish(&fx, RM_CMD_GAME_CONTROL, frame, sizeof(frame)) > 0u);
        (void)rm_game_mon_step(fx.mon, 1000u);
        TEST_ASSERT_EQ_INT(rm_game_state_get_area(fx.gs), 8);
        if (cancel) {
            TEST_ASSERT_EQ_INT(fx.kick_out_detached, 1);
            rm_game_mon_enable_api(fx.mon);
            TEST_ASSERT_EQ_INT(rm_game_mon_kick_out_active(fx.mon), 0);
            TEST_ASSERT_EQ_INT(fx.kick_out_detached, 0);
            /* A restart back to Wi-Fi must not revive the cancelled timer. */
            rm_api_mode_set_enabled(0);
        } else {
            /* Exercise the expiry guard without cancelling the armed timer. */
            rm_api_mode_set_enabled(1);
        }
        (void)rm_game_mon_step(fx.mon, 2100u);
        TEST_ASSERT_EQ_INT(fx.game_area_entries, 0);
        TEST_ASSERT_EQ_INT(rm_game_state_get_area(fx.gs), cancel ? 7 : 8);
        TEST_ASSERT_STR_EQ(rm_sysparam_get_remember_ssid(fx.sp), "Keep this SSID");
        rm_api_mode_set_enabled(0);
        fixture_deinit(&fx);
    }
}

static void test_api_local_settlement_and_central_guard(void)
{
    fixture_t fx;
    uint8_t armor[0x1a] = {0};
    uint8_t central[0x55] = {0};
    uint8_t hurt[8] = {0};
    float percent = 5.0f;

    rm_api_mode_set_enabled(1);
    if (!rm_api_mode_enabled()) {
        return; /* API-disabled build. */
    }
    rm_api_mode_set_enabled(0);
    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_game_mon_enable_api(fx.mon);
    TEST_ASSERT_EQ_INT(rm_game_state_get_module_online_count(fx.gs), 0);
    rm_game_state_set_work_mode(fx.gs, 2);
    rm_game_state_set_cur_hp(fx.gs, 200);
    rm_game_state_set_max_hp(fx.gs, 300);

    central[8] = 0x80u;
    TEST_ASSERT(publish(&fx, RM_CMD_GAME_STATE_SYNC, central, sizeof(central)) > 0u);
    (void)rm_game_mon_step(fx.mon, 1000u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_work_mode(fx.gs), 2);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 200);

    armor[9] = 1u;
    armor[0x17] = 1u;
    armor[0x19] = 1u; /* Board's hit counter. */
    rm_put_be16(armor + 10u, 42u);
    TEST_ASSERT(publish(&fx, RM_CMD_ARMOR_HIT, armor, sizeof(armor)) > 0u);
    (void)rm_hp_engine_step(fx.hp, 1010u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 190);

    rm_game_state_set_cur_hp(fx.gs, 0);
    (void)rm_hp_engine_step(fx.hp, 1025u);
    {
        uint8_t target[3];

        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_MEM_EQ(target, "\x01\x01\x01", sizeof(target));
        rm_game_state_set_cur_hp(fx.gs, 190);
        (void)rm_hp_engine_step(fx.hp, 1030u);
        rm_power_mgr_get_switch_state_target(fx.ps, target);
        TEST_ASSERT_MEM_EQ(target, "\x02\x02\x02", sizeof(target));
    }
    TEST_ASSERT(publish(&fx, RM_CMD_ARMOR_HIT, armor, sizeof(armor)) > 0u);
    (void)rm_hp_engine_step(fx.hp, 1035u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 190);

    /* An independent hit may reuse the transport sequence. */
    rm_game_state_set_work_mode_direct(fx.gs, 1u, NULL);
    TEST_ASSERT_EQ_INT(rm_game_state_get_work_mode(fx.gs), 1);
    armor[0x19] = 2u;
    TEST_ASSERT(publish(&fx, RM_CMD_ARMOR_HIT, armor, sizeof(armor)) > 0u);
    (void)rm_hp_engine_step(fx.hp, 1040u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 180);

    /* A late retry of the first hit is still a duplicate. */
    armor[0x19] = 1u;
    TEST_ASSERT(publish(&fx, RM_CMD_ARMOR_HIT, armor, sizeof(armor)) > 0u);
    (void)rm_hp_engine_step(fx.hp, 1060u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 180);

    memcpy(hurt + 4, &percent, sizeof(percent));
    TEST_ASSERT(publish(&fx, RM_EVT_SHOOTER_HURT, hurt, sizeof(hurt)) > 0u);
    (void)rm_hp_engine_step(fx.hp, 1080u);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), 165);
    rm_api_mode_set_enabled(0);
    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_telemetry_and_game_update);
    RUN_TEST(test_hp_damage_and_grace);
    RUN_TEST(test_enter_local_referee_with_zero_hp);
    RUN_TEST(test_heartbeat_and_control);
    RUN_TEST(test_power_event_chain);
    RUN_TEST(test_cfg_update_and_login);
    RUN_TEST(test_cfg_update_exact_wire_frame);
    RUN_TEST(test_forwarded_report_timestamps);
    RUN_TEST(test_forwarded_report_le64_bytes);
    RUN_TEST(test_forwarded_report_duplicate_suppression);
    RUN_TEST(test_telemetry_mac_suffix_cached);
    RUN_TEST(test_uwb_latest_value);
    RUN_TEST(test_api_local_settlement_and_central_guard);
    RUN_TEST(test_api_activation_reconciles_power);
    RUN_TEST(test_kick_out_expiry_in_api_mode);
    return rm_test_summary("game_hp_engine");
}
