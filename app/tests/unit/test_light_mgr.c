/*
 * RM MC02 v2 - five-channel light manager wire-exact tests.
 *
 * Every expected frame was derived from the golden 5 x 29 descriptor table
 * (.data 0x004893e0) and the light_manager_* payload builders.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/core/endian.h"
#include "rm/core/event_bus.h"
#include "rm/domain/game_state.h"
#include "rm/domain/light_mgr.h"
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

#define MAX_RECORDS 64u
#define MAX_PAYLOAD 0x120u

typedef struct frame_rec {
    uint16_t cmd;
    uint8_t version;
    uint8_t receiver_type;
    uint8_t receiver_module_type;
    uint8_t receiver_module_attr;
    uint8_t flags;
    size_t payload_len;
    uint8_t payload[MAX_PAYLOAD];
} frame_rec_t;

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
    rm_errno_db_t *db;
    rm_light_mgr_t *light;
    frame_rec_t recs[MAX_RECORDS];
    size_t rec_count;
    uint8_t stream[16384];
    size_t stream_len;
    uint64_t now;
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
    rm_errno_db_cfg_t dcfg;
    rm_light_mgr_cfg_t lcfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_light_XXXXXX");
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
    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.engine = fx->engine;
    fx->ps = rm_power_shooter_create(&pcfg);
    if (fx->ps == NULL) {
        return -1;
    }
    memset(&dcfg, 0, sizeof(dcfg));
    dcfg.game_state = fx->gs;
    fx->db = rm_errno_db_create(&dcfg);
    if (fx->db == NULL) {
        return -1;
    }
    memset(&lcfg, 0, sizeof(lcfg));
    lcfg.bus = fx->bus;
    lcfg.engine = fx->engine;
    lcfg.sysparam = fx->sp;
    lcfg.robot_cfg = fx->rc;
    lcfg.game_state = fx->gs;
    lcfg.power = fx->ps;
    lcfg.errno_db = fx->db;
    fx->light = rm_light_mgr_create(&lcfg);
    if (fx->light == NULL) {
        return -1;
    }
    if (rm_proto_engine_start(fx->engine) != RM_OK) {
        return -1;
    }
    fx->now = 1000u;
    return 0;
}

static void fixture_deinit(fixture_t *fx)
{
    if (fx->light != NULL) {
        rm_light_mgr_destroy(fx->light);
    }
    if (fx->db != NULL) {
        rm_errno_db_destroy(fx->db);
    }
    if (fx->ps != NULL) {
        rm_power_shooter_destroy(fx->ps);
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
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)rmdir(fx->dir);
}

static void collect(fixture_t *fx)
{
    uint64_t deadline = rm_now_ms() + 200u;
    uint8_t tmp[4096];

    while (rm_now_ms() < deadline) {
        size_t got = rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                             sizeof(tmp));

        if (got == 0u) {
            rm_sleep_ms(2u);
            continue;
        }
        if (fx->stream_len + got > sizeof(fx->stream)) {
            break;
        }
        memcpy(fx->stream + fx->stream_len, tmp, got);
        fx->stream_len += got;
    }
    while (fx->stream_len > 0u) {
        rm_proto_frame_t frame;
        size_t consumed = 0u;
        rm_err_t rc;

        if (fx->stream[0] != RM_PROTO_SOF) {
            memmove(fx->stream, fx->stream + 1, fx->stream_len - 1u);
            fx->stream_len--;
            continue;
        }
        rc = rm_proto_frame_decode(fx->stream, fx->stream_len, &frame,
                                   &consumed);
        if (rc == RM_ERR_AGAIN) {
            break;
        }
        if (rc != RM_OK || consumed == 0u) {
            memmove(fx->stream, fx->stream + 1, fx->stream_len - 1u);
            fx->stream_len--;
            continue;
        }
        if (fx->rec_count < MAX_RECORDS) {
            frame_rec_t *rec = &fx->recs[fx->rec_count];

            memset(rec, 0, sizeof(*rec));
            rec->cmd = frame.cmd_id;
            rec->version = frame.version;
            rec->receiver_type = frame.receiver_robot_type;
            rec->receiver_module_type = frame.receiver_module_type;
            rec->receiver_module_attr = frame.receiver_module_attr;
            rec->flags = frame.flags;
            rec->payload_len = frame.payload_len < MAX_PAYLOAD
                                   ? frame.payload_len
                                   : MAX_PAYLOAD;
            memcpy(rec->payload, frame.payload, rec->payload_len);
            fx->rec_count++;
        }
        memmove(fx->stream, fx->stream + consumed,
                fx->stream_len - consumed);
        fx->stream_len -= consumed;
    }
}

static void frames_clear(fixture_t *fx)
{
    uint8_t tmp[4096];

    /* Let the transmitter flush earlier frames, then discard them. */
    rm_sleep_ms(10u);
    while (rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                   sizeof(tmp)) > 0u) {
    }
    fx->rec_count = 0u;
    fx->stream_len = 0u;
}

