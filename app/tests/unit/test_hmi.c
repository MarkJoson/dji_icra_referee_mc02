/*
 * RM MC02 v2 - HMI tests: canvas/fonts/GB2312/scroll, i18n/dynamic block,
 * page navigation, remote GUI queries and the HMI aggregate lifecycle.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/app/hmi.h"
#include "rm/core/endian.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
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
    rm_canvas_t *canvas;
    rm_ui_i18n_t *i18n;
    rm_ui_nav_t *nav;
    rm_ui_pages_t *pages;
    rm_hmi_t *hmi;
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

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_hmi_XXXXXX");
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
    fx->gs = rm_game_state_create();
    fx->hal = rm_hal_create();
    if (fx->rc == NULL || fx->gs == NULL || fx->hal == NULL) {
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

static int fixture_ui(fixture_t *fx)
{
    rm_ui_pages_cfg_t pcfg;

    if (fixture_init(fx) != 0) {
        return -1;
    }
    fx->canvas = rm_canvas_create(fx->hal);
    fx->i18n = rm_ui_i18n_create();
    if (fx->canvas == NULL || fx->i18n == NULL) {
        return -1;
    }
    fx->nav = rm_ui_nav_create(fx->canvas);
    if (fx->nav == NULL) {
        return -1;
    }
    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.nav = fx->nav;
    pcfg.i18n = fx->i18n;
    pcfg.sysparam = fx->sp;
    pcfg.robot_cfg = fx->rc;
    pcfg.game_state = fx->gs;
    pcfg.power = fx->ps;
    pcfg.hal = fx->hal;
    fx->pages = rm_ui_pages_create(&pcfg);
    if (fx->pages == NULL) {
        return -1;
    }
    if (rm_canvas_start(fx->canvas) != RM_OK) {
        return -1;
    }
    return rm_ui_pages_enter(fx->pages, 0) == RM_OK ? 0 : -1;
}

/* ------------------------------------------------------------------ */
/* Canvas                                                              */
/* ------------------------------------------------------------------ */

static void test_canvas_pixels_fonts(void)
{
    fixture_t fx;
    const uint8_t *fb;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.canvas = rm_canvas_create(fx.hal);
    TEST_ASSERT(fx.canvas != NULL);

    rm_canvas_pixel(fx.canvas, 10, 9, 1);
    fb = rm_canvas_data(fx.canvas);
    TEST_ASSERT_EQ_U64(fb[10u * 8u + 1u], 0x02u);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 10, 9), 1u);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 10, 8), 0u);
    rm_canvas_pixel(fx.canvas, 10, 9, 0);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 10, 9), 0u);

    rm_canvas_clear(fx.canvas, 0);
    (void)rm_canvas_char(fx.canvas, 0, 0, 'A', RM_UI_FONT_8X16, 0);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 0, 13), 1u);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 0, 0), 0u);

    rm_canvas_clear(fx.canvas, 0);
    (void)rm_canvas_char(fx.canvas, 0, 0, 'A', RM_UI_FONT_6X12, 0);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 0, 9), 1u);

    rm_canvas_clear(fx.canvas, 0);
    (void)rm_canvas_gb_char(fx.canvas, 0, 0, 0xb1u, 0xb1u, 0);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 3, 0), 1u);
    TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 0, 0), 0u);

    rm_canvas_clear(fx.canvas, 0);
    {
        static const uint8_t bitmap[8] = {0x80u, 0, 0, 0, 0, 0, 0, 0};
        const rm_ui_bitmap_t pic = {8u, 8u, bitmap};

        (void)rm_canvas_bitmap(fx.canvas, 0, 0, &pic, 0);
        TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 0, 0), 1u);
        TEST_ASSERT_EQ_U64(rm_canvas_get_pixel(fx.canvas, 1, 0), 0u);
    }

    /* Dirty flush reaches the mock OLED framebuffer. */
    TEST_ASSERT_EQ_INT(rm_canvas_start(fx.canvas), RM_OK);
    rm_canvas_clear(fx.canvas, 0);
    (void)rm_canvas_char(fx.canvas, 3, 4, 'Z', RM_UI_FONT_6X12, 0);
    TEST_ASSERT_EQ_INT(rm_canvas_flush(fx.canvas), 1);
    {
        uint8_t oled[RM_CFG_OLED_FRAME_SIZE];

        rm_hal_mock_oled_get_fb(fx.hal, oled);
        TEST_ASSERT_MEM_EQ(oled, rm_canvas_data(fx.canvas),
                           RM_CFG_OLED_FRAME_SIZE);
    }
    TEST_ASSERT_EQ_INT(rm_canvas_flush(fx.canvas), 0);

    fixture_deinit(&fx);
}

static void test_canvas_line_keeps_whole_glyphs(void)
{
    rm_canvas_t *canvas = rm_canvas_create(NULL);
    rm_canvas_t *expected = rm_canvas_create(NULL);

    TEST_ASSERT(canvas != NULL && expected != NULL);
    (void)rm_canvas_char(expected, 107, 52, 'A', RM_UI_FONT_6X12, 0);
    TEST_ASSERT_EQ_INT(rm_canvas_gb_line(canvas, 107, 52, "A\xb1\xb1"
                                        "B", 0, 123), 113);
    TEST_ASSERT_MEM_EQ(rm_canvas_data(canvas), rm_canvas_data(expected), RM_UI_FB_SIZE);

    (void)rm_canvas_gb_char(expected, 113, 52, 0xb1u, 0xb1u, 0);
    TEST_ASSERT_EQ_INT(rm_canvas_gb_line(canvas, 107, 52, "A\xb1\xb1"
                                        "B", 0, 124), 125);
    TEST_ASSERT_MEM_EQ(rm_canvas_data(canvas), rm_canvas_data(expected), RM_UI_FB_SIZE);
    rm_canvas_destroy(expected);
    rm_canvas_destroy(canvas);
}

static void test_glyph_top_clip_preserves_pixel_positions(void)
{
    rm_canvas_t *reference = rm_canvas_create(NULL);
    rm_canvas_t *clipped = rm_canvas_create(NULL);
    static const char text[] = "A\xb1\xb1";
    int x;
    int y;

    TEST_ASSERT(reference != NULL && clipped != NULL);
    (void)rm_canvas_gb_text(reference, 0, 0, text, 0);
    (void)rm_canvas_gb_text_box(clipped, 0, 0, text, 0, 0, 3, 17, 11);
    for (y = 0; y < 12; y++) {
        for (x = 0; x < 18; x++) {
            int expected = y < 3 ? 0 : rm_canvas_get_pixel(reference, x, y);

            TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(clipped, x, y), expected);
        }
    }
    rm_canvas_destroy(clipped);
    rm_canvas_destroy(reference);
}

/*
 * V1 regression: golden oled_show_string() advances by glyph_size / 2,
 * which is the full cell width (6 px for ASC2-1206/6x8, 8 px for
 * ASC2-1608).  The old font_width/2 advance overlapped every second
 * glyph by 50%.
 */
