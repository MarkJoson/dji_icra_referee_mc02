/*
 * RM MC02 v2 - Fix Batch 3 HMI regression tests.
 *
 * Covers the real page actions and live data paths that the forensic
 * audit flagged: robot ID team mapping + restart hook, robot type,
 * game setup apply/persist, Wi-Fi scan/connect/info, cap measure and
 * 0x1A07/0x1A08 live data, module errors, ext-mon inquiry ordering,
 * read-version formatting + 0x0080 query, language/0x1418 dynamic names,
 * the game-area menu tree and modal wait-key UiTips dismissal.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/app/hmi.h"
#include "rm/app/housekeep.h"
#include "rm/app/linktest.h"
#include "rm/core/endian.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "test_harness.h"

#define STREAM_CAP 65536u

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
    rm_armor_ir_t *armor;
    rm_errno_db_t *db;
    rm_hmi_t *hmi;
    rm_canvas_t *canvas;
    rm_ui_i18n_t *i18n;
    rm_ui_nav_t *nav;
    rm_ui_pages_t *pages;
    int restart_count;
    int sync_count;
    int wifi_disconnect_count;
    int scan_start_count;
    int light_on_count;
    int bullet_test_count;
    int connect_count;
    char last_connect_ssid[64];
    int camera_update_count;
    int prepare_mode_count;
    int coredump_test_count;
    int coredump_tip_active;
    int country_set_count;
    uint8_t serial[STREAM_CAP];
    size_t serial_len;
} fixture_t;

/* ------------------------------------------------------------------ */
/* Fixture                                                             */
/* ------------------------------------------------------------------ */

static void write_loader(const char *path)
{
    uint8_t versions[10];
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    TEST_ASSERT(fd >= 0);
    rm_put_be32(versions, 1u);
    rm_put_be32(versions + 4u, 0x01020304u);
    if (fd >= 0) {
        TEST_ASSERT_EQ_INT((int)write(fd, versions, 10), 10);
        (void)close(fd);
    }
}

static void fx_restart(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->restart_count++;
}

static void fx_sync_identity(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->sync_count++;
}

static void fx_wifi_disconnect(void *user, uint8_t type)
{
    fixture_t *fx = (fixture_t *)user;

    if (type == 0u) {
        fx->wifi_disconnect_count++;
    }
}

static void fx_wifi_connect_ssid(void *user, const char *ssid)
{
    fixture_t *fx = (fixture_t *)user;

    fx->connect_count++;
    (void)snprintf(fx->last_connect_ssid, sizeof(fx->last_connect_ssid),
                   "%s", ssid != NULL ? ssid : "");
}

static void fx_scan_start(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->scan_start_count++;
    (void)rm_housekeep_wifi_scan_start(fx->hk);
}

static int fx_scan_status(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_scan_status(fx->hk);
}

static uint32_t fx_scan_count(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_scan_count(fx->hk);
}

static const char *fx_scan_ssid(void *user, uint32_t index)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_scan_ssid(fx->hk, index);
}

static const char *fx_cur_ssid(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_ssid(fx->hk);
}

static int fx_signal(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_signal(fx->hk);
}

static int fx_rate(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_rate(fx->hk);
}

static int fx_rssi(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_rssi(fx->hk);
}

static int fx_wifi_connected(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_connected(fx->hk);
}

static int fx_wifi_cur_type(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_cur_ssid_type(fx->hk);
}

static int fx_wifi_setup_type(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return rm_housekeep_wifi_setup_ssid_type(fx->hk);
}

static void fx_camera_update(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->camera_update_count++;
}

/* Supervisor-equivalent 0x1414 language_update wiring. */
static void fx_language_update(void *user, int lang_index)
{
    fixture_t *fx = (fixture_t *)user;

    rm_hmi_set_language(fx->hmi, lang_index);
}

static void fx_prepare_mode(void *user, uint8_t mode)
{
    fixture_t *fx = (fixture_t *)user;

    RM_UNUSED(mode);
    fx->prepare_mode_count++;
}

static void fx_light_on(void *user, int on)
{
    fixture_t *fx = (fixture_t *)user;

    RM_UNUSED(on);
    fx->light_on_count++;
}

static void fx_bullet_test(void *user, int on)
{
    fixture_t *fx = (fixture_t *)user;

    RM_UNUSED(on);
    fx->bullet_test_count++;
}

static int fx_coredump_enable_get(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    return (int)rm_sysparam_get_coredump_enable(fx->sp);
}

static void fx_coredump_enable_set(void *user, int enable)
{
    fixture_t *fx = (fixture_t *)user;

    rm_sysparam_set_coredump_enable(fx->sp, enable ? 1u : 0u);
}

static void fx_coredump_test(void *user)
{
    fixture_t *fx = (fixture_t *)user;

    fx->coredump_test_count++;
    /* The terminating hook must run only after the tip was flushed. */
    fx->coredump_tip_active =
        fx->hmi != NULL ? (int)rm_hmi_tip_active(fx->hmi) : -1;
}

static int fx_coredump_info(void *user, uint32_t *count, uint32_t *size_mb)
{
    RM_UNUSED(user);
    if (count != NULL) {
        *count = 2u;
    }
    if (size_mb != NULL) {
        *size_mb = 7u;
    }
    return 0;
}

static uint64_t fx_coredump_free(void *user)
{
    RM_UNUSED(user);
    return (uint64_t)8u * 1024u * 1024u;
}

static uint32_t fx_country_set(void *user, uint32_t code, int persist)
{
    fixture_t *fx = (fixture_t *)user;

    RM_UNUSED(persist);
    fx->country_set_count++;
    return code;
}

static int fx_wifi_get_ip(void *user, uint8_t out[4])
{
    RM_UNUSED(user);
    out[0] = 192;
    out[1] = 168;
    out[2] = 1;
    out[3] = 9;
    return 0;
}

static int fx_wifi_get_mac(void *user, uint8_t out[6])
{
    RM_UNUSED(user);
    out[0] = 0x02;
    out[1] = 0x11;
    out[2] = 0x22;
    out[3] = 0x33;
    out[4] = 0x44;
    out[5] = 0x55;
    return 0;
}

