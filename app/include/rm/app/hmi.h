/*
 * RM MC02 v2 - L4 human machine interface.
 *
 * The HMI is split into four cooperating pieces, all owned by rm_hmi_t:
 *
 *   ui_canvas    128x64 monochrome framebuffer in the golden column-page
 *                layout: byte index x*8 + (y>>3), bit y&7.  It provides
 *                the golden drawing primitives, the ASC2 6x12/8x16 and
 *                compact 6x8 fonts, the GB2312 12x12 Chinese font, bitmap
 *                pictures, the scroll_text widget and dirty-flush to the
 *                HAL OLED device.
 *   ui_i18n      static English/Chinese string tables plus the dynamic
 *                string block delivered by command 0x1418.
 *   ui_navigator declarative page stack, generic list / checkbox /
 *                number-edit / info page controllers, key handling and
 *                the remote GUI commands 0x1410 (query current page,
 *                reply 0x1411) and 0x1412 (set page, reply 0x1413).
 *   ui_pages     the main status page and the full menu hierarchy built
 *                on top of the navigator.
 *
 * rm_hmi_start() opens the OLED and attaches the command inbox;
 * rm_hmi_step(now_ms) is fully deterministic and is what unit tests use.
 */
#ifndef RM_APP_HMI_H
#define RM_APP_HMI_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "rm/api/api_mode.h"
#include "rm/core/event_bus.h"
#include "rm/core/kvstore.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_mon.h"
#include "rm/domain/game_state.h"
#include "rm/domain/light_mgr.h"
#include "rm/domain/module_mon.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Canvas                                                              */
/* ------------------------------------------------------------------ */

#define RM_UI_WIDTH 128
#define RM_UI_HEIGHT 64
#define RM_UI_FB_SIZE RM_CFG_OLED_FRAME_SIZE /* 1024 */

/* Golden glyph_size arguments: 0x0c (6x12), 0x10 (8x16). */
typedef enum rm_ui_font {
    RM_UI_FONT_6X12 = 12,
    RM_UI_FONT_8X16 = 16
} rm_ui_font_t;

/*
 * Bitmap picture, golden oled_show_picture() layout:
 *   width (native u16), height (native u16), then column-major bytes:
 *   column x holds ceil(height/8) bytes, bit 7 is the top pixel.
 */
typedef struct rm_ui_bitmap {
    uint16_t width;
    uint16_t height;
    const uint8_t *data;
} rm_ui_bitmap_t;

typedef struct rm_canvas rm_canvas_t;

rm_canvas_t *rm_canvas_create(rm_hal_t *hal);
void rm_canvas_destroy(rm_canvas_t *canvas);

/* oled_enable()/oled_init(): open the device and issue the init ioctl. */
rm_err_t rm_canvas_start(rm_canvas_t *canvas);
void rm_canvas_stop(rm_canvas_t *canvas);
int rm_canvas_is_open(const rm_canvas_t *canvas);

/* Framebuffer primitives. */
void rm_canvas_clear(rm_canvas_t *canvas, int fill);
void rm_canvas_pixel(rm_canvas_t *canvas, int x, int y, int on);
void rm_canvas_invert_pixel(rm_canvas_t *canvas, int x, int y);
int rm_canvas_get_pixel(const rm_canvas_t *canvas, int x, int y);
void rm_canvas_hline(rm_canvas_t *canvas, int x0, int x1, int y, int on);
void rm_canvas_vline(rm_canvas_t *canvas, int x, int y0, int y1, int on);
void rm_canvas_rect(rm_canvas_t *canvas, int x0, int y0, int x1, int y1,
                    int on);
void rm_canvas_fill_rect(rm_canvas_t *canvas, int x0, int y0, int x1,
                         int y1, int on);
void rm_canvas_invert_rect(rm_canvas_t *canvas, int x0, int y0, int x1,
                           int y1);

/* Golden oled_show_char()/oled_show_string(): returns the x cursor after
 * the last glyph (golden pads with spaces up to the wrap point). */
int rm_canvas_char(rm_canvas_t *canvas, int x, int y, uint8_t ch,
                   rm_ui_font_t font, int invert);
int rm_canvas_text(rm_canvas_t *canvas, int x, int y, const char *text,
                   rm_ui_font_t font, int invert);
/*
 * Clip to a rectangle (golden oled_show_char_box()).  The glyph advances
 * vertically by the font height and horizontally by font/2 per glyph.
 */
int rm_canvas_char_box(rm_canvas_t *canvas, int x, int y, uint8_t ch,
                       rm_ui_font_t font, int invert, int clip_x0,
                       int clip_y0, int clip_x1, int clip_y1);
int rm_canvas_text_box(rm_canvas_t *canvas, int x, int y, const char *text,
                       rm_ui_font_t font, int invert, int clip_x0,
                       int clip_y0, int clip_x1, int clip_y1);

/*
 * 12x12 GB2312 glyphs.  Golden buffer_ShowChinese1212() computes the table
 * offset as ((lead + 0x50) * 0x5e + (trail - 0xa1)) * 0x18; the embedded
 * table is the full golden 162434-byte chinese1212 library.  A double-byte
 * character occupies 12 horizontal pixels and may be clipped.
 */
int rm_canvas_gb_char(rm_canvas_t *canvas, int x, int y, uint8_t lead,
                      uint8_t trail, int invert);
int rm_canvas_gb_char_box(rm_canvas_t *canvas, int x, int y, uint8_t lead,
                          uint8_t trail, int invert, int clip_x0,
                          int clip_y0, int clip_x1, int clip_y1);