static void test_canvas_text_advance(void)
{
    fixture_t fx;
    rm_canvas_t *canvas;
    uint8_t expected[RM_UI_FB_SIZE];
    static const char two[] = "AB";
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    canvas = rm_canvas_create(fx.hal);
    TEST_ASSERT(canvas != NULL);

    /* Single-glyph and boxed variants return the full cell advance. */
    TEST_ASSERT_EQ_INT(rm_canvas_char(canvas, 4, 0, 'A',
                                      RM_UI_FONT_6X12, 0),
                       10);
    TEST_ASSERT_EQ_INT(rm_canvas_char(canvas, 4, 0, 'A',
                                      RM_UI_FONT_8X16, 0),
                       12);
    TEST_ASSERT_EQ_INT(rm_canvas_char_box(canvas, 4, 0, 'A',
                                          RM_UI_FONT_6X12, 0, 0, 0,
                                          RM_UI_WIDTH - 1,
                                          RM_UI_HEIGHT - 1),
                       10);
    TEST_ASSERT_EQ_INT(rm_canvas_char_box(canvas, 4, 0, 'A',
                                          RM_UI_FONT_8X16, 0, 0, 0,
                                          RM_UI_WIDTH - 1,
                                          RM_UI_HEIGHT - 1),
                       12);
    TEST_ASSERT_EQ_INT(rm_canvas_text_box(canvas, 0, 0, two,
                                          RM_UI_FONT_6X12, 0, 0, 0,
                                          RM_UI_WIDTH - 1,
                                          RM_UI_HEIGHT - 1),
                       12);
    TEST_ASSERT_EQ_INT(rm_canvas_text_box(canvas, 0, 0, two,
                                          RM_UI_FONT_8X16, 0, 0, 0,
                                          RM_UI_WIDTH - 1,
                                          RM_UI_HEIGHT - 1),
                       16);

    /* 6x12: text starts at x+2 and advances 6 px per glyph. */
    rm_canvas_clear(canvas, 0);
    TEST_ASSERT_EQ_INT(rm_canvas_text(canvas, 0, 0, two, RM_UI_FONT_6X12,
                                      0),
                       14);
    memcpy(expected, rm_canvas_data(canvas), sizeof(expected));
    rm_canvas_clear(canvas, 0);
    (void)rm_canvas_char(canvas, 2, 0, 'A', RM_UI_FONT_6X12, 0);
    (void)rm_canvas_char(canvas, 8, 0, 'B', RM_UI_FONT_6X12, 0);
    TEST_ASSERT_MEM_EQ(expected, rm_canvas_data(canvas), RM_UI_FB_SIZE);

    /* 8x16: text starts at x+2 and advances 8 px per glyph. */
    rm_canvas_clear(canvas, 0);
    TEST_ASSERT_EQ_INT(rm_canvas_text(canvas, 0, 0, two, RM_UI_FONT_8X16,
                                      0),
                       18);
    memcpy(expected, rm_canvas_data(canvas), sizeof(expected));
    rm_canvas_clear(canvas, 0);
    (void)rm_canvas_char(canvas, 2, 0, 'A', RM_UI_FONT_8X16, 0);
    (void)rm_canvas_char(canvas, 10, 0, 'B', RM_UI_FONT_8X16, 0);
    TEST_ASSERT_MEM_EQ(expected, rm_canvas_data(canvas), RM_UI_FB_SIZE);

    /*
     * Golden wrap boundary: a glyph may be drawn with its left edge at
     * 128 - width (21 cells at x=2..122); the next shift wraps to x=0 on
     * the next 12-pixel row.
     */
    rm_canvas_clear(canvas, 0);
    TEST_ASSERT_EQ_INT(
        rm_canvas_text(canvas, 0, 0, "ABCDEFGHIJKLMNOPQRSTUV",
                       RM_UI_FONT_6X12, 0),
        6);
    memcpy(expected, rm_canvas_data(canvas), sizeof(expected));
    rm_canvas_clear(canvas, 0);
    for (i = 0u; i < 21u; i++) {
        (void)rm_canvas_char(canvas, 2 + (int)i * 6, 0,
                             (uint8_t)('A' + (int)i), RM_UI_FONT_6X12, 0);
    }
    (void)rm_canvas_char(canvas, 0, 12, 'V', RM_UI_FONT_6X12, 0);
    TEST_ASSERT_MEM_EQ(expected, rm_canvas_data(canvas), RM_UI_FB_SIZE);

    rm_canvas_destroy(canvas);
    fixture_deinit(&fx);
}

static void test_canvas_scroll_text(void)
{
    fixture_t fx;
    rm_scroll_text_t scroll;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    fx.canvas = rm_canvas_create(fx.hal);
    TEST_ASSERT(fx.canvas != NULL);
    rm_scroll_text_clear(&scroll);
    rm_scroll_text_set(&scroll, fx.canvas, 0, 0, 32, 0, 100,
                       "a very long scrolling message");
    scroll.last_ms = 100u;
    TEST_ASSERT(scroll.active == 1u);
    TEST_ASSERT_EQ_U64(scroll.x, 0u);
    TEST_ASSERT_EQ_U64(scroll.y, 0u);
    TEST_ASSERT_EQ_U64(scroll.width, 32u);
    TEST_ASSERT_EQ_U64(scroll.counter, 0u);
    TEST_ASSERT_EQ_INT(rm_scroll_text_refresh(&scroll, fx.canvas, 50u), 0);
    TEST_ASSERT_EQ_INT(rm_scroll_text_refresh(&scroll, fx.canvas, 100u), 0);
    TEST_ASSERT_EQ_INT(rm_scroll_text_refresh(&scroll, fx.canvas, 200u), 1);
    TEST_ASSERT_EQ_U64(scroll.counter, 1u);
    (void)rm_scroll_text_refresh(&scroll, fx.canvas, 300u);
    TEST_ASSERT_EQ_U64(scroll.counter, 2u);
    rm_scroll_text_change(&scroll, "short");
    TEST_ASSERT_STR_EQ(scroll.text, "short");
    TEST_ASSERT_EQ_U64(scroll.counter, 0u);
    rm_scroll_text_clear(&scroll);
    TEST_ASSERT(scroll.active == 0u);

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* i18n                                                                */
/* ------------------------------------------------------------------ */

static void test_i18n_tables_and_dynamic(void)
{
    fixture_t fx;
    rm_ui_i18n_t *i18n;
    uint8_t frame[0x100];
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    i18n = rm_ui_i18n_create();
    TEST_ASSERT(i18n != NULL);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_lang(i18n), RM_UI_LANG_EN);
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(i18n, RM_UI_TEXT_MAIN_PAGE),
                       "MainPage");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(i18n, RM_UI_TEXT_ROBOT_ID_SETUP),
                       "Robot ID   Setup");

    rm_ui_i18n_set_lang(i18n, RM_UI_LANG_ZH);
    TEST_ASSERT_EQ_U64((uint8_t)rm_ui_i18n_str(i18n,
                                               RM_UI_TEXT_MAIN_PAGE)[0],
                       0xd6u);

    memset(frame, 0, sizeof(frame));
    memcpy(frame + 0x0fu, "EquipQ", 6u);
    for (i = 6u; i < 0x90u; i++) {
        frame[0x0fu + i] = 0u;
    }
    TEST_ASSERT_EQ_INT(rm_ui_i18n_load_dynamic(i18n, frame,
                                               0x0fu + 0x90u),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_dynamic_loaded(i18n), 1u);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_dynamic_revision(i18n), 1u);
    rm_ui_i18n_set_lang(i18n, RM_UI_LANG_EN);
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(i18n, RM_UI_TEXT_EQUIPMENT_X),
                       "EquipQ");
    TEST_ASSERT_STR_EQ(rm_ui_i18n_str(i18n, RM_UI_TEXT_ROBOT_TYPE_10),
                       "Robot  EquipQ");

    rm_ui_i18n_language_update(i18n, 1);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_lang(i18n), RM_UI_LANG_ZH);
    /* HMI row 11: the Chinese dynamic name has no "Robot  " prefix. */
    TEST_ASSERT(strncmp(rm_ui_i18n_str(i18n, RM_UI_TEXT_ROBOT_TYPE_10),
                        "Robot  ", 7u) != 0);
    TEST_ASSERT_EQ_INT(rm_ui_i18n_load_dynamic(i18n, frame, 10u),
                       RM_ERR_PARAM);

    rm_ui_i18n_destroy(i18n);
    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* Navigator                                                           */