static int fixture_init(fixture_t *fx)
{
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_power_shooter_cfg_t pcfg;
    rm_proto_engine_cfg_t ecfg;
    rm_housekeep_cfg_t hcfg;
    rm_armor_ir_cfg_t acfg;
    rm_errno_db_cfg_t dcfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_b3h_XXXXXX");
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
    memset(&acfg, 0, sizeof(acfg));
    acfg.hal = fx->hal;
    acfg.bus = fx->bus;
    acfg.engine = fx->engine;
    acfg.sysparam = fx->sp;
    acfg.robot_cfg = fx->rc;
    acfg.game_state = fx->gs;
    fx->armor = rm_armor_ir_create(&acfg);
    memset(&dcfg, 0, sizeof(dcfg));
    dcfg.game_state = fx->gs;
    fx->db = rm_errno_db_create(&dcfg);
    if (fx->armor == NULL || fx->db == NULL) {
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
    if (fx->hmi != NULL) {
        rm_hmi_destroy(fx->hmi);
        fx->hmi = NULL;
        /* The HMI owned the canvas/i18n/nav/pages hierarchy. */
        fx->pages = NULL;
        fx->nav = NULL;
        fx->i18n = NULL;
        fx->canvas = NULL;
    }
    if (fx->pages != NULL) {
        rm_ui_pages_destroy(fx->pages);
    }
    if (fx->nav != NULL) {
        rm_ui_nav_destroy(fx->nav);
    }
    if (fx->i18n != NULL) {
        rm_ui_i18n_destroy(fx->i18n);
    }
    if (fx->canvas != NULL) {
        rm_canvas_destroy(fx->canvas);
    }
    if (fx->engine != NULL) {
        (void)rm_proto_engine_stop(fx->engine);
        rm_proto_engine_destroy(fx->engine);
    }
    if (fx->armor != NULL) {
        rm_armor_ir_destroy(fx->armor);
    }
    if (fx->db != NULL) {
        rm_errno_db_destroy(fx->db);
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

static int fixture_hmi(fixture_t *fx, int game_area)
{
    rm_hmi_cfg_t cfg;

    if (fixture_init(fx) != 0) {
        return -1;
    }
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx->bus;
    cfg.engine = fx->engine;
    cfg.hal = fx->hal;
    cfg.sysparam = fx->sp;
    cfg.robot_cfg = fx->rc;
    cfg.game_state = fx->gs;
    cfg.power = fx->ps;
    cfg.armor = fx->armor;
    cfg.errno_db = fx->db;
    cfg.light = NULL;
    cfg.wifi_connected = fx_wifi_connected;
    cfg.wifi_setup_ssid_type = fx_wifi_setup_type;
    cfg.wifi_cur_ssid_type = fx_wifi_cur_type;
    cfg.wifi_rssi = fx_rssi;
    cfg.wifi_scan_start = fx_scan_start;
    cfg.wifi_scan_status = fx_scan_status;
    cfg.wifi_scan_count = fx_scan_count;
    cfg.wifi_scan_ssid = fx_scan_ssid;
    cfg.wifi_cur_ssid = fx_cur_ssid;
    cfg.wifi_cur_signal = fx_signal;
    cfg.wifi_cur_rate = fx_rate;
    cfg.wifi_connect_ssid = fx_wifi_connect_ssid;
    cfg.wifi_connect_type = fx_wifi_disconnect;
    cfg.wifi_get_ip = fx_wifi_get_ip;
    cfg.wifi_get_mac = fx_wifi_get_mac;
    cfg.restart = fx_restart;
    cfg.sync_identity = fx_sync_identity;
    cfg.camera_update = fx_camera_update;
    cfg.prepare_work_mode = fx_prepare_mode;
    cfg.light_on = fx_light_on;
    cfg.bullet_test = fx_bullet_test;
    cfg.coredump_enable_get = fx_coredump_enable_get;
    cfg.coredump_enable_set = fx_coredump_enable_set;
    cfg.coredump_test = fx_coredump_test;
    cfg.coredump_info = fx_coredump_info;
    cfg.coredump_free_space = fx_coredump_free;
    cfg.country_code_set = fx_country_set;
    cfg.kv = rm_sysparam_kv(fx->sp);
    cfg.user = fx;
    cfg.game_area = game_area;
    cfg.skip_oled = 1;
    cfg.threadless = 1;
    fx->hmi = rm_hmi_create(&cfg);
    if (fx->hmi == NULL) {
        return -1;
    }
    fx->pages = rm_hmi_pages(fx->hmi);
    fx->nav = rm_hmi_nav(fx->hmi);
    fx->i18n = rm_hmi_i18n(fx->hmi);
    if (rm_hmi_start(fx->hmi) != RM_OK) {
        return -1;
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/* Frame helpers                                                       */
/* ------------------------------------------------------------------ */

static void build_frame(uint8_t *frame, uint16_t cmd, uint8_t sender_type,
                        uint8_t sender_attr, const void *payload, size_t len)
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

static rm_proto_frame_t *fx_wait_cmd(fixture_t *fx, uint16_t cmd,
                                     uint8_t *payload, size_t cap,
                                     uint32_t timeout_ms)
{
    static rm_proto_frame_t frame;
    uint64_t deadline = rm_now_ms() + timeout_ms;

    for (;;) {
        size_t off = 0u;

        while (off < fx->serial_len) {
            size_t consumed = 0u;

            if (fx->serial[off] != RM_PROTO_SOF) {
                off++;
                continue;
            }
            if (rm_proto_frame_decode(fx->serial + off,
                                      fx->serial_len - off, &frame,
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
                memmove(fx->serial, fx->serial + off + consumed,
                        fx->serial_len - off - consumed);
                fx->serial_len -= off + consumed;
                return &frame;
            }
            off += consumed;
        }
        if (off > 0u) {
            memmove(fx->serial, fx->serial + off, fx->serial_len - off);
            fx->serial_len -= off;
        }
        if (rm_now_ms() >= deadline) {
            return NULL;
        }
        {
            uint8_t tmp[4096];
            size_t got = rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1,
                                                 tmp, sizeof(tmp));

            if (got == 0u) {
                rm_sleep_ms(1u);
                continue;
            }
            if (fx->serial_len + got > STREAM_CAP) {
                return NULL;
            }
            memcpy(fx->serial + fx->serial_len, tmp, got);
            fx->serial_len += got;
        }
    }
}

static rm_ui_list_page_t *page_list(fixture_t *fx, const char *name)
{
    rm_ui_page_t *page = rm_ui_pages_find(fx->pages, name);

    return (rm_ui_list_page_t *)page;
}

static void draw_page(fixture_t *fx, const char *name)
{
    rm_ui_page_t *page = rm_ui_pages_find(fx->pages, name);

    TEST_ASSERT(page != NULL);
    (void)rm_ui_nav_set_current(fx->nav, page);
    rm_ui_nav_refresh(fx->nav);
}

/* ------------------------------------------------------------------ */
/* Robot ID / robot type                                               */
/* ------------------------------------------------------------------ */

static void test_robot_id_team_mapping(void)
{
    fixture_t fx;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);

    /*
     * P0-16: long Enter on the Robot ID page must neither commit the
     * sysparam identity nor request a restart/exit.
     */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "RedRobotIDSetupPage", 17u,
                                                 0u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 7u);
    TEST_ASSERT_EQ_INT(fx.restart_count, 0);
    TEST_ASSERT_EQ_INT(fx.sync_count, 0);
    TEST_ASSERT_EQ_INT(fx.wifi_disconnect_count, 0);
    TEST_ASSERT_EQ_INT(rm_ui_pages_last_robot_id(fx.pages), 0);

    /* Red page: the selected line is the robot ID verbatim (short Enter). */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "RedRobotIDSetupPage", 17u,
                                                 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 17u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_color(fx.sp), 1u);
    TEST_ASSERT_EQ_INT(fx.restart_count, 1);
    TEST_ASSERT(fx.sync_count >= 1);
    TEST_ASSERT(fx.wifi_disconnect_count >= 1);
    TEST_ASSERT_EQ_INT(rm_ui_pages_last_robot_id(fx.pages), 17);

    /* Blue page: line + 100 -> 101..117, blue colour. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(
                           fx.nav, "BlueRobotIDSetupPage", 17u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 117u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_color(fx.sp), 2u);

    /* Neutral page: (line - 0x38) & 0xff -> 201..210. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(
                           fx.nav, "NeutralRobotIDSetupPage", 1u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 201u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(
                           fx.nav, "NeutralRobotIDSetupPage", 10u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(fx.sp), 210u);
    TEST_ASSERT_EQ_INT(fx.restart_count, 4);

    fixture_deinit(&fx);
}

static void test_robot_type_mapping(void)
{
    fixture_t fx;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);

    /* Long Enter on the Robot Type page is a no-op (no commit / exit). */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(
                           fx.nav, "RobotTypeSetupPage", 8u, 0u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_type(fx.sp), 1u);
    TEST_ASSERT_EQ_INT(fx.restart_count, 0);
    TEST_ASSERT_EQ_INT(fx.camera_update_count, 0);

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(
                           fx.nav, "RobotTypeSetupPage", 8u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_type(fx.sp), 0x80u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_fun_mask(fx.sp) & 0x08u, 0u);
    /* Golden Robot Type scope: no camera update and no RobotCfgTab load. */
    TEST_ASSERT_EQ_INT(fx.camera_update_count, 0);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_get_valid(fx.rc), 0);

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(
                           fx.nav, "RobotTypeSetupPage", 2u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_type(fx.sp), 2u);
    TEST_ASSERT_EQ_INT(fx.restart_count, 2);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Game setup                                                          */
/* ------------------------------------------------------------------ */

/*
 * Golden six value tables, byte-for-byte from wifiapp.elf .rodata:
 *   max HP     100,150,200,250,300,350,500,600,-1
 *   max power  50,60,70,80,100,120,-1
 *   speed 17   15,18,22,30,-1
 *   speed 42   10.0,12.0,14.0,16.0,-1.0
 *   heat 17    120,180,200,240,300,-1
 *   heat 42    200,300,400,-1
 */
static void test_game_setup_elf_tables(void)
{
    fixture_t fx;
    rm_ui_list_page_t *page;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);

    draw_page(&fx, "GameOptionPage0");
    page = page_list(&fx, "GameOptionPage0");
    TEST_ASSERT_EQ_U64(page->count, 9u);
    TEST_ASSERT_STR_EQ(page->items[0].label, "MaxHP:  100");
    TEST_ASSERT_STR_EQ(page->items[7].label, "MaxHP:  600");
    TEST_ASSERT_STR_EQ(page->items[8].label, "MaxHP:  Unlimit");

    draw_page(&fx, "GameOptionPage1");
    page = page_list(&fx, "GameOptionPage1");
    TEST_ASSERT_EQ_U64(page->count, 7u);
    TEST_ASSERT_STR_EQ(page->items[0].label, "MaxPower:  50");
    TEST_ASSERT_STR_EQ(page->items[5].label, "MaxPower:  120");
    TEST_ASSERT_STR_EQ(page->items[6].label, "MaxPower:  Unlimit");

    draw_page(&fx, "GameOptionPage2");
    page = page_list(&fx, "GameOptionPage2");
    TEST_ASSERT_EQ_U64(page->count, 5u);
    TEST_ASSERT_STR_EQ(page->items[0].label, "MaxSpeed0: 15");
    TEST_ASSERT_STR_EQ(page->items[3].label, "MaxSpeed0: 30");
    TEST_ASSERT_STR_EQ(page->items[4].label, "MaxSpeed0: Unlimit");

    draw_page(&fx, "GameOptionPage3");
    page = page_list(&fx, "GameOptionPage3");
    TEST_ASSERT_EQ_U64(page->count, 5u);
    TEST_ASSERT_STR_EQ(page->items[0].label, "MaxSpeed1: 10.0");
    TEST_ASSERT_STR_EQ(page->items[3].label, "MaxSpeed1: 16.0");
    TEST_ASSERT_STR_EQ(page->items[4].label, "MaxSpeed1: Unlimit");

    draw_page(&fx, "GameOptionPage4");
    page = page_list(&fx, "GameOptionPage4");
    TEST_ASSERT_EQ_U64(page->count, 6u);
    TEST_ASSERT_STR_EQ(page->items[0].label, "MaxHeat0: 120");
    TEST_ASSERT_STR_EQ(page->items[4].label, "MaxHeat0: 300");
    TEST_ASSERT_STR_EQ(page->items[5].label, "MaxHeat0: Unlimit");

    draw_page(&fx, "GameOptionPage5");
    page = page_list(&fx, "GameOptionPage5");
    TEST_ASSERT_EQ_U64(page->count, 4u);
    TEST_ASSERT_STR_EQ(page->items[0].label, "MaxHeat1: 200");
    TEST_ASSERT_STR_EQ(page->items[2].label, "MaxHeat1: 400");
    TEST_ASSERT_STR_EQ(page->items[3].label, "MaxHeat1: Unlimit");

    fixture_deinit(&fx);
}

static void test_game_setup_apply_and_persist(void)
{
    fixture_t fx;
    rm_robot_power_cfg_t power;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    /* MaxHP list line 5 -> 300. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameOptionPage0",
                                                 5u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_game_state_get_max_hp(fx.gs), 300u);
    TEST_ASSERT_EQ_U64(rm_game_state_get_cur_hp(fx.gs), 300u);

    /*
     * MaxPower list line 4 -> 80.  The golden callback updates the
     * in-memory RobotCfgTab power-limit field only; it must not perform
     * an immediate param.dat write.
     */
    {
        uint8_t file_before[8192];
        uint8_t file_after[8192];
        ssize_t len_before = -1;
        ssize_t len_after = -1;
        int fd = open(fx.param, O_RDONLY);

        if (fd >= 0) {
            len_before = read(fd, file_before, sizeof(file_before));
            (void)close(fd);
        }
        TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                     "GameOptionPage1",
                                                     4u, 1u),
                           0);
        fd = open(fx.param, O_RDONLY);
        if (fd >= 0) {
            len_after = read(fd, file_after, sizeof(file_after));
            (void)close(fd);
        }
        TEST_ASSERT_EQ_INT(len_after, len_before);
        if (len_before > 0 && len_after == len_before) {
            TEST_ASSERT_MEM_EQ(file_after, file_before,
                               (size_t)len_before);
        }
    }
    TEST_ASSERT_EQ_INT(rm_power_get_threshold(fx.ps), 80);
    rm_robot_cfg_get_power_limit(fx.rc, &power);
    TEST_ASSERT_EQ_U64(power.threshold, 80u);

    /*
     * P0-2: the -1 "Unlimit" HP sentinel is stored as a full signed
     * 32-bit value in game state (never truncated to 65535).
     */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameOptionPage0",
                                                 9u, 1u),
                       0);
    TEST_ASSERT_EQ_INT(rm_game_state_get_cur_hp(fx.gs), -1);
    TEST_ASSERT_EQ_INT(rm_game_state_get_max_hp(fx.gs), -1);

    /* Heat 17 line 4 -> 240; heat 42 line 3 -> 400. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameOptionPage4",
                                                 4u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_shooter_get_heat_threshold(fx.ps, 0u), 240u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameOptionPage5",
                                                 3u, 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_shooter_get_heat_threshold(fx.ps, 1u), 400u);

    /* Speed 17 line 1 -> 15; speed 42 line 2 -> 12.0. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameOptionPage2",
                                                 1u, 1u),
                       0);
    TEST_ASSERT(rm_shooter_get_speed_threshold(fx.ps, 0u) == 15.0f);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameOptionPage3",
                                                 2u, 1u),
                       0);
    TEST_ASSERT(rm_shooter_get_speed_threshold(fx.ps, 1u) == 12.0f);

    /* -1 sentinel selection is applied verbatim ("Unlimit"). */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameOptionPage1",
                                                 7u, 1u),
                       0);
    TEST_ASSERT_EQ_INT(rm_power_get_threshold(fx.ps), -1);

    /* Reset HP restores cur_hp = max_hp. */
    rm_game_state_set_max_hp(fx.gs, 300);
    rm_game_state_set_cur_hp(fx.gs, 50);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "GameSetupPage", 1u,
                                                 1u),
                       0);
    TEST_ASSERT_EQ_U64(rm_game_state_get_cur_hp(fx.gs), 300u);
    TEST_ASSERT(rm_ui_pages_last_tip(fx.pages)[0] != '\0');

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Wi-Fi                                                               */
/* ------------------------------------------------------------------ */

static void test_wifi_scan_connect_and_info(void)
{
    fixture_t fx;
    rm_ui_list_page_t *scan;
    rm_ui_list_page_t *info;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    rm_hal_mock_wifi_set_scan(fx.hal, "RM-GAME-AREA\nReady_AP\n");
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "WIFISetupPage", 1u,
                                                 1u),
                       0);
    TEST_ASSERT_EQ_INT(fx.scan_start_count, 1);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "WIFIScanListPage");
    rm_ui_nav_refresh(fx.nav);
    scan = page_list(&fx, "WIFIScanListPage");
    TEST_ASSERT(scan != NULL);
    TEST_ASSERT_EQ_U64(scan->count, 2u);
    TEST_ASSERT_MEM_EQ(scan->items[0].label, "1: RM-GAME-AREA", 15u);

    /* Connect, show the real outcome, and return to Wi-Fi setup. */
    rm_ui_pages_set_now(fx.pages, 1000u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 1u, 1u), 0);
    TEST_ASSERT_EQ_INT(fx.connect_count, 1);
    TEST_ASSERT_STR_EQ(fx.last_connect_ssid, "RM-GAME-AREA");
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "WiFi connecting");
    TEST_ASSERT_EQ_U64(rm_game_state_get_area(fx.gs), 7u);
    rm_housekeep_wifi_set_state(fx.hk, 1, 5u, 5u, 120u, "RM-GAME-AREA");
    (void)rm_hmi_step(fx.hmi, 1100u);
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "WiFi connect success");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "WIFISetupPage");

    /* Long Enter connects and also remembers the selection. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 1u, 1u), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 2u, 0u), 0);
    TEST_ASSERT_EQ_INT(fx.connect_count, 2);
    TEST_ASSERT_STR_EQ(fx.last_connect_ssid, "Ready_AP");
    rm_housekeep_wifi_set_state(fx.hk, 1, 5u, 5u, 120u, "Ready_AP");
    (void)rm_hmi_step(fx.hmi, 1200u);
    TEST_ASSERT_STR_EQ(rm_sysparam_get_remember_ssid(fx.sp), "Ready_AP");
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "Remember SSID success");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ESC);

    TEST_ASSERT_EQ_U64(page_list(&fx, "WIFISetupPage")->count, 3u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 1u, 1u), 0);
    rm_ui_pages_set_now(fx.pages, 0u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 1u, 1u), 0);
    (void)rm_hmi_step(fx.hmi, 9999u);
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "WiFi connecting");
    (void)rm_hmi_step(fx.hmi, 10000u);
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "WiFi connect timeout");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "WIFISetupPage");

    /* Live connection info renders SSID/signal/RSSI/rate. */
    rm_housekeep_wifi_set_state(fx.hk, 1, 5u, 5u, 120u, "OpenAP");
    draw_page(&fx, "WIFIInfoPage");
    info = page_list(&fx, "WIFIInfoPage");
    TEST_ASSERT(info != NULL);
    TEST_ASSERT_EQ_U64(info->count, 4u);
    TEST_ASSERT(strstr(info->items[0].label, "OpenAP") != NULL);
    TEST_ASSERT(strstr(info->items[2].label, "Rssi:") != NULL);
    TEST_ASSERT(strstr(info->items[3].label, "Rate:") != NULL);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Cap measure / live pushes                                           */