static void step(fixture_t *fx)
{
    rm_light_mgr_step(fx->light, fx->now);
    fx->now += RM_LIGHT_LOOP_PERIOD_MS;
}

static void step_n(fixture_t *fx, unsigned n)
{
    unsigned i;

    for (i = 0u; i < n; i++) {
        step(fx);
    }
}

static const frame_rec_t *find_rec(fixture_t *fx, uint16_t cmd,
                                   unsigned occurrence)
{
    size_t i;
    unsigned seen = 0u;

    for (i = 0u; i < fx->rec_count; i++) {
        if (fx->recs[i].cmd == cmd) {
            if (seen == occurrence) {
                return &fx->recs[i];
            }
            seen++;
        }
    }
    return NULL;
}

/* Find the first record with cmd and an exact payload. */
static const frame_rec_t *find_payload(fixture_t *fx, uint16_t cmd,
                                       const void *payload, size_t len)
{
    size_t i;

    for (i = 0u; i < fx->rec_count; i++) {
        const frame_rec_t *rec = &fx->recs[i];

        if (rec->cmd == cmd && rec->payload_len >= len &&
            memcmp(rec->payload, payload, len) == 0) {
            return rec;
        }
    }
    return NULL;
}

/* Find a 0x002b record for one light colour channel. */
static const frame_rec_t *find_color2b(fixture_t *fx, uint8_t channel,
                                       unsigned occurrence)
{
    size_t i;
    unsigned seen = 0u;

    for (i = 0u; i < fx->rec_count; i++) {
        const frame_rec_t *rec = &fx->recs[i];

        if (rec->cmd == 0x002bu && rec->payload_len >= 4u &&
            rec->payload[0] == channel) {
            if (seen == occurrence) {
                return rec;
            }
            seen++;
        }
    }
    return NULL;
}

static void enable_channels(fixture_t *fx)
{
    rm_light_manager_online(fx->light, 0u);
    rm_light_manager_online(fx->light, 2u);
    rm_light_manager_online(fx->light, 3u);
    rm_light_manager_online(fx->light, 4u);
}

static void base_state(fixture_t *fx)
{
    rm_game_state_set_work_mode(fx->gs, 1);
    rm_game_state_set_max_hp(fx->gs, 100);
    rm_game_state_set_cur_hp(fx->gs, 100);
    rm_game_state_set_level(fx->gs, 1);
    rm_game_state_set_progress(fx->gs, 0);
}

/* ------------------------------------------------------------------ */