/* ------------------------------------------------------------------ */

static uint8_t *hmi_udp_take(fixture_t *fx, size_t *len)
{
    static uint8_t buf[8192];
    uint64_t deadline = rm_now_ms() + 3000u;

    while (rm_now_ms() < deadline) {
        size_t got = rm_hal_mock_udp_take_sent(fx->hal, RM_UDP_ROLE_SERVER,
                                               buf, sizeof(buf));

        if (got > 0u) {
            *len = got;
            return buf;
        }
        rm_sleep_ms(1u);
    }
    *len = 0u;
    return NULL;
}

static void build_remote_frame(uint8_t *frame, uint16_t cmd,
                               const void *payload, size_t len)
{
    memset(frame, 0, 0x100u);
    frame[0] = RM_PROTO_SOF;
    frame[1] = (uint8_t)((1u << 4) | ((len >> 8) & 0x0fu));
    frame[2] = (uint8_t)(len & 0xffu);
    frame[4] = 0xffu;
    frame[5] = 0xffu;
    frame[6] = 0xffu;
    frame[8] = 0x80u;
    frame[9] = 0x00u;
    frame[13] = (uint8_t)(cmd >> 8);
    frame[14] = (uint8_t)(cmd & 0xffu);
    if (len > 0u) {
        memcpy(frame + 0x0fu, payload, len);
    }
}

static void test_navigator_keys_and_remote(void)
{
    fixture_t fx;
    rm_ui_page_t *page;
    uint8_t frame[0x100];
    uint8_t req[0x40];
    uint8_t *sent;
    size_t sent_len;
    rm_proto_frame_t decoded;
    size_t consumed;

    TEST_ASSERT_EQ_INT(fixture_ui(&fx), 0);
    page = rm_ui_nav_current(fx.nav);
    TEST_ASSERT(page != NULL);
    TEST_ASSERT_STR_EQ(page->name, "MainPage");

    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ENTER);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "RealTimeDataPage");
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "MainPage");
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ENTER_LONG);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");

    page = rm_ui_nav_current(fx.nav);
    TEST_ASSERT_EQ_U64(page->selected, 1u);
    TEST_ASSERT_EQ_U64(page->child_count, 8u);
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_DOWN);
    TEST_ASSERT_EQ_U64(page->selected, 2u);
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_DOWN);
    TEST_ASSERT_EQ_U64(page->selected, 3u);
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_UP);
    TEST_ASSERT_EQ_U64(page->selected, 2u);
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_DOWN_LONG);
    TEST_ASSERT_EQ_U64(page->selected, 3u);
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_UP_LONG);
    TEST_ASSERT_EQ_U64(page->selected, 2u);
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_DOWN);
    TEST_ASSERT_EQ_U64(page->selected, 3u);
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ENTER);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ModuleSetupPage");
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");
    (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ESC_LONG);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "MainPage");

    /* Explicit page stack push/pop. */
    page = rm_ui_nav_current(fx.nav);
    TEST_ASSERT(page->child_short[0] != NULL);
    TEST_ASSERT_EQ_INT(rm_ui_nav_push(fx.nav, page->child_short[0]), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_nav_depth(fx.nav), 1);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name,
                       "RealTimeDataPage");
    TEST_ASSERT_EQ_INT(rm_ui_nav_pop(fx.nav), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_nav_depth(fx.nav), 0);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "MainPage");

    /* Remote current-page query -> 0x1411, 422 bytes. */
    build_remote_frame(frame, 0x1410u, NULL, 0u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_current_page_req(fx.nav, fx.engine, frame,
                                                  0x12u),
                       1);
    sent = hmi_udp_take(&fx, &sent_len);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(sent, sent_len, &decoded,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(decoded.cmd_id, 0x1411u);
    TEST_ASSERT_EQ_U64(decoded.payload_len, 0x1a6u);
    TEST_ASSERT_MEM_EQ(decoded.payload, "MainPage", 8u);
    TEST_ASSERT_EQ_U64(decoded.payload[0x1a4], 1u);
    TEST_ASSERT_EQ_U64(decoded.payload[0x1a5], 1u);

    /* Remote set page: FunctionPage line 3, kind 1 (short enter) ->
     * ModuleSetupPage. */
    memset(req, 0, sizeof(req));
    memcpy(req, "FunctionPage", 12u);
    req[0x14] = 3u;
    req[0x15] = 1u;
    build_remote_frame(frame, 0x1412u, req, 0x16u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_set_page_req(fx.nav, fx.engine, frame,
                                              0x27u),
                       1);
    sent = hmi_udp_take(&fx, &sent_len);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(sent, sent_len, &decoded,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(decoded.cmd_id, 0x1413u);
    TEST_ASSERT_EQ_U64(rm_get_be32(decoded.payload), 0u);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "ModuleSetupPage");

    /* Unknown page -> rc -1. */
    memset(req, 0, sizeof(req));
    memcpy(req, "NoSuchPage", 10u);
    build_remote_frame(frame, 0x1412u, req, 0x16u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_set_page_req(fx.nav, fx.engine, frame,
                                              0x27u),
                       1);
    sent = hmi_udp_take(&fx, &sent_len);
    TEST_ASSERT(sent != NULL);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(sent, sent_len, &decoded,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_get_be32(decoded.payload), 0xffffffffu);

    /* Kind 0 selects the long-enter table (MainPage -> FunctionPage). */
    memset(req, 0, sizeof(req));
    memcpy(req, "MainPage", 8u);
    req[0x14] = 1u;
    req[0x15] = 0u;
    build_remote_frame(frame, 0x1412u, req, 0x16u);
    TEST_ASSERT_EQ_INT(rm_ui_nav_set_page_req(fx.nav, fx.engine, frame,
                                              0x27u),
                       1);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "FunctionPage");

    /* Key idle timeout resumes the main page after 2999 empty ticks. */
    {
        unsigned i;

        for (i = 0u; i < 3000u; i++) {
            (void)rm_ui_nav_idle_tick(fx.nav);
        }
        TEST_ASSERT_STR_EQ(rm_ui_nav_current(fx.nav)->name, "MainPage");
    }

    fixture_deinit(&fx);
}