/* ------------------------------------------------------------------ */

static void test_cap_measure_live_data(void)
{
    fixture_t fx;
    rm_ui_list_page_t *cap_info;
    uint8_t frame[0x400];
    uint8_t payload[0x40];
    rm_proto_frame_t *sent;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "CapMeasurePage",
                                                 1u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "CapMeasureInfoPage");
    sent = fx_wait_cmd(&fx, 0x1a03u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->payload_len, 8u);
    TEST_ASSERT_EQ_U64(rm_get_be32(payload), 0x78000000u);

    /* 0x1A07 live capacitance info (golden field order). */
    memset(payload, 0, sizeof(payload));
    rm_put_le_f32(payload + 0x00u, 300.0f); /* voltage rated */
    rm_put_le_f32(payload + 0x04u, 280.5f); /* voltage */
    rm_put_le_f32(payload + 0x08u, 42.0f);  /* time remaining */
    rm_put_le_f32(payload + 0x0cu, 11.0f);  /* charge out */
    rm_put_le_f32(payload + 0x10u, 12.0f);  /* charge in */
    rm_put_le_f32(payload + 0x14u, 55.0f);  /* capacitance */
    rm_put_le_f32(payload + 0x18u, 60.0f);  /* capacitance rated */
    /* Let the enter-page tip expire first so the next step performs no
     * dismissal redraw that would consume the freshness sentinel. */
    (void)rm_hmi_step(fx.hmi, 600u);
    build_frame(frame, 0x1a07u, 0x80u, 0u, payload, 0x1du);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1a07u, frame, 0x2du) >= 1u);
    (void)rm_hmi_step(fx.hmi, 1000u);
    /* HMI row 5: the freshness sentinel is consumed by the page draw. */
    TEST_ASSERT_EQ_INT(rm_ui_pages_cap_fresh(fx.pages), 1);
    draw_page(&fx, "CapMeasureInfoPage");
    TEST_ASSERT_EQ_INT(rm_ui_pages_cap_fresh(fx.pages), 0);
    draw_page(&fx, "CapMeasureInfoPage");
    TEST_ASSERT_EQ_INT(rm_ui_pages_cap_fresh(fx.pages), 0);
    cap_info = page_list(&fx, "CapMeasureInfoPage");
    TEST_ASSERT(cap_info != NULL);
    TEST_ASSERT_EQ_U64(cap_info->count, 6u);
    TEST_ASSERT_STR_EQ(cap_info->items[0].label, "Time:  42/120 ");
    TEST_ASSERT_STR_EQ(cap_info->items[1].label,
                       "Cap:     55.0 / 60.0");
    TEST_ASSERT_STR_EQ(cap_info->items[2].label,
                       "Voltage: 280.5 / 300.0");
    TEST_ASSERT(strstr(cap_info->items[2].label, "n/a") == NULL);
    /* energy = 0.5 * 55 * 280.5^2 ~= 2163706 -> clamped to 99999 */
    TEST_ASSERT_STR_EQ(cap_info->items[5].label, " 99999J");

    /*
     * 0x1A08 short inputs of 29/30/31 bytes must be rejected before the
     * final float (payload bytes 0x1c..0x1f) is decoded.  Nothing may
     * change and ASan must not report an overread.
     */
    {
        unsigned short_len;

        for (short_len = 0x1du; short_len <= 0x1fu; short_len++) {
            memset(payload, 0, sizeof(payload));
            rm_put_le_f32(payload + 0x00u, 111.0f);
            rm_put_le_f32(payload + 0x04u, 7.0f);
            rm_put_le_f32(payload + 0x08u, 6.0f);
            rm_put_le_f32(payload + 0x0cu, 555.0f);
            rm_put_le_f32(payload + 0x10u, 44.0f);
            rm_put_le_f32(payload + 0x14u, 33.0f);
            rm_put_le_f32(payload + 0x18u, 22.0f);
            build_frame(frame, 0x1a08u, 0x80u, 0u, payload, short_len);
            /* Direct consumer call: bus subscriptions require 0x31. */
            TEST_ASSERT_EQ_INT(rm_ui_pages_handle_hmi_data(
                                   fx.pages, 0x1a08u, frame,
                                   0x0fu + short_len),
                               1);
        }
        draw_page(&fx, "CapMeasureInfoPage");
        TEST_ASSERT(strstr(cap_info->items[1].label, "55.0") != NULL);
        TEST_ASSERT(strstr(cap_info->items[2].label, "280.5") != NULL);
    }

    /* Full 32-byte 0x1A08 record updates voltage/current/charge. */
    memset(payload, 0, sizeof(payload));
    rm_put_le_f32(payload + 0x00u, 270.0f);
    rm_put_le_f32(payload + 0x04u, 20.0f);
    rm_put_le_f32(payload + 0x08u, 21.5f);
    rm_put_le_f32(payload + 0x0cu, 300.0f);
    rm_put_le_f32(payload + 0x10u, 41.0f);
    rm_put_le_f32(payload + 0x14u, 54.0f);
    rm_put_le_f32(payload + 0x18u, 13.0f);
    rm_put_le_f32(payload + 0x1cu, 14.0f);
    build_frame(frame, 0x1a08u, 0x80u, 0u, payload, 0x22u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1a08u, frame, 0x31u) >= 1u);
    (void)rm_hmi_step(fx.hmi, 1020u);
    draw_page(&fx, "CapMeasureInfoPage");
    TEST_ASSERT_STR_EQ(cap_info->items[2].label,
                       "Voltage: 270.0 / 300.0");
    TEST_ASSERT_STR_EQ(cap_info->items[3].label,
                       "Current: 21.50/20.00");
    TEST_ASSERT_STR_EQ(cap_info->items[4].label,
                       "Charge i:  13 o:  14 ");

    /* Golden freshness timeout: stale cap data renders as n/a. */
    (void)rm_hmi_step(fx.hmi, 4200u);
    draw_page(&fx, "CapMeasureInfoPage");
    TEST_ASSERT_STR_EQ(cap_info->items[0].label, "Time: n/a");

    /* Stop command. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "CapMeasurePage",
                                                 2u, 1u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1a05u, payload, sizeof(payload), 3000u) !=
                NULL);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Real-time live data                                                 */
/* ------------------------------------------------------------------ */

static int canvas_region_equal(const rm_canvas_t *a, const rm_canvas_t *b,
                               int x0, int y0, int x1, int y1);

static void assert_realtime_row(fixture_t *fx, int y, const char *text)
{
    rm_canvas_t *expected = rm_canvas_create(NULL);

    TEST_ASSERT(expected != NULL);
    if (expected != NULL) {
        (void)rm_canvas_gb_line(expected, 2, y, text, 0, RM_UI_WIDTH - 1);
        TEST_ASSERT_MSG(canvas_region_equal(rm_hmi_canvas(fx->hmi), expected,
                                            0, y, RM_UI_WIDTH - 1, y + 11),
                        text);
        rm_canvas_destroy(expected);
    }
}

static void test_realtime_live_data(void)
{
    fixture_t fx;
    uint8_t payload[0x100];
    uint8_t frame[0x400];
    rm_ui_list_page_t *ext;
    float a = 0.0f;
    float b = 0.0f;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    rm_sysparam_set_robot_type(fx.sp, 1u);
    rm_sysparam_set_robot_id(fx.sp, 4u);
    rm_sysparam_set_robot_color(fx.sp, 1u);
    rm_game_state_set_max_hp(fx.gs, 200);
    rm_game_state_set_cur_hp(fx.gs, 150);
    rm_shooter_set_speed_threshold(fx.ps, 0u, 30.0f);
    rm_shooter_set_speed_threshold(fx.ps, 1u, 16.0f);
    rm_shooter_set_speed_threshold(fx.ps, 2u, 25.0f);

    /* Per-source speed samples never collapse into one pair. */
    memset(payload, 0, sizeof(payload));
    payload[0] = 1u; /* chassis kind */
    rm_put_le_f32(payload + 1u, 3.5f);
    /* Keep the one-decimal display fixture off a libc rounding tie. */
    rm_put_le_f32(payload + 5u, 1.1875f);
    build_frame(frame, 0x1200u, 0x80u, 0u, payload, 9u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1200u, frame, 0x26u) >= 1u);

    payload[0] = 2u; /* 42 mm, shooter channel 1 */
    rm_put_le_f32(payload + 1u, 8.5f);
    rm_put_le_f32(payload + 5u, 6.1875f);
    build_frame(frame, 0x1200u, 0x80u, 1u, payload, 9u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1200u, frame, 0x26u) >= 1u);

    payload[0] = 1u; /* external 17 mm, shooter channel 2 */
    rm_put_le_f32(payload + 1u, 11.0f);
    rm_put_le_f32(payload + 5u, 22.0f);
    build_frame(frame, 0x1200u, 0x80u, 2u, payload, 9u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1200u, frame, 0x26u) >= 1u);

    /* Angle gate: module 0x0C online requires sender attr 1. */
    rm_game_state_module_online_add(fx.gs, 0x0cu);
    memset(payload, 0, sizeof(payload));
    rm_put_le_f32(payload, 45.0f);
    build_frame(frame, 0x1204u, 0x80u, 0u, payload, 4u); /* attr 0: reject */
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1204u, frame, 0x1du) >= 1u);
    build_frame(frame, 0x1204u, 0x80u, 1u, payload, 4u); /* attr 1: accept */
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1204u, frame, 0x1du) >= 1u);

    memset(payload, 0, sizeof(payload));
    rm_put_le_f32(payload, 1.5f);
    rm_put_le_f32(payload + 4u, -2.5f);
    payload[0x12] = 7u;
    build_frame(frame, 0x1700u, 0x80u, 0u, payload, 0x13u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1700u, frame, 0x25u) >= 1u);

    memset(payload, 0, sizeof(payload));
    payload[0] = 1u;
    memcpy(payload + 1u, "BOX", 3u);
    build_frame(frame, 0x1416u, 0x80u, 0u, payload, 0x11u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1416u, frame, 0x92u) >= 1u);

    (void)rm_hmi_step(fx.hmi, 1000u);
    draw_page(&fx, "RealTimeDataPage");
    assert_realtime_row(&fx, 0, "Red #4 Standard");
    assert_realtime_row(&fx, 12, "Speed 3.5/30 m/s");
    assert_realtime_row(&fx, 36, "Rate 1.2 Hz");
    assert_realtime_row(&fx, 48, "HP 150/200");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    assert_realtime_row(&fx, 0, "UWB 1.5,-2.5 S7");
    assert_realtime_row(&fx, 12, "Speed 8.5/16 m/s");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    assert_realtime_row(&fx, 36, "Angle 45.00");
    assert_realtime_row(&fx, 48, "Buff: 1.BOX ");
    rm_sysparam_set_fun_mask(fx.sp, rm_sysparam_get_fun_mask(fx.sp) | 8u);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    assert_realtime_row(&fx, 0, "External speed");
    assert_realtime_row(&fx, 12, "Speed 11.0/25 m/s");
    assert_realtime_row(&fx, 36, "Rate 22.0 Hz");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER_LONG);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");
    TEST_ASSERT_EQ_INT(rm_ui_pages_speed_source(fx.pages, 0u, &a, &b), 1);
    TEST_ASSERT(a == 3.5f && b == 1.1875f);
    TEST_ASSERT_EQ_INT(rm_ui_pages_speed_source(fx.pages, 1u, &a, &b), 1);
    TEST_ASSERT(a == 8.5f && b == 6.1875f);
    TEST_ASSERT_EQ_INT(rm_ui_pages_speed_source(fx.pages, 2u, &a, &b), 1);
    TEST_ASSERT(a == 11.0f && b == 22.0f);

    /* Ext-mon inquiry lifecycle: entry clears and re-queries. */
    draw_page(&fx, "InquireExtMonPage");
    ext = page_list(&fx, "InquireExtMonPage");
    TEST_ASSERT(ext != NULL);
    TEST_ASSERT_STR_EQ(ext->items[0].label, "Display Version");
    {
        rm_proto_frame_t *query =
            fx_wait_cmd(&fx, 0x39a0u, payload, sizeof(payload), 3000u);

        TEST_ASSERT(query != NULL);
        TEST_ASSERT_EQ_U64(query->payload_len, 0u);
    }
    memset(payload, 0, sizeof(payload));
    payload[0] = 0x11u;
    payload[1] = 0x22u;
    payload[2] = 0x33u;
    payload[3] = 0x44u;
    memcpy(payload + 4u, "MOD", 3u);
    build_frame(frame, 0x39a0u, 0x80u, 0x11u, payload, 0x13u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x39a0u, frame, 0x23u) >= 1u);
    (void)rm_hmi_step(fx.hmi, 1010u);
    draw_page(&fx, "InquireExtMonPage");
    TEST_ASSERT_EQ_U64(ext->count, 2u);
    /*
     * Golden serial display prints the big-endian 32-bit word low byte
     * first: raw[3]:raw[2]:raw[1]:raw[0].
     */
    TEST_ASSERT_STR_EQ(ext->items[1].label, "80-0-11:V68:51:34:17");

    /*
     * Selecting a result row issues a fresh 0x39A0 inquiry and clears
     * the cached table (no static tip).
     */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "InquireExtMonPage", 2u,
                                                 1u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x39a0u, payload, sizeof(payload),
                            3000u) != NULL);
    draw_page(&fx, "InquireExtMonPage");
    TEST_ASSERT_EQ_U64(ext->count, 1u); /* only the Inquire header row */
    TEST_ASSERT_STR_EQ(ext->items[0].label, "Display Version");
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "");

    /* Row 1 toggles to version+decoded-name mode and re-queries. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "InquireExtMonPage", 1u,
                                                 1u),
                       0);
    draw_page(&fx, "InquireExtMonPage");
    TEST_ASSERT_STR_EQ(ext->items[0].label, "Display SN");
    TEST_ASSERT(fx_wait_cmd(&fx, 0x39a0u, payload, sizeof(payload), 3000u) !=
                NULL);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x39a0u, frame, 0x23u) >= 1u);
    (void)rm_hmi_step(fx.hmi, 1020u);
    draw_page(&fx, "InquireExtMonPage");
    TEST_ASSERT_STR_EQ(ext->items[1].label, "80-0-11:MOD");

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Read version / debug / developer                                    */
/* ------------------------------------------------------------------ */