static void test_default_steady_and_bar(void)
{
    fixture_t fx;
    const frame_rec_t *rec;
    static const uint8_t bar[] = {0xfe, 0x01, 0x01, 0x64, 0x00, 0x64,
                                  0x00, 0x00};
    static const uint8_t color2b[] = {0x00, 0x64, 0x00, 0x00};
    static const uint8_t color5[] = {0x64, 0x00, 0x00, 0x00};

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    enable_channels(&fx);
    step_n(&fx, 3u);
    collect(&fx);

    TEST_ASSERT_EQ_U64(rm_light_mgr_active_color(fx.light), 0x64000000u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_enabled(fx.light, 0u), 1);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_HP_BAR);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 2u),
                       RM_LIGHT_FX_STEADY_CH2);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 4u),
                       RM_LIGHT_FX_STEADY_CH4);

    rec = find_rec(&fx, 0x1156u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->receiver_type, 5);
        TEST_ASSERT_EQ_INT(rec->version, 1);
        TEST_ASSERT_EQ_INT(rec->payload_len, sizeof(bar));
        TEST_ASSERT_MEM_EQ(rec->payload, bar, sizeof(bar));
    }
    rec = find_rec(&fx, 0x002bu, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->receiver_type, 4);
        TEST_ASSERT_MEM_EQ(rec->payload, color2b, sizeof(color2b));
    }
    rec = find_rec(&fx, 0x0005u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->payload_len, 4);
        TEST_ASSERT_MEM_EQ(rec->payload, color5, sizeof(color5));
    }
    /* ch4 sends the same colour to receivers (3,0,0), (3,1,1), (3,0,2). */
    rec = find_color2b(&fx, 0u, 4u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->receiver_type, 3);
        TEST_ASSERT_EQ_INT(rec->receiver_module_type, 0);
        TEST_ASSERT_EQ_INT(rec->receiver_module_attr, 2);
    }
    fixture_deinit(&fx);
}

static void test_hp_bar_levels(void)
{
    fixture_t fx;
    const frame_rec_t *rec;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    rm_game_state_set_max_hp(fx.gs, 300);
    rm_game_state_set_cur_hp(fx.gs, 150);
    enable_channels(&fx);
    frames_clear(&fx);
    step_n(&fx, 3u);
    collect(&fx);
    rec = find_rec(&fx, 0x1156u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->payload[3], 50);
    }
    frames_clear(&fx);
    /* A non-zero HP that rounds to 0 % is reported as 1 %. */
    rm_game_state_set_cur_hp(fx.gs, 1);
    step_n(&fx, 3u);
    collect(&fx);
    rec = find_rec(&fx, 0x1156u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->payload[3], 1);
    }
    /* cur == 0 raises effect bit 18 (flash dark) and clears the bar. */
    rm_game_state_set_cur_hp(fx.gs, 0);
    step_n(&fx, 2u);
    TEST_ASSERT(rm_light_mgr_effect_mask(fx.light) & 0x40000u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_FLASH_DARK);
    fixture_deinit(&fx);
}

static void test_manual_hp_bar_color(void)
{
    fixture_t fx;
    rm_light_channel_status_t channels[RM_LIGHT_CHANNELS];
    uint32_t effect_mask;
    static const uint8_t manual[] = {0xfe, 1, 1, 60, 0x56, 0x12, 0x34, 0};
    static const uint8_t reduced[] = {0xfe, 1, 1, 35, 0x56, 0x12, 0x34, 0};
    static const uint8_t restored[] = {0xfe, 1, 1, 35, 0, 0x64, 0, 0};

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    rm_light_manager_online(fx.light, 0u);
    rm_game_state_set_cur_hp(fx.gs, 60);
    step_n(&fx, 3u);
    frames_clear(&fx);

    rm_light_api_color(fx.light, 0u, 0x12345600u, 1);
    step_n(&fx, 2u);
    collect(&fx);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_BAR, manual, sizeof(manual)) != NULL);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_SOLID, manual, 2u) == NULL);
    rm_light_api_status(fx.light, channels, &effect_mask);
    TEST_ASSERT_EQ_INT(channels[0].manual_dispatched, 1);

    frames_clear(&fx);
    rm_game_state_set_cur_hp(fx.gs, 35);
    step_n(&fx, 2u);
    collect(&fx);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_BAR, reduced, sizeof(reduced)) != NULL);

    frames_clear(&fx);
    rm_light_api_color(fx.light, 0u, 0u, 0);
    step_n(&fx, 2u);
    collect(&fx);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_BAR, restored, sizeof(restored)) != NULL);
    fixture_deinit(&fx);
}