static void test_main_page_render(void)
{
    fixture_t fx;
    uint8_t fb[RM_CFG_OLED_FRAME_SIZE];
    unsigned nonzero = 0u;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_ui(&fx), 0);
    rm_sysparam_set_robot_id(fx.sp, 7u);
    rm_sysparam_set_robot_type(fx.sp, 1u);
    rm_game_state_set_cur_hp(fx.gs, 123);
    rm_game_state_set_max_hp(fx.gs, 200);
    rm_game_state_set_level(fx.gs, 2u);
    rm_game_state_set_shoot_heat(fx.gs, 0u, 45.0f);
    rm_game_state_set_shoot_heat_threshold(fx.gs, 0u, 120.0f);

    (void)rm_ui_nav_resume_main(fx.nav);
    rm_ui_nav_refresh(fx.nav);
    TEST_ASSERT_EQ_INT(rm_canvas_flush(fx.canvas), 0);
    rm_hal_mock_oled_get_fb(fx.hal, fb);
    for (i = 0u; i < sizeof(fb); i++) {
        if (fb[i] != 0u) {
            nonzero++;
        }
    }
    TEST_ASSERT(nonzero > 20u);

    /* The developer line is hidden until developer_option_cmd(1). */
    {
        rm_ui_page_t *main_page = rm_ui_nav_main(fx.nav);
        rm_ui_page_t *function;

        TEST_ASSERT(main_page != NULL);
        (void)rm_ui_nav_key(fx.nav, RM_UI_KEY_ENTER_LONG);
        function = rm_ui_nav_current(fx.nav);
        TEST_ASSERT_STR_EQ(function->name, "FunctionPage");
        TEST_ASSERT_EQ_U64(function->child_count, 8u);
        rm_ui_pages_developer_option(fx.pages, 1);
        TEST_ASSERT_EQ_U64(function->child_count, 9u);
        TEST_ASSERT_EQ_U64(rm_ui_pages_developer_option_enabled(fx.pages),
                           1u);
        rm_ui_pages_developer_option(fx.pages, 0);
        TEST_ASSERT_EQ_U64(function->child_count, 8u);
    }

    fixture_deinit(&fx);
}

/* ------------------------------------------------------------------ */
/* HMI aggregate                                                       */
/* ------------------------------------------------------------------ */

static void test_hmi_lifecycle_and_events(void)
{
    fixture_t fx;
    rm_hmi_cfg_t cfg;
    uint8_t frame[0x100];
    uint8_t fb[RM_CFG_OLED_FRAME_SIZE];
    unsigned nonzero = 0u;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.hal = fx.hal;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.game_area = 0;
    cfg.threadless = 1;
    fx.hmi = rm_hmi_create(&cfg);
    TEST_ASSERT(fx.hmi != NULL);
    TEST_ASSERT_EQ_INT(rm_hmi_start(fx.hmi), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hmi_is_running(fx.hmi), 1);
    TEST_ASSERT(rm_hmi_canvas(fx.hmi) != NULL);
    TEST_ASSERT(rm_hmi_i18n(fx.hmi) != NULL);
    TEST_ASSERT(rm_hmi_nav(fx.hmi) != NULL);
    TEST_ASSERT(rm_hmi_pages(fx.hmi) != NULL);

    for (i = 0u; i < 12u; i++) {
        (void)rm_hmi_step(fx.hmi, 1000u + i * 10u);
    }
    rm_hal_mock_oled_get_fb(fx.hal, fb);
    for (i = 0u; i < sizeof(fb); i++) {
        if (fb[i] != 0u) {
            nonzero++;
        }
    }
    TEST_ASSERT(nonzero > 0u);

    /* 0x1418 dynamic language block through the HMI inbox. */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[1] = (uint8_t)((1u << 4) | 0x00u);
    frame[2] = 0xa1u;
    frame[8] = 0x80u;
    frame[13] = 0x14u;
    frame[14] = 0x18u;
    memcpy(frame + 0x0fu, "EquipZ", 6u);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(fx.bus, 0x1418u, frame, 0xa1u),
                       1u);
    (void)rm_hmi_step(fx.hmi, 1200u);
    TEST_ASSERT_EQ_U64(rm_ui_i18n_dynamic_loaded(rm_hmi_i18n(fx.hmi)), 1u);

    /* Inject an ENTER key: short-enter opens the realtime page. */
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(rm_hmi_nav(fx.hmi))->name,
                       "RealTimeDataPage");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ESC_LONG);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(rm_hmi_nav(fx.hmi))->name,
                       "MainPage");

    /* Refresh stop suppresses the flush. */
    rm_hmi_set_refresh_stop(fx.hmi, 1);
    TEST_ASSERT_EQ_U64(rm_canvas_refresh_stopped(rm_hmi_canvas(fx.hmi)),
                       1u);
    rm_hmi_set_refresh_stop(fx.hmi, 0);

    /* Tips display and expire deterministically. */
    rm_hmi_tips(fx.hmi, NULL, "hello", 50u, 0);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 1u);
    (void)rm_hmi_step(fx.hmi, 1300u);
    (void)rm_hmi_step(fx.hmi, 1320u);
    (void)rm_hmi_step(fx.hmi, 1360u);
    TEST_ASSERT_EQ_U64(rm_hmi_tip_active(fx.hmi), 0u);

    rm_hmi_stop(fx.hmi);
    TEST_ASSERT_EQ_U64(rm_hmi_is_running(fx.hmi), 0u);
    fixture_deinit(&fx);
}

/*
 * Periodic ATSHA watchdog from the UI loop + sustained-fault indication.
 * Golden gui_loop runs the self-test every 1000 ticks and only shows the
 * fault after two consecutive failures.
 */