static void test_read_version_and_debug(void)
{
    fixture_t fx;
    rm_ui_list_page_t *rv;
    uint8_t payload[0x40];
    rm_proto_frame_t *sent;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);

    draw_page(&fx, "ReadVersionPage");
    rv = page_list(&fx, "ReadVersionPage");
    TEST_ASSERT(rv != NULL);
    TEST_ASSERT_EQ_U64(rv->count, 12u);
    TEST_ASSERT_STR_EQ(rv->items[0].label, "Main Control");
    TEST_ASSERT_STR_EQ(rv->items[2].label, "Power Manager");
    TEST_ASSERT_STR_EQ(rv->items[11].label, "Ext Module C");

    /* Selecting the Main Control row shows the local APP block. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "ReadVersionPage",
                                                 1u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "VersionAppInfoPage");
    draw_page(&fx, "VersionAppInfoPage");
    {
        rm_ui_list_page_t *app_info = page_list(&fx, "VersionAppInfoPage");

        TEST_ASSERT(strstr(app_info->items[0].label, "APP:1.2.3.4") != NULL);
        TEST_ASSERT(strstr(app_info->items[1].label, "Loader:") != NULL);
        TEST_ASSERT(strstr(app_info->items[2].label,
                           "IP  192.168.1.9") != NULL);
        TEST_ASSERT_STR_EQ(app_info->items[3].label, "MAC02:11:22:33:44:55");
    }

    /*
     * Selecting Power Manager (line 3, module type 0x0F) clears the
     * table and sends a v0 0x0080 query addressed to that type.
     */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "ReadVersionPage",
                                                 3u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "VersionListPage");
    sent = fx_wait_cmd(&fx, 0x0080u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->version, RM_PROTO_VERSION_V0);
    TEST_ASSERT_EQ_U64(sent->receiver_robot_type, 0x0fu);

    /* Filter by sender type and decode the version word little-endian. */
    {
        uint8_t vf[0x400];
        uint8_t vp[0x1a]; /* golden 0x0080 payload length (0x29 - 0x0f) */

        memset(vp, 0, sizeof(vp));
        vp[4] = 0x01u;
        vp[5] = 0x02u;
        vp[6] = 0x03u;
        vp[7] = 0x04u;
        memset(vf, 0, sizeof(vf));
        build_frame(vf, 0x0080u, 0x0fu, 0u, vp, sizeof(vp));
        vf[9] = 2u; /* module id 2 */
        TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x0080u, vf, 0x29u) >= 1u);

        memset(vp, 0, sizeof(vp));
        vp[4] = 0xaau;
        memset(vf, 0, sizeof(vf));
        build_frame(vf, 0x0080u, 0x03u, 0u, vp,
                    sizeof(vp)); /* wrong type */
        vf[9] = 4u;
        TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x0080u, vf, 0x29u) >= 1u);

        memset(vp + 4u, 0xff, 4u); /* damaged firmware sentinel */
        memset(vf, 0, sizeof(vf));
        build_frame(vf, 0x0080u, 0x0fu, 0u, vp, sizeof(vp));
        vf[9] = 3u;
        TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x0080u, vf, 0x29u) >= 1u);
    }
    (void)rm_hmi_step(fx.hmi, 1000u);
    draw_page(&fx, "VersionListPage");
    {
        rm_ui_list_page_t *versions = page_list(&fx, "VersionListPage");

        TEST_ASSERT(versions != NULL);
        TEST_ASSERT_EQ_U64(versions->count, 2u);
        TEST_ASSERT_STR_EQ(versions->items[0].label,
                           "Module2: 4.3.2.1");
        TEST_ASSERT_STR_EQ(versions->items[1].label,
                           "Module3: Firmware Damaged");
    }

    /* Selecting another module type clears the previous version table. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "ReadVersionPage",
                                                 4u, 1u),
                       0);
    sent = fx_wait_cmd(&fx, 0x0080u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->receiver_robot_type, 3u);
    draw_page(&fx, "VersionListPage");
    TEST_ASSERT_EQ_U64(page_list(&fx, "VersionListPage")->count, 1u);
    TEST_ASSERT_STR_EQ(page_list(&fx, "VersionListPage")->items[0].label,
                       "Module: n/a");

    /* Each debug option keeps its original row and short-press action. */
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 0u), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "DebugOptionPage",
                                                 3u, 0u), 0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_fun_mask(fx.sp) & 0x08u, 0u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "DebugOptionPage",
                                                 3u, 1u), 0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_fun_mask(fx.sp) & 0x08u, 0x08u);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_get_valid(fx.rc), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "DebugOptionPage",
                                                 5u, 1u), 0);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 0u), 1);

    /* Light off and bullet test bind to the light manager hooks. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "DebugOptionPage",
                                                 6u, 1u),
                       0);
    TEST_ASSERT_EQ_INT(fx.light_on_count, 1);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "DebugOptionPage",
                                                 7u, 1u),
                       0);
    TEST_ASSERT_EQ_INT(fx.bullet_test_count, 1);

    fixture_deinit(&fx);
}

/*
 * HMI row 10: the golden 500 ms Read Version window is judged by the
 * reply's PUBLICATION time, not by when the HMI happens to drain it.
 *   - published +2 ms after the query, drained at 9600 ms synthetic:
 *     accepted;
 *   - published +600 ms after the query: rejected even if drained
 *     immediately.
 */
static void test_read_version_query_window(void)
{
    fixture_t fx;
    uint8_t vf[0x400];
    uint8_t vp[0x1a];
    uint8_t payload[0x40];
    uint64_t start;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    rm_ui_pages_set_now(fx.pages, 9000u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "ReadVersionPage", 3u,
                                                 1u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x0080u, payload, sizeof(payload),
                            3000u) != NULL);
    start = rm_now_realtime_us();
    memset(vp, 0, sizeof(vp));
    vp[4] = 0x09u;
    build_frame(vf, 0x0080u, 0x0fu, 0u, vp, sizeof(vp));
    vf[9] = 5u;
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, 0x0080u, vf, 0x29u,
                                        start + 2000u) >= 1u);
    /* Drained 600 ms after the query start, but published at +2 ms. */
    (void)rm_hmi_step(fx.hmi, 9600u);
    draw_page(&fx, "VersionListPage");
    TEST_ASSERT_EQ_U64(page_list(&fx, "VersionListPage")->count, 1u);
    TEST_ASSERT_STR_EQ(page_list(&fx, "VersionListPage")->items[0].label,
                       "Module5: 0.0.0.9");

    /* A fresh query reopens the window; a +600 ms reply is rejected. */
    rm_ui_pages_set_now(fx.pages, 10000u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "ReadVersionPage", 3u,
                                                 1u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x0080u, payload, sizeof(payload),
                            3000u) != NULL);
    start = rm_now_realtime_us();
    TEST_ASSERT(rm_event_bus_publish_at(fx.bus, 0x0080u, vf, 0x29u,
                                        start + 600000u) >= 1u);
    (void)rm_hmi_step(fx.hmi, 10100u);
    draw_page(&fx, "VersionListPage");
    TEST_ASSERT_EQ_U64(page_list(&fx, "VersionListPage")->count, 1u);
    TEST_ASSERT_STR_EQ(page_list(&fx, "VersionListPage")->items[0].label,
                       "Module: n/a");

    fixture_deinit(&fx);
}

/*
 * P1-4: a 31-byte 0x1A08 frame injected through the REAL protocol engine
 * dispatcher is padded to the 0x31-byte event spec, but its canonical
 * header still declares 31 payload bytes.  The UI consumer must reject it
 * and keep showing "Voltage: n/a"; a 32-byte record is accepted.
 */
static void test_1a08_short_payload_via_engine(void)
{
    fixture_t fx;
    rm_proto_frame_params_t params;
    uint8_t payload[0x22];
    uint8_t wire[0x80];
    size_t wire_len = 0u;
    uint32_t i;
    int updated = 0;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    draw_page(&fx, "CapMeasureInfoPage");
    {
        rm_ui_list_page_t *cap = page_list(&fx, "CapMeasureInfoPage");

        TEST_ASSERT(cap != NULL);
        TEST_ASSERT_STR_EQ(cap->items[2].label, "Voltage: n/a");
    }

    /* 31-byte body: every float up to +0x1c is present, but the header
     * declares only 31 bytes so the final float at +0x1c is incomplete. */
    memset(payload, 0, sizeof(payload));
    rm_put_le_f32(payload + 0x00u, 111.0f);
    rm_put_le_f32(payload + 0x04u, 7.0f);
    rm_put_le_f32(payload + 0x08u, 6.0f);
    rm_put_le_f32(payload + 0x0cu, 555.0f);
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0xffu;
    params.cmd_id = 0x1a08u;
    params.payload = payload;
    params.payload_len = 0x1fu;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 wire, wire_len),
                       RM_OK);
    for (i = 0u; i < 200u; i++) {
        rm_sleep_ms(5u);
        (void)rm_hmi_step(fx.hmi, 1000u + i * 5u);
    }
    draw_page(&fx, "CapMeasureInfoPage");
    TEST_ASSERT_STR_EQ(page_list(&fx, "CapMeasureInfoPage")->items[2].label,
                       "Voltage: n/a");

    /* 32-byte body: accepted and rendered. */
    rm_put_le_f32(payload + 0x10u, 41.0f);
    rm_put_le_f32(payload + 0x14u, 54.0f);
    rm_put_le_f32(payload + 0x18u, 13.0f);
    rm_put_le_f32(payload + 0x1cu, 14.0f);
    params.payload_len = 0x20u;
    wire_len = 0u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, wire, sizeof(wire),
                                             &wire_len),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(fx.hal, RM_SERIAL_UART1,
                                                 wire, wire_len),
                       RM_OK);
    for (i = 0u; i < 200u && !updated; i++) {
        rm_sleep_ms(5u);
        (void)rm_hmi_step(fx.hmi, 3000u + i * 5u);
        draw_page(&fx, "CapMeasureInfoPage");
        if (page_list(&fx, "CapMeasureInfoPage")->items[2].label[0] != '\0' &&
            strstr(page_list(&fx, "CapMeasureInfoPage")->items[2].label,
                   "111.0") != NULL) {
            updated = 1;
        }
    }
    TEST_ASSERT(updated != 0);

    fixture_deinit(&fx);
}