static void test_manual_color_without_module(void)
{
    fixture_t fx;
    rm_light_channel_status_t channels[RM_LIGHT_CHANNELS];
    static const uint8_t armor[] = {0x12, 0x34, 0x56, 0x00};
    static const uint8_t auxiliary[] = {0xfe, 0x02, 0x01, 0x56, 0x12, 0x34, 0x00};
    uint32_t mask;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    rm_light_manager_off(fx.light);
    rm_light_api_color(fx.light, 1u, 0x12345600u, 1);
    rm_light_api_color(fx.light, 3u, 0x12345600u, 1);
    rm_light_api_color(fx.light, RM_LIGHT_CHANNELS, 0x12345600u, 1);
    step_n(&fx, 2u);
    collect(&fx);
    rm_light_api_status(fx.light, channels, &mask);
    TEST_ASSERT_EQ_INT(channels[1].enabled, 0);
    TEST_ASSERT_EQ_INT(channels[1].manual_dispatched, 1);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_SOLID, auxiliary, sizeof(auxiliary)) != NULL);
    TEST_ASSERT(find_rec(&fx, RM_CMD_LIGHT_RESET, 0u) != NULL);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_COLOR, armor, sizeof(armor)) != NULL);
    TEST_ASSERT(find_rec(&fx, 0x002bu, 0u) != NULL);

    frames_clear(&fx);
    step_n(&fx, 20u);
    collect(&fx);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_COLOR, armor, sizeof(armor)) != NULL);
    frames_clear(&fx);
    rm_light_api_color(fx.light, 1u, 0u, 0);
    rm_light_api_color(fx.light, 3u, 0u, 0);
    step_n(&fx, 2u);
    collect(&fx);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_RESET, "\x02", 1u) != NULL);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_COLOR, "\0\0\0\0", 4u) != NULL);
    fixture_deinit(&fx);
}

static void test_hit_flash_and_priority(void)
{
    fixture_t fx;
    const frame_rec_t *rec;
    static const uint8_t white[] = {0xfe, 0x01, 0x01, 0x80, 0x80, 0x80,
                                    0x00};
    static const uint8_t auxiliary_white[] = {0xfe, 0x02, 0x01, 0x80, 0x80, 0x80,
                                              0x00};

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    enable_channels(&fx);
    step_n(&fx, 1u);
    rm_game_state_set_light_effect_bits(fx.gs, RM_LIGHT_BIT_ARMOR_42MM);
    frames_clear(&fx);
    step_n(&fx, 2u);
    collect(&fx);
    TEST_ASSERT(rm_light_mgr_effect_mask(fx.light) & 0x4000u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_FLASH_HIT_WHITE);
    TEST_ASSERT(rm_light_mgr_channel_priority(fx.light, 0u) == 0x10u);
    rec = find_rec(&fx, 0x1154u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_MEM_EQ(rec->payload, white, sizeof(white));
    }
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_RESET, "\x02", 1u) != NULL);
    TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_SOLID, auxiliary_white,
                             sizeof(auxiliary_white)) != NULL);
    rm_game_state_set_light_effect_bits(fx.gs, RM_LIGHT_BIT_ARMOR_17MM);
    step_n(&fx, 2u);
    TEST_ASSERT_EQ_U64(rm_light_mgr_effect_mask(fx.light) & 0xc000u, 0xc000u);
    rm_game_state_set_work_mode(fx.gs, 0);
    step_n(&fx, 2u);
    TEST_ASSERT_EQ_U64(rm_light_mgr_effect_mask(fx.light) & 0xc000u, 0u);
    rm_game_state_set_work_mode(fx.gs, 1);
    /* The 42 mm hit clears itself through game_mon timers; emulate a clear
     * and verify the channel falls back to the default HP bar. */
    rm_game_state_clear_light_effect_bits(fx.gs, RM_LIGHT_BIT_ARMOR_42MM);
    rm_game_state_clear_light_effect_bits(fx.gs, RM_LIGHT_BIT_ARMOR_17MM);
    step_n(&fx, 2u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_HP_BAR);
    fixture_deinit(&fx);
}