/* Render a NUL-terminated GB2312/ASCII string; returns the x cursor. */
int rm_canvas_gb_text(rm_canvas_t *canvas, int x, int y, const char *text,
                      int invert);
int rm_canvas_gb_text_box(rm_canvas_t *canvas, int x, int y,
                          const char *text, int invert, int clip_x0,
                          int clip_y0, int clip_x1, int clip_y1);
/* Draw one line of whole glyphs through max_x (inclusive). */
int rm_canvas_gb_line(rm_canvas_t *canvas, int x, int y, const char *text,
                      int invert, int max_x);

int rm_canvas_bitmap(rm_canvas_t *canvas, int x, int y,
                     const rm_ui_bitmap_t *bitmap, int invert);

/* Golden buffer_TextPrintf: 12x12 text centred in a 128-pixel line. */
int rm_canvas_printf_centered(rm_canvas_t *canvas, int page_y, int invert,
                              const char *fmt, ...);
int rm_canvas_printf(rm_canvas_t *canvas, int x, int page_y, int invert,
                     const char *fmt, ...);

/* Mark dirty / flush (write the complete 1024-byte frame). */
void rm_canvas_invalidate(rm_canvas_t *canvas);
int rm_canvas_flush(rm_canvas_t *canvas);
const uint8_t *rm_canvas_data(const rm_canvas_t *canvas);
void rm_canvas_set_refresh_stopped(rm_canvas_t *canvas, int stopped);
int rm_canvas_refresh_stopped(const rm_canvas_t *canvas);

/* ------------------------------------------------------------------ */
/* scroll_text widget                                                  */
/* ------------------------------------------------------------------ */

/* Golden scroll_state is 0x94 bytes: text at +0, x/y/width at
 * +0x80..+0x82, step_ms at +0x84, alignment at +0x8c, timestamp at +0x90. */
typedef struct rm_scroll_text {
    char text[128];
    uint8_t x;
    uint8_t y;
    uint8_t width;
    uint8_t align_mode; /* 0 left, 1 right, 2 centre */
    uint16_t step_ms;
    uint8_t active;
    uint16_t counter;
    uint64_t last_ms;
} rm_scroll_text_t;

void rm_scroll_text_clear(rm_scroll_text_t *state);
/* Golden scroll_text(): set text and draw immediately. */
void rm_scroll_text_set(rm_scroll_text_t *state, rm_canvas_t *canvas,
                        int x, int y, int width, int align_mode,
                        int step_ms, const char *fmt, ...);
/* Golden scroll_text_change(): replace text, reset phase if length differs. */
void rm_scroll_text_change(rm_scroll_text_t *state, const char *fmt, ...);
/* Advance/redraw; returns 1 when the canvas changed. */
int rm_scroll_text_refresh(rm_scroll_text_t *state, rm_canvas_t *canvas,
                           uint64_t now_ms);

/* ------------------------------------------------------------------ */
/* Internationalisation                                                */
/* ------------------------------------------------------------------ */

typedef enum rm_ui_lang {
    RM_UI_LANG_EN = 0,
    RM_UI_LANG_ZH = 1
} rm_ui_lang_t;