static void test_module_error_and_ext_actions(void)
{
    fixture_t fx;
    rm_ui_list_page_t *err;
    uint8_t payload[0x40];
    rm_proto_frame_t *sent;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    rm_errno_db_set(fx.db, 1u, 5u);
    rm_errno_db_set(fx.db, 2u, 0xffu);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "DebugOptionPage",
                                                 1u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "ModuleErrorListPage");
    draw_page(&fx, "ModuleErrorListPage");
    err = page_list(&fx, "ModuleErrorListPage");
    TEST_ASSERT(err != NULL);
    TEST_ASSERT_EQ_U64(err->count, 1u);
    TEST_ASSERT(strstr(err->items[0].label, ": 5") != NULL);
    /* Selecting the fault shows its live status string via UiTips. */
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 1u);

    /* Developer coredump/VTM/special pages execute real providers. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperCoredumpPage",
                                                 1u, 1u),
                       0);
    TEST_ASSERT_EQ_INT(fx_coredump_enable_get(&fx), 1);
    /* Long Enter is ignored: only the golden short-Enter event runs. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperCoredumpPage",
                                                 3u, 0u),
                       0);
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperCoredumpPage",
                                                 3u, 1u),
                       0);
    /*
     * HMI row 9: the golden UiTips(page, ..., 1000, 1) blocks before
     * coredump_test(), so the terminating hook must not fire while the
     * tip is still active.  It runs once the tip finishes.
     */
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 0);
    TEST_ASSERT_EQ_INT(rm_hmi_tip_active(fx.hmi), 1);
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "CoreDump test");
    (void)rm_hmi_step(fx.hmi, 1u);
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 0);
    (void)rm_hmi_step(fx.hmi, 100u);
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 0);
    (void)rm_hmi_step(fx.hmi, 1000u);
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 1);
    TEST_ASSERT_EQ_INT(fx.coredump_tip_active, 0);
    TEST_ASSERT_EQ_INT(rm_hmi_tip_active(fx.hmi), 0);
    draw_page(&fx, "DeveloperCoredumpPage");
    err = page_list(&fx, "DeveloperCoredumpPage");
    TEST_ASSERT(err != NULL);
    TEST_ASSERT(strstr(err->items[3].label, "2 file") != NULL);

    /*
     * VTM sends only the 1-byte 0x1406 remote command: no local country
     * persistence and no Wi-Fi/camera side effect.
     */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperVTMCodePage", 2u,
                                                 1u),
                       0);
    TEST_ASSERT_EQ_INT(fx.country_set_count, 0);
    TEST_ASSERT_EQ_INT(fx.camera_update_count, 0);
    sent = fx_wait_cmd(&fx, 0x1406u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->payload_len, 1u);
    TEST_ASSERT_EQ_U64(payload[0], 1u); /* row 2 -> country code 1 */

    /* Special Mode only calls prepare_work_mode(). */
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 4u), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperSpecialModePage",
                                                 3u, 1u),
                       0);
    TEST_ASSERT_EQ_INT(fx.prepare_mode_count, 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 4u), 0);

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "DebugOptionPage",
                                                 2u, 1u), 0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ExtModuleSetupPage");
    TEST_ASSERT_EQ_U64(page_list(&fx, "ExtModuleSetupPage")->count, 3u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 3u, 1u), 0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "RFIDSetupPage");

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Language + 0x1418 dynamic names                                     */
/* ------------------------------------------------------------------ */

static void test_factory_menu_rows_and_module_actions(void)
{
    static const struct {
        const char *page;
        unsigned count;
        const char *labels[12];
    } recorded[] = {
        {"RobotIDSetupPage", 3u, {
             "\xba\xec\xb7\xbd", /* 红方 */
             "\xc0\xb6\xb7\xbd", /* 蓝方 */
             "\xd6\xd0\xc1\xa2\xb7\xbd", /* 中立方 */
         }},
        {"RobotTypeSetupPage", 12u, {
             "\xb2\xbd\xb1\xf8", /* 步兵 */
             "\xd3\xa2\xd0\xdb", /* 英雄 */
             "\xb9\xa4\xb3\xcc", /* 工程 */
             "\xc9\xda\xb1\xf8", /* 哨兵 */
             "\xbf\xd5\xd6\xd0", /* 空中 */
             "\xb7\xc9\xef\xda", /* 飞镖 */
             "\xc0\xd7\xb4\xef", /* 雷达 */
             "\xbb\xf9\xb5\xd8", /* 基地 */
             "\xc7\xb0\xc9\xda\xd5\xbe", /* 前哨站 */
             "\xb5\xc0\xbe\xdf\x58", /* 道具X */
             "\xb5\xc0\xbe\xdf\x59", /* 道具Y */
             "\xb5\xc0\xbe\xdf\x5a", /* 道具Z */
         }},
        {"ModuleSetupPage", 4u, {
             "\xd7\xb0\xbc\xd7\x49\x44\xd6\xd8\xd6\xc3", /* 装甲ID重置 */
             "\xb2\xe2\xcb\xd9\xc4\xa3\xbf\xe9\x49\x44\xd6\xd8\xd6\xc3", /* 测速模块ID重置 */
             "\xb4\xc5\xc1\xa6\xbc\xc6\xd0\xa3\xd7\xbc", /* 磁力计校准 */
             "\xb5\xe7\xc8\xdd\xb2\xe2\xc1\xbf", /* 电容测量 */
         }},
        {"GameSetupPage", 7u, {
             "\xd6\xd8\xd6\xc3\xd1\xaa\xc1\xbf", /* 重置血量 */
             "\xd1\xaa\xc1\xbf\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 血量上限设置 */
             "\xb9\xa6\xc2\xca\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 功率上限设置 */
             "\x31\x37\x6d\x6d\xb3\xf5\xca\xbc\xc9\xe4\xcb\xd9\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 17mm初始射速上限设置 */
             "\x34\x32\x6d\x6d\xb3\xf5\xca\xbc\xc9\xe4\xcb\xd9\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 42mm初始射速上限设置 */
             "\x31\x37\x6d\x6d\xc8\xc8\xc1\xbf\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 17mm热量上限设置 */
             "\x34\x32\x6d\x6d\xc8\xc8\xc1\xbf\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 42mm热量上限设置 */
         }},
        {"WIFISetupPage", 3u, {
             "\xc9\xa8\xc3\xe8", /* 扫描 */
             "\xcd\xfc\xbc\xc7\x53\x53\x49\x44", /* 忘记SSID */
             "\xc1\xac\xbd\xd3\xd0\xc5\xcf\xa2", /* 连接信息 */
         }},
        {"DebugOptionPage", 7u, {
             "\xc4\xa3\xbf\xe9\xd7\xb4\xcc\xac\xc2\xeb", /* 模块状态码 */
             "\xc4\xa3\xbf\xe9\xc6\xe4\xcb\xfb\xc9\xe8\xd6\xc3", /* 模块其他设置 */
             "\xbb\xfa\xb6\xaf\xc7\xb9\xb9\xdc\xc9\xe8\xd6\xc3", /* 机动枪管设置 */
             "\xc0\xeb\xcf\xdf\xc4\xa3\xbf\xe9\xbc\xec\xb2\xe2", /* 离线模块检测 */
             "\xc0\xeb\xcf\xdf\xc4\xa3\xca\xbd", /* 离线模式 */
             "\xd5\xfb\xb3\xb5\xb5\xc6\xd0\xa7\xbf\xd8\xd6\xc6", /* 整车灯效控制 */
             "\xb7\xa2\xb9\xe2\xd7\xd3\xb5\xaf\xb2\xe2\xca\xd4", /* 发光子弹测试 */
         }},
        {"ReadVersionPage", 12u, {
             "\xd6\xf7\xbf\xd8\xc4\xa3\xbf\xe9", /* 主控模块 */
             "\xd7\xb0\xbc\xd7\xc4\xa3\xbf\xe9", /* 装甲模块 */
             "\xb5\xe7\xd4\xb4\xb9\xdc\xc0\xed\xc4\xa3\xbf\xe9", /* 电源管理模块 */
             "\xb2\xe2\xcb\xd9\xc4\xa3\xbf\xe9", /* 测速模块 */
             "\xb3\xa1\xb5\xd8\xbd\xbb\xbb\xa5\xc4\xa3\xbf\xe9", /* 场地交互模块 */
             "\xb5\xc6\xcc\xf5\xc4\xa3\xbf\xe9", /* 灯条模块 */
             "\xcd\xbc\xb4\xab\xc4\xa3\xbf\xe9", /* 图传模块 */
             "\xb6\xa8\xce\xbb\xc4\xa3\xbf\xe9", /* 定位模块 */
             "\xb5\xe7\xc8\xdd\xb9\xdc\xc0\xed\xc4\xa3\xbf\xe9", /* 电容管理模块 */
             "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\x41", /* 扩展模块A */
             "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\x42", /* 扩展模块B */
             "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\x43", /* 扩展模块C */
         }},
        {"LanguageSetupPage", 2u, {
             "English", /* English */
             "\xbc\xf2\xcc\xe5\xd6\xd0\xce\xc4", /* 简体中文 */
         }},
    };
    fixture_t fx;
    uint8_t payload[16];
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "LanguageSetupPage",
                                                 2u, 1u), 0);
    for (i = 0u; i < RM_ARRAY_SIZE(recorded); i++) {
        unsigned row;
        rm_ui_list_page_t *list;

        draw_page(&fx, recorded[i].page);
        list = page_list(&fx, recorded[i].page);
        TEST_ASSERT(list != NULL);
        TEST_ASSERT_EQ_U64(list->count, recorded[i].count);
        for (row = 0u; row < recorded[i].count; row++) {
            TEST_ASSERT_STR_EQ(list->items[row].label, recorded[i].labels[row]);
        }
    }

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "FunctionPage",
                                                 3u, 1u), 0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ModuleSetupPage");
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 1u, 1u), 0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1005u, payload, sizeof(payload), 3000u) != NULL);
    TEST_ASSERT_EQ_U64(payload[0], 0xffu);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ModuleSetupPage");

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 2u, 1u), 0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1206u, payload, sizeof(payload), 3000u) != NULL);
    TEST_ASSERT_EQ_U64(payload[0], 0xffu);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ModuleSetupPage");

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 3u, 0u), 0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1203u, payload, sizeof(payload), 100u) == NULL);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 3u, 1u), 0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1203u, payload, sizeof(payload), 3000u) != NULL);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ModuleSetupPage");

    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 4u, 1u), 0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "CapMeasurePage");
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ModuleSetupPage");
    TEST_ASSERT_EQ_U64(rm_ui_nav_current(fx.nav)->selected, 4u);

    fixture_deinit(&fx);
}