static void test_find_robot_kick_out(void)
{
    fixture_t fx;
    const frame_rec_t *rec;
    /* 0x1158 period is little-endian (golden bswap32 before the BE store). */
    static const uint8_t blink_green[] = {0xfe, 0x01, 0x01, 0x01, 0x32, 0xff,
                                          0xf4, 0x01, 0x00, 0x00, 0x00, 0x00,
                                          0x80, 0x00, 0x00, 0x00, 0x00, 0x00};

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    enable_channels(&fx);
    step_n(&fx, 1u);
    rm_game_state_set_light_effect_bits(fx.gs, RM_LIGHT_BIT_FIND_ROBOT);
    frames_clear(&fx);
    step_n(&fx, 2u);
    collect(&fx);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_BLINK_FIND_ROBOT);
    rec = find_rec(&fx, 0x1158u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->payload_len, sizeof(blink_green));
        TEST_ASSERT_MEM_EQ(rec->payload, blink_green, sizeof(blink_green));
    }
    TEST_ASSERT(rec != NULL && rec->receiver_type == 5);
    rm_game_state_clear_light_effect_bits(fx.gs, RM_LIGHT_BIT_FIND_ROBOT);
    rm_game_state_set_light_effect_bits(fx.gs, RM_LIGHT_BIT_KICK_OUT);
    step_n(&fx, 2u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_BLINK_KICK_OUT);

    /*
     * Priority transition must reset the channel tick: SET_GREEN only
     * emits on tick 0, so the first frame after the handler switch has to
     * appear on that very iteration.
     */
    rm_game_state_clear_light_effect_bits(fx.gs, RM_LIGHT_BIT_KICK_OUT);
    frames_clear(&fx);
    rm_game_state_set_server_light_effect(fx.gs, 0x80u); /* effect bit 12 */
    {
        int emitted = 0;
        unsigned i;

        for (i = 0u; i < 2u; i++) {
            step(&fx);
            collect(&fx);
            if (rm_light_mgr_channel_effect(fx.light, 0u) ==
                RM_LIGHT_FX_SET_GREEN) {
                emitted = find_rec(&fx, 0x1154u, 0u) != NULL;
                break;
            }
        }
        TEST_ASSERT(emitted);
    }
    rm_game_state_set_server_light_effect(fx.gs, 0u);
    fixture_deinit(&fx);
}

static void test_armor_team_color(void)
{
    static const struct {
        uint8_t team;
        uint8_t lurk;
        uint8_t payload[4];
    } cases[] = {
        {1u, 0u, {0xff, 0x00, 0x00, 0x00}},
        {2u, 0u, {0x00, 0x00, 0xff, 0x00}},
        {1u, 2u, {0x00, 0x00, 0xff, 0x00}},
        {2u, 2u, {0xff, 0x00, 0x00, 0x00}},
    };
    size_t i;

    for (i = 0u; i < sizeof(cases) / sizeof(cases[0]); i++) {
        fixture_t fx;
        const frame_rec_t *rec;

        TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
        base_state(&fx);
        rm_sysparam_set_robot_color(fx.sp, cases[i].team);
        rm_game_state_set_lurk_state(fx.gs, cases[i].lurk);
        rm_light_manager_online(fx.light, 3u);
        step_n(&fx, 3u);
        collect(&fx);

        TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 3u),
                           RM_LIGHT_FX_LURK_CH3);
        rec = find_rec(&fx, RM_CMD_LIGHT_COLOR, 0u);
        TEST_ASSERT(rec != NULL);
        if (rec != NULL) {
            TEST_ASSERT_EQ_INT(rec->receiver_type, 2u);
            TEST_ASSERT_EQ_INT(rec->receiver_module_type, 7u);
            TEST_ASSERT_EQ_INT(rec->receiver_module_attr, 0x1fu);
            TEST_ASSERT_EQ_INT(rec->payload_len, sizeof(cases[i].payload));
            TEST_ASSERT_MEM_EQ(rec->payload, cases[i].payload,
                               sizeof(cases[i].payload));
        }
        frames_clear(&fx);
        rm_light_manager_online(fx.light, 3u);
        step_n(&fx, 2u);
        collect(&fx);
        TEST_ASSERT(find_payload(&fx, RM_CMD_LIGHT_COLOR, cases[i].payload,
                                 sizeof(cases[i].payload)) != NULL);
        fixture_deinit(&fx);
    }
}

