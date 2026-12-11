/*
 * RM MC02 v2 - L4 student_if / autotest / linktest wire tests.
 *
 * Every expected packet layout is taken from the golden reports:
 *   student_if  0x0201/0x0202/0x0203/0x0206/0x0207 + 0x29/0x1801/0x28
 *   autotest    0xE1..0xEF queries, 0xE0 observables, 0x30 forward mode
 *   linktest    0x91/0x92/0x99/0x100/0x101/0x102/0x1414 + retry hook
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/app/autotest.h"
#include "rm/app/linktest.h"
#include "rm/app/student_if.h"
#include "rm/core/endian.h"
#include "rm/core/event_bus.h"
#include "rm/crypto/crc.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "rm/proto/link_test.h"
#include "test_harness.h"

#define STREAM_CAP 32768u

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
    rm_student_if_t *stu;
    rm_autotest_t *at;
    rm_linktest_t *lt;
    uint8_t serial[STREAM_CAP];
    size_t serial_len;
    uint8_t udp[STREAM_CAP];
    size_t udp_len;
    int scan_status;
    uint32_t scan_count;
    int camera_updates;
    uint8_t scan_test_mode;
    int language_updates;
    int language_index;
} fixture_t;

static void write_loader(const char *path)
{
    uint8_t versions[10];
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    TEST_ASSERT(fd >= 0);
    rm_put_be32(versions, 1u);
    rm_put_be32(versions + 4u, 2u);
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

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_l4_XXXXXX");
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
    if (fx->stu != NULL) {
        rm_student_if_destroy(fx->stu);
    }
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

/* Collect transport bytes until `cmd` is decoded (or timeout). */
static int wait_cmd(fixture_t *fx, int udp, uint16_t cmd,
                    rm_proto_frame_t *out, uint8_t *payload, size_t cap,
                    uint32_t timeout_ms)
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

                if (out != NULL) {
                    *out = frame;
                }
                if (payload != NULL && copy > 0u) {
                    memcpy(payload, frame.payload, copy);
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
            size_t got = udp ? rm_hal_mock_udp_take_sent(
                                   fx->hal, RM_UDP_ROLE_SERVER, tmp,
                                   sizeof(tmp))
                             : rm_hal_mock_serial_take(
                                   fx->hal, RM_SERIAL_UART1, tmp,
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

/* Wait for a 0x1801 frame whose 2-byte big-endian message id matches. */
static int wait_1801_msg(fixture_t *fx, uint16_t msg_id,
                         rm_proto_frame_t *frame, uint8_t *payload,
                         size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    for (;;) {
        uint32_t left = (uint32_t)(deadline > rm_now_ms()
                                       ? deadline - rm_now_ms()
                                       : 0u);
        int got = wait_cmd(fx, 0, RM_STUDENT_MSG_1801, frame, payload, cap,
                           left);

        if (got < 0) {
            return -1;
        }
        if (got >= 2 && payload[0] == (uint8_t)(msg_id >> 8) &&
            payload[1] == (uint8_t)(msg_id & 0xffu)) {
            return got;
        }
        if (rm_now_ms() >= deadline) {
            return -1;
        }
    }
}

/* Wait for a 0x1801 frame whose raw payload starts with a chosen prefix
 * (the 0x28/0x2A time-sync reply has no message-id prefix). */
static int wait_1801_prefix(fixture_t *fx, uint8_t b0, uint8_t b1,
                            rm_proto_frame_t *frame, uint8_t *payload,
                            size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    for (;;) {
        uint32_t left = (uint32_t)(deadline > rm_now_ms()
                                       ? deadline - rm_now_ms()
                                       : 0u);
        int got = wait_cmd(fx, 0, RM_STUDENT_MSG_1801, frame, payload, cap,
                           left);

        if (got < 0) {
            return -1;
        }
        if (got >= 2 && payload[0] == b0 && payload[1] == b1) {
            return got;
        }
        if (rm_now_ms() >= deadline) {
            return -1;
        }
    }
}

static void publish_cmd(rm_event_bus_t *bus, uint16_t cmd, size_t max_len,
                        uint8_t sender_module_type, uint8_t sender_attr,
                        const void *payload, size_t payload_len)
{
    uint8_t frame[0x220];

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[1] = (uint8_t)((RM_PROTO_VERSION_V1 << 4) |
                         ((payload_len >> 8) & 0x0fu));
    frame[2] = (uint8_t)(payload_len & 0xffu);
    frame[4] = 0xffu;
    frame[5] = 0xffu;
    frame[6] = 0xffu;
    frame[8] = sender_module_type;
    frame[9] = sender_attr;
    frame[13] = (uint8_t)(cmd >> 8);
    frame[14] = (uint8_t)(cmd & 0xffu);
    if (payload_len > 0u && payload != NULL) {
        memcpy(frame + 0x0fu, payload, payload_len);
    }
    TEST_ASSERT(rm_event_bus_publish(bus, cmd, frame, max_len) >= 1u);
}

/* ------------------------------------------------------------------ */
/* student_if                                                          */
/* ------------------------------------------------------------------ */

static void test_student_periodic_packets(void)
{
    fixture_t fx;
    rm_student_if_cfg_t cfg;
    rm_proto_frame_t frame;
    uint8_t payload[0x100];
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    fx.stu = rm_student_if_create(&cfg);
    TEST_ASSERT(fx.stu != NULL);

    (void)rm_student_if_step(fx.stu, 1000u);
    (void)rm_student_if_step(fx.stu, 1010u);

    got = wait_cmd(&fx, 0, RM_STUDENT_MSG_1801, &frame, payload,
                   sizeof(payload), 3000u);
    TEST_ASSERT(got >= 18);
    TEST_ASSERT_EQ_U64(frame.version, RM_PROTO_VERSION_V1);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x0fu);
    TEST_ASSERT_EQ_U64(payload[0], 0x02u);
    TEST_ASSERT_EQ_U64(payload[1], 0x02u);
    TEST_ASSERT_EQ_U64(got, 18);

    got = wait_cmd(&fx, 0, RM_STUDENT_MSG_1801, &frame, payload,
                   sizeof(payload), 3000u);
    TEST_ASSERT(got >= 18);
    TEST_ASSERT_EQ_U64(payload[0], 0x02u);
    TEST_ASSERT_EQ_U64(payload[1], 0x03u);
    TEST_ASSERT_EQ_U64(got, 18);
    TEST_ASSERT_EQ_U64(rm_student_0202_count(fx.stu), 1u);
    TEST_ASSERT_EQ_U64(rm_student_0203_count(fx.stu), 1u);

    fixture_deinit(&fx);
}

static void test_student_0201_layout(void)
{
    fixture_t fx;
    rm_student_if_cfg_t cfg;
    uint8_t pkt[0x1b];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    fx.stu = rm_student_if_create(&cfg);
    TEST_ASSERT(fx.stu != NULL);

    rm_game_state_set_level(fx.gs, 3u);
    rm_game_state_set_cur_hp(fx.gs, 150);
    rm_game_state_set_max_hp(fx.gs, 200);
    rm_game_state_set_shoot_heat_cd(fx.gs, 0u, 11.0f);
    rm_game_state_set_shoot_heat_threshold(fx.gs, 0u, 120.0f);
    rm_game_state_set_shoot_heat_cd(fx.gs, 1u, 22.0f);
    rm_game_state_set_shoot_heat_threshold(fx.gs, 1u, 180.0f);
    rm_game_state_set_shoot_heat_cd(fx.gs, 2u, 33.0f);
    rm_game_state_set_shoot_heat_threshold(fx.gs, 2u, 240.0f);
    rm_shooter_set_speed_threshold(fx.ps, 0u, 15.0f);
    rm_shooter_set_speed_threshold(fx.ps, 1u, 18.0f);
    rm_shooter_set_speed_threshold(fx.ps, 2u, 22.0f);
    rm_power_set_threshold(fx.ps, 60);
    rm_power_mgr_set_switch_state_current(fx.ps, 1u, 2u, 1u);

    TEST_ASSERT_EQ_U64(rm_student_build_0201(fx.stu, pkt), 0x1bu);
    TEST_ASSERT_EQ_U64(pkt[0], 7u);
    TEST_ASSERT_EQ_U64(pkt[1], 3u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 2), 150u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 4), 200u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 6), 11u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 8), 120u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 0x0a), 15u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 0x0c), 33u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 0x0e), 240u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 0x10), 22u);
    TEST_ASSERT_EQ_U64(pkt[0x12], 22u);
    TEST_ASSERT_EQ_U64(pkt[0x13], 0u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 0x14), 180u);
    TEST_ASSERT_EQ_U64(pkt[0x16], 18u);
    TEST_ASSERT_EQ_U64(pkt[0x17], 0u);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 0x18), 60u);
    TEST_ASSERT_EQ_U64(pkt[0x1a] & 0x03u, 0x01u);

    /*
     * P0-2 wire encode: the signed -1 "Unlimit" HP is stored in full by
     * game state and 0x0201 sends its low 16 bits as 0xffff.
     */
    rm_game_state_set_cur_hp(fx.gs, -1);
    rm_game_state_set_max_hp(fx.gs, -1);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), -1);
    TEST_ASSERT_EQ_INT(rm_game_state_get_max_hp(fx.gs), -1);
    TEST_ASSERT_EQ_U64(rm_student_build_0201(fx.stu, pkt), 0x1bu);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 2), 0xffffu);
    TEST_ASSERT_EQ_U64(rm_get_le16(pkt + 4), 0xffffu);

    fixture_deinit(&fx);
}