static void test_language_and_dynamic_names(void)
{
    fixture_t fx;
    uint8_t frame[0x100];
    const char *slot;
    size_t pos = 0x0fu;
    static const char *const names[6] = {"XName", "YName", "ZName",
                                         "ExtA", "ExtB", "ExtC"};

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "LanguageSetupPage", 2u,
                                                 1u),
                       0);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 2u), 1);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_lang(fx.i18n), RM_UI_LANG_ZH);

    /* Switch back to English through the real menu action so the 0x1418
     * refresh path runs with the English table selected. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "LanguageSetupPage", 1u,
                                                 1u),
                       0);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 2u), 0);

    /*
     * 0x1418 dynamic block: six fixed 24-byte records.  Each record is a
     * 12-byte English name followed by a 12-byte Chinese name; the reader
     * must use the fixed offsets so an empty slot cannot shift the rest.
     */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[1] = (uint8_t)((RM_PROTO_VERSION_V1 << 4) | 0x00u);
    frame[2] = 0xa1u;
    frame[8] = 0x80u;
    frame[13] = 0x14u;
    frame[14] = 0x18u;
    pos = 0x0fu;
    {
        /* Chinese half of the bilingual record starts at +12. */
        static const char k_zh_x[] = "\xd6\xd0X";     /* GB2312 '中' + X */
        static const char k_zh_ext_a[] = "\xc0\xa9" "A"; /* '扩' + A */
        unsigned i;

        for (i = 0u; i < 6u; i++) {
            memcpy(frame + pos + i * 24u, names[i], strlen(names[i]));
        }
        memcpy(frame + pos + 0u * 24u + 12u, k_zh_x, strlen(k_zh_x));
        memcpy(frame + pos + 3u * 24u + 12u, k_zh_ext_a,
               strlen(k_zh_ext_a));
    }
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1418u, frame, 0xa1u) >= 1u);
    (void)rm_hmi_step(fx.hmi, 1000u);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_dynamic_loaded(fx.i18n), 1u);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_lang(fx.i18n), RM_UI_LANG_EN);
    slot = rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_EQUIPMENT_X);
    TEST_ASSERT_STR_EQ(slot, "XName");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_EQUIPMENT_Y),
                       "YName");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_EQUIPMENT_Z),
                       "ZName");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_ROBOT_TYPE_10),
                       "Robot  XName");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_ROBOT_TYPE_11),
                       "Robot  YName");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_MODULE_EXT_A0),
                       "ExtA0");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_MODULE_EXT_B2),
                       "ExtB2");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_MODULE_EXT_C1),
                       "ExtC1");

    /*
     * P1-11 / HMI row 11: Chinese equipment/ext labels use the decoded
     * dynamic slot at record + 12; only empty slots fall back to the
     * compiled-in GB2312 table.
     */
    rm_ui_i18n_set_lang(fx.i18n, RM_UI_LANG_ZH);
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_EQUIPMENT_X),
                       "\xd6\xd0X");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_MODULE_EXT_A0),
                       "\xc0\xa9" "A0");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_MODULE_EXT_A1),
                       "\xc0\xa9" "A1");
    TEST_ASSERT_EQ_U64((uint8_t)rm_ui_i18n_str(
                           fx.i18n, RM_UI_TEXT_EQUIPMENT_Y)[0],
                       0xd7u);
    /*
     * HMI row 11: golden copies the Chinese dynamic name verbatim and
     * adds "Robot  " only in the English branch.
     */
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_ROBOT_TYPE_10),
                       "\xd6\xd0X");
    rm_hmi_set_language(fx.hmi, 1);
    TEST_ASSERT_STR_EQ(page_list(&fx, "RobotTypeSetupPage")->items[9].label,
                       "\xd6\xd0X");

    /* Restore English for the menu-label checks below. */
    rm_hmi_set_language(fx.hmi, 0);

    /* Menu labels were refreshed by the 0x1418 handler. */
    TEST_ASSERT_STR_EQ(page_list(&fx, "FunctionPage")->items[0].label,
                       "Robot ID   Setup");
    TEST_ASSERT_STR_EQ(page_list(&fx, "RobotTypeSetupPage")->items[9].label,
                       "Robot  XName");
    TEST_ASSERT_STR_EQ(page_list(&fx, "RobotTypeSetupPage")->items[10].label,
                       "Robot  YName");
    TEST_ASSERT_STR_EQ(page_list(&fx, "RobotTypeSetupPage")->items[11].label,
                       "Robot  ZName");

    /*
     * KV key 0x0B: magic + raw 0x90 block.  Reloading it into a fresh
     * i18n reproduces the same fixed-offset names.
     */
    {
        uint8_t record[0x94];
        rm_ui_i18n_t *fresh;

        TEST_ASSERT_EQ_INT(
            (int)rm_kv_get(rm_sysparam_kv(fx.sp), 0x0Bu, record,
                           sizeof(record)),
            0x94);
        TEST_ASSERT_EQ_U64(rm_get_be32(record), 0x8712ba01u);
        fresh = rm_ui_i18n_create();
        TEST_ASSERT(fresh != NULL);
        TEST_ASSERT_EQ_INT(rm_ui_i18n_load_block(fresh, record + 4u,
                                                 0x90u),
                           RM_OK);
        rm_ui_i18n_set_lang(fresh, RM_UI_LANG_EN);
        TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fresh, RM_UI_TEXT_EQUIPMENT_X),
                           "XName");
        TEST_ASSERT_STR_EQ(rm_ui_i18n_str(fresh, RM_UI_TEXT_MODULE_EXT_C1),
                           "ExtC1");
        rm_ui_i18n_destroy(fresh);
    }

    fixture_deinit(&fx);
}

/*
 * 0x1414[13] language flag change must run language_update(): the live
 * HMI switches tables and relabels its menus (supervisor wires the
 * linktest callback to rm_hmi_set_language()).
 */
static void test_1414_language_updates_hmi(void)
{
    fixture_t fx;
    rm_linktest_cfg_t lcfg;
    rm_linktest_t *lt;
    uint8_t frame[0x400];

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    memset(&lcfg, 0, sizeof(lcfg));
    lcfg.bus = fx.bus;
    lcfg.engine = fx.engine;
    lcfg.sysparam = fx.sp;
    lcfg.language_update = fx_language_update;
    lcfg.user = &fx;
    lt = rm_linktest_create(&lcfg);
    TEST_ASSERT(lt != NULL);

    rm_sysparam_set_fun_en(fx.sp, 2u, 1);
    rm_hmi_set_language(fx.hmi, 1);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_lang(fx.i18n), RM_UI_LANG_ZH);

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[1] = (uint8_t)((RM_PROTO_VERSION_V1 << 4) | 0x00u);
    frame[2] = 6u;
    frame[8] = 0x80u;
    frame[13] = 0x14u;
    frame[14] = 0x14u;
    rm_put_le32(frame + 0x0fu, 13u);
    frame[0x0fu + 4u] = 0u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1414u, frame, 0x3du) >= 1u);
    (void)rm_linktest_step(lt, 1000u);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_fun_en(fx.sp, 2u), 0);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_lang(fx.i18n), RM_UI_LANG_EN);
    TEST_ASSERT_STR_EQ(page_list(&fx, "FunctionPage")->items[0].label,
                       "Robot ID   Setup");

    rm_linktest_destroy(lt);
    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Game-area menu tree                                                 */
/* ------------------------------------------------------------------ */

static void test_game_area_menu_tree(void)
{
    fixture_t fx;
    rm_ui_page_t *function;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 1), 0);
    function = rm_ui_pages_find(fx.pages, "FunctionPage");
    TEST_ASSERT(function != NULL);
    TEST_ASSERT_EQ_U64(function->child_count, 6u);
    TEST_ASSERT(rm_ui_pages_find(fx.pages, "FunctionPageFull") != NULL);
    {
        rm_ui_list_page_t *wifi =
            page_list(&fx, "WIFISetupPage");

        TEST_ASSERT(wifi != NULL);
        TEST_ASSERT_EQ_U64(wifi->count, 1u);
        TEST_ASSERT_STR_EQ(wifi->items[0].label, "Connect Information");
    }
    {
        rm_ui_list_page_t *debug =
            page_list(&fx, "DebugOptionPage");

        TEST_ASSERT(debug != NULL);
        TEST_ASSERT_EQ_U64(debug->count, 2u);
    }

    /* Game-area restrictions: no Game Setup / Language / Developer. */
    {
        unsigned i;

        for (i = 0u; i < function->child_count; i++) {
            TEST_ASSERT(strstr(function->child_lines[i], "Game") == NULL);
            TEST_ASSERT(strstr(function->child_lines[i], "Language") == NULL);
            TEST_ASSERT(strstr(function->child_lines[i], "Develop") == NULL);
        }
        TEST_ASSERT(strstr(function->child_lines[3], "WIFI") != NULL);
    }

    /* Real-Time lines 1..3 open the restricted game-area FunctionPage. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "RealTimeDataPage",
                                                 1u, 0u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");
    TEST_ASSERT_EQ_U64(rm_ui_nav_current(fx.nav)->child_count, 6u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "RealTimeDataPage",
                                                 3u, 0u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");

    TEST_ASSERT_EQ_INT(rm_ui_pages_enter(fx.pages, 0), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "RealTimeDataPage",
                                                 1u, 0u), 0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");
    TEST_ASSERT_EQ_U64(rm_ui_nav_current(fx.nav)->child_count, 8u);
    TEST_ASSERT_EQ_U64(page_list(&fx, "DebugOptionPage")->count, 7u);

    /* Extended robot types expose the additional debug lines. */
    rm_sysparam_set_robot_type(fx.sp, 8u);
    TEST_ASSERT_EQ_INT(rm_ui_pages_enter(fx.pages, 0), RM_OK);
    TEST_ASSERT_EQ_U64(page_list(&fx, "DebugOptionPage")->count, 8u);
    TEST_ASSERT_EQ_INT(rm_ui_pages_enter(fx.pages, 1), RM_OK);
    TEST_ASSERT_EQ_U64(page_list(&fx, "DebugOptionPage")->count, 3u);
    rm_sysparam_set_robot_type(fx.sp, 0x80u);
    TEST_ASSERT_EQ_INT(rm_ui_pages_enter(fx.pages, 0), RM_OK);
    TEST_ASSERT_EQ_U64(page_list(&fx, "DebugOptionPage")->count, 9u);
    TEST_ASSERT_EQ_INT(rm_ui_pages_enter(fx.pages, 1), RM_OK);
    TEST_ASSERT_EQ_U64(page_list(&fx, "DebugOptionPage")->count, 4u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Modal UiTips                                                        */
/* ------------------------------------------------------------------ */

static void test_modal_tips_dismissal(void)
{
    fixture_t fx;
    const char *page_before;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    page_before = rm_ui_nav_current(fx.nav)->name;

    rm_hmi_tips(fx.hmi, NULL, "wait-key tip", 1000u, 1);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 1u);
    /* First key dismisses and is consumed: no page navigation. */
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 0u);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, page_before);

    /* Timeout expiry without a key also dismisses. */
    (void)rm_hmi_step(fx.hmi, 2000u);
    rm_hmi_tips(fx.hmi, NULL, "timeout tip", 50u, 1);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 1u);
    (void)rm_hmi_step(fx.hmi, 2060u);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 0u);

    /* A non-wait tip swallows keys while visible. */
    rm_hmi_tips(fx.hmi, NULL, "modal", 50u, 0);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, page_before);
    (void)rm_hmi_step(fx.hmi, 2100u);
    (void)rm_hmi_step(fx.hmi, 2200u);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 0u);

    fixture_deinit(&fx);
}


/* ------------------------------------------------------------------ */
/* Main-page scroll / real-time navigation / RFID card write           */
/* ------------------------------------------------------------------ */