typedef enum rm_ui_text_id {
    RM_UI_TEXT_MAIN_PAGE = 0,
    RM_UI_TEXT_REAL_TIME_DATA,
    RM_UI_TEXT_ROBOT_ID_SETUP,
    RM_UI_TEXT_ROBOT_TYPE_SETUP,
    RM_UI_TEXT_MODULE_SETUP,
    RM_UI_TEXT_GAME_SETUP,
    RM_UI_TEXT_WIFI_SETUP,
    RM_UI_TEXT_LANGUAGE_SETUP,
    RM_UI_TEXT_DEBUG_OPTIONS,
    RM_UI_TEXT_READ_VERSION,
    RM_UI_TEXT_DEVELOPER_OPTION,
    RM_UI_TEXT_ROBOT_RED,
    RM_UI_TEXT_ROBOT_BLUE,
    RM_UI_TEXT_ROBOT_NEUTRAL,
    RM_UI_TEXT_EXT_MODULE_SETUP,
    RM_UI_TEXT_EXT_MON_INQUIRE,
    RM_UI_TEXT_RFID_WRITE_SETUP,
    RM_UI_TEXT_VTM_COUNTRY_CODE,
    RM_UI_TEXT_SPECIAL_MODE,
    RM_UI_TEXT_COREDUMP,
    RM_UI_TEXT_ARMOR_ID_SETUP,
    RM_UI_TEXT_SHOOTER_SETUP,
    RM_UI_TEXT_RFID_SETUP,
    RM_UI_TEXT_CAPACITANCE_MEASURE_INFO,
    RM_UI_TEXT_RFID_WRITE_RED_SETUP,
    RM_UI_TEXT_RFID_WRITE_BLUE_SETUP,
    RM_UI_TEXT_RFID_WRITE_ICRA_SETUP,
    RM_UI_TEXT_LINE_1,
    RM_UI_TEXT_LINE_2,
    RM_UI_TEXT_LINE_3,
    RM_UI_TEXT_ROBOT_TYPE_10,
    RM_UI_TEXT_ROBOT_TYPE_11,
    RM_UI_TEXT_ROBOT_TYPE_12,
    RM_UI_TEXT_EQUIPMENT_X,
    RM_UI_TEXT_EQUIPMENT_Y,
    RM_UI_TEXT_EQUIPMENT_Z,
    RM_UI_TEXT_MODULE_EXT_A0,
    RM_UI_TEXT_MODULE_EXT_A1,
    RM_UI_TEXT_MODULE_EXT_A2,
    RM_UI_TEXT_MODULE_EXT_B0,
    RM_UI_TEXT_MODULE_EXT_B1,
    RM_UI_TEXT_MODULE_EXT_B2,
    RM_UI_TEXT_MODULE_EXT_C0,
    RM_UI_TEXT_MODULE_EXT_C1,
    RM_UI_TEXT_MODULE_EXT_C2,
    RM_UI_TEXT_MAIN_FACTORY_TIP,
    RM_UI_TEXT_MAIN_LOGGING_IN,
    RM_UI_TEXT_MAIN_WIFI_CONNECTING,
    RM_UI_TEXT_MAIN_MODULE_FAULT,
    RM_UI_TEXT_MAIN_SINGLE_MODULE,
    RM_UI_TEXT_MAIN_MULTI_MODULE,
    RM_UI_TEXT_MAIN_MODULE_OFFLINE,
    RM_UI_TEXT_MAIN_MODULE_FAULT_FMT,
    RM_UI_TEXT_TIPS_NOT_EXCEPT_MODULE,
    RM_UI_TEXT_TIPS_COMMAND_SENT,
    RM_UI_TEXT_TIPS_REBOOT,
    RM_UI_TEXT_TIPS_FOR_READ_VERSION,
    RM_UI_TEXT_TIPS_MODULE_NOT_FOUND,
    RM_UI_TEXT_TIPS_SETUP_SUCCESS,
    RM_UI_TEXT_TIPS_SAVE_SUCCESS,
    RM_UI_TEXT_TIPS_FAILED,
    RM_UI_TEXT_TIPS_UPDATING,
    RM_UI_TEXT_COMM_RUNNING_WELL,
    RM_UI_TEXT_COMM_OFFLINE,
    RM_UI_TEXT_LANG_ENGLISH,
    RM_UI_TEXT_LANG_CHINESE,
    RM_UI_TEXT_MENU_BACK,
    RM_UI_TEXT_MENU_SAVE,
    RM_UI_TEXT_MENU_CANCEL,
    RM_UI_TEXT_WIFI_SCAN,
    RM_UI_TEXT_WIFI_CONNECT,
    RM_UI_TEXT_WIFI_SSID,
    RM_UI_TEXT_WIFI_PASSWORD,
    RM_UI_TEXT_WIFI_MAC,
    RM_UI_TEXT_WIFI_IP,
    RM_UI_TEXT_ROBOT_ID,
    RM_UI_TEXT_ROBOT_TYPE,
    RM_UI_TEXT_MAX_HP,
    RM_UI_TEXT_MAX_POWER,
    RM_UI_TEXT_MAX_HEAT,
    RM_UI_TEXT_MAX_SPEED,
    RM_UI_TEXT_ARMOR_ID,
    RM_UI_TEXT_ERROR_LIST,
    RM_UI_TEXT_READ_VERSION_TITLE,
    RM_UI_TEXT_VTM_COUNTRY_CODE_TITLE,
    RM_UI_TEXT_RFID_WRITE_TITLE,
    RM_UI_TEXT_CAP_MEASURE_TITLE,
    RM_UI_TEXT_CAP_REALTIME_TITLE,
    RM_UI_TEXT_DEVELOPER_OPTION_TITLE,
    RM_UI_TEXT_SPECIAL_MODE_TITLE,
    RM_UI_TEXT_COREDUMP_TITLE,
    RM_UI_TEXT_DEBUG_TITLE,
    RM_UI_TEXT_YES,
    RM_UI_TEXT_NO,
    RM_UI_TEXT_ON,
    RM_UI_TEXT_OFF,
    RM_UI_TEXT_API_MODE,
    RM_UI_TEXT_API_CURRENT_MODE,
    RM_UI_TEXT_API_USB_DOWN,
    RM_UI_TEXT_API_USB_NO_IP,
    RM_UI_TEXT_API_USB_UP,
    RM_UI_TEXT_API_WAIT,
    RM_UI_TEXT_API_START,
    RM_UI_TEXT_API_ON,
    RM_UI_TEXT_API_ERR,
    RM_UI_TEXT_API_OFF,
    RM_UI_TEXT_API_RESTART,
    RM_UI_TEXT_API_ENABLE_WIFI,
    RM_UI_TEXT_API_ENABLE,
    RM_UI_TEXT_API_WIFI_RESTART,
    RM_UI_TEXT_API_DISABLE_WIFI,
    RM_UI_TEXT_API_CONFIRM,
    RM_UI_TEXT_API_READ_ONLY,
    RM_UI_TEXT_API_CHANGE_MODE,
    RM_UI_TEXT_API_LISTEN_FAILED,
    RM_UI_TEXT_API_SAVE_FAILED,
    RM_UI_TEXT_ROBOT_STANDARD,
    RM_UI_TEXT_ROBOT_HERO,
    RM_UI_TEXT_ROBOT_ENGINEER,
    RM_UI_TEXT_ROBOT_SENTRY,
    RM_UI_TEXT_ROBOT_AERIAL,
    RM_UI_TEXT_ROBOT_DART,
    RM_UI_TEXT_ROBOT_RADAR,
    RM_UI_TEXT_ROBOT_BASE,
    RM_UI_TEXT_ROBOT_OUTPOST,
    RM_UI_TEXT_VERSION_MAIN,
    RM_UI_TEXT_VERSION_ARMOR,
    RM_UI_TEXT_VERSION_POWER,
    RM_UI_TEXT_VERSION_SHOOTER,
    RM_UI_TEXT_VERSION_RFID,
    RM_UI_TEXT_VERSION_LIGHT,
    RM_UI_TEXT_VERSION_VTM,
    RM_UI_TEXT_VERSION_LOCATION,
    RM_UI_TEXT_VERSION_CAP,
    RM_UI_TEXT_VERSION_EXT_A,
    RM_UI_TEXT_VERSION_EXT_B,
    RM_UI_TEXT_VERSION_EXT_C,
    RM_UI_TEXT_ARMOR_ID_RESET,
    RM_UI_TEXT_SPEED_MON_ID_RESET,
    RM_UI_TEXT_COMPASS_CALIBRATION,
    RM_UI_TEXT_CAP_MEASURE_START,
    RM_UI_TEXT_CAP_MEASURE_STOP,
    RM_UI_TEXT_CAP_MEASURE_INFO,
    RM_UI_TEXT_GAME_RESET_HP,
    RM_UI_TEXT_GAME_MAX_HP,
    RM_UI_TEXT_GAME_MAX_POWER,
    RM_UI_TEXT_GAME_MAX_SPEED_17,
    RM_UI_TEXT_GAME_MAX_SPEED_42,
    RM_UI_TEXT_GAME_MAX_HEAT_17,
    RM_UI_TEXT_GAME_MAX_HEAT_42,
    RM_UI_TEXT_WIFI_SCAN_MENU,
    RM_UI_TEXT_WIFI_FORGET_SSID,
    RM_UI_TEXT_WIFI_CONNECTION_INFO,
    RM_UI_TEXT_DEBUG_MODULE_STATUS,
    RM_UI_TEXT_DEBUG_OTHER_MODULE_SETTINGS,
    RM_UI_TEXT_DEBUG_MOBILE_BARREL,
    RM_UI_TEXT_DEBUG_OFFLINE_DETECTION,
    RM_UI_TEXT_DEBUG_OFFLINE_MODE,
    RM_UI_TEXT_DEBUG_LIGHT,
    RM_UI_TEXT_DEBUG_BULLET_TEST,
    RM_UI_TEXT_DEBUG_BASE_SHIELD,
    RM_UI_TEXT_MODULE_ARMOR_ID,
    RM_UI_TEXT_MODULE_SPEED_MON,
    RM_UI_TEXT_MODULE_RFID,
    RM_UI_TEXT_EXT_DISPLAY_VERSION,
    RM_UI_TEXT_EXT_DISPLAY_SN,
    RM_UI_TEXT_TIPS_ARMOR_ID_RESET,
    RM_UI_TEXT_TIPS_ARMOR_CONFLICT,
    RM_UI_TEXT_TIPS_RESET_HP_SUCCESS,
    RM_UI_TEXT_TIPS_COMPASS_CALIBRATING,
    RM_UI_TEXT_TIPS_COMPASS_SUCCESS,
    RM_UI_TEXT_TIPS_COMPASS_FAILURE,
    RM_UI_TEXT_TIPS_SPEED_MON_RESET,
    RM_UI_TEXT_TIPS_WIFI_SCAN_TIMEOUT,
    RM_UI_TEXT_TIPS_WIFI_FORGET,
    RM_UI_TEXT_TIPS_WIFI_CONNECT_SUCCESS,
    RM_UI_TEXT_TIPS_WIFI_CONNECT_TIMEOUT,
    RM_UI_TEXT_TIPS_WIFI_REMEMBER,
    RM_UI_TEXT_TIPS_WIFI_INVALID_SSID,
    RM_UI_TEXT_COUNT
} rm_ui_text_id_t;