static void test_student_1800_time_sync_and_events(void)
{
    fixture_t fx;
    rm_student_if_cfg_t cfg;
    rm_proto_frame_t frame;
    uint8_t payload[0x100];
    uint8_t req[16];
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    fx.stu = rm_student_if_create(&cfg);
    TEST_ASSERT(fx.stu != NULL);

    /* 0x1800 sub-command 0x0301 with valid ports -> cmd 0x29 echo. */
    memset(req, 0, sizeof(req));
    rm_put_le16(req + 0, 0x0301u);
    rm_put_le16(req + 2, 0x0100u);
    rm_put_le16(req + 4, 0x0001u);
    rm_put_le16(req + 6, 0x0001u);
    publish_cmd(fx.bus, RM_CMD_STUDENT_CMD, 0x93u, 0x80u, 0u, req, 12u);
    (void)rm_student_if_step(fx.stu, 1020u);
    got = wait_cmd(&fx, 1, 0x0029u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got >= 12);
    TEST_ASSERT_MEM_EQ(payload, req, 12u);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x80u);

    /* 0x0028 time sync: LE16 1 + 11 bytes -> 0x1801 echo. */
    memset(req, 0, sizeof(req));
    rm_put_le16(req, 1u);
    publish_cmd(fx.bus, RM_CMD_TIME_SYNC, 0x93u, 0x81u, 0u, req, 13u);
    (void)rm_student_if_step(fx.stu, 1030u);
    got = wait_1801_prefix(&fx, 0x01u, 0x00u, &frame, payload,
                           sizeof(payload), 3000u);
    TEST_ASSERT(got >= 13);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload), 1u);
    TEST_ASSERT(rm_get_le32(payload + 5u) != 0u ||
                rm_get_le32(payload + 9u) != 0u);

    /* 0x1000 event notify class 1, sender attr 5 -> 0x1801 0206 05. */
    memset(req, 0, sizeof(req));
    req[8] = 1u;
    publish_cmd(fx.bus, RM_CMD_ARMOR_HIT, 0x1au, 0x82u, 0x05u, req, 11u);
    (void)rm_student_if_step(fx.stu, 1040u);
    got = wait_1801_msg(&fx, 0x0206u, &frame, payload, sizeof(payload),
                        3000u);
    TEST_ASSERT(got >= 3);
    TEST_ASSERT_EQ_U64(payload[0], 0x02u);
    TEST_ASSERT_EQ_U64(payload[1], 0x06u);
    TEST_ASSERT_EQ_U64(payload[2], 0x05u);

    fixture_deinit(&fx);
}

static void test_student_shoot_report(void)
{
    fixture_t fx;
    rm_student_if_cfg_t cfg;
    rm_proto_frame_t frame;
    uint8_t payload[0x100];
    uint8_t req[0x20];
    float speed = 25.0f;
    float heat = 100.0f;
    unsigned seen_0207 = 0u;
    unsigned seen_warn = 0u;
    int got;
    int i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    fx.stu = rm_student_if_create(&cfg);
    TEST_ASSERT(fx.stu != NULL);
    rm_shooter_set_speed_threshold(fx.ps, 0u, 10.0f);
    rm_game_state_set_shoot_heat(fx.gs, 0u, 100.0f);
    rm_game_state_set_shoot_heat_threshold(fx.gs, 0u, 40.0f);

    memset(req, 0, sizeof(req));
    req[0] = 9u;
    rm_put_le_f32(req + 1u, speed);
    rm_put_le_f32(req + 5u, heat);
    publish_cmd(fx.bus, RM_CMD_SHOOTER_DETECT, 0x26u, 0x83u, 0u, req, 0x17u);
    (void)rm_student_if_step(fx.stu, 1050u);

    got = wait_1801_msg(&fx, 0x0207u, &frame, payload, sizeof(payload),
                        3000u);
    if (got >= 2) {
        seen_0207++;
        TEST_ASSERT_EQ_U64(payload[2], 9u);
        TEST_ASSERT_EQ_U64(payload[3], 1u);
        TEST_ASSERT_EQ_U64(payload[4], 100u);
        TEST_ASSERT_MEM_EQ(payload + 5, req + 1u, 4u);
        TEST_ASSERT_EQ_U64(got, 9u);
    }
    for (i = 0; i < 2; i++) {
        got = wait_1801_msg(&fx, 0x0206u, &frame, payload, sizeof(payload),
                            2000u);
        if (got < 2) {
            break;
        }
        seen_warn++;
        TEST_ASSERT(payload[2] == 0x20u || payload[2] == 0x30u);
    }
    TEST_ASSERT(seen_0207 >= 1u);
    TEST_ASSERT(seen_warn >= 2u);

    fixture_deinit(&fx);
}