static void test_hmi_atsha_watchdog_fault(void)
{
    fixture_t fx;
    rm_hmi_cfg_t cfg;
    rm_atsha_svc_t *svc;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    svc = rm_atsha_svc_create(fx.engine, fx.hal);
    TEST_ASSERT(svc != NULL);
    TEST_ASSERT_EQ_INT(rm_atsha_svc_start(svc), RM_OK);

    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.hal = fx.hal;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.atsha = svc;
    cfg.threadless = 1;
    cfg.atsha_watchdog_period_ms = 100u;
    cfg.atsha_fault_threshold = 2u;
    fx.hmi = rm_hmi_create(&cfg);
    TEST_ASSERT(fx.hmi != NULL);
    TEST_ASSERT_EQ_INT(rm_hmi_start(fx.hmi), RM_OK);

    rm_hal_mock_atsha_set_fail(fx.hal, 1);

    /*
     * P1-2: the first deadline is first_step + period (50 + 100 = 150),
     * not absolute uptime 100.  No watchdog runs before then.
     */
    (void)rm_hmi_step(fx.hmi, 50u);
    TEST_ASSERT_EQ_U64(rm_hmi_atsha_watchdog_runs(fx.hmi), 0u);
    (void)rm_hmi_step(fx.hmi, 100u);
    TEST_ASSERT_EQ_U64(rm_hmi_atsha_watchdog_runs(fx.hmi), 0u);

    /* First failure: below threshold, no fault indication yet. */
    (void)rm_hmi_step(fx.hmi, 150u);
    TEST_ASSERT_EQ_U64(rm_hmi_atsha_watchdog_runs(fx.hmi), 1u);
    TEST_ASSERT_EQ_U64(rm_hmi_atsha_err_count(fx.hmi), 1u);
    TEST_ASSERT_EQ_INT(rm_hmi_atsha_fault(fx.hmi), 0);

    /*
     * Golden retry cadence: a failed self-test leaves watchdog_tick
     * unreset, so the very next UI iteration (10 ms later, not 100 ms)
     * retries and reaches the threshold.
     */
    (void)rm_hmi_step(fx.hmi, 160u);
    TEST_ASSERT_EQ_U64(rm_hmi_atsha_watchdog_runs(fx.hmi), 2u);
    TEST_ASSERT_EQ_U64(rm_hmi_atsha_err_count(fx.hmi), 2u);
    TEST_ASSERT_EQ_INT(rm_hmi_atsha_fault(fx.hmi), 1);

    /*
     * Sustained failure suppresses ordinary page refreshes: ten 10 ms
     * ticks would normally trigger one 100 ms refresh, but the golden
     * loop keeps resetting refresh_tick while the watchdog fails.
     */
    {
        uint32_t runs = rm_hmi_refresh_runs(fx.hmi);
        uint64_t t;

        for (t = 170u; t <= 260u; t += 10u) {
            (void)rm_hmi_step(fx.hmi, t);
        }
        TEST_ASSERT_EQ_U64(rm_hmi_refresh_runs(fx.hmi), runs);
        TEST_ASSERT_EQ_INT(rm_hmi_atsha_fault(fx.hmi), 1);

        /* Recovery clears both the count and the fault flag. */
        rm_hal_mock_atsha_set_fail(fx.hal, 0);
        (void)rm_hmi_step(fx.hmi, 270u);
        TEST_ASSERT_EQ_INT(rm_hmi_atsha_fault(fx.hmi), 0);
        TEST_ASSERT_EQ_U64(rm_hmi_atsha_err_count(fx.hmi), 0u);
        for (t = 280u; t <= 360u; t += 10u) {
            (void)rm_hmi_step(fx.hmi, t);
        }
        /* Refresh cadence resumes once the fault is gone. */
        TEST_ASSERT_EQ_U64(rm_hmi_refresh_runs(fx.hmi), runs + 1u);
    }
    TEST_ASSERT(rm_hmi_atsha_watchdog_runs(fx.hmi) >= 3u);

    /* The OLED bus mutex is usable by the ATSHA pause hook. */
    rm_hmi_oled_lock(fx.hmi);
    rm_hmi_oled_unlock(fx.hmi);

    rm_hmi_destroy(fx.hmi);
    fx.hmi = NULL;
    rm_atsha_svc_destroy(svc);
    fixture_deinit(&fx);
}

/*
 * P1-2: 0x0085 update screen explicitly re-enables the physical panel
 * under the shared OLED lock, so an OLED disabled by the ATSHA pause hook
 * still displays the updating tip.
 */
static void test_hmi_update_screen_enables_oled(void)
{
    fixture_t fx;
    rm_hmi_cfg_t cfg;
    uint8_t fb[RM_CFG_OLED_FRAME_SIZE];
    unsigned zero_bytes = 0u;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    memset(&cfg, 0, sizeof(cfg));
    cfg.bus = fx.bus;
    cfg.engine = fx.engine;
    cfg.hal = fx.hal;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    cfg.game_state = fx.gs;
    cfg.power = fx.ps;
    cfg.threadless = 1;
    fx.hmi = rm_hmi_create(&cfg);
    TEST_ASSERT(fx.hmi != NULL);
    TEST_ASSERT_EQ_INT(rm_hmi_start(fx.hmi), RM_OK);

    /* Simulate the ATSHA pause hook leaving the panel disabled. */
    TEST_ASSERT_EQ_INT(fx.hal->ops->oled_disable(fx.hal), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(fx.hal), 1);

    rm_hmi_show_update_screen(fx.hmi);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(fx.hal), 0);

    rm_hal_mock_oled_get_fb(fx.hal, fb);
    for (i = 0u; i < sizeof(fb); i++) {
        if (fb[i] == 0u) {
            zero_bytes++;
        }
    }
    /* The updating tip was painted (frame is not the all-on init image). */
    TEST_ASSERT(zero_bytes > 0u);

    fixture_deinit(&fx);
}

static rm_api_status_t test_api_status(void *user)
{
    rm_api_status_t snapshot = {0};

    RM_UNUSED(user);
    snapshot.enabled = 1;
    return snapshot;
}

static void test_api_request(void *user)
{
    unsigned *requests = user;

    ++*requests;
}

static void test_physical_key(fixture_t *fx, unsigned pin, unsigned ticks, uint64_t now)
{
    unsigned i;

    rm_hal_mock_gpio_set(fx->hal, pin, 0);
    for (i = 0; i < ticks; i++) {
        (void)rm_hmi_step(fx->hmi, now + i * 10u);
    }
    rm_hal_mock_gpio_set(fx->hal, pin, 1);
    (void)rm_hmi_step(fx->hmi, now + ticks * 10u);
}

static void test_physical_enter(fixture_t *fx, uint64_t now)
{
    test_physical_key(fx, RM_CFG_GPIO_KEY3_PIN, 4u, now);
}

static void refresh_hmi(fixture_t *fx, uint64_t now)
{
    unsigned tick;

    for (tick = 0u; tick < 10u; tick++) {
        (void)rm_hmi_step(fx->hmi, now + tick * 10u);
    }
}

static void assert_api_frame(fixture_t *fx, const char *header,
                             const char *first, const char *second,
                             const char *third, const char *error)
{
    rm_canvas_t *expected = rm_canvas_create(NULL);
    uint8_t oled[RM_CFG_OLED_FRAME_SIZE];

    TEST_ASSERT(expected != NULL);
    (void)rm_canvas_gb_text(expected, 2, 0, header, 0);
    (void)rm_canvas_gb_text(expected, 2, 14, first, 0);
    (void)rm_canvas_gb_text(expected, 2, 27, second, 0);
    (void)rm_canvas_gb_text(expected, 2, 40, third, 0);
    (void)rm_canvas_gb_text(expected, 2, 52, error, 0);
    rm_hal_mock_oled_get_fb(fx->hal, oled);
    TEST_ASSERT_MEM_EQ(oled, rm_canvas_data(expected), RM_UI_FB_SIZE);
    rm_canvas_destroy(expected);
}