static void test_lurk_and_purple(void)
{
    fixture_t fx;
    const frame_rec_t *rec;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    enable_channels(&fx);
    step_n(&fx, 1u);
    /* Server bit 0x400 sets effect bit 3 -> ch3 pulse purple. */
    rm_game_state_set_server_light_effect(fx.gs, 0x400u);
    frames_clear(&fx);
    step_n(&fx, 3u);
    collect(&fx);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 3u),
                       RM_LIGHT_FX_PULSE_PURPLE_CH3);
    rec = find_payload(&fx, 0x0006u, "\x80\x00\x80\x00", 4u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->receiver_type, 2);
        TEST_ASSERT_EQ_INT(rec->receiver_module_type, 7);
        TEST_ASSERT_EQ_INT(rec->receiver_module_attr, 0x1f);
    }
    /* lurk_state == 1 raises effect bit 28 (blink team white on ch3). */
    rm_game_state_set_server_light_effect(fx.gs, 0u);
    rm_game_state_set_lurk_state(fx.gs, 1u);
    step_n(&fx, 2u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 3u),
                       RM_LIGHT_FX_BLINK_TEAM_WHITE_CH3);
    fixture_deinit(&fx);
}

static void test_revive_progress(void)
{
    fixture_t fx;
    const frame_rec_t *rec;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    enable_channels(&fx);
    step_n(&fx, 1u);
    /* The revive bit survives only while the robot is low on HP. */
    rm_game_state_set_cur_hp(fx.gs, 10);
    rm_game_state_set_light_effect_bits(fx.gs, RM_LIGHT_BIT_REVIVE);
    rm_light_manager_set_revive_progress(fx.light, 50u);
    frames_clear(&fx);
    step_n(&fx, 2u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_REVIVE_CH0);
    TEST_ASSERT(rm_light_mgr_effect_mask(fx.light) & 0x20000u);
    /* After the 1 s animation delay the progress bar is emitted. */
    fx.now += 2000u;
    step_n(&fx, 3u);
    collect(&fx);
    rec = find_rec(&fx, 0x1156u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->payload[3], 50);
        TEST_ASSERT_MEM_EQ(rec->payload + 4u, "\x00\x00\x80\x00", 4u);
    }
    /* 0x1157 duration is little-endian (1 ms revive charge). */
    rec = find_rec(&fx, 0x1157u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->payload_len, 0x10);
        TEST_ASSERT_MEM_EQ(rec->payload + 8u, "\x01\x00\x00\x00", 4u);
    }
    fixture_deinit(&fx);
}

static void test_ir_and_bullet_off(void)
{
    fixture_t fx;
    const frame_rec_t *rec;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    enable_channels(&fx);
    step_n(&fx, 1u);
    rm_light_manager_ir_recv_handler(fx.light);
    frames_clear(&fx);
    step_n(&fx, 2u);
    collect(&fx);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_BLINK_IR_CH0);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 4u),
                       RM_LIGHT_FX_BLINK_IR_CH4);
    rec = find_color2b(&fx, 2u, 0u);
    TEST_ASSERT(rec != NULL);
    if (rec != NULL) {
        TEST_ASSERT_EQ_INT(rec->payload[1], 0x64);
    }
    /* The IR bit is cleared by the handler after two ticks. */
    step_n(&fx, 3u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_effect_mask(fx.light) & 0x1000000u, 0);

    frames_clear(&fx);
    rm_light_manager_bullet_test_on(fx.light);
    TEST_ASSERT_EQ_INT(rm_light_manager_bullet_test_is_off(fx.light), 0);
    /* The golden tick for channel 4 is never reset by online(4); step
     * until the blink tick reaches a multiple of the 10-tick interval. */
    {
        unsigned i;
        const frame_rec_t *found = NULL;

        for (i = 0u; i < 40u && found == NULL; i++) {
            step(&fx);
            collect(&fx);
            found = find_payload(&fx, 0x002bu, "\x01\x00\x01\x00", 4u);
        }
        rec = found;
    }
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 4u),
                       RM_LIGHT_FX_BLINK_BULLET_CH4);
    TEST_ASSERT(rec != NULL);
    rm_light_manager_bullet_test_off(fx.light);
    TEST_ASSERT_EQ_INT(rm_light_manager_bullet_test_is_off(fx.light), 1);
    fixture_deinit(&fx);
}