typedef struct rm_ui_i18n rm_ui_i18n_t;

rm_ui_i18n_t *rm_ui_i18n_create(void);
void rm_ui_i18n_destroy(rm_ui_i18n_t *i18n);
void rm_ui_i18n_set_lang(rm_ui_i18n_t *i18n, rm_ui_lang_t lang);
rm_ui_lang_t rm_ui_i18n_lang(const rm_ui_i18n_t *i18n);
const char *rm_ui_i18n_str(const rm_ui_i18n_t *i18n, rm_ui_text_id_t id);
/* language_update(): refresh all pointers from the selected table. */
void rm_ui_i18n_language_update(rm_ui_i18n_t *i18n, int lang_index);

/*
 * ui_lang_dynamic_str_load_handle(): the 0x1418 event payload is the
 * canonical frame; the dynamic string block starts at payload + 15.  The
 * block contains a big-endian magic and length-delimited English strings.
 * Returns RM_OK when the block was accepted.
 */
rm_err_t rm_ui_i18n_load_dynamic(rm_ui_i18n_t *i18n, const uint8_t *frame,
                                 size_t len);
/*
 * Load the raw 0x90-byte dynamic language block (the KV 0x0B payload
 * after its magic word).  Layout: six fixed 24-byte bilingual records.
 */
rm_err_t rm_ui_i18n_load_block(rm_ui_i18n_t *i18n, const uint8_t *block,
                               size_t len);
int rm_ui_i18n_dynamic_loaded(const rm_ui_i18n_t *i18n);
uint32_t rm_ui_i18n_dynamic_revision(const rm_ui_i18n_t *i18n);
/* Override a single slot (used by ui_lang_set_dynamicy_str). */
void rm_ui_i18n_set_slot(rm_ui_i18n_t *i18n, unsigned slot, const char *text);

/* ------------------------------------------------------------------ */
/* Navigator                                                           */
/* ------------------------------------------------------------------ */

/* Key event bits as returned by rm_hal_key_read(). */
#define RM_UI_KEY_DOWN        0x00000001u
#define RM_UI_KEY_UP          0x00000100u
#define RM_UI_KEY_ESC         0x00010000u
#define RM_UI_KEY_ENTER       0x01000000u
#define RM_UI_KEY_DOWN_LONG   0x00000002u
#define RM_UI_KEY_UP_LONG     0x00000200u
#define RM_UI_KEY_ESC_LONG    0x00020000u
#define RM_UI_KEY_ENTER_LONG  0x02000000u