static void test_main_scroll_and_realtime_nav(void)
{
    fixture_t fx;
    rm_ui_page_t *rt;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    /*
     * A fresh sysparam record is factory-pending (1), so golden
     * FUN_00417828() shows the server prompt and the first main-page key
     * press only consumes beginning_flag.  Mark the configuration table
     * as committed (2) to exercise the normal page and its scroller.
     */
    rm_sysparam_set_factory_pending(fx.sp, 2u);
    rm_game_state_set_module_in_use(fx.gs, 2u, (1ull << 1) | (1ull << 2));
    rm_game_state_module_online_add(fx.gs, 1u);
    rm_game_state_module_online_add(fx.gs, 2u);
    rm_errno_db_set(fx.db, 1u, 5u);
    rm_errno_db_set(fx.db, 2u, 5u);
    rm_errno_db_fault_add(fx.db, 1u);
    rm_errno_db_fault_add(fx.db, 2u);
    draw_page(&fx, "MainPage");
    TEST_ASSERT_EQ_U64(rm_ui_pages_fault_index(fx.pages), 1u);
    rm_ui_nav_refresh(fx.nav);
    TEST_ASSERT_EQ_U64(rm_ui_pages_fault_index(fx.pages), 1u);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    TEST_ASSERT_EQ_U64(rm_ui_pages_fault_index(fx.pages), 2u);
    rm_ui_nav_refresh(fx.nav);
    TEST_ASSERT_EQ_U64(rm_ui_pages_fault_index(fx.pages), 2u);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_UP);
    TEST_ASSERT_EQ_U64(rm_ui_pages_fault_index(fx.pages), 1u);

    /* Real-time data wraps across three screens by default. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "RealTimeDataPage",
                                                 1u, 1u),
                       0);
    rm_ui_nav_refresh(fx.nav);
    rt = rm_ui_pages_find(fx.pages, "RealTimeDataPage");
    TEST_ASSERT(rt != NULL);
    TEST_ASSERT_EQ_U64(rt->line_count, 3u);
    TEST_ASSERT_EQ_U64(rt->child_count, 3u);
    TEST_ASSERT_EQ_U64(rm_ui_nav_current(fx.nav)->selected, 1u);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_UP);
    TEST_ASSERT_EQ_U64(rm_ui_nav_current(fx.nav)->selected, 3u);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    TEST_ASSERT_EQ_U64(rm_ui_nav_current(fx.nav)->selected, 1u);
    rm_sysparam_set_robot_type(fx.sp, 1u);
    rm_sysparam_set_fun_mask(fx.sp, rm_sysparam_get_fun_mask(fx.sp) | 8u);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_UP);
    TEST_ASSERT_EQ_U64(rt->line_count, 4u);
    TEST_ASSERT_EQ_U64(rt->child_count, 4u);
    TEST_ASSERT_EQ_U64(rt->selected, 4u);
    rm_sysparam_set_robot_type(fx.sp, 4u);
    rm_ui_nav_refresh(fx.nav);
    TEST_ASSERT_EQ_U64(rt->line_count, 3u);
    TEST_ASSERT_EQ_U64(rt->child_count, 3u);
    TEST_ASSERT_EQ_U64(rt->selected, 1u);

    /* Golden UI_Init(): Real-Time line 1..3 open the full FunctionPage. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "RealTimeDataPage",
                                                 2u, 0u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");
    TEST_ASSERT_EQ_U64(rm_ui_nav_current(fx.nav)->child_count, 8u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Main-page factory prompt (V3) and row-5 collision (V2)              */
/* ------------------------------------------------------------------ */

static int canvas_region_equal(const rm_canvas_t *a, const rm_canvas_t *b,
                               int x0, int y0, int x1, int y1)
{
    int x;
    int y;

    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            if (rm_canvas_get_pixel(a, x, y) != rm_canvas_get_pixel(b, x, y)) {
                return 0;
            }
        }
    }
    return 1;
}

/*
 * Golden oled_show_text(0, 0, 128, 64, 2, MAIN_FACTORY_TIP) with the
 * English LANG_MAIN_FACTORY_TIP string: 21 bytes per line, block centred
 * vertically (three lines at y = 12 / 26 / 40) and left aligned.
 */
static void draw_expected_factory_tip_en(rm_canvas_t *canvas)
{
    static const char *const lines[3] = {
        "Please connect to the",
        "server to update the",
        "configuration table"
    };
    unsigned i;
    const char *p;
    int x;

    rm_canvas_clear(canvas, 0);
    for (i = 0u; i < 3u; i++) {
        x = 0;
        for (p = lines[i]; *p != '\0'; p++) {
            (void)rm_canvas_char(canvas, x, 12 + (int)i * 14,
                                 (uint8_t)*p, RM_UI_FONT_6X12, 0);
            x += 6;
        }
    }
}

/*
 * Chinese golden string at .rodata 0x447568:
 * "    请连接服务器          更新配置表" (36 GB2312 bytes).  show_text()
 * wraps it into two 21-byte lines and centres it at y = 19 / 33; the
 * embedded spaces place the 12x12 glyphs at byte_index * 6.
 */
static void draw_expected_factory_tip_zh(rm_canvas_t *canvas)
{
    static const uint8_t gb[12] = {
        0xc7u, 0xebu, 0xc1u, 0xacu, 0xbdu, 0xd3u,
        0xb7u, 0xfeu, 0xceu, 0xf1u, 0xc6u, 0xf7u
    };
    static const uint8_t gb2[10] = {
        0xb8u, 0xfcu, 0xd0u, 0xc2u, 0xc5u,
        0xe4u, 0xd6u, 0xc3u, 0xb1u, 0xedu
    };
    unsigned i;

    rm_canvas_clear(canvas, 0);
    /* Line 0: four spaces then six 12x12 glyphs at x = 24 + 12*i. */
    for (i = 0u; i < 6u; i++) {
        (void)rm_canvas_gb_char(canvas, 24 + (int)i * 12, 19,
                                gb[i * 2u], gb[i * 2u + 1u], 0);
    }
    /* Line 1: five spaces then five 12x12 glyphs at x = 30 + 12*i. */
    for (i = 0u; i < 5u; i++) {
        (void)rm_canvas_gb_char(canvas, 30 + (int)i * 12, 33,
                                gb2[i * 2u], gb2[i * 2u + 1u], 0);
    }
}

static void test_main_page_factory_tip_and_clear(void)
{
    fixture_t fx;
    rm_canvas_t *canvas;
    rm_canvas_t *expected;
    uint8_t prompt_fb[RM_UI_FB_SIZE];
    unsigned before;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    canvas = rm_hmi_canvas(fx.hmi);
    TEST_ASSERT(canvas != NULL);

    /* A fresh sysparam record is factory-pending and beginning_flag = 1. */
    TEST_ASSERT_EQ_U64(rm_sysparam_factory_pending(fx.sp), 1u);
    TEST_ASSERT_STR_EQ(
        rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_MAIN_FACTORY_TIP),
        "Please connect to theserver to update the configuration table");

    expected = rm_canvas_create(fx.hal);
    TEST_ASSERT(expected != NULL);
    draw_expected_factory_tip_en(expected);

    draw_page(&fx, "MainPage");
    TEST_ASSERT_MEM_EQ(rm_canvas_data(canvas), rm_canvas_data(expected),
                       RM_UI_FB_SIZE);
    memcpy(prompt_fb, rm_canvas_data(canvas), sizeof(prompt_fb));

    /*
     * Golden FUN_00416400: the first main-page DOWN press only consumes
     * beginning_flag; the fault scroller must not move and the prompt is
     * replaced by the normal status page even though the record is still
     * factory-pending.
     */
    before = rm_ui_pages_fault_index(fx.pages);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    TEST_ASSERT_EQ_U64(rm_ui_pages_fault_index(fx.pages), before);
    TEST_ASSERT(memcmp(prompt_fb, rm_canvas_data(canvas),
                       sizeof(prompt_fb)) != 0);
    draw_page(&fx, "MainPage");
    TEST_ASSERT(memcmp(prompt_fb, rm_canvas_data(canvas),
                       sizeof(prompt_fb)) != 0);

    /* Once the configuration table is committed (pending = 2) the prompt
     * condition is false regardless of the beginning flag. */
    rm_sysparam_set_factory_pending(fx.sp, 2u);
    draw_page(&fx, "MainPage");
    TEST_ASSERT(memcmp(prompt_fb, rm_canvas_data(canvas),
                       sizeof(prompt_fb)) != 0);

    rm_canvas_destroy(expected);
    fixture_deinit(&fx);
}

static void test_main_page_factory_tip_chinese(void)
{
    fixture_t fx;
    rm_canvas_t *canvas;
    rm_canvas_t *expected;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    canvas = rm_hmi_canvas(fx.hmi);
    TEST_ASSERT(canvas != NULL);
    TEST_ASSERT_EQ_U64(rm_sysparam_factory_pending(fx.sp), 1u);
    rm_ui_i18n_set_lang(fx.i18n, RM_UI_LANG_ZH);

    expected = rm_canvas_create(fx.hal);
    TEST_ASSERT(expected != NULL);
    draw_expected_factory_tip_zh(expected);
    draw_page(&fx, "MainPage");
    TEST_ASSERT_MEM_EQ(rm_canvas_data(canvas), rm_canvas_data(expected),
                       RM_UI_FB_SIZE);

    rm_canvas_destroy(expected);
    fixture_deinit(&fx);
}

static void test_main_fault_layout(void)
{
    fixture_t fx;
    rm_canvas_t *canvas;
    rm_canvas_t *ref;
    rm_scroll_text_t scroll;
    char fault_text[128];
    const char *fmt;
    const char *status;
    int x;
    int y;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    canvas = rm_hmi_canvas(fx.hmi);
    TEST_ASSERT(canvas != NULL);
    /* Committed configuration table: normal MainPage, no factory prompt. */
    rm_sysparam_set_factory_pending(fx.sp, 2u);
    draw_page(&fx, "MainPage");

    /*
     * No fault: rows 5 and 6 (y = 48..63) must be empty.  The removed
     * "ENTER/MENU  LONG:REALTIME" footer used to paint y = 52..59 on
     * every MainPage refresh.
     */
    for (y = 48; y < RM_UI_HEIGHT; y++) {
        for (x = 0; x < RM_UI_WIDTH; x++) {
            TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(canvas, x, y), 0u);
        }
    }

    /* An online module fault displays its error code and status text. */
    rm_game_state_set_module_in_use(fx.gs, 1u, 1ull << 1);
    rm_game_state_module_online_add(fx.gs, 1u);
    rm_errno_db_set(fx.db, 1u, 5u);
    rm_errno_db_fault_add(fx.db, 1u);
    draw_page(&fx, "MainPage");

    fmt = rm_ui_i18n_str(fx.i18n, RM_UI_TEXT_MAIN_MODULE_FAULT_FMT);
    status = rm_errno_db_get_str(fx.db, 5u);
    (void)snprintf(fault_text, sizeof(fault_text), fmt,
                   rm_module_name_str(1u), 5, status != NULL ? status : "");
    ref = rm_canvas_create(fx.hal);
    TEST_ASSERT(ref != NULL);
    rm_scroll_text_clear(&scroll);
    rm_scroll_text_set(&scroll, ref, 0, 52, RM_UI_WIDTH, 2, 100, "%s",
                       fault_text);
    (void)rm_canvas_gb_text(ref, 56, 16, "1 module", 0);
    (void)rm_canvas_gb_text(ref, 56, 30, "Fault", 0);
    TEST_ASSERT(canvas_region_equal(canvas, ref, 0, 52, RM_UI_WIDTH - 1, 63));
    TEST_ASSERT(canvas_region_equal(canvas, ref, 56, 16, RM_UI_WIDTH - 1, 41));
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, 8, 22), 1);
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, 8, 35), 1);

    rm_errno_db_fault_del(fx.db, 1u);
    draw_page(&fx, "MainPage");
    rm_canvas_clear(ref, 0);
    TEST_ASSERT(canvas_region_equal(canvas, ref, 0, 52, RM_UI_WIDTH - 1, 63));
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, 29, 27), 1);

    rm_canvas_destroy(ref);
    fixture_deinit(&fx);
}