static rm_api_status_t api_snapshot(void *user)
{
    return *(const rm_api_status_t *)user;
}

static void assert_logo_frame(fixture_t *fx, const char *header)
{
    rm_canvas_t *expected = rm_canvas_create(NULL);
    rm_canvas_t *canvas = rm_hmi_canvas(fx->hmi);
    int x;

    TEST_ASSERT(expected != NULL);
    (void)rm_canvas_gb_text(expected, 2, 0, header, 0);
    for (x = 0; x < RM_UI_WIDTH; x++) {
        int y;

        for (y = 0; y < 27; y++) {
            TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, x, y),
                               rm_canvas_get_pixel(expected, x, y));
        }
        for (y = 48; y < RM_UI_HEIGHT; y++) {
            TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, x, y), 0);
        }
    }
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, 29, 27), 1);
    rm_canvas_destroy(expected);
}

static void assert_status_frame(fixture_t *fx, const char *const rows[5])
{
    rm_canvas_t *expected = rm_canvas_create(NULL);
    uint8_t oled[RM_CFG_OLED_FRAME_SIZE];
    unsigned row;

    TEST_ASSERT(expected != NULL);
    for (row = 0u; row < 5u; row++) {
        (void)rm_canvas_gb_line(expected, 2, (int)row * 12, rows[row], 0,
                                RM_UI_WIDTH - 1);
    }
    rm_hal_mock_oled_get_fb(fx->hal, oled);
    TEST_ASSERT_MEM_EQ(oled, rm_canvas_data(expected), RM_UI_FB_SIZE);
    rm_canvas_destroy(expected);
}

static void test_api_layout(void)
{
    const char *top_rows[] = {"IP 192.168.77.1", "HTTP 8080 / WS 8081",
                              "Red #4 Standard", "Speed --/0", "HP40/100 H0/0"};
    static const char *const last_rows[] = {"Power --", "Buffer --", "WiFi --",
                                           "Angle --", "Buff: --"};
    fixture_t fx;
    rm_hmi_cfg_t cfg = {0};
    rm_api_status_t api = {
        .enabled = 1, .usb = RM_API_USB_UP, .service = RM_API_SERVICE_ON
    };
    rm_ui_nav_t *nav;
    rm_canvas_t *expected;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    cfg.bus = fx.bus;
    cfg.hal = fx.hal;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    cfg.game_state = fx.gs;
    cfg.threadless = 1;
    cfg.api_status = api_snapshot;
    cfg.user = &api;
    fx.hmi = rm_hmi_create(&cfg);
    TEST_ASSERT(fx.hmi != NULL);
    TEST_ASSERT_EQ_INT(rm_hmi_start(fx.hmi), RM_OK);
    nav = rm_hmi_nav(fx.hmi);

    refresh_hmi(&fx, 0u);
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(rm_hmi_canvas(fx.hmi), 3, 4), 0);
    rm_sysparam_set_factory_pending(fx.sp, 2u);
    rm_sysparam_set_robot_type(fx.sp, 1u);
    rm_sysparam_set_robot_id(fx.sp, 4u);
    rm_sysparam_set_robot_color(fx.sp, 1u);
    rm_game_state_set_max_hp(fx.gs, 100);
    rm_game_state_set_cur_hp(fx.gs, 40);
    refresh_hmi(&fx, 2000u);
    assert_logo_frame(&fx, "USB:UP API:ON");

    test_physical_enter(&fx, 2100u);
    refresh_hmi(&fx, 2150u);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->name, "RealTimeDataPage");
    TEST_ASSERT_EQ_INT(rm_ui_nav_current(nav)->line_count, 3);
    assert_status_frame(&fx, top_rows);
    {
        static const char *const wide_rows[] = {
            "192.168.77.1:8080", "B#117 LongRobot123", "Speed 12.5/0 5.0Hz",
            "HP65535/65535 WS 8081", "H12345/32767"
        };
        uint8_t names[0x0f + 0x90] = {0};
        uint8_t shot[0x26] = {0};

        memcpy(names + 0x0fu, "LongRobot123", 12u);
        TEST_ASSERT_EQ_INT(rm_ui_i18n_load_dynamic(rm_hmi_i18n(fx.hmi), names, sizeof(names)), RM_OK);
        rm_sysparam_set_robot_id(fx.sp, 117u);
        rm_sysparam_set_robot_type(fx.sp, 0x41u);
        rm_game_state_set_max_hp(fx.gs, 65535);
        rm_game_state_set_cur_hp(fx.gs, 65535);
        rm_game_state_set_shoot_heat(fx.gs, 0u, 12345.0f);
        rm_game_state_set_shoot_heat_threshold(fx.gs, 0u, 32767.0f);
        shot[2] = 9u;
        shot[15] = 1u;
        rm_put_le_f32(shot + 16, 12.5f);
        rm_put_le_f32(shot + 20, 5.0f);
        TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_SHOOTER_DETECT, shot, sizeof(shot)) != 0u);
        refresh_hmi(&fx, 2170u);
        assert_status_frame(&fx, wide_rows);

        rm_sysparam_set_robot_id(fx.sp, 4u);
        rm_sysparam_set_robot_type(fx.sp, 1u);
        rm_game_state_set_max_hp(fx.gs, 100);
        rm_game_state_set_cur_hp(fx.gs, 40);
        rm_game_state_set_shoot_heat(fx.gs, 0u, 0.0f);
        rm_game_state_set_shoot_heat_threshold(fx.gs, 0u, 0.0f);
        top_rows[3] = "Speed 12.5/0 5.0Hz";
    }
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER_LONG);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->name, "FunctionPage");
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->child_lines[8], "API Mode");
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->name, "RealTimeDataPage");

    for (i = 0u; i < 2u; i++) {
        rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    }
    TEST_ASSERT_EQ_INT(rm_ui_nav_current(nav)->selected, 3);
    assert_status_frame(&fx, last_rows);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    TEST_ASSERT_EQ_INT(rm_ui_nav_current(nav)->selected, 1);
    api.usb = RM_API_USB_DOWN;
    api.service = RM_API_SERVICE_WAIT;
    refresh_hmi(&fx, 2250u);
    top_rows[0] = "IP --";
    assert_status_frame(&fx, top_rows);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->name, "MainPage");
    assert_logo_frame(&fx, "USB:DOWN API:WAIT");

    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER_LONG);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->name, "FunctionPage");
    for (i = 0u; i < 8u; i++) {
        rm_hmi_inject_key(fx.hmi, RM_UI_KEY_DOWN);
    }
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ENTER);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->name, "ApiModePage");
    api.enabled = 0;
    refresh_hmi(&fx, 2350u);
    assert_api_frame(&fx, "API Mode", "Current mode: WiFi", "OK change mode", "", "");
    api.enabled = 1;
    refresh_hmi(&fx, 2450u);
    assert_api_frame(&fx, "API Mode", "Current mode: API", "OK change mode", "", "");

    api.service = RM_API_SERVICE_ERR;
    (void)snprintf(api.error, sizeof(api.error), "0123456789012345678901234567890");
    refresh_hmi(&fx, 2550u);
    assert_api_frame(&fx, "API Mode", "Current mode: API", "OK change mode", "",
                     "012345678901234567890");

    api.restart_seconds = 5u;
    refresh_hmi(&fx, 2650u);
    rm_hmi_inject_key(fx.hmi, RM_UI_KEY_ESC);
    TEST_ASSERT_STR_EQ(rm_ui_nav_current(nav)->name, "ApiModePage");
    expected = rm_canvas_create(NULL);
    TEST_ASSERT(expected != NULL);
    (void)rm_canvas_gb_text(expected, 2, 25, "Restarting in 5s", 0);
    TEST_ASSERT_MEM_EQ(rm_canvas_data(rm_hmi_canvas(fx.hmi)), rm_canvas_data(expected),
                       RM_UI_FB_SIZE);
    rm_canvas_destroy(expected);
    fixture_deinit(&fx);
}