static void test_student_angle_cache(void)
{
    fixture_t fx;
    rm_student_if_cfg_t cfg;
    uint8_t req[0x20];
    uint8_t pkt[0x10];
    float angle = 1.5f;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    fx.stu = rm_student_if_create(&cfg);
    TEST_ASSERT(fx.stu != NULL);

    memset(req, 0, sizeof(req));
    rm_put_le_f32(req, angle);
    memcpy(req + 4, "ABCD", 4u);
    memcpy(req + 8, "WXYZ", 4u);
    /* Shooter slot 1 (sender attr low 5 bits). */
    publish_cmd(fx.bus, RM_CMD_ROBOT_POSE, 0x1du, 0x83u, 0x01u, req, 12u);
    (void)rm_student_if_step(fx.stu, 2000u);

    /* Module 0x0C offline -> slot 0 (the other slot was not cached). */
    (void)rm_student_build_0203(fx.stu, pkt);
    TEST_ASSERT_MEM_EQ(pkt + 12, "\x00\x00\x00\x00", 4u);

    /* Inject slot 0 and make module 0x0C online -> slot 1 is used. */
    publish_cmd(fx.bus, RM_CMD_ROBOT_POSE, 0x1du, 0x83u, 0x00u, req, 12u);
    (void)rm_student_if_step(fx.stu, 2010u);
    rm_game_state_module_online_add(fx.gs, 0x0cu);
    (void)rm_student_build_0203(fx.stu, pkt);
    TEST_ASSERT_MEM_EQ(pkt + 12, req, 4u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* autotest                                                            */
/* ------------------------------------------------------------------ */

static void fx_scan_start(void *user)
{
    RM_UNUSED(user);
}

static int fx_scan_status(void *user)
{
    return ((fixture_t *)user)->scan_status;
}

static uint32_t fx_scan_count(void *user)
{
    return ((fixture_t *)user)->scan_count;
}

static const char *fx_scan_ssid(void *user, uint32_t index)
{
    static const char *const names[] = {"AP1", "AP2", "AP3"};

    RM_UNUSED(user);
    return index < 3u ? names[index] : "";
}

static void fx_camera_update(void *user)
{
    ((fixture_t *)user)->camera_updates++;
}

static void fx_scan_test_set(void *user, uint8_t mode)
{
    ((fixture_t *)user)->scan_test_mode = mode;
}

static void fx_language_update(void *user, int lang_index)
{
    fixture_t *fx = (fixture_t *)user;

    fx->language_updates++;
    fx->language_index = lang_index;
}

static rm_autotest_t *autotest_create(fixture_t *fx)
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
    cfg.wifi_scan_start = fx_scan_start;
    cfg.wifi_scan_status = fx_scan_status;
    cfg.wifi_scan_count = fx_scan_count;
    cfg.wifi_scan_ssid = fx_scan_ssid;
    cfg.camera_update = fx_camera_update;
    cfg.user = fx;
    return rm_autotest_create(&cfg);
}

static void test_autotest_registry_and_queries(void)
{
    fixture_t fx;
    rm_proto_frame_t frame;
    uint8_t payload[0x200];
    uint8_t req[8];
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.at = autotest_create(&fx);
    TEST_ASSERT(fx.at != NULL);

    TEST_ASSERT_EQ_U64(rm_autotest_module_count(fx.at), 4u);
    TEST_ASSERT_STR_EQ(rm_autotest_module_at(fx.at, 0u)->name,
                       "autotest_temp");
    TEST_ASSERT_STR_EQ(rm_autotest_module_at(fx.at, 1u)->name,
                       "protocol_auto");
    TEST_ASSERT_STR_EQ(rm_autotest_module_at(fx.at, 2u)->name,
                       "autotest_attr_id_type");
    TEST_ASSERT_STR_EQ(rm_autotest_module_at(fx.at, 3u)->name,
                       "autotest_wifi");
    TEST_ASSERT_EQ_U64(rm_autotest_case_count(fx.at, 0u, 0u), 5u);
    TEST_ASSERT_EQ_U64(rm_autotest_obse_count(fx.at, 0u, 0u), 4u);
    TEST_ASSERT_EQ_U64(rm_autotest_case_count(fx.at, 1u, 0u), 8u);
    TEST_ASSERT_EQ_U64(rm_autotest_obse_count(fx.at, 1u, 0u), 3u);
    TEST_ASSERT_EQ_U64(rm_autotest_case_count(fx.at, 2u, 0u), 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_obse_count(fx.at, 2u, 0u), 2u);

    /* Module info before entering mode: status 1 (not yet passed). */
    memset(req, 0, sizeof(req));
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_5, 0x75u, 0x80u, 0u, req, 0u);
    (void)rm_autotest_step(fx.at, 1000u);
    got = wait_cmd(&fx, 1, 0x00Eau, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 4);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload), 0u);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload + 2), 0u);

    /* Enter mode (0xEB payload[0]=1). */
    req[0] = 1u;
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_6, 0x75u, 0x80u, 0x05u, req, 1u);
    (void)rm_autotest_step(fx.at, 1010u);
    got = wait_cmd(&fx, 1, 0x00ECu, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 0x14);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(rm_get_be32(payload + 1), 3u);
    TEST_ASSERT_MEM_EQ(payload + 5, "RM_MC_AUTOTEST_", 15u);
    TEST_ASSERT(rm_autotest_mode_active(fx.at) == 1);

    /* Modules num -> 4 ok, 0 failed. */
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_5, 0x75u, 0x80u, 0u, req, 0u);
    (void)rm_autotest_step(fx.at, 1020u);
    got = wait_cmd(&fx, 1, 0x00Eau, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 4);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload), 4u);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload + 2), 0u);

    /* Module info slot 0 -> autotest_temp, 5 cases / 4 observables. */
    memset(req, 0, sizeof(req));
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_4, 0x75u, 0x80u, 0u, req, 2u);
    (void)rm_autotest_step(fx.at, 1030u);
    got = wait_cmd(&fx, 1, 0x00E8u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 8 + 13);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(payload[1], 0u);
    TEST_ASSERT_EQ_U64(payload[3], 13u);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload + 4), 5u);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload + 6), 4u);
    TEST_ASSERT_MEM_EQ(payload + 8, "autotest_temp", 13u);

    /* Group info (selector 0 -> power_ob). */
    memset(req, 0, sizeof(req));
    req[2] = 0u;
    rm_put_be16(req + 3, 0u);
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_3, 0x75u, 0x80u, 0u, req, 5u);
    (void)rm_autotest_step(fx.at, 1040u);
    got = wait_cmd(&fx, 1, 0x00E6u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 6 + 8);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload + 1), 0u);
    TEST_ASSERT_EQ_U64(payload[3], 8u);
    TEST_ASSERT_MEM_EQ(payload + 6, "power_ob", 8u);

    /* Case item 0 -> data1, type 0, flag 4, aux return_val. */
    memset(req, 0, sizeof(req));
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_2, 0x75u, 0x80u, 0u, req, 4u);
    (void)rm_autotest_step(fx.at, 1050u);
    got = wait_cmd(&fx, 1, 0x00E4u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got > 7);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(payload[1], 0u);
    TEST_ASSERT_EQ_U64(payload[2], 5u);
    TEST_ASSERT_EQ_U64(payload[3], 0x04u);
    TEST_ASSERT_EQ_U64(payload[4], 10u);
    TEST_ASSERT_MEM_EQ(payload + 7, "data1", 5u);
    TEST_ASSERT_MEM_EQ(payload + 12, "return_val", 10u);

    /* Observable item 3 -> obse_str (string type 10). */
    memset(req, 0, sizeof(req));
    rm_put_be16(req + 2, 3u);
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_1, 0x75u, 0x80u, 0u, req, 6u);
    (void)rm_autotest_step(fx.at, 1060u);
    got = wait_cmd(&fx, 1, 0x00E2u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 3 + 8);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(payload[1], 10u);
    TEST_ASSERT_MEM_EQ(payload + 3, "obse_str", 8u);

    /* 0xEF set case data -> 0xF0 success header + module/item echo. */
    memset(req, 0, sizeof(req));
    req[4] = 0xaau;
    req[5] = 0xbbu;
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_8, 0x75u, 0x80u, 0u, req, 6u);
    (void)rm_autotest_step(fx.at, 1070u);
    got = wait_cmd(&fx, 1, 0x00F0u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 5);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload + 1), 0u);
    TEST_ASSERT_EQ_U64(rm_get_be16(payload + 3), 0u);

    fixture_deinit(&fx);
}