static void test_shooter_heat_glow_and_decay(void)
{
    fixture_t fx;
    rm_robot_heat_cfg_t heat;
    rm_robot_speed_cfg_t speed;
    rm_robot_speed_cfg_t freq;
    uint8_t frame[0x26];
    uint32_t mask;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    memset(&heat, 0, sizeof(heat));
    memset(&speed, 0, sizeof(speed));
    memset(&freq, 0, sizeof(freq));
    heat.threshold = 5u;
    rm_shooter_calc_init(fx.ps, 0u, &heat, &speed, &freq);
    rm_shooter_set_speed_threshold(fx.ps, 0u, 10.0f);
    rm_shooter_set_heat(fx.ps, 0u, 8.0f);
    rm_game_state_set_shoot_heat(fx.gs, 0u, 8.0f);
    rm_game_state_set_shoot_heat_threshold(fx.gs, 0u, 5.0f);
    enable_channels(&fx);
    step_n(&fx, 3u);
    collect(&fx);
    TEST_ASSERT(rm_light_mgr_shooter_fx_mask(fx.light) & 1u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 4u),
                       RM_LIGHT_FX_PULSE_HEAT_CH4);

    /* 0x1200 over-speed shot arms the 600 ms glow timer (bit 2). */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[9] = 0u; /* shooter 0 */
    rm_put_le_f32(frame + 15u + 1u, 20.0f);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_SHOOTER_DETECT, frame,
                                     sizeof(frame)) > 0u);
    step(&fx);
    mask = rm_light_mgr_shooter_fx_mask(fx.light);
    TEST_ASSERT(mask & 2u);
    /* after the hold time the timer bit decays even without a stimer. */
    fx.now += 700u;
    step(&fx);
    mask = rm_light_mgr_shooter_fx_mask(fx.light);
    TEST_ASSERT_EQ_INT(mask & 2u, 0);
    fixture_deinit(&fx);
}

static void test_off_and_offline(void)
{
    fixture_t fx;
    const frame_rec_t *rec;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    base_state(&fx);
    enable_channels(&fx);
    step_n(&fx, 2u);
    rm_light_manager_off(fx.light);
    TEST_ASSERT(rm_light_manager_is_off(fx.light) != 0u);
    /* Restart the animations so the off handler runs from tick zero. */
    rm_light_manager_online(fx.light, 0u);
    rm_light_manager_online(fx.light, 4u);
    frames_clear(&fx);
    step_n(&fx, 4u);
    collect(&fx);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_effect(fx.light, 0u),
                       RM_LIGHT_FX_FLASH_DARK);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_priority(fx.light, 0u),
                       0xffffffffu);
    /* ch4 sends the dark colour to all three sub-channels. */
    rec = find_payload(&fx, 0x002bu, "\x01\x00\x00\x00", 4u);
    TEST_ASSERT(rec != NULL);
    rm_light_manager_on(fx.light);
    TEST_ASSERT_EQ_INT(rm_light_manager_is_off(fx.light), 0);

    rm_light_manager_offline(fx.light, 0u);
    step_n(&fx, 2u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_enabled(fx.light, 0u), 0);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_enabled(fx.light, 1u), 0);
    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_default_steady_and_bar);
    RUN_TEST(test_hp_bar_levels);
    RUN_TEST(test_manual_hp_bar_color);
    RUN_TEST(test_manual_color_without_module);
    RUN_TEST(test_hit_flash_and_priority);
    RUN_TEST(test_find_robot_kick_out);
    RUN_TEST(test_armor_team_color);
    RUN_TEST(test_lurk_and_purple);
    RUN_TEST(test_revive_progress);
    RUN_TEST(test_ir_and_bullet_off);
    RUN_TEST(test_shooter_heat_glow_and_decay);
    RUN_TEST(test_off_and_offline);
    return rm_test_summary("test_light_mgr");
}