static void test_saved_chinese_api_layout(void)
{
    static const char header[] = "USB:\xd2\xd1\xc1\xac\xbd\xd3 API:\xd4\xcb\xd0\xd0";
    static const char api_mode[] = "API\xc4\xa3\xca\xbd";
    fixture_t fx;
    rm_hmi_cfg_t cfg = {0};
    rm_api_status_t api = {
        .enabled = 1, .usb = RM_API_USB_UP, .service = RM_API_SERVICE_ON, .clients = 2u
    };
    rm_ui_nav_t *nav;
    rm_ui_pages_t *pages;
    rm_ui_page_t *menu;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    rm_sysparam_set_fun_en(fx.sp, 2u, 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_save(fx.sp), RM_OK);
    rm_sysparam_set_fun_en(fx.sp, 2u, 0);
    TEST_ASSERT_EQ_INT(rm_sysparam_init(fx.sp), RM_OK);
    cfg.bus = fx.bus;
    cfg.hal = fx.hal;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    cfg.game_state = fx.gs;
    cfg.threadless = 1;
    cfg.api_status = api_snapshot;
    cfg.user = &api;
    fx.hmi = rm_hmi_create(&cfg);
    TEST_ASSERT(fx.hmi != NULL);
    TEST_ASSERT_EQ_INT(rm_hmi_start(fx.hmi), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_i18n_lang(rm_hmi_i18n(fx.hmi)), RM_UI_LANG_ZH);
    rm_sysparam_set_factory_pending(fx.sp, 2u);
    refresh_hmi(&fx, 0u);
    assert_logo_frame(&fx, header);

    nav = rm_hmi_nav(fx.hmi);
    pages = rm_hmi_pages(fx.hmi);
    menu = rm_ui_nav_find(nav, "FunctionPage");
    TEST_ASSERT_STR_EQ(menu->child_lines[8], api_mode);
    rm_ui_pages_developer_option(pages, 1);
    TEST_ASSERT_STR_EQ(menu->child_lines[9], api_mode);
    rm_hmi_set_language(fx.hmi, RM_UI_LANG_EN);
    TEST_ASSERT_STR_EQ(menu->child_lines[9], "API Mode");
    rm_hmi_set_language(fx.hmi, RM_UI_LANG_ZH);
    TEST_ASSERT_STR_EQ(menu->child_lines[9], api_mode);

    TEST_ASSERT_EQ_INT(rm_ui_nav_set_current(nav, rm_ui_nav_find(nav, "ApiModePage")), RM_OK);
    api.service = RM_API_SERVICE_ERR;
    (void)snprintf(api.error, sizeof(api.error), "Listen 8080 failed");
    refresh_hmi(&fx, 2100u);
    assert_api_frame(&fx, api_mode, "\xb5\xb1\xc7\xb0\xc4\xa3\xca\xbd API",
                     "\xb0\xb4\xc8\xb7\xc8\xcf\xbc\xfc\xc7\xd0\xbb\xbb\xc4\xa3\xca\xbd", "",
                     "\xb6\xcb\xbf\xda 8080 \xbc\xe0\xcc\xfd\xca\xa7\xb0\xdc");

    TEST_ASSERT_EQ_INT(rm_ui_pages_enter(pages, 1), RM_OK);
    menu = rm_ui_nav_find(nav, "FunctionPage");
    TEST_ASSERT_STR_EQ(menu->child_lines[6], api_mode);
    TEST_ASSERT_EQ_INT(rm_ui_nav_set_current(nav, rm_ui_nav_find(nav, "ApiModePage")), RM_OK);
    refresh_hmi(&fx, 2200u);
    assert_api_frame(&fx, api_mode, "\xb5\xb1\xc7\xb0\xc4\xa3\xca\xbd API",
                     "\xb1\xc8\xc8\xfc\xc7\xf8\xd6\xbb\xb6\xc1", "",
                     "\xb6\xcb\xbf\xda 8080 \xbc\xe0\xcc\xfd\xca\xa7\xb0\xdc");
    fixture_deinit(&fx);
}

static void test_menu_layout(void)
{
    rm_canvas_t *canvas = rm_canvas_create(NULL);
    rm_canvas_t *expected = rm_canvas_create(NULL);
    rm_ui_nav_t *nav = rm_ui_nav_create(canvas);
    rm_ui_list_page_t list;
    unsigned i;

    TEST_ASSERT(canvas != NULL && expected != NULL && nav != NULL);
    TEST_ASSERT_EQ_INT(rm_ui_list_init(&list, "Example menu", nav), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_list_add(&list, "First", RM_UI_ITEM_TEXT, 0, 0, 0, 0), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_list_add(&list, "Second", RM_UI_ITEM_TEXT, 0, 0, 0, 0), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_list_add(&list, "Third", RM_UI_ITEM_TEXT, 0, 0, 0, 0), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_list_add(&list, "Long check box label", RM_UI_ITEM_CHECKBOX,
                                      1, 0, 0, 0), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_list_add(&list, "Long numeric label", RM_UI_ITEM_NUMBER,
                                      INT32_MIN, INT32_MIN, 0, 1), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_list_add(&list, "Sixth", RM_UI_ITEM_TEXT, 0, 0, 0, 0), RM_OK);

    for (i = 0u; i < 4u; i++) {
        rm_ui_list_action(&list.page, RM_UI_ACT_SHORT_DOWN, &list);
    }
    rm_ui_list_draw(&list.page, canvas, &list);
    TEST_ASSERT_EQ_INT(list.top, 0);
    (void)rm_canvas_gb_text(expected, 2, 0, "First", 0);
    (void)rm_canvas_gb_text(expected, 2, 13, "Second", 0);
    (void)rm_canvas_gb_text(expected, 2, 26, "Third", 0);
    (void)rm_canvas_gb_text(expected, 2, 39, "Long check box la", 0);
    (void)rm_canvas_gb_text(expected, 108, 39, "[x]", 0);
    rm_canvas_fill_rect(expected, 0, 52, 127, 63, 1);
    (void)rm_canvas_gb_text(expected, 2, 52, "Long nume", 1);
    (void)rm_canvas_gb_text(expected, 60, 52, "-2147483648", 1);
    TEST_ASSERT_MEM_EQ(rm_canvas_data(canvas), rm_canvas_data(expected), RM_UI_FB_SIZE);
    rm_ui_list_action(&list.page, RM_UI_ACT_SHORT_DOWN, &list);
    rm_ui_list_draw(&list.page, canvas, &list);
    TEST_ASSERT_EQ_INT(list.top, 1);
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, 127, 51), 0);
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, 127, 52), 1);
    TEST_ASSERT_EQ_INT(rm_canvas_get_pixel(canvas, 127, 63), 1);
    rm_ui_list_action(&list.page, RM_UI_ACT_SHORT_UP, &list);
    rm_ui_list_draw(&list.page, canvas, &list);
    TEST_ASSERT_EQ_INT(list.top, 0);
    rm_ui_nav_destroy(nav);
    rm_canvas_destroy(expected);
    rm_canvas_destroy(canvas);
}