static void test_rfid_card_write_and_digit_editor(void)
{
    fixture_t fx;
    uint8_t payload[0x40];
    rm_proto_frame_t *sent;
    rm_ui_list_page_t *write_page;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "RFIDSetupPage",
                                                 1u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "RFIDWriteRedSetupPage");
    write_page = page_list(&fx, "RFIDWriteRedSetupPage");
    TEST_ASSERT(write_page != NULL);
    TEST_ASSERT_EQ_U64(write_page->count, 13u);

    /* Long Enter on a team row is ignored (golden short Enter only). */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "RFIDWriteRedSetupPage", 1u,
                                                 0u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1605u, payload, sizeof(payload),
                            100u) == NULL);

    /* Red row 1 -> Base Zone 0: [mode,color,area,id] = 0,1,1,0. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "RFIDWriteRedSetupPage", 1u,
                                                 1u),
                       0);
    sent = fx_wait_cmd(&fx, 0x1605u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->payload_len, 8u);
    TEST_ASSERT_EQ_U64(payload[0], 0u); /* team mode */
    TEST_ASSERT_EQ_U64(payload[1], 1u); /* red card */
    TEST_ASSERT_EQ_U64(payload[2], 1u); /* area */
    TEST_ASSERT_EQ_U64(payload[3], 0u); /* id */

    /*
     * Golden 500 ms completion interval before 0x1606; the UI timer
     * fires it even while the wait-key "Command sent" tip is active.
     */
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload), 200u) ==
                NULL);
    (void)rm_hmi_step(fx.hmi, rm_now_ms() + 500u);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload), 3000u) !=
                NULL);

    /* Red row 13 -> area 8, id 0. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "RFIDWriteRedSetupPage",
                                                 13u, 1u),
                       0);
    sent = fx_wait_cmd(&fx, 0x1605u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(payload[1], 1u);
    TEST_ASSERT_EQ_U64(payload[2], 8u);
    TEST_ASSERT_EQ_U64(payload[3], 0u);

    /* ICRA row 1 -> mode 1, color 0, area 16, id 1. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "RFIDSetupPage",
                                                 3u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "RFIDWriteICRASetupPage");
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "RFIDWriteICRASetupPage",
                                                 1u, 1u),
                       0);
    sent = fx_wait_cmd(&fx, 0x1605u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(payload[0], 1u);
    TEST_ASSERT_EQ_U64(payload[1], 0u);
    TEST_ASSERT_EQ_U64(payload[2], 16u);
    TEST_ASSERT_EQ_U64(payload[3], 1u);

    /*
     * Developer page has exactly four editable values (Type, Area, ID,
     * Sub ID) plus Write; the seventh scratch digit is gone.
     */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(
                           fx.nav, "DeveloperRFIDWritePage", 1u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "RFIDDigitEditPage");
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav, "None", 6u, 1u),
                       0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "DeveloperRFIDWritePage");
    draw_page(&fx, "DeveloperRFIDWritePage");
    {
        rm_ui_list_page_t *dev = page_list(&fx, "DeveloperRFIDWritePage");

        TEST_ASSERT(dev != NULL);
        TEST_ASSERT_EQ_U64(dev->count, 5u);
        TEST_ASSERT(strstr(dev->items[0].label, "Type: 5") != NULL);
        TEST_ASSERT_STR_EQ(dev->items[4].label, "Write");
    }
    /* Long Enter on Write is ignored. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperRFIDWritePage",
                                                 5u, 0u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1605u, payload, sizeof(payload),
                            100u) == NULL);
    /*
     * HMI row 4: golden UiTips(..., 500, 1) blocks before the 0x1606
     * done frame, so the developer path defers it until the tip ends.
     * Use a deterministic synthetic clock base.
     */
    (void)rm_hmi_step(fx.hmi, 500000000u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperRFIDWritePage",
                                                 5u, 1u),
                       0);
    sent = fx_wait_cmd(&fx, 0x1605u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->payload_len, 8u);
    TEST_ASSERT_EQ_U64(payload[0], 5u);
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "Command sent");
    TEST_ASSERT_EQ_INT(rm_hmi_tip_active(fx.hmi), 1);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload),
                            100u) == NULL);
    (void)rm_hmi_step(fx.hmi, 500000001u);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload),
                            100u) == NULL);
    (void)rm_hmi_step(fx.hmi, 500000100u);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload),
                            100u) == NULL);
    /* Key dismissal ends the tip immediately and fires the done frame. */
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload),
                            3000u) != NULL);

    /* Timeout path: a second write sends 0x1606 at the 500 ms expiry. */
    (void)rm_hmi_step(fx.hmi, 500001000u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperRFIDWritePage",
                                                 5u, 1u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1605u, payload, sizeof(payload),
                            3000u) != NULL);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload),
                            100u) == NULL);
    (void)rm_hmi_step(fx.hmi, 500001100u);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload),
                            100u) == NULL);
    (void)rm_hmi_step(fx.hmi, 500001500u);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1606u, payload, sizeof(payload),
                            3000u) != NULL);

    fixture_deinit(&fx);
}

static void test_shooter_calibration_and_ack(void)
{
    fixture_t fx;
    uint8_t payload[0x400];
    rm_proto_frame_t *sent;
    uint16_t heat0;
    uint16_t heat1;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    heat0 = rm_shooter_get_heat_threshold(fx.ps, 0u);
    heat1 = rm_shooter_get_heat_threshold(fx.ps, 1u);

    /* Long Enter on Shooter row 1 never starts calibration. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "ShooterSetupPage", 1u,
                                                 0u),
                       0);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x1203u, payload, sizeof(payload),
                            100u) == NULL);

    /* Shooter row 1 starts calibration; heat thresholds are untouched. */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "ShooterSetupPage", 1u,
                                                 1u),
                       0);
    sent = fx_wait_cmd(&fx, 0x1203u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->payload_len, 1u);
    TEST_ASSERT_EQ_U64(payload[0], 0u);
    TEST_ASSERT_EQ_U64(rm_shooter_get_heat_threshold(fx.ps, 0u), heat0);
    TEST_ASSERT_EQ_U64(rm_shooter_get_heat_threshold(fx.ps, 1u), heat1);

    /* 0x1203 ACK consumer surfaces the actual result. */
    {
        uint8_t ack = 1u; /* success */

        build_frame(payload, 0x1203u, 0x80u, 0u, &ack, 1u);
        TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1203u, payload, 0x12u) >=
                    1u);
        (void)rm_hmi_step(fx.hmi, 1000u);
        TEST_ASSERT_EQ_INT(rm_ui_pages_calib_ack(fx.pages), 1);
        TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages),
                           "Calibrate Success");
    }

    /* Shooter row 2 cancels calibration (0x1206, payload 0xFF). */
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "ShooterSetupPage", 2u,
                                                 1u),
                       0);
    sent = fx_wait_cmd(&fx, 0x1206u, payload, sizeof(payload), 3000u);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_U64(sent->payload_len, 1u);
    TEST_ASSERT_EQ_U64(payload[0], 0xffu);

    /*
     * An unsolicited 0x1203 ACK (no calibration started) stores the
     * result but must not overwrite the page's current tip.
     */
    {
        uint8_t ack = 1u;

        build_frame(payload, 0x1203u, 0x80u, 0u, &ack, 1u);
        TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1203u, payload, 0x12u) >=
                    1u);
        (void)rm_hmi_step(fx.hmi, 2000u);
        TEST_ASSERT_EQ_INT(rm_ui_pages_calib_ack(fx.pages), 1);
        TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages),
                           "Speed Mon ID Reset");
    }

    fixture_deinit(&fx);
}

static void test_first_tip_draw_is_immediate(void)
{
    fixture_t fx;
    rm_canvas_t *canvas;
    const uint8_t *fb;
    unsigned i;
    int lit = 0;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    canvas = rm_hmi_canvas(fx.hmi);
    TEST_ASSERT(canvas != NULL);
    rm_canvas_clear(canvas, 0);
    /* 1 ms tip: the first frame must be painted synchronously. */
    rm_hmi_tips(fx.hmi, NULL, "TIP", 1u, 0);
    fb = rm_canvas_data(canvas);
    for (i = 0u; i < RM_UI_FB_SIZE; i++) {
        if (fb[i] != 0u) {
            lit = 1;
            break;
        }
    }
    TEST_ASSERT(lit == 1);
    /* The short tip then expires on the next step. */
    (void)rm_hmi_step(fx.hmi, 10u);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 0u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Fix Batch 6 micro-fixes                                             */
/* ------------------------------------------------------------------ */

/* HMI row 3 (0x1203 gating) + HMI row 5 (28-byte 0x1A07). */
static void test_batch6_calib_ack_and_1a07(void)
{
    fixture_t fx;
    uint8_t frame[0x400];
    uint8_t payload[0x40];
    rm_ui_list_page_t *cap;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);

    /*
     * An unsolicited 0x1203 before any calibration must not touch the
     * cached readable ACK (stays -1) nor show a result tip.
     */
    memset(payload, 0, sizeof(payload));
    payload[0] = 1u; /* success */
    build_frame(frame, 0x1203u, 0x80u, 0u, payload, 1u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, 0x1203u, frame, 0x12u) >= 1u);
    (void)rm_hmi_step(fx.hmi, 1000u);
    TEST_ASSERT_EQ_INT(rm_ui_pages_calib_ack(fx.pages), -1);
    TEST_ASSERT_STR_EQ(rm_ui_pages_last_tip(fx.pages), "");

    /*
     * A complete 7-float (28-byte) 0x1A07 report is accepted; the last
     * float (capacitance rated, payload +0x18) is rendered.
     */
    memset(payload, 0, sizeof(payload));
    rm_put_le_f32(payload + 0x00u, 300.0f); /* voltage rated */
    rm_put_le_f32(payload + 0x04u, 280.5f); /* voltage */
    rm_put_le_f32(payload + 0x08u, 42.0f);  /* time remaining */
    rm_put_le_f32(payload + 0x0cu, 11.0f);  /* charge out */
    rm_put_le_f32(payload + 0x10u, 12.0f);  /* charge in */
    rm_put_le_f32(payload + 0x14u, 55.0f);  /* capacitance */
    rm_put_le_f32(payload + 0x18u, 79.0f);  /* capacitance rated */
    build_frame(frame, 0x1a07u, 0x80u, 0u, payload, 0x1cu);
    TEST_ASSERT_EQ_INT(rm_ui_pages_handle_hmi_data(
                           fx.pages, 0x1a07u, frame, 0x0fu + 0x1cu),
                       1);
    draw_page(&fx, "CapMeasureInfoPage");
    cap = page_list(&fx, "CapMeasureInfoPage");
    TEST_ASSERT(cap != NULL);
    TEST_ASSERT_STR_EQ(cap->items[1].label, "Cap:     55.0 / 79.0");

    fixture_deinit(&fx);
}

/* HMI row 8: every Ext-Mon page entry issues exactly one 0x39A0. */
static void test_batch6_ext_inquiry_reentry(void)
{
    fixture_t fx;
    uint8_t payload[0x40];

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);

    draw_page(&fx, "InquireExtMonPage");
    TEST_ASSERT(fx_wait_cmd(&fx, 0x39a0u, payload, sizeof(payload),
                            3000u) != NULL);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x39a0u, payload, sizeof(payload),
                            100u) == NULL);

    /* Leave and reopen: a fresh inquiry must be emitted again. */
    draw_page(&fx, "MainPage");
    draw_page(&fx, "InquireExtMonPage");
    TEST_ASSERT(fx_wait_cmd(&fx, 0x39a0u, payload, sizeof(payload),
                            3000u) != NULL);
    TEST_ASSERT(fx_wait_cmd(&fx, 0x39a0u, payload, sizeof(payload),
                            100u) == NULL);

    fixture_deinit(&fx);
}

/* HMI row 9 key-dismissal path: coredump_test waits for the tip. */
static void test_batch6_coredump_tip_dismiss(void)
{
    fixture_t fx;

    TEST_ASSERT_EQ_INT(fixture_hmi(&fx, 0), 0);
    TEST_ASSERT_EQ_INT(rm_ui_nav_enter_page_line(fx.nav,
                                                 "DeveloperCoredumpPage",
                                                 3u, 1u),
                       0);
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 0);
    TEST_ASSERT_EQ_INT(rm_hmi_tip_active(fx.hmi), 1);
    (void)rm_hmi_step(fx.hmi, 100u);
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 0);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER);
    TEST_ASSERT_EQ_INT(fx.coredump_test_count, 1);
    TEST_ASSERT_EQ_INT(fx.coredump_tip_active, 0);
    TEST_ASSERT_EQ_INT(rm_hmi_tip_active(fx.hmi), 0);

    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_robot_id_team_mapping);
    RUN_TEST(test_robot_type_mapping);
    RUN_TEST(test_game_setup_elf_tables);
    RUN_TEST(test_game_setup_apply_and_persist);
    RUN_TEST(test_1a08_short_payload_via_engine);
    RUN_TEST(test_wifi_scan_connect_and_info);
    RUN_TEST(test_cap_measure_live_data);
    RUN_TEST(test_realtime_live_data);
    RUN_TEST(test_read_version_and_debug);
    RUN_TEST(test_read_version_query_window);
    RUN_TEST(test_module_error_and_ext_actions);
    RUN_TEST(test_language_and_dynamic_names);
    RUN_TEST(test_factory_menu_rows_and_module_actions);
    RUN_TEST(test_1414_language_updates_hmi);
    RUN_TEST(test_game_area_menu_tree);
    RUN_TEST(test_modal_tips_dismissal);
    RUN_TEST(test_main_scroll_and_realtime_nav);
    RUN_TEST(test_main_page_factory_tip_and_clear);
    RUN_TEST(test_main_page_factory_tip_chinese);
    RUN_TEST(test_main_fault_layout);
    RUN_TEST(test_rfid_card_write_and_digit_editor);
    RUN_TEST(test_shooter_calibration_and_ack);
    RUN_TEST(test_first_tip_draw_is_immediate);
    RUN_TEST(test_batch6_calib_ack_and_1a07);
    RUN_TEST(test_batch6_ext_inquiry_reentry);
    RUN_TEST(test_batch6_coredump_tip_dismiss);
    return rm_test_summary("test_fix_batch3_hmi");
}