#define RM_UI_KEY_IDLE_TIMEOUT_TICKS 2999u
#define RM_UI_PAGE_LINE_NAME_MAX 28u
#define RM_UI_PAGE_MAX_CHILDREN 20u

typedef struct rm_ui_nav rm_ui_nav_t;
typedef struct rm_ui_page rm_ui_page_t;

typedef enum rm_ui_action {
    RM_UI_ACT_SHORT_ENTER = 0,
    RM_UI_ACT_SHORT_ESC,
    RM_UI_ACT_SHORT_UP,
    RM_UI_ACT_SHORT_DOWN,
    RM_UI_ACT_LONG_ENTER,
    RM_UI_ACT_LONG_ESC,
    RM_UI_ACT_LONG_UP,
    RM_UI_ACT_LONG_DOWN
} rm_ui_action_t;

typedef void (*rm_ui_draw_fn)(rm_ui_page_t *page, rm_canvas_t *canvas,
                              void *user);
typedef void (*rm_ui_key_fn)(rm_ui_page_t *page, rm_ui_action_t action,
                             void *user);

typedef struct rm_ui_page_ops {
    rm_ui_draw_fn draw;
    rm_ui_key_fn short_enter;
    rm_ui_key_fn short_esc;
    rm_ui_key_fn short_up;
    rm_ui_key_fn short_down;
    rm_ui_key_fn long_enter;
    rm_ui_key_fn long_esc;
    rm_ui_key_fn long_up;
    rm_ui_key_fn long_down;
} rm_ui_page_ops_t;

/*
 * Page object.  The layout mirrors the golden UiPageRegister tables:
 * the selected line is 1-based (0 when the page has no children), line
 * labels and short/long-enter children are indexed by that 1-based line,
 * and the event byte carries bit0 refresh / bit1 redraw like the golden
 * UiPageSetEvent()/UiPageCleanEvent() flags.
 */
struct rm_ui_page {
    char name[RM_UI_PAGE_LINE_NAME_MAX];
    rm_ui_nav_t *nav;
    const rm_ui_page_ops_t *ops;
    void *user;
    rm_ui_page_t *parent;
    uint8_t selected;
    uint8_t line_count;
    uint8_t flags;
    uint8_t child_count;
    uint8_t child_long[RM_UI_PAGE_MAX_CHILDREN];
    char child_lines[RM_UI_PAGE_MAX_CHILDREN][RM_UI_PAGE_LINE_NAME_MAX];
    rm_ui_page_t *child_short[RM_UI_PAGE_MAX_CHILDREN];
    rm_ui_page_t *child_long_pages[RM_UI_PAGE_MAX_CHILDREN];
};

rm_ui_nav_t *rm_ui_nav_create(rm_canvas_t *canvas);
void rm_ui_nav_destroy(rm_ui_nav_t *nav);

/* Page registration mirrors UiPageRegister(page,parent,line,long_press).
 * The page object is caller-owned and must stay alive until destroy. */
rm_err_t rm_ui_nav_register(rm_ui_nav_t *nav, rm_ui_page_t *page,
                            const char *parent_name, const char *line_name,
                            int long_press);
rm_err_t rm_ui_nav_unregister(rm_ui_nav_t *nav, const char *parent_name,
                              const char *line_name);
/* Find a registered page by name (NULL when absent). */
rm_ui_page_t *rm_ui_nav_find(rm_ui_nav_t *nav, const char *name);

/* Stack and navigation. */
rm_err_t rm_ui_nav_push(rm_ui_nav_t *nav, rm_ui_page_t *page);
rm_err_t rm_ui_nav_pop(rm_ui_nav_t *nav);
rm_err_t rm_ui_nav_set_current(rm_ui_nav_t *nav, rm_ui_page_t *page);
rm_err_t rm_ui_nav_resume_main(rm_ui_nav_t *nav);
rm_ui_page_t *rm_ui_nav_current(const rm_ui_nav_t *nav);
rm_ui_page_t *rm_ui_nav_main(const rm_ui_nav_t *nav);
int rm_ui_nav_depth(const rm_ui_nav_t *nav);
int rm_ui_nav_is_first(const rm_ui_nav_t *nav);
/*
 * UiPageEnterPageLine(page_name, line_index, enter_kind): make `page_name`
 * current, select the 1-based line and invoke the short (kind 0) or long
 * (kind 1) enter callback.  "None" selects the current page.  Returns 0 on
 * success, -1 unknown page, -2 invalid line and -3 no enter callback.
 */
int rm_ui_nav_enter_page_line(rm_ui_nav_t *nav, const char *page_name,
                              uint8_t line_index, uint8_t enter_kind);
/* UiPageSetEvent()/CleanEvent()/GetEvent() helpers. */
void rm_ui_page_set_event(rm_ui_page_t *page, uint8_t bits);
void rm_ui_page_clean_event(rm_ui_page_t *page, uint8_t bits);
uint8_t rm_ui_page_get_event(rm_ui_page_t *page, uint8_t mask);
/* Route one key bitfield (rm_hal_key_read() format).  Returns 1 when a
 * handler was invoked. */
int rm_ui_nav_key(rm_ui_nav_t *nav, uint32_t key_bits);
/* Idle timer (golden 2999 * 10 ms): returns 1 when the page was reset. */
int rm_ui_nav_idle_tick(rm_ui_nav_t *nav);
void rm_ui_nav_key_timeout_reset(rm_ui_nav_t *nav);