static void test_autotest_observables_and_forward(void)
{
    fixture_t fx;
    rm_proto_frame_t frame;
    uint8_t payload[0x200];
    uint8_t req[8];
    int got;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.at = autotest_create(&fx);
    TEST_ASSERT(fx.at != NULL);

    req[0] = 1u;
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_6, 0x75u, 0x80u, 0x05u, req, 1u);
    (void)rm_autotest_step(fx.at, 1000u);
    TEST_ASSERT(wait_cmd(&fx, 1, 0x00ECu, &frame, payload, sizeof(payload),
                         3000u) == 0x14);

    /* Frequency module 0 = 10 packets/s. */
    memset(req, 0, sizeof(req));
    req[2] = 10u;
    publish_cmd(fx.bus, RM_CMD_AUTOTEST_REQ_7, 0x75u, 0x80u, 0u, req, 3u);
    (void)rm_autotest_step(fx.at, 1010u);
    TEST_ASSERT(wait_cmd(&fx, 1, 0x00EEu, &frame, payload, sizeof(payload),
                         3000u) == 1);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(rm_autotest_obse_frequency(fx.at, 0u), 10u);

    /* The temperature ramp runs on the 50 ms countdown; run enough steps
     * to reach the first update and then send observables. */
    for (i = 0u; i < 12u; i++) {
        (void)rm_autotest_step(fx.at, 1020u + i * 10u);
    }
    {
        int saw_ramp = 0;

        for (i = 0u; i < 8u; i++) {
            got = wait_cmd(&fx, 1, 0x00E0u, &frame, payload,
                           sizeof(payload), 1000u);
            if (got <= 6) {
                break;
            }
            TEST_ASSERT_EQ_U64(rm_get_be16(payload), 0u);
            if (payload[6] == 0x3fu &&
                (payload[7] != 0u || payload[8] != 0u ||
                 payload[9] != 0u)) {
                saw_ramp = 1;
            }
        }
        TEST_ASSERT(saw_ramp == 1);
    }

    /* 0x0030 forward mode switch is global. */
    req[0] = 2u;
    publish_cmd(fx.bus, RM_CMD_COMM_TEST, 0x12u, 0x80u, 0u, req, 1u);
    (void)rm_autotest_step(fx.at, 1200u);
    TEST_ASSERT_EQ_U64(rm_proto_engine_get_forward_mode(fx.engine), 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_forward_switch_count(fx.at), 1u);
    (void)rm_proto_engine_set_forward_mode(fx.engine, 0u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* linktest                                                            */
/* ------------------------------------------------------------------ */

static rm_linktest_t *linktest_create(fixture_t *fx)
{
    rm_linktest_cfg_t cfg;

    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx->bus;
    cfg.engine = fx->engine;
    cfg.hal = fx->hal;
    cfg.sysparam = fx->sp;
    cfg.wifi_scan_ssid_test_set = fx_scan_test_set;
    cfg.language_update = fx_language_update;
    cfg.user = fx;
    return rm_linktest_create(&cfg);
}

static void test_linktest_reports_and_lost(void)
{
    fixture_t fx;
    rm_proto_frame_t frame;
    uint8_t payload[0x200];
    uint8_t req[0x20];
    int got;
    uint16_t i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.lt = linktest_create(&fx);
    TEST_ASSERT(fx.lt != NULL);

    /* 0x99: interval 1, count 2, payload length 4. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 1u);
    rm_put_le32(req + 4, 2u);
    rm_put_le16(req + 8, 4u);
    publish_cmd(fx.bus, RM_CMD_TEST_DELAY_ENV_DATA, 0x200u, 0x80u, 0u, req, 12u);
    (void)rm_linktest_step(fx.lt, 1000u);
    TEST_ASSERT_EQ_INT(rm_linktest_countdown(fx.lt), 1);
    TEST_ASSERT_EQ_U64(rm_linktest_report_count(fx.lt), 1u);

    got = wait_cmd(&fx, 0, RM_CMD_SERVERTEST_REPORT, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 0x1c + 4);
    TEST_ASSERT_EQ_U64(frame.version, RM_PROTO_VERSION_V0);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x0fu);
    TEST_ASSERT_EQ_U64(payload[4], 4u);
    TEST_ASSERT_EQ_U64(payload[0x16], 0xffu);
    TEST_ASSERT_EQ_U64(payload[0x17], 0xffu);
    TEST_ASSERT_EQ_U64(payload[0x18], 0x1fu);
    TEST_ASSERT_EQ_INT(rm_linktest_countdown(fx.lt), 1);

    (void)rm_linktest_step(fx.lt, 1010u);
    got = wait_cmd(&fx, 0, RM_CMD_SERVERTEST_REPORT, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 0x1c + 4);
    TEST_ASSERT_EQ_INT(rm_linktest_countdown(fx.lt), 0);
    TEST_ASSERT_EQ_U64(rm_linktest_report_count(fx.lt), 2u);

    /* 0x91 rx stats -> 0x93 echo. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 5u);
    rm_put_le32(req + 4, 1000u);
    rm_put_le32(req + 8, 0xdeadbeefu);
    publish_cmd(fx.bus, RM_CMD_TEST_DELAY_DOWN_DATA, 0x200u, 0x80u, 0u, req, 12u);
    (void)rm_linktest_step(fx.lt, 1030u);
    got = wait_cmd(&fx, 1, 0x0093u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 12);
    TEST_ASSERT_MEM_EQ(payload, req, 12u);
    TEST_ASSERT(rm_linktest_lost_ranges(fx.lt) >= 1u);

    /* 0x92 lost report -> 0x94 with the LE16 lost table at +10. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 10u);
    publish_cmd(fx.bus, RM_CMD_TEST_DELAY_DOWN_COMPLETE, 0x200u, 0x80u, 0u, req, 4u);
    (void)rm_linktest_step(fx.lt, 1040u);
    got = wait_cmd(&fx, 1, 0x0094u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 0x1ef);
    TEST_ASSERT_EQ_U64(payload[9], 8u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 10), 0u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 12), 1u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 14), 2u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 16), 3u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 18), 4u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 20), 6u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 22), 7u);
    TEST_ASSERT_EQ_U64(rm_get_le16(payload + 24), 8u);
    for (i = 25u; i < 0x1efu; i++) {
        if (payload[i] != 0u) {
            break;
        }
    }
    TEST_ASSERT(i == 0x1efu);

    fixture_deinit(&fx);
}

static void test_linktest_commands_and_retry_hook(void)
{
    fixture_t fx;
    rm_proto_frame_t frame;
    uint8_t payload[0x200];
    uint8_t req[0x40];
    int got;
    uint8_t wire[64];
    rm_proto_frame_params_t params;
    size_t wire_len = 0u;
    size_t consumed = 0u;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.lt = linktest_create(&fx);
    TEST_ASSERT(fx.lt != NULL);

    /* 0x101 -> 0x102 echo with retry 5 / period 1000 / band 1. */
    memset(req, 0, sizeof(req));
    memcpy(req, "linktest", 8u);
    publish_cmd(fx.bus, RM_CMD_SERVERTEST_CFG, 0x1fu, 0x80u, 0u, req, 8u);
    (void)rm_linktest_step(fx.lt, 1100u);
    got = wait_cmd(&fx, 1, RM_CMD_SERVERTEST_CFG_ACK, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 8);
    TEST_ASSERT_MEM_EQ(payload, req, 8u);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x80u);
    TEST_ASSERT_EQ_U64(frame.flags & 0x60u, 0x20u);

    /* Incoming 0x102 is answered with a 0x102 echo (retry 2 / 500 ms). */
    memset(req, 0, sizeof(req));
    memcpy(req, "abc", 3u);
    publish_cmd(fx.bus, RM_CMD_SERVERTEST_CFG_ACK, 0x15u, 0x80u, 0u, req, 3u);
    (void)rm_linktest_step(fx.lt, 1105u);
    got = wait_cmd(&fx, 1, RM_CMD_SERVERTEST_CFG_ACK, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 3);
    TEST_ASSERT_MEM_EQ(payload, req, 3u);
    TEST_ASSERT_EQ_U64(frame.flags & 0x60u, 0x20u);

    /* 0x1414 sub-command 3 -> identity reply. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 3u);
    publish_cmd(fx.bus, RM_CMD_SERVER_TEST, 0x3du, 0x80u, 0u, req, 6u);
    (void)rm_linktest_step(fx.lt, 1110u);
    got = wait_cmd(&fx, 1, RM_CMD_SERVER_TEST, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 0x2c);
    TEST_ASSERT_EQ_U64(payload[0], 3u);
    TEST_ASSERT_EQ_U64(payload[4], 7u);
    TEST_ASSERT_EQ_U64(payload[5], 1u);

    /* ServerTestDownlinkRetryHook(): increment the LE16 counter at +0x1B
     * and refresh both CRCs. */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 1u;
    params.sender_robot_type = 0x80u;
    params.sender_robot_id = 0u;
    params.receiver_robot_type = 0x0fu;
    params.sender_module_type = 0x80u;
    params.cmd_id = RM_CMD_SERVERTEST_CFG;
    params.payload = req;
    params.payload_len = 16u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    TEST_ASSERT(wire_len > 0x1eu);
    TEST_ASSERT_EQ_U64(rm_get_le16(wire + 0x1b), 0u);
    rm_linktest_downlink_retry_hook(fx.lt, wire, wire_len);
    TEST_ASSERT_EQ_U64(rm_get_le16(wire + 0x1b), 1u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(wire, wire_len, &frame,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(consumed, wire_len);
    rm_linktest_downlink_retry_hook(fx.lt, wire, wire_len);
    TEST_ASSERT_EQ_U64(rm_get_le16(wire + 0x1b), 2u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(wire, wire_len, &frame,
                                             &consumed),
                       RM_OK);

    /* 0x1414 sub-command 12 changes the server port. */
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 12u);
    req[4] = 1u;
    publish_cmd(fx.bus, RM_CMD_SERVER_TEST, 0x3du, 0x80u, 0u, req, 6u);
    (void)rm_linktest_step(fx.lt, 1120u);
    TEST_ASSERT_EQ_U64(rm_proto_engine_server_port(fx.engine), 1u);

    fixture_deinit(&fx);
}

static void test_linktest_stats_record(void)
{
    fixture_t fx;
    rm_linktest_t *lt;
    uint8_t frame[0x200];
    uint32_t now;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    lt = linktest_create(&fx);
    TEST_ASSERT(lt != NULL);
    now = 5000u;
    (void)rm_linktest_step(lt, now);

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[1] = (RM_PROTO_VERSION_V1 << 4) | 0x00u;
    frame[2] = 0x1cu;
    frame[8] = 0x80u;
    frame[13] = 0x01u;
    frame[14] = 0x00u;
    /* seq low16 = 3, probe timestamp = now-10, interval sources 10/20. */
    rm_put_be32(frame + 0x0f, 3u);
    rm_put_be32(frame + 0x0f + 0x0a, now - 10u);
    rm_put_be32(frame + 0x0f + 0x0e, 0u);
    rm_put_be32(frame + 0x0f + 0x12, 0x0a000000u);
    frame[0x0f + 0x19] = 1u;
    frame[0x0f + 0x1a] = 2u;
    frame[0x0f + 0x1b] = 3u;
    rm_linktest_stats_record_cb(lt, frame, 0x0f + 0x1cu);
    TEST_ASSERT_EQ_U64(rm_linktest_module_count(lt), 1u);
    {
        const rm_linktest_module_t *m = rm_linktest_module_at(lt, 0u);

        TEST_ASSERT(m != NULL);
        TEST_ASSERT_EQ_U64(m->robot_id, 1u);
        TEST_ASSERT_EQ_U64(m->robot_type, 3u);
        TEST_ASSERT_EQ_U64(m->module_attr, 2u);
        TEST_ASSERT_EQ_U64(m->recv_count, 1u);
        TEST_ASSERT_EQ_U64(m->delay_sum, 10u);
        TEST_ASSERT_EQ_U64(m->delay_min, 10u);
        TEST_ASSERT_EQ_U64(m->delay_max, 10u);
    }
    TEST_ASSERT_EQ_U64(rm_linktest_stats_records(lt), 1u);
    rm_linktest_destroy(lt);
    fx.lt = NULL;
    fixture_deinit(&fx);
}

/*
 * P0-15: the low-buffer warning is a 1-byte store (info_pkt[0] = 0x40);
 * bytes 1..3 of the shared scratch must survive into the next 0x0202.
 */
static void test_student_low_buffer_single_byte(void)
{
    fixture_t fx;
    rm_student_if_cfg_t cfg;
    uint8_t pkt[0x1b];
    uint8_t out[0x10];
    uint8_t power[0x30];
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    fx.stu = rm_student_if_create(&cfg);
    TEST_ASSERT(fx.stu != NULL);

    rm_game_state_set_level(fx.gs, 7u);
    rm_game_state_set_cur_hp(fx.gs, 0x1234);
    rm_game_state_set_max_hp(fx.gs, 0x2000);
    (void)rm_student_build_0201(fx.stu, pkt);
    TEST_ASSERT_EQ_U64(pkt[1], 7u);
    TEST_ASSERT_EQ_U64(pkt[2], 0x34u);
    TEST_ASSERT_EQ_U64(pkt[3], 0x12u);

    /* Force a low-buffer warning: power > threshold, calc buffer <= 0. */
    {
        rm_robot_power_cfg_t pcfg;

        memset(&pcfg, 0, sizeof(pcfg));
        pcfg.threshold = 60;
        pcfg.limit = 0;
        rm_power_mgr_calc_init(fx.ps, &pcfg);
    }
    memset(power, 0, sizeof(power));
    rm_put_le_f32(power + 0, 12.0f);
    rm_put_le_f32(power + 8, 100.0f); /* channel 0 power */
    rm_put_le_f32(power + 12, 0.0f);  /* channel 0 buffer */
    rm_power_mgr_data_update(fx.ps, power);
    for (i = 0u; i < 10u; i++) {
        (void)rm_student_if_step(fx.stu, 2000u + i * 10u);
    }
    TEST_ASSERT_EQ_U64(rm_student_0206_count(fx.stu), 1u);

    (void)rm_student_build_0202(fx.stu, out);
    TEST_ASSERT_EQ_U64(out[0], 0x40u); /* warning byte only */
    TEST_ASSERT_EQ_U64(out[1], 7u);    /* level survives */
    TEST_ASSERT_EQ_U64(out[2], 0x34u); /* HP low byte survives */
    TEST_ASSERT_EQ_U64(out[3], 0x12u); /* HP high byte survives */

    fixture_deinit(&fx);
}

/* P1-1: student 0x1700 is latest-value; 0x0203 uses the newest payload. */
static void test_student_uwb_latest_value(void)
{
    fixture_t fx;
    rm_student_if_cfg_t cfg;
    uint8_t frame[0x40];
    uint8_t out[0x10];
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    fx.stu = rm_student_if_create(&cfg);
    TEST_ASSERT(fx.stu != NULL);

    for (i = 0u; i < 3u; i++) {
        memset(frame, 0, sizeof(frame));
        frame[0] = RM_PROTO_SOF;
        memset(frame + 15u, (int)(0x50u + i), 12u);
        TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1700u, frame, 0x25u) >
                    0u);
    }
    /* First step arms send_power_flag, second builds 0x0203. */
    (void)rm_student_if_step(fx.stu, 3000u);
    (void)rm_student_if_step(fx.stu, 3010u);
    (void)rm_student_build_0203(fx.stu, out);
    TEST_ASSERT_EQ_U64(out[0], 0x52u);
    TEST_ASSERT_EQ_U64(out[11], 0x52u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Batch 4B regressions                                                */
/* ------------------------------------------------------------------ */

static void autotest_mode(fixture_t *fx)
{
    uint8_t req[2];
    uint8_t reply[0x20];

    memset(req, 0, sizeof(req));
    req[0] = 1u;
    publish_cmd(fx->bus, RM_CMD_AUTOTEST_REQ_6, 0x75u, 0x80u, 0x05u, req, 1u);
    (void)rm_autotest_step(fx->at, 1000u);
    TEST_ASSERT(rm_autotest_mode_active(fx->at) == 1);
    TEST_ASSERT(wait_cmd(fx, 1, 0x00ECu, NULL, reply, sizeof(reply),
                         3000u) == 0x14);
}

static void publish_case_data(fixture_t *fx, uint8_t module,
                              uint16_t index, const uint8_t *data,
                              size_t len)
{
    uint8_t req[0x40];

    memset(req, 0, sizeof(req));
    rm_put_be16(req, module);
    rm_put_be16(req + 2u, index);
    if (len > 0u) {
        memcpy(req + 4u, data, len);
    }
    publish_cmd(fx->bus, RM_CMD_AUTOTEST_REQ_8, 0x75u, 0x80u, 0u, req,
                len + 4u);
    (void)rm_autotest_step(fx->at, 1100u);
}

/* Golden 0x0103 probe wire fixture + 0x0104 matching statistics. */
static void test_link_test_wire_fixture(void)
{
    fixture_t fx;
    rm_proto_link_test_t *lt;
    void *handle;
    rm_proto_frame_t frame;
    uint8_t payload[0x200];
    uint8_t echo[0x40];
    uint8_t pkt[0x40];
    rm_proto_link_test_results_t snap;
    int got;
    uint32_t seq;
    uint32_t id;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    lt = rm_proto_engine_link_test(fx.engine);
    TEST_ASSERT(lt != NULL);
    handle = protocol_link_test_start(lt, 0x05510000u, 100u, 2u, 50u, 2u);
    TEST_ASSERT(handle != NULL);

    got = wait_cmd(&fx, 0, 0x0103u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got == 114);
    TEST_ASSERT_EQ_U64(frame.version, RM_PROTO_VERSION_V1);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x05u);
    TEST_ASSERT_EQ_U64(frame.receiver_module_type, 0x02u);
    TEST_ASSERT_EQ_U64(frame.receiver_module_attr, 0x11u);
    TEST_ASSERT_EQ_U64(payload[0], 0u); /* fresh probe aux byte */
    seq = rm_get_be32(payload + 1u);
    id = rm_get_be32(payload + 9u);
    TEST_ASSERT(seq <= 1u); /* first two probe sequences are 0 and 1 */
    TEST_ASSERT_EQ_U64(id, 0u); /* first test id allocated by the engine */
    TEST_ASSERT(rm_get_be32(payload + 5u) != 0u);
    {
        unsigned i;

        for (i = 13u; i < 114u; i++) {
            TEST_ASSERT_EQ_U64(payload[i], 0u);
            if (payload[i] != 0u) {
                break;
            }
        }
    }

    /* Echo the exact golden fields: id +9, seq +1, timestamp +5. */
    memset(&frame, 0, sizeof(frame));
    memset(pkt, 0, sizeof(pkt));
    frame.cmd_id = 0x0104u;
    frame.version = RM_PROTO_VERSION_V1;
    frame.sender_robot_type = 0x05u;
    frame.sender_module_type = 0x02u;
    memcpy(pkt + 0x0fu, payload, 13u);
    pkt[0x0fu] = 7u; /* payload[0] folds into the aux sum */
    protocol_link_test_pack_handle(lt, &frame, pkt, 0x0fu + 13u);
    (void)rm_proto_link_test_get_results_copy(lt, &snap);
    TEST_ASSERT(snap.sent >= 1u);
    TEST_ASSERT_EQ_U64(snap.recv, 1u);
    TEST_ASSERT_EQ_U64(snap.lost_total, snap.sent - snap.recv);
    TEST_ASSERT_EQ_U64(snap.aux_sum, 7u);
    TEST_ASSERT_EQ_U64(snap.out_of_order, 0u);

    /* Duplicate echo: id matches but the sequence is no longer pending. */
    protocol_link_test_pack_handle(lt, &frame, pkt, 0x0fu + 13u);
    TEST_ASSERT_EQ_U64(rm_proto_link_test_out_of_order(lt), 1u);

    protocol_link_test_relase(lt, handle);
    fixture_deinit(&fx);
    (void)echo;
}