static void test_home_logo(int api_mode)
{
    fixture_t fx;
    rm_hmi_cfg_t cfg = {0};
    rm_api_status_t api = {.enabled = api_mode};
    uint8_t initial[RM_CFG_OLED_FRAME_SIZE];
    uint8_t later[RM_CFG_OLED_FRAME_SIZE];

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    cfg.bus = fx.bus;
    cfg.hal = fx.hal;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    cfg.game_state = fx.gs;
    cfg.threadless = 1;
    cfg.api_status = api_snapshot;
    cfg.user = &api;
    rm_sysparam_set_factory_pending(fx.sp, 2u);
    fx.hmi = rm_hmi_create(&cfg);
    TEST_ASSERT(fx.hmi != NULL);
    TEST_ASSERT_EQ_INT(rm_hmi_start(fx.hmi), RM_OK);
    refresh_hmi(&fx, 0u);
    assert_logo_frame(&fx, api_mode ? "USB:DOWN API:WAIT" : "USB:DOWN API:OFF");
    rm_hal_mock_oled_get_fb(fx.hal, initial);
    refresh_hmi(&fx, 3000u);
    rm_hal_mock_oled_get_fb(fx.hal, later);
    TEST_ASSERT_MEM_EQ(initial, later, RM_UI_FB_SIZE);
    fixture_deinit(&fx);
}

static void test_api_physical_confirm(void)
{
    fixture_t fx;
    rm_hmi_cfg_t cfg = {0};
    rm_ui_nav_t *nav;
    rm_ui_pages_t *pages;
    rm_ui_page_t *menu;
    rm_ui_page_t *page;
    unsigned requests = 0;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx), 0);
    cfg.bus = fx.bus;
    cfg.hal = fx.hal;
    cfg.sysparam = fx.sp;
    cfg.robot_cfg = fx.rc;
    cfg.game_state = fx.gs;
    cfg.threadless = 1;
    cfg.api_status = test_api_status;
    cfg.api_request = test_api_request;
    cfg.user = &requests;
    fx.hmi = rm_hmi_create(&cfg);
    TEST_ASSERT(fx.hmi != NULL);
    TEST_ASSERT_EQ_INT(rm_hmi_start(fx.hmi), RM_OK);
    for (i = 0u; i < RM_CFG_GPIO_KEY_COUNT; i++) {
        static const unsigned pins[] = {11u, 12u, 14u, 16u};

        rm_hal_mock_gpio_set(fx.hal, pins[i], 1);
    }

    nav = rm_hmi_nav(fx.hmi);
    pages = rm_hmi_pages(fx.hmi);
    menu = rm_ui_pages_find(pages, "FunctionPage");
    page = rm_ui_pages_find(pages, "ApiModePage");
    TEST_ASSERT(page != NULL && menu != NULL);
    test_physical_key(&fx, RM_CFG_GPIO_KEY3_PIN, RM_CFG_KEY_LONG_PRESS_TICKS + 5u, 0u);
    TEST_ASSERT(rm_ui_nav_current(nav) == menu);
    menu->selected = 9u;
    test_physical_enter(&fx, 900u);
    TEST_ASSERT(rm_ui_nav_current(nav) == page);
    (void)rm_ui_nav_key(nav, RM_UI_KEY_ENTER);
    TEST_ASSERT_EQ_INT(requests, 0);
    test_physical_enter(&fx, 1000u);
    TEST_ASSERT_EQ_INT(requests, 0);
    refresh_hmi(&fx, 1050u);
    assert_api_frame(&fx, "API Mode", "Enable WiFi?", "App will restart",
                     "OK confirm / Back", "");
    test_physical_key(&fx, RM_CFG_GPIO_KEY2_PIN, 4u, 1150u);
    TEST_ASSERT(rm_ui_nav_current(nav) == menu);
    test_physical_enter(&fx, 1250u);
    test_physical_enter(&fx, 1350u);
    TEST_ASSERT_EQ_INT(requests, 0);
    test_physical_key(&fx, RM_CFG_GPIO_KEY2_PIN, RM_CFG_KEY_LONG_PRESS_TICKS + 5u, 1450u);
    TEST_ASSERT(rm_ui_nav_current(nav) == rm_ui_nav_main(nav));

    TEST_ASSERT_EQ_INT(rm_ui_nav_set_current(nav, page), RM_OK);
    test_physical_enter(&fx, 2400u);
    TEST_ASSERT_EQ_INT(requests, 0);
    test_physical_enter(&fx, 2500u);
    TEST_ASSERT_EQ_INT(requests, 1);

    TEST_ASSERT_EQ_INT(rm_ui_pages_enter(pages, 1), RM_OK);
    TEST_ASSERT_EQ_INT(rm_ui_nav_set_current(nav, page), RM_OK);
    test_physical_enter(&fx, 2600u);
    test_physical_enter(&fx, 2700u);
    TEST_ASSERT_EQ_INT(requests, 1);
    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_canvas_pixels_fonts);
    RUN_TEST(test_canvas_line_keeps_whole_glyphs);
    RUN_TEST(test_glyph_top_clip_preserves_pixel_positions);
    RUN_TEST(test_canvas_text_advance);
    RUN_TEST(test_canvas_scroll_text);
    RUN_TEST(test_i18n_tables_and_dynamic);
    RUN_TEST(test_navigator_keys_and_remote);
    RUN_TEST(test_main_page_render);
    RUN_TEST(test_hmi_lifecycle_and_events);
    RUN_TEST(test_hmi_atsha_watchdog_fault);
    RUN_TEST(test_hmi_update_screen_enables_oled);
    RUN_TEST_ARGS(test_home_logo, 0);
    RUN_TEST_ARGS(test_home_logo, 1);
    RUN_TEST(test_api_layout);
    RUN_TEST(test_saved_chinese_api_layout);
    RUN_TEST(test_api_physical_confirm);
    RUN_TEST(test_menu_layout);
    return rm_test_summary("test_hmi");
}