/* Draw the current page and flush the canvas. */
void rm_ui_nav_refresh(rm_ui_nav_t *nav);

/* Remote GUI handlers.  `frame` is the canonical event payload (15-byte
 * header + data); the handlers build the golden replies.  They return 1
 * when a reply was emitted. */
int rm_ui_nav_current_page_req(rm_ui_nav_t *nav, rm_proto_engine_t *engine,
                               const uint8_t *frame, size_t len);
int rm_ui_nav_set_page_req(rm_ui_nav_t *nav, rm_proto_engine_t *engine,
                           const uint8_t *frame, size_t len);
/* Last UiPageEnterPageLine() return value from a 0x1412 request. */
int rm_ui_nav_last_enter_result(const rm_ui_nav_t *nav);

/* ------------------------------------------------------------------ */
/* Generic page controllers                                            */
/* ------------------------------------------------------------------ */

#define RM_UI_LIST_MAX_ITEMS 32u

typedef enum rm_ui_item_kind {
    RM_UI_ITEM_TEXT = 0,
    RM_UI_ITEM_CHECKBOX,
    RM_UI_ITEM_NUMBER
} rm_ui_item_kind_t;

typedef struct rm_ui_list_item {
    char label[40];
    rm_ui_item_kind_t kind;
    int32_t value;
    int32_t min_value;
    int32_t max_value;
    int32_t step;
    uint8_t checked;
} rm_ui_list_item_t;

typedef struct rm_ui_list_page {
    rm_ui_page_t page;
    rm_ui_list_item_t items[RM_UI_LIST_MAX_ITEMS];
    uint8_t count;
    uint8_t top;
    uint8_t visible;
    rm_ui_key_fn on_change; /* called after an item changes */
    void *user;
} rm_ui_list_page_t;

rm_err_t rm_ui_list_init(rm_ui_list_page_t *list, const char *name,
                         rm_ui_nav_t *nav);
rm_err_t rm_ui_list_add(rm_ui_list_page_t *list, const char *label,
                        rm_ui_item_kind_t kind, int32_t value, int32_t min,
                        int32_t max, int32_t step);
/* Draw callback; exposed for tests. */
void rm_ui_list_draw(rm_ui_page_t *page, rm_canvas_t *canvas, void *user);
/* Draw the scrollable rows below any content already drawn by the page. */
void rm_ui_list_draw_rows(rm_ui_list_page_t *list, rm_canvas_t *canvas, int first_y);
void rm_ui_list_action(rm_ui_page_t *page, rm_ui_action_t action, void *user);

/* A simple informational page whose body lines are static strings. */
typedef struct rm_ui_info_page {
    rm_ui_page_t page;
    const char *lines[8];
    uint8_t count;
} rm_ui_info_page_t;
rm_err_t rm_ui_info_init(rm_ui_info_page_t *info, const char *name,
                         rm_ui_nav_t *nav);
void rm_ui_info_draw(rm_ui_page_t *page, rm_canvas_t *canvas, void *user);

/* ------------------------------------------------------------------ */
/* Main page + menu hierarchy                                          */
/* ------------------------------------------------------------------ */

typedef struct rm_ui_pages rm_ui_pages_t;

typedef struct rm_ui_pages_cfg {
    rm_ui_nav_t *nav;
    rm_ui_i18n_t *i18n;
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_game_state_t *game_state;
    rm_power_shooter_t *power;
    rm_module_mon_t *module_mon;
    rm_errno_db_t *errno_db;
    rm_armor_ir_t *armor;
    rm_camera_vtm_t *camera;
    rm_game_mon_t *game_mon;
    rm_light_mgr_t *light;
    rm_proto_engine_t *engine; /* page actions emit real wire commands */
    rm_hal_t *hal;
    int game_area;
    /* Wi-Fi state accessors; NULL => unavailable / zero. */
    rm_api_status_t (*api_status)(void *user);
    int (*wifi_connected)(void *user);
    int (*wifi_setup_ssid_type)(void *user);
    int (*wifi_cur_ssid_type)(void *user);
    int (*wifi_rssi)(void *user);
    /* Live Wi-Fi / housekeeping providers. */
    void (*wifi_scan_start)(void *user);
    int (*wifi_scan_status)(void *user);
    uint32_t (*wifi_scan_count)(void *user);
    const char *(*wifi_scan_ssid)(void *user, uint32_t index);
    const char *(*wifi_cur_ssid)(void *user);
    int (*wifi_cur_signal)(void *user);
    int (*wifi_cur_rate)(void *user);
    void (*wifi_connect_ssid)(void *user, const char *ssid);
    void (*wifi_connect_type)(void *user, uint8_t ssid_type);
    int (*wifi_get_ip)(void *user, uint8_t out[4]);
    int (*wifi_get_mac)(void *user, uint8_t out[6]);
    /* Modal UiTips() output (text, duration, wait-for-key). */
    void (*tips)(void *user, const char *text, uint32_t duration_ms,
                 int wait_key);
    void *tips_user;
    /* Clean supervisor restart/exit hook after an identity change. */
    void (*restart)(void *user);
    void (*sync_identity)(void *user);
    void (*camera_update)(void *user);
    void (*prepare_work_mode)(void *user, uint8_t work_mode);
    void (*enter_offline_mode)(void *user);
    void (*light_on)(void *user, int on);
    void (*bullet_test)(void *user, int on);
    /* System environment providers (coredump / VTM country). */
    int (*coredump_enable_get)(void *user);
    void (*coredump_enable_set)(void *user, int enable);
    void (*coredump_clear)(void *user);
    void (*coredump_test)(void *user);
    int (*coredump_info)(void *user, uint32_t *count, uint32_t *size_mb);
    uint64_t (*coredump_free_space)(void *user);
    uint32_t (*country_code_get)(void *user);
    uint32_t (*country_code_set)(void *user, uint32_t code, int persist);
    void *user;
} rm_ui_pages_cfg_t;