/*
 * P1-9: the golden 0x100 clamp belongs to the probe PAYLOAD-LENGTH
 * parameter, not to the probe count.  A 300-probe test keeps count 300;
 * a 0x300-byte payload request is clamped to 0x100 data bytes (wire
 * 0x0103 body = 0x10e).  A fresh 0x0104 echo keeps the observed retry
 * byte 0 (both payload[0] and payload[13]).
 */
static void test_link_test_payload_and_retry_bytes(void)
{
    fixture_t fx;
    rm_proto_link_test_t *lt;
    void *handle;
    rm_proto_frame_t frame;
    rm_proto_frame_params_t params;
    rm_proto_link_test_results_t snap;
    uint8_t payload[0x200];
    uint8_t wire[0x40];
    uint8_t peer[14];
    size_t wire_len;
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    lt = rm_proto_engine_link_test(fx.engine);
    TEST_ASSERT(lt != NULL);

    /* Probe count is no longer artificially capped at 256. */
    handle = protocol_link_test_start(lt, 0x05510000u, 100u, 300u, 0u, 0u);
    TEST_ASSERT(handle != NULL);
    (void)rm_proto_link_test_get_results_copy(lt, &snap);
    TEST_ASSERT_EQ_U64(snap.send_count, 300u);
    protocol_link_test_relase(lt, handle);
    while (wait_cmd(&fx, 0, 0x0103u, &frame, payload, sizeof(payload),
                    100u) >= 0) {
    }

    /* Payload-length parameter is clamped to the golden 0x100 bound. */
    handle = protocol_link_test_start(lt, 0x05510000u, 0x300u, 1u, 0u, 0u);
    TEST_ASSERT(handle != NULL);
    got = wait_cmd(&fx, 0, 0x0103u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT_EQ_INT(got, (int)(0x100u + 0x0eu));
    TEST_ASSERT_EQ_U64(payload[0], 0u);  /* fresh probe aux/retry byte */
    TEST_ASSERT_EQ_U64(payload[13], 0u); /* payload data zeroed */
    protocol_link_test_step(lt, rm_now_ms() + 2000u);
    protocol_link_test_relase(lt, handle);

    /*
     * Inbound 0x0103 (14-byte body, retry byte 0) is answered with a
     * 0x0104 echo carrying the same fields; the echo retry byte is 0.
     */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 7u;
    /* Wildcard source/receiver so the engine accepts the frame locally. */
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.sender_module_type = 0x02u;
    params.sender_module_attr = 0x11u;
    params.receiver_robot_type = 0xffu;
    params.cmd_id = 0x0103u;
    memset(peer, 0, sizeof(peer));
    rm_put_be32(peer + 1u, 0u);
    rm_put_be32(peer + 5u, 1u);
    rm_put_be32(peer + 9u, 0u);
    peer[13] = 0u; /* golden fresh probe retry hook byte */
    params.payload = peer;
    params.payload_len = sizeof(peer);
    wire_len = 0u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    TEST_ASSERT(wire_len > 0u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 wire, wire_len),
                       RM_OK);
    got = wait_cmd(&fx, 0, 0x0104u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT_EQ_INT(got, 14);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(payload[13], 0u);
    TEST_ASSERT_EQ_U64(frame.version, RM_PROTO_VERSION_V1);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0xffu);

    fixture_deinit(&fx);
}