rm_ui_pages_t *rm_ui_pages_create(const rm_ui_pages_cfg_t *cfg);
void rm_ui_pages_destroy(rm_ui_pages_t *pages);
/* UI_Init(0)/UI_Init(1) + UiPageResumeMain(). */
rm_err_t rm_ui_pages_enter(rm_ui_pages_t *pages, int game_area);
/* Main page draw (golden FUN_00417828). */
void rm_ui_pages_draw_main(rm_ui_page_t *page, rm_canvas_t *canvas,
                           void *user);
/* developer_option_cmd(): the developer menu is hidden by default. */
void rm_ui_pages_developer_option(rm_ui_pages_t *pages, int enabled);
int rm_ui_pages_developer_option_enabled(const rm_ui_pages_t *pages);

/* Look up a registered page by its golden name (NULL when absent). */
rm_ui_page_t *rm_ui_pages_find(rm_ui_pages_t *pages, const char *name);

/*
 * Feed one subscribed HMI data topic (canonical event frame) into the live
 * page model: 0x1200 speed, 0x1204 angle, 0x1700 UWB, 0x1416 buff,
 * 0x39A0 extended-monitor, 0x1A07/0x1A08 capacitance, 0x0080 module
 * version.  Returns 1 when the topic was consumed.
 */
int rm_ui_pages_handle_hmi_data(rm_ui_pages_t *pages, uint32_t topic,
                                const uint8_t *frame, size_t len);
/*
 * Meta-aware variant: the 0x0080 Read Version consumer uses the event's
 * publication timestamp to enforce the golden 500 ms reply window, so a
 * reply published inside the window is still accepted when the HMI
 * drains it after the window elapsed.
 */
int rm_ui_pages_handle_hmi_data_meta(rm_ui_pages_t *pages, uint32_t topic,
                                     const uint8_t *frame, size_t len,
                                     const rm_event_meta_t *meta);
/* Deterministic clock used by cap freshness / delayed RFID completion. */
void rm_ui_pages_set_now(rm_ui_pages_t *pages, uint64_t now_ms);
/* Per-step timer: delayed 0x1606 RFID completion. */
int rm_ui_pages_in_game_area(const rm_ui_pages_t *pages);
void rm_ui_pages_tick(rm_ui_pages_t *pages, uint64_t now_ms);
/*
 * Modal UiTips completion: fires actions golden placed after a blocking
 * ui_tips_pause() (developer RFID 0x1606, coredump Test hook).  Called by
 * the HMI when a wait-key tip is dismissed by a key or expires.
 */
void rm_ui_pages_tip_finished(rm_ui_pages_t *pages);

/* Refresh every already-created menu label after language / 0x1418. */
void rm_ui_pages_relabel(rm_ui_pages_t *pages);

/* Test diagnostics: last real action kind and accumulated action count. */
unsigned rm_ui_pages_action_count(const rm_ui_pages_t *pages);
int rm_ui_pages_last_action(const rm_ui_pages_t *pages);
const char *rm_ui_pages_last_tip(const rm_ui_pages_t *pages);
/* Live value accessors (deterministic regression tests). */
int rm_ui_pages_last_robot_id(const rm_ui_pages_t *pages);
int rm_ui_pages_last_robot_type(const rm_ui_pages_t *pages);
unsigned rm_ui_pages_fault_index(const rm_ui_pages_t *pages);
/* Per-source 0x1200 samples: 0 chassis0, 1 chassis1, 2 type 2. */
int rm_ui_pages_speed_source(const rm_ui_pages_t *pages, unsigned source,
                             float *a, float *b);
/* Last 0x1203 calibration acknowledgement (-1 = none yet). */
int rm_ui_pages_calib_ack(const rm_ui_pages_t *pages);
/* Golden cap freshness sentinel; consumed once by the PG_CAP_INFO draw. */
int rm_ui_pages_cap_fresh(const rm_ui_pages_t *pages);

/* ------------------------------------------------------------------ */
/* HMI aggregate                                                       */
/* ------------------------------------------------------------------ */

typedef struct rm_hmi rm_hmi_t;