/*
 * P1-9: golden protocol_link_test_resend_flush_hook() loads the two
 * command bytes at frame+13/+14 with a big-endian 16-bit access, but the
 * canonical v1 wire layout stores cmd low at +13 and cmd high at +14.
 * The golden hook therefore never matches a canonical 0x0103/0x0104
 * frame: the first retry leaves the retry counter at 0 (and a 0x0104
 * echo keeps its payload[0] byte).  A deliberately byte-swapped frame
 * enters the 0x0103 counter / 0x0104 payload-write branch exactly as on
 * the MIPS target.
 */
static void test_link_test_retry_hook_golden_accounting(void)
{
    fixture_t fx;
    rm_proto_link_test_t *lt;
    void *handle;
    rm_proto_frame_t frame;
    rm_proto_frame_params_t params;
    rm_proto_link_test_results_t snap;
    uint8_t payload[0x200];
    uint8_t probe[16];
    uint8_t wire[64];
    size_t wire_len = 0u;
    uint32_t id;
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    lt = rm_proto_engine_link_test(fx.engine);
    TEST_ASSERT(lt != NULL);
    handle = protocol_link_test_start(lt, 0x05510000u, 13u, 1u, 50u, 2u);
    TEST_ASSERT(handle != NULL);
    got = wait_cmd(&fx, 0, 0x0103u, &frame, payload, sizeof(payload),
                   3000u);
    TEST_ASSERT(got >= 13);
    id = rm_get_be32(payload + 9u);

    memset(probe, 0, sizeof(probe));
    rm_put_be32(probe + 9u, id); /* reply match key at payload +9 */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 1u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0x05u;
    params.receiver_module_type = 0x02u;
    params.receiver_module_attr = 0x11u;
    params.cmd_id = 0x0103u;
    params.payload = probe;
    params.payload_len = 13u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    TEST_ASSERT(wire_len >= 30u);
    /* Canonical wire order: command id low at +13, high at +14. */
    TEST_ASSERT_EQ_U64(wire[13], 0x03u);
    TEST_ASSERT_EQ_U64(wire[14], 0x01u);

    /*
     * First retry (attempt = 1) of the canonical frame: the golden
     * big-endian load yields 0x0301, so no branch runs and retries
     * stays exactly 0.
     */
    protocol_link_test_resend_flush_hook(lt, wire, wire_len, 1u);
    TEST_ASSERT_EQ_INT(rm_proto_link_test_get_results_copy(lt, &snap),
                       RM_OK);
    TEST_ASSERT_EQ_U64(snap.retries, 0u);

    /* A byte-swapped 0x0103 image is what the golden compare matches. */
    wire[13] = 0x01u;
    wire[14] = 0x03u;
    protocol_link_test_resend_flush_hook(lt, wire, wire_len, 1u);
    TEST_ASSERT_EQ_INT(rm_proto_link_test_get_results_copy(lt, &snap),
                       RM_OK);
    TEST_ASSERT_EQ_U64(snap.retries, 1u);

    /* 0x0104: canonical echo keeps payload[0]; swapped image rewrites it. */
    params.cmd_id = 0x0104u;
    params.payload_len = 13u;
    probe[0] = 0x5au;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(wire[13], 0x04u);
    TEST_ASSERT_EQ_U64(wire[14], 0x01u);
    protocol_link_test_resend_flush_hook(lt, wire, wire_len, 3u);
    TEST_ASSERT_EQ_U64(wire[15], 0x5au);
    wire[13] = 0x01u;
    wire[14] = 0x04u;
    protocol_link_test_resend_flush_hook(lt, wire, wire_len, 3u);
    TEST_ASSERT_EQ_U64(wire[15], 3u);

    protocol_link_test_relase(lt, handle);
    fixture_deinit(&fx);
}

static void test_autotest_wifi_scan_status(void)
{
    fixture_t fx;
    uint8_t data[2];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.at = autotest_create(&fx);
    TEST_ASSERT(fx.at != NULL);
    autotest_mode(&fx);

    /* Failed scan must be reported as failure, never success. */
    fx.scan_status = 1;
    fx.scan_count = 0u;
    data[0] = 0u;
    data[1] = 0u;
    publish_case_data(&fx, 3u, 0u, data, 0u);
    TEST_ASSERT_EQ_U64(rm_autotest_last_case_status(fx.at), 1u);
    TEST_ASSERT_EQ_U64(rm_autotest_wifi_scan_status(fx.at), 1u);
    TEST_ASSERT_EQ_U64(rm_autotest_wifi_scan_count(fx.at), 0u);

    /* Completed scan (status 2) succeeds and caches the list. */
    fx.scan_status = 2;
    fx.scan_count = 3u;
    publish_case_data(&fx, 3u, 0u, data, 0u);
    TEST_ASSERT_EQ_U64(rm_autotest_last_case_status(fx.at), 0u);
    TEST_ASSERT_EQ_U64(rm_autotest_wifi_scan_status(fx.at), 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_wifi_scan_count(fx.at), 3u);

    fixture_deinit(&fx);
}