typedef struct rm_hmi_cfg {
    rm_event_bus_t *bus;       /* required */
    rm_proto_engine_t *engine; /* optional wire sink */
    rm_hal_t *hal;             /* OLED + keys */
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_game_state_t *game_state;
    rm_power_shooter_t *power;
    rm_module_mon_t *module_mon;
    rm_errno_db_t *errno_db;
    rm_armor_ir_t *armor;
    rm_camera_vtm_t *camera;
    rm_game_mon_t *game_mon;
    rm_light_mgr_t *light;
    rm_atsha_svc_t *atsha; /* optional periodic watchdog self-test */
    /*
     * Shared param.dat handle (supervisor.c): the 0x1418 dynamic
     * language block is persisted under golden KV key 0x0B as
     * [magic 0x8712BA01][0x90-byte six-record block].
     */
    rm_kv_t *kv;

    rm_api_status_t (*api_status)(void *user);
    void (*api_request)(void *user);
    int (*wifi_connected)(void *user);
    int (*wifi_setup_ssid_type)(void *user);
    int (*wifi_cur_ssid_type)(void *user);
    int (*wifi_rssi)(void *user);
    void (*wifi_scan_start)(void *user);
    int (*wifi_scan_status)(void *user);
    uint32_t (*wifi_scan_count)(void *user);
    const char *(*wifi_scan_ssid)(void *user, uint32_t index);
    const char *(*wifi_cur_ssid)(void *user);
    int (*wifi_cur_signal)(void *user);
    int (*wifi_cur_rate)(void *user);
    void (*wifi_connect_ssid)(void *user, const char *ssid);
    void (*wifi_connect_type)(void *user, uint8_t ssid_type);
    int (*wifi_get_ip)(void *user, uint8_t out[4]);
    int (*wifi_get_mac)(void *user, uint8_t out[6]);
    void (*restart)(void *user);
    void (*sync_identity)(void *user);
    void (*camera_update)(void *user);
    void (*prepare_work_mode)(void *user, uint8_t work_mode);
    void (*enter_offline_mode)(void *user);
    void (*light_on)(void *user, int on);
    void (*bullet_test)(void *user, int on);
    int (*coredump_enable_get)(void *user);
    void (*coredump_enable_set)(void *user, int enable);
    void (*coredump_clear)(void *user);
    void (*coredump_test)(void *user);
    int (*coredump_info)(void *user, uint32_t *count, uint32_t *size_mb);
    uint64_t (*coredump_free_space)(void *user);
    uint32_t (*country_code_get)(void *user);
    uint32_t (*country_code_set)(void *user, uint32_t code, int persist);
    void *user;

    int game_area;   /* start in the game-area menu (golden UI_EnterGameArea) */
    int skip_oled;   /* do not open the OLED device (deterministic tests) */
    int threadless;  /* drive rm_hmi_step() manually (unit tests) */
    uint32_t tick_ms; /* 0 => 10 */
    /*
     * Periodic ATSHA self-test cadence (golden UI loop: every 1000 ticks
     * of 10 ms = 10 s) and consecutive-failure threshold before a
     * sustained-fault indication is drawn (golden: count > 1).
     * 0 selects the golden defaults (10 s / 2 failures).
     */
    uint32_t atsha_watchdog_period_ms;
    uint32_t atsha_fault_threshold;
} rm_hmi_cfg_t;

rm_hmi_t *rm_hmi_create(const rm_hmi_cfg_t *cfg);
void rm_hmi_destroy(rm_hmi_t *hmi);

rm_err_t rm_hmi_start(rm_hmi_t *hmi);
void rm_hmi_stop(rm_hmi_t *hmi);
int rm_hmi_is_running(const rm_hmi_t *hmi);

/* Deterministic 10 ms loop body: drain the inbox, scan keys, idle timer,
 * refresh the current page on the golden 100 ms cadence. */
size_t rm_hmi_step(rm_hmi_t *hmi, uint64_t now_ms);

rm_canvas_t *rm_hmi_canvas(rm_hmi_t *hmi);
rm_ui_i18n_t *rm_hmi_i18n(rm_hmi_t *hmi);
rm_ui_nav_t *rm_hmi_nav(rm_hmi_t *hmi);
rm_ui_pages_t *rm_hmi_pages(rm_hmi_t *hmi);
/* Inject one key event bitfield and run the page handlers immediately. */
void rm_hmi_inject_key(rm_hmi_t *hmi, uint32_t key_bits);
/*
 * language_update(): select the English/Chinese table, relabel every
 * menu page and request a redraw.  Used by the 0x1414 language command
 * (wired through supervisor.c) and by the Language Setup page.
 */
void rm_hmi_set_language(rm_hmi_t *hmi, int lang_index);
/* UiTips(): draw a tip and hold it for duration_ms (deterministic). */
void rm_hmi_tips(rm_hmi_t *hmi, const rm_ui_bitmap_t *picture,
                 const char *text, uint32_t duration_ms, int wait_key);
int rm_hmi_tip_active(const rm_hmi_t *hmi);
/* set_ui_refresh_stop() / get_key_raw_value(). */
void rm_hmi_set_refresh_stop(rm_hmi_t *hmi, int stop);
/*
 * app_update_mode_enter_handle(): stop periodic refresh, clear the panel,
 * paint the "updating" tip and flush it once (golden oled_refresh() still
 * runs while the GUI refresh flag is stopped).
 */
void rm_hmi_show_update_screen(rm_hmi_t *hmi);
void rm_hmi_get_key_raw_value(rm_hmi_t *hmi, int keys[4]);
/* Last remote page query reply / last set-page return code. */
uint32_t rm_hmi_last_set_page_rc(const rm_hmi_t *hmi);
unsigned rm_hmi_page_query_count(const rm_hmi_t *hmi);

/*
 * OLED bus arbitration (GPIO 0/1 are shared with the ATSHA I2C bus):
 * lock/unlock serialize OLED SPI writes against ATSHA chip transactions.
 * rm_atsha_svc_set_oled_pause() is wired to these by the supervisor.
 */
void rm_hmi_oled_lock(rm_hmi_t *hmi);
void rm_hmi_oled_unlock(rm_hmi_t *hmi);

/* ATSHA watchdog diagnostics. */
uint32_t rm_hmi_atsha_err_count(const rm_hmi_t *hmi);
int rm_hmi_atsha_fault(const rm_hmi_t *hmi);
unsigned rm_hmi_atsha_watchdog_runs(const rm_hmi_t *hmi);
/* Number of ordinary page refreshes performed (fault suppression test). */
uint32_t rm_hmi_refresh_runs(const rm_hmi_t *hmi);

#ifdef __cplusplus
}
#endif

#endif /* RM_APP_HMI_H */