static void test_autotest_identity_type_zero_once(void)
{
    fixture_t fx;
    uint8_t data[2];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.at = autotest_create(&fx);
    TEST_ASSERT(fx.at != NULL);
    autotest_mode(&fx);

    data[0] = 5u;
    data[1] = 0u; /* robot type 0 is applied, not skipped */
    publish_case_data(&fx, 2u, 0u, data, 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_last_case_status(fx.at), 0u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 5u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_type(fx.sp), 0u);
    TEST_ASSERT_EQ_INT(fx.camera_updates, 1); /* exactly once */

    fixture_deinit(&fx);
}

static void test_autotest_0030_emits_no_reply(void)
{
    fixture_t fx;
    uint8_t req[2];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.at = autotest_create(&fx);
    TEST_ASSERT(fx.at != NULL);
    autotest_mode(&fx);

    req[0] = 2u;
    publish_cmd(fx.bus, RM_CMD_COMM_TEST, 0x12u, 0x80u, 0u, req, 1u);
    (void)rm_autotest_step(fx.at, 1200u);
    TEST_ASSERT_EQ_U64(rm_proto_engine_get_forward_mode(fx.engine), 2u);
    TEST_ASSERT_EQ_U64(rm_autotest_forward_switch_count(fx.at), 1u);
    TEST_ASSERT_EQ_INT(wait_cmd(&fx, 1, 0x0031u, NULL, NULL, 0u, 300u),
                       -1);
    (void)rm_proto_engine_set_forward_mode(fx.engine, 0u);

    fixture_deinit(&fx);
}

static void test_linktest_1414_scan_arg_and_language(void)
{
    fixture_t fx;
    uint8_t req[8];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.lt = linktest_create(&fx);
    TEST_ASSERT(fx.lt != NULL);

    memset(req, 0, sizeof(req));
    rm_put_le32(req, 7u);
    req[4] = 1u;
    publish_cmd(fx.bus, RM_CMD_SERVER_TEST, 0x3du, 0x80u, 0u, req, 6u);
    (void)rm_linktest_step(fx.lt, 1000u);
    TEST_ASSERT_EQ_U64(rm_linktest_scan_test_mode(fx.lt), 1u);
    TEST_ASSERT_EQ_U64(fx.scan_test_mode, 1u);

    rm_sysparam_set_fun_en(fx.sp, 2u, 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 2), 1);
    memset(req, 0, sizeof(req));
    rm_put_le32(req, 13u);
    req[4] = 0u;
    publish_cmd(fx.bus, RM_CMD_SERVER_TEST, 0x3du, 0x80u, 0u, req, 6u);
    (void)rm_linktest_step(fx.lt, 1010u);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 2), 0);
    TEST_ASSERT_EQ_INT(fx.language_updates, 1);
    TEST_ASSERT_EQ_INT(fx.language_index, 0);

    /* No change -> no second live relabel. */
    publish_cmd(fx.bus, RM_CMD_SERVER_TEST, 0x3du, 0x80u, 0u, req, 6u);
    (void)rm_linktest_step(fx.lt, 1020u);
    TEST_ASSERT_EQ_INT(fx.language_updates, 1);

    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_student_periodic_packets);
    RUN_TEST(test_student_0201_layout);
    RUN_TEST(test_student_1800_time_sync_and_events);
    RUN_TEST(test_student_shoot_report);
    RUN_TEST(test_student_angle_cache);
    RUN_TEST(test_student_low_buffer_single_byte);
    RUN_TEST(test_student_uwb_latest_value);
    RUN_TEST(test_autotest_registry_and_queries);
    RUN_TEST(test_autotest_observables_and_forward);
    RUN_TEST(test_linktest_reports_and_lost);
    RUN_TEST(test_linktest_commands_and_retry_hook);
    RUN_TEST(test_linktest_stats_record);
    RUN_TEST(test_link_test_wire_fixture);
    RUN_TEST(test_link_test_retry_hook_golden_accounting);
    RUN_TEST(test_link_test_payload_and_retry_bytes);
    RUN_TEST(test_autotest_wifi_scan_status);
    RUN_TEST(test_autotest_identity_type_zero_once);
    RUN_TEST(test_autotest_0030_emits_no_reply);
    RUN_TEST(test_linktest_1414_scan_arg_and_language);
    return rm_test_summary("test_student_if_autotest_linktest");
}
