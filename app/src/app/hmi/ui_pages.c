/*
 * RM MC02 v2 - main status page and full menu hierarchy.
 *
 * Every page registered here is wired to its real domain/HAL owner:
 *   - Robot ID pages apply the exact golden red/blue/neutral ID mapping
 *     through sysparam_set_robotid(), persist once, disconnect Wi-Fi, sync
 *     the running protocol identity and invoke the supervisor restart hook.
 *   - Game setup pages load live values from game_state/power_shooter/
 *     RobotCfgTab, apply them on confirm and persist RobotCfgTab.
 *   - Wi-Fi pages run real scans, connect/forget through the housekeeping
 *     manager and render the live SSID/signal/RSSI/rate.
 *   - Cap-measure, RFID, armor, shooter, ext-module, coredump and VTM pages
 *     emit the golden protocol commands and display live feedback.
 *   - Real-time data pages are fed by the 0x1200/0x1204/0x1700/0x1416/
 *     0x1A07/0x1A08/0x39A0/0x0080 subscriptions handled by ui_hmi.c.
 *
 * UI_Init(0) builds the full menu; UI_Init(1) builds the restricted
 * game-area tree (no Game Setup, no Language, no Developer options).
 */
#include "rm/app/hmi.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"

/*
 * Synthetic page-action codes recorded by pages_note_action() for
 * diagnostics (rm_ui_pages_last_action()): the high bits name the UI
 * page, the low bits the selected item or action variant.
 */
#define UI_PAGE_ROBOT_ID     0x100
#define UI_PAGE_ROBOT_TYPE   0x200
#define UI_PAGE_ARMOR        0x300
#define UI_PAGE_SHOOTER      0x400
#define UI_PAGE_CAP          0x500
#define UI_PAGE_GAME         0x600
#define UI_PAGE_WIFI         0x700
#define UI_PAGE_WIFI_SCAN    0x800
#define UI_PAGE_MODULE_ERROR 0x900
#define UI_PAGE_DEBUG        0xA00
#define UI_PAGE_EXT_MODULE   0xB00
#define UI_PAGE_RFID_WRITE   0xC00
#define UI_PAGE_RFID_DIGIT   0xD00
#define UI_PAGE_VTM          0xE00
#define UI_PAGE_SPECIAL      0xF00
#define UI_PAGE_COREDUMP     0x1000
#define UI_PAGE_CUSTOM_0     0x1100
#define UI_PAGE_CUSTOM_1     0x1200
#define UI_PAGE_CUSTOM_2     0x1300
#define UI_PAGE_CUSTOM_3     0x1400
#define UI_ACT_LONG_VARIANT  0x001   /* wifi scan: long-enter variant */
#define UI_ACT_GAME_CUSTOM   0x010   /* game page custom action      */
#define UI_ACT_CUSTOM0_B     0x020   /* custom page 0 item 0x20      */


#define PAGES_LIST_MAX 48u
#define PAGES_CTX_MAX 48u
#define PAGES_GAME_OPT_MAX 8u
#define PAGES_EXT_MAX 8u
#define PAGES_VERSION_MAX 16u
#define PAGES_ERR_MAX 32u
#define PAGES_RFID_FIELDS 5u
#define PAGES_RFID_DIGITS 30u
#define PAGES_READ_VERSION_TYPES 12u
#define PAGES_CAP_STALE_MS 3000u
#define PAGES_RFID_WRITE_DELAY_MS 500u
#define PAGES_READ_VERSION_WINDOW_MS 500u
#define PAGES_WIFI_CONNECT_TIMEOUT_MS 10000u

/* Golden game setup lists (extracted from wifiapp.elf .rodata):
 *   0x446a48 max HP      100,150,200,250,300,350,500,600,-1
 *   0x446a38 max power   50,60,70,80,100,120,-1
 *   0x446a2c speed 17mm  15,18,22,30,-1          (u16)
 *   0x446a18 speed 42mm  10,12,14,16,-1          (float)
 *   0x446a0c heat 17mm   120,180,200,240,300,-1   (u16)
 *   0x446a04 heat 42mm   200,300,400,-1           (u16)
 * A negative entry is displayed as "Unlimit" (sentinel -1). */
static const int32_t k_max_hp_values[] = {100, 150, 200, 250, 300, 350,
                                          500, 600, -1};
static const int16_t k_max_power_values[] = {50, 60, 70, 80, 100, 120, -1};
static const int16_t k_speed17_values[] = {15, 18, 22, 30, -1};
static const float k_speed42_values[] = {10.0f, 12.0f, 14.0f, 16.0f, -1.0f};
static const int16_t k_heat17_values[] = {120, 180, 200, 240, 300, -1};
static const int16_t k_heat42_values[] = {200, 300, 400, -1};

/* Golden ui_page_read_version_cb() menu-line -> module type map. */
static const uint8_t k_read_version_type_map[PAGES_READ_VERSION_TYPES] = {
    1u, 2u, 0x0fu, 3u, 4u, 5u, 6u, 0x0eu, 0x10u, 0x20u, 0x21u, 0x22u
};
static const rm_ui_text_id_t k_read_version_names[PAGES_READ_VERSION_TYPES] = {
    RM_UI_TEXT_VERSION_MAIN, RM_UI_TEXT_VERSION_ARMOR, RM_UI_TEXT_VERSION_POWER,
    RM_UI_TEXT_VERSION_SHOOTER, RM_UI_TEXT_VERSION_RFID, RM_UI_TEXT_VERSION_LIGHT,
    RM_UI_TEXT_VERSION_VTM, RM_UI_TEXT_VERSION_LOCATION, RM_UI_TEXT_VERSION_CAP,
    RM_UI_TEXT_VERSION_EXT_A, RM_UI_TEXT_VERSION_EXT_B, RM_UI_TEXT_VERSION_EXT_C
};
static const rm_ui_text_id_t k_robot_type_names[] = {
    RM_UI_TEXT_ROBOT_STANDARD, RM_UI_TEXT_ROBOT_HERO, RM_UI_TEXT_ROBOT_ENGINEER,
    RM_UI_TEXT_ROBOT_SENTRY, RM_UI_TEXT_ROBOT_AERIAL, RM_UI_TEXT_ROBOT_DART,
    RM_UI_TEXT_ROBOT_RADAR, RM_UI_TEXT_ROBOT_BASE, RM_UI_TEXT_ROBOT_OUTPOST,
    RM_UI_TEXT_ROBOT_TYPE_10, RM_UI_TEXT_ROBOT_TYPE_11, RM_UI_TEXT_ROBOT_TYPE_12
};
static const rm_ui_text_id_t k_module_names[] = {
    RM_UI_TEXT_ARMOR_ID_RESET, RM_UI_TEXT_SPEED_MON_ID_RESET,
    RM_UI_TEXT_COMPASS_CALIBRATION, RM_UI_TEXT_CAP_MEASURE_TITLE
};
static const rm_ui_text_id_t k_game_names[] = {
    RM_UI_TEXT_GAME_RESET_HP, RM_UI_TEXT_GAME_MAX_HP, RM_UI_TEXT_GAME_MAX_POWER,
    RM_UI_TEXT_GAME_MAX_SPEED_17, RM_UI_TEXT_GAME_MAX_SPEED_42,
    RM_UI_TEXT_GAME_MAX_HEAT_17, RM_UI_TEXT_GAME_MAX_HEAT_42
};
static const rm_ui_text_id_t k_wifi_names[] = {
    RM_UI_TEXT_WIFI_SCAN_MENU, RM_UI_TEXT_WIFI_FORGET_SSID,
    RM_UI_TEXT_WIFI_CONNECTION_INFO
};
static const rm_ui_text_id_t k_debug_names[] = {
    RM_UI_TEXT_DEBUG_MODULE_STATUS, RM_UI_TEXT_DEBUG_OTHER_MODULE_SETTINGS,
    RM_UI_TEXT_DEBUG_MOBILE_BARREL, RM_UI_TEXT_DEBUG_OFFLINE_DETECTION,
    RM_UI_TEXT_DEBUG_OFFLINE_MODE, RM_UI_TEXT_DEBUG_LIGHT,
    RM_UI_TEXT_DEBUG_BULLET_TEST, RM_UI_TEXT_EXT_MON_INQUIRE,
    RM_UI_TEXT_DEBUG_BASE_SHIELD
};
static const rm_ui_text_id_t k_game_debug_names[] = {
    RM_UI_TEXT_DEBUG_MODULE_STATUS, RM_UI_TEXT_DEBUG_MOBILE_BARREL,
    RM_UI_TEXT_EXT_MON_INQUIRE, RM_UI_TEXT_DEBUG_BASE_SHIELD
};
static const rm_ui_text_id_t k_ext_module_names[] = {
    RM_UI_TEXT_MODULE_ARMOR_ID, RM_UI_TEXT_MODULE_SPEED_MON, RM_UI_TEXT_MODULE_RFID
};
static const rm_ui_text_id_t k_shooter_names[] = {
    RM_UI_TEXT_COMPASS_CALIBRATION, RM_UI_TEXT_SPEED_MON_ID_RESET
};
static const rm_ui_text_id_t k_cap_names[] = {
    RM_UI_TEXT_CAP_MEASURE_START, RM_UI_TEXT_CAP_MEASURE_STOP,
    RM_UI_TEXT_CAP_MEASURE_INFO
};

/* Golden RFID team-row mapping: {id, area} for the 8-byte 0x1605 record. */
static const uint8_t k_rfid_team_map[13][2] = {
    {0u, 1u}, {1u, 1u}, {2u, 1u}, {0u, 2u}, {0u, 3u}, {1u, 4u}, {2u, 4u},
    {0u, 5u}, {0u, 6u}, {0u, 7u}, {1u, 7u}, {2u, 7u}, {0u, 8u}
};
static const char *const k_rfid_team_names[13] = {
    "Base Zone 0", "Base Zone 1", "Base Zone 2", "Power Rune",
    "Elevated Ground", "Launch Ramp Start", "Launch Ramp End",
    "Outpost Zone", "Resource Island", "Restoration Left",
    "Restoration Right", "Restoration Outside", "Engineer Card"
};

typedef enum page_kind {
    PG_GENERIC = 0,
    PG_ROBOT_ID_RED,
    PG_ROBOT_ID_BLUE,
    PG_ROBOT_ID_NEUTRAL,
    PG_ROBOT_TYPE,
    PG_MODULE_SETUP,
    PG_ARMOR_ID,
    PG_SHOOTER,
    PG_CAP,
    PG_CAP_INFO,
    PG_GAME,
    PG_GAME_OPT,
    PG_WIFI,
    PG_WIFI_SCAN,
    PG_WIFI_INFO,
    PG_LANGUAGE,
    PG_DEBUG,
    PG_DEBUG_GAME,
    PG_MODULE_ERROR,
    PG_EXT_MON,
    PG_EXT_INFO,
    PG_READ_VERSION,
    PG_VERSION_LIST,
    PG_VERSION_APP,
    PG_DEVELOPER,
    PG_RFID_WRITE,
    PG_RFID_DIGIT,
    PG_VTM,
    PG_SPECIAL,
    PG_COREDUMP
} page_kind_t;

typedef struct page_ctx {
    rm_ui_pages_t *pages;
    rm_ui_list_page_t *list;
    page_kind_t kind;
    int arg;
    int query_sent;
    int light_on;
    int bullet_test;
    int module_detection;
    int base_shield_open;
    int rfid_done_pending;
    uint64_t rfid_done_ms;
    /* Developer RFID write: wait for the dismissible UiTips to end. */
    int rfid_tip_done_pending;
    uint64_t rfid_tip_done_ms;
    /* Coredump Test: wait for the dismissible UiTips to end. */
    int coredump_test_pending;
    uint64_t coredump_test_ms;
    uint8_t err_ids[PAGES_ERR_MAX];
    uint8_t err_count;
} page_ctx_t;

typedef struct page_list_slot {
    rm_ui_list_page_t *list;
} page_list_slot_t;

typedef struct ext_mon_entry {
    uint8_t raw[0x12];
    uint8_t status;
    uint8_t version;
    uint8_t used;
} ext_mon_entry_t;

struct rm_ui_pages {
    rm_ui_pages_cfg_t cfg;
    rm_ui_nav_t *nav;
    rm_ui_i18n_t *i18n;
    rm_ui_page_t main_page;
    page_list_slot_t slots[PAGES_LIST_MAX];
    unsigned slot_count;
    page_ctx_t *ctxs[PAGES_CTX_MAX];
    unsigned ctx_count;

    rm_ui_list_page_t *function_page;
    rm_ui_list_page_t *game_function_page;
    rm_ui_list_page_t *api_page;
    rm_ui_list_page_t *game_wifi_page;
    rm_ui_list_page_t *game_debug_page;
    rm_ui_page_t real_time_page;
    rm_ui_list_page_t *robot_id_menu;
    rm_ui_list_page_t *robot_type_menu;
    rm_ui_list_page_t *module_menu;
    rm_ui_list_page_t *armor_menu;
    rm_ui_list_page_t *shooter_menu;
    rm_ui_list_page_t *cap_menu;
    rm_ui_list_page_t *ext_module_menu;
    rm_ui_list_page_t *game_menu;
    rm_ui_list_page_t *wifi_menu;
    rm_ui_list_page_t *language_menu;
    rm_ui_list_page_t *debug_menu;
    rm_ui_list_page_t *developer_page;
    rm_ui_list_page_t *read_version_page;
    rm_ui_list_page_t *cap_info_page;
    rm_ui_list_page_t *ext_mon_page;
    rm_ui_list_page_t *ext_info_page;
    rm_ui_list_page_t *module_error_page;
    rm_ui_list_page_t *version_list_page;
    rm_ui_list_page_t *version_app_page;
    rm_ui_list_page_t *wifi_scan_page;
    rm_ui_list_page_t *wifi_info_page;
    char wifi_requested_ssid[31];
    uint64_t wifi_connect_deadline_ms;
    int wifi_remember_requested;
    int wifi_return_pending;
    rm_ui_list_page_t *rfid_write_page;
    rm_ui_list_page_t *rfid_digit_page;
    rm_ui_list_page_t *game_opt_pages[PAGES_GAME_OPT_MAX];
    unsigned game_opt_count;

    rm_scroll_text_t fault_scroll;
    rm_scroll_text_t realtime_buff;
    char fault_text[128];
    uint8_t fault_index;
    int fault_dir;
    /*
     * Golden beginning_flag (.data initial value 1): while the factory
     * record is still pending the main page shows the "connect to the
     * server" prompt until the first main-page key press or until the
     * configuration table arrives.
     */
    int factory_beginning;
    int developer_enabled;
    int game_area;
    int game_tree_built;
    uint64_t now_ms;
    uint32_t refresh_ticks;

    /* ---- live data fed by ui_hmi.c -------------------------------- */
    float speed_a;
    float speed_b;
    uint8_t speed_kind;
    uint8_t speed_attr;
    int speed_valid;
    /* Golden menu_get_speed_info_handle(): one pair per source. */
    float speed_src_a[3]; /* 0 chassis 17 mm, 1 chassis 42 mm, 2 external 17 mm */
    float speed_src_b[3];
    uint8_t speed_src_valid[3];
    float angle;
    uint8_t angle_attr;
    int angle_valid;
    int calib_ack;
    int calib_ack_valid;
    int calib_pending; /* 0x1203 was sent from the Shooter page row 1 */
    int version_query_active;
    uint64_t version_query_end_ms;
    /* Same wall clock as rm_event_meta_t.pub_ts_us (P1 HMI row 10). */
    uint64_t version_query_start_us;
    float uwb_x;
    float uwb_y;
    uint8_t uwb_status;
    int uwb_valid;
    char buff_text[128];
    uint32_t buff_rev;
    int cap_valid;
    float cap_cap;
    float cap_cap_rated;
    float cap_voltage;
    float cap_voltage_rated;
    float cap_current;
    float cap_current_rated;
    float cap_time;
    float cap_charge_in;
    float cap_charge_out;
    int cap_fresh;
    uint64_t cap_last_ms;
    ext_mon_entry_t ext[PAGES_EXT_MAX];
    uint8_t ext_count;
    int ext_display_version; /* 1 = name mode, 0 = version-bytes mode */
    int ext_dirty;
    uint32_t version_by_id[PAGES_VERSION_MAX];
    uint8_t version_count;
    int version_query_sent;
    uint8_t version_filter_type;
    uint8_t version_app_module_type;

    /* ---- RFID / developer state ----------------------------------- */
    uint8_t rfid_fields[PAGES_RFID_FIELDS];
    uint8_t rfid_digit_target;

    /* ---- diagnostics ---------------------------------------------- */
    unsigned action_count;
    int last_action;
    int last_robot_id;
    int last_robot_type;
    char last_tip[64];
};

/* ------------------------------------------------------------------ */
/* Small helpers                                                       */
/* ------------------------------------------------------------------ */

static const char *pages_str(rm_ui_pages_t *pages, rm_ui_text_id_t id)
{
    return rm_ui_i18n_str(pages->i18n, id);
}

/* Deterministic clock: rm_hmi_step() feeds its timestamp here. */
static uint64_t pages_now(const rm_ui_pages_t *pages)
{
    return pages->now_ms;
}

void rm_ui_pages_set_now(rm_ui_pages_t *pages, uint64_t now_ms)
{
    if (pages != NULL) {
        pages->now_ms = now_ms;
    }
}

static void pages_send(rm_ui_pages_t *pages, uint8_t version,
                       uint16_t cmd, uint8_t robot_type, uint8_t module_type,
                       uint8_t module_attr, uint8_t retry,
                       uint16_t period_ms, uint8_t band, const void *payload,
                       size_t len);

static void pages_fire_rfid_done(rm_ui_pages_t *pages, page_ctx_t *ctx)
{
    ctx->rfid_done_pending = 0;
    ctx->rfid_tip_done_pending = 0;
    pages_send(pages, RM_PROTO_VERSION_V1, 0x1606u, 4u, 7u, 0x1fu, 1u, 0u,
               0u, NULL, 0u);
}

static void pages_fire_coredump_test(rm_ui_pages_t *pages, page_ctx_t *ctx)
{
    ctx->coredump_test_pending = 0;
    if (pages->cfg.coredump_test != NULL) {
        pages->cfg.coredump_test(pages->cfg.user);
    }
}

/*
 * Per-step page timer.
 *
 * Team/ICRA RFID writes have no tip: golden sleeps a fixed 500 ms between
 * 0x1605 and 0x1606, so a deadline is enough.  The developer RFID write
 * and the coredump Test row, however, are followed by a wait-key UiTips:
 * golden only reaches the trailing action once ui_tips_pause() returns,
 * i.e. after a key dismisses the tip or its timeout expires.  Those two
 * pending actions are fired by rm_ui_pages_tip_finished(); the deadline
 * checks below exist only as a fallback for page sets with no tip sink.
 */
static void pages_poll_wifi_connection(rm_ui_pages_t *pages);
static unsigned pages_sync_realtime_count(rm_ui_pages_t *pages);

void rm_ui_pages_tick(rm_ui_pages_t *pages, uint64_t now_ms)
{
    unsigned i;

    if (pages == NULL) {
        return;
    }
    pages->now_ms = now_ms;
    (void)pages_sync_realtime_count(pages);
    pages_poll_wifi_connection(pages);
    for (i = 0u; i < pages->ctx_count; i++) {
        page_ctx_t *ctx = pages->ctxs[i];

        if (ctx == NULL) {
            continue;
        }
        if (ctx->kind == PG_RFID_WRITE && ctx->rfid_done_pending &&
            now_ms >= ctx->rfid_done_ms) {
            pages_fire_rfid_done(pages, ctx);
        }
        if (pages->cfg.tips == NULL) {
            if (ctx->kind == PG_RFID_WRITE && ctx->rfid_tip_done_pending &&
                now_ms >= ctx->rfid_tip_done_ms) {
                pages_fire_rfid_done(pages, ctx);
            }
            if (ctx->kind == PG_COREDUMP && ctx->coredump_test_pending &&
                now_ms >= ctx->coredump_test_ms) {
                pages_fire_coredump_test(pages, ctx);
            }
        }
    }
}

/*
 * Modal UiTips completion hook (key dismissal or timeout).  golden
 * UiTips() blocks inside ui_tips_pause(); the statements following the
 * call run only after the tip has ended.  rm_hmi_step()/rm_hmi_inject_key()
 * invoke this immediately after a wait-key tip is dismissed.
 */
void rm_ui_pages_tip_finished(rm_ui_pages_t *pages)
{
    unsigned i;

    if (pages == NULL) {
        return;
    }
    if (pages->wifi_return_pending) {
        pages->wifi_return_pending = 0;
        if (rm_ui_nav_current(pages->nav) == &pages->wifi_scan_page->page) {
            (void)rm_ui_nav_key(pages->nav, RM_UI_KEY_ESC);
        }
    }
    for (i = 0u; i < pages->ctx_count; i++) {
        page_ctx_t *ctx = pages->ctxs[i];

        if (ctx == NULL) {
            continue;
        }
        if (ctx->kind == PG_RFID_WRITE && ctx->rfid_tip_done_pending) {
            pages_fire_rfid_done(pages, ctx);
        }
        if (ctx->kind == PG_COREDUMP && ctx->coredump_test_pending) {
            pages_fire_coredump_test(pages, ctx);
        }
    }
}

static rm_ui_list_page_t *list_alloc(rm_ui_pages_t *pages, const char *name)
{
    rm_ui_list_page_t *list;
    page_list_slot_t *slot;

    if (pages->slot_count >= PAGES_LIST_MAX) {
        return NULL;
    }
    list = (rm_ui_list_page_t *)calloc(1u, sizeof(*list));
    if (list == NULL) {
        return NULL;
    }
    if (rm_ui_list_init(list, name, pages->nav) != RM_OK) {
        free(list);
        return NULL;
    }
    slot = &pages->slots[pages->slot_count++];
    slot->list = list;
    return list;
}

static void list_destroy(rm_ui_pages_t *pages)
{
    unsigned i;

    for (i = 0u; i < pages->slot_count; i++) {
        free(pages->slots[i].list);
    }
    for (i = 0u; i < pages->ctx_count; i++) {
        free(pages->ctxs[i]);
    }
    pages->slot_count = 0u;
    pages->ctx_count = 0u;
}

static page_ctx_t *ctx_alloc(rm_ui_pages_t *pages, rm_ui_list_page_t *list,
                             page_kind_t kind, int arg)
{
    page_ctx_t *ctx;

    if (pages->ctx_count >= PAGES_CTX_MAX) {
        return NULL;
    }
    ctx = (page_ctx_t *)calloc(1u, sizeof(*ctx));
    if (ctx == NULL) {
        return NULL;
    }
    ctx->pages = pages;
    ctx->list = list;
    ctx->kind = kind;
    ctx->arg = arg;
    pages->ctxs[pages->ctx_count++] = ctx;
    return ctx;
}

static void list_sync_line(rm_ui_list_page_t *list, const char *label)
{
    unsigned index;

    if (list == NULL || list->count == 0u) {
        return;
    }
    index = list->count - 1u;
    if (index >= RM_UI_PAGE_MAX_CHILDREN) {
        return;
    }
    (void)snprintf(list->page.child_lines[index],
                   RM_UI_PAGE_LINE_NAME_MAX, "%s",
                   label != NULL ? label : "");
    if (list->page.child_count < list->count) {
        list->page.child_count = (uint8_t)(list->count >
                                                   RM_UI_PAGE_MAX_CHILDREN
                                               ? RM_UI_PAGE_MAX_CHILDREN
                                               : list->count);
    }
}

static void list_add_text(rm_ui_list_page_t *list, const char *text)
{
    (void)rm_ui_list_add(list, text, RM_UI_ITEM_TEXT, 0, 0, 0, 0);
    list_sync_line(list, text);
}

static void pages_add_labels(rm_ui_pages_t *pages, rm_ui_list_page_t *list,
                             const rm_ui_text_id_t *ids, unsigned count)
{
    unsigned i;

    for (i = 0u; i < count; i++) {
        list_add_text(list, pages_str(pages, ids[i]));
    }
}

static void list_add_checkbox(rm_ui_list_page_t *list, const char *text,
                              int checked)
{
    (void)rm_ui_list_add(list, text, RM_UI_ITEM_CHECKBOX, checked, 0, 1, 1);
    list_sync_line(list, text);
}

static void list_set_label(rm_ui_list_page_t *list, unsigned index,
                           const char *text)
{
    if (list != NULL && index < list->count) {
        (void)snprintf(list->items[index].label,
                       sizeof(list->items[index].label), "%s",
                       text != NULL ? text : "");
        if (index < RM_UI_PAGE_MAX_CHILDREN) {
            (void)snprintf(list->page.child_lines[index],
                           RM_UI_PAGE_LINE_NAME_MAX, "%s",
                           text != NULL ? text : "");
        }
    }
}

static void list_clear(rm_ui_list_page_t *list)
{
    if (list == NULL) {
        return;
    }
    list->count = 0u;
    list->page.line_count = 0u;
    list->page.child_count = 0u;
    memset(list->page.child_lines, 0, sizeof(list->page.child_lines));
}

static void list_keep_selection(rm_ui_list_page_t *list)
{
    if (list->count == 0u) {
        list->page.selected = 0u;
    } else if (list->page.selected == 0u) {
        list->page.selected = 1u;
    } else if (list->page.selected > list->count) {
        list->page.selected = list->count;
    }
}

static rm_err_t attach(rm_ui_pages_t *pages, rm_ui_page_t *child,
                       const char *parent_name, const char *line,
                       int long_press)
{
    return rm_ui_nav_register(pages->nav, child, parent_name, line,
                              long_press);
}

static rm_err_t attach_item(rm_ui_pages_t *pages, rm_ui_list_page_t *parent,
                            unsigned index, rm_ui_page_t *child,
                            int long_press)
{
    if (index >= parent->count) {
        return RM_ERR_PARAM;
    }
    return attach(pages, child, parent->page.name,
                  parent->items[index].label, long_press);
}

static void pages_tip(rm_ui_pages_t *pages, const char *text,
                      uint32_t duration_ms, int wait_key)
{
    if (pages == NULL || text == NULL) {
        return;
    }
    (void)snprintf(pages->last_tip, sizeof(pages->last_tip), "%s", text);
    if (pages->cfg.tips != NULL) {
        pages->cfg.tips(pages->cfg.tips_user, text, duration_ms, wait_key);
    }
}

static void pages_tip_id(rm_ui_pages_t *pages, rm_ui_text_id_t id,
                         uint32_t duration_ms, int wait_key)
{
    pages_tip(pages, pages_str(pages, id), duration_ms, wait_key);
}

static void pages_note_action(rm_ui_pages_t *pages, int action)
{
    pages->action_count++;
    pages->last_action = action;
}

static void pages_send(rm_ui_pages_t *pages, uint8_t version,
                       uint16_t cmd, uint8_t robot_type, uint8_t module_type,
                       uint8_t module_attr, uint8_t retry,
                       uint16_t period_ms, uint8_t band, const void *payload,
                       size_t len)
{
    rm_proto_sendcfg_t cfg;

    if (pages->cfg.engine == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.version = version;
    cfg.receiver_robot_type = robot_type;
    cfg.receiver_module_type = (uint8_t)(module_type & 0x07u);
    cfg.receiver_module_attr = (uint8_t)(module_attr & 0x1fu);
    cfg.retry = retry;
    cfg.period_ms = period_ms;
    cfg.band = band;
    cfg.crypto = 0u;
    if (version == RM_PROTO_VERSION_V0) {
        (void)rm_proto_send_v0(pages->cfg.engine, &cfg, cmd, payload, len);
    } else {
        (void)rm_proto_send(pages->cfg.engine, &cfg, cmd, payload, len);
    }
}

/* ------------------------------------------------------------------ */
/* Live domain snapshots                                               */
/* ------------------------------------------------------------------ */

static int pages_load_robot_health(rm_ui_pages_t *pages, int *cur_hp,
                                   int *max_hp)
{
    rm_robot_health_cfg_t health;

    memset(&health, 0, sizeof(health));
    if (pages->cfg.robot_cfg == NULL) {
        return 0;
    }
    rm_robot_cfg_get_health(pages->cfg.robot_cfg, &health);
    *cur_hp = (int)health.cur_hp;
    *max_hp = (int)health.max_hp;
    return 1;
}

static int pages_cur_max_hp(rm_ui_pages_t *pages)
{
    int cur_hp = 0;
    int max_hp = 0;

    if (pages->cfg.game_state != NULL) {
        return (int)rm_game_state_get_max_hp(pages->cfg.game_state);
    }
    (void)pages_load_robot_health(pages, &cur_hp, &max_hp);
    return max_hp;
}

static float pages_cur_speed(rm_ui_pages_t *pages, uint32_t idx)
{
    if (pages->cfg.power != NULL) {
        return rm_shooter_get_speed_threshold(pages->cfg.power, idx);
    }
    return 0.0f;
}

static uint16_t pages_cur_heat(rm_ui_pages_t *pages, uint32_t idx)
{
    if (pages->cfg.power != NULL) {
        return rm_shooter_get_heat_threshold(pages->cfg.power, idx);
    }
    return 0u;
}

/* ------------------------------------------------------------------ */
/* Main page                                                           */
/* ------------------------------------------------------------------ */

static void pages_main_short_enter(rm_ui_page_t *page, rm_ui_action_t action,
                                   void *user)
{
    rm_ui_pages_t *pages = (rm_ui_pages_t *)user;
    rm_ui_page_t *target = NULL;

    RM_UNUSED(action);
    if (page != NULL && page->selected >= 1u &&
        page->selected <= page->child_count &&
        page->child_short[page->selected - 1u] != NULL) {
        target = page->child_short[page->selected - 1u];
    }
    if (target != NULL) {
        (void)rm_ui_nav_set_current(pages->nav, target);
    }
}

static void pages_main_long_enter(rm_ui_page_t *page, rm_ui_action_t action,
                                  void *user)
{
    rm_ui_pages_t *pages = (rm_ui_pages_t *)user;
    rm_ui_page_t *target = NULL;

    RM_UNUSED(action);
    if (page != NULL && page->selected >= 1u &&
        page->selected <= page->child_count &&
        page->child_long_pages[page->selected - 1u] != NULL) {
        target = page->child_long_pages[page->selected - 1u];
    }
    if (target != NULL) {
        (void)rm_ui_nav_set_current(pages->nav, target);
    }
}

/*
 * Golden FUN_00417828() shows the factory tip while
 * g_sysparam_factory_pending == 1 and beginning_flag != 0.  Any main-page
 * up/down/esc press consumes beginning_flag exactly once
 * (FUN_00416400, FUN_0041646c, FUN_00417ecc); the configuration table
 * commit (factory_pending = 2) clears the tip condition permanently.
 */
static int pages_main_factory_pending(rm_ui_pages_t *pages)
{
    return pages != NULL && pages->factory_beginning != 0 &&
           pages->cfg.sysparam != NULL &&
           rm_sysparam_factory_pending(pages->cfg.sysparam) == 1u;
}

static int pages_main_factory_consume(rm_ui_pages_t *pages)
{
    if (!pages_main_factory_pending(pages)) {
        return 0;
    }
    pages->factory_beginning = 0;
    return 1;
}

/*
 * FUN_00416400 / FUN_0041646c: the main-page up/down keys scroll the
 * 33-slot module fault window.  While the factory tip is shown the first
 * press is consumed by beginning_flag and the scroller does not move.
 */
static void pages_main_scroll(rm_ui_pages_t *pages, int delta)
{
    int index;

    index = (int)pages->fault_index + delta;
    if (index >= (int)RM_MODULE_COUNT) {
        index = 0;
    }
    if (index < 0) {
        index = (int)RM_MODULE_COUNT - 1;
    }
    pages->fault_index = (uint8_t)index;
    pages->fault_dir = delta < 0 ? 0xff : 0;
}

static void pages_main_up(rm_ui_page_t *page, rm_ui_action_t action,
                          void *user)
{
    rm_ui_pages_t *pages = (rm_ui_pages_t *)user;

    RM_UNUSED(action);
    if (pages_main_factory_consume(pages)) {
        return;
    }
    pages_main_scroll(pages, -1);
    rm_ui_page_set_event(page, 1u);
}

static void pages_main_down(rm_ui_page_t *page, rm_ui_action_t action,
                            void *user)
{
    rm_ui_pages_t *pages = (rm_ui_pages_t *)user;

    RM_UNUSED(action);
    if (pages_main_factory_consume(pages)) {
        return;
    }
    pages_main_scroll(pages, 1);
    rm_ui_page_set_event(page, 1u);
}

/* FUN_00417ecc: a short ESC press only dismisses the factory tip. */
static void pages_main_short_esc(rm_ui_page_t *page, rm_ui_action_t action,
                                 void *user)
{
    RM_UNUSED(page);
    RM_UNUSED(action);
    (void)pages_main_factory_consume((rm_ui_pages_t *)user);
}

static const rm_ui_page_ops_t k_main_ops = {
    rm_ui_pages_draw_main, pages_main_short_enter, pages_main_short_esc,
    pages_main_up, pages_main_down, pages_main_long_enter, NULL,
    pages_main_up, pages_main_down
};

/*
 * Golden oled_show_text(): byte-wrap the string into width/6 columns,
 * vertically centre the block with a 12-pixel glyph plus line_gap and
 * draw every ASCII/GB2312 glyph at x_start + byte_index * 6.  This is the
 * exact renderer used by FUN_00417828() for MAIN_FACTORY_TIP:
 *   oled_show_text(0, 0, 0x80, 0x40, 2, MAIN_FACTORY_TIP)
 */
static void pages_show_wrapped_text(rm_canvas_t *canvas, int x_start,
                                    int width, int height, int line_gap,
                                    const char *text)
{
    size_t length;
    unsigned chars_per_line;
    unsigned line_count;
    int y_pos;
    unsigned line;

    if (canvas == NULL || text == NULL) {
        return;
    }
    length = strlen(text) & 0xffu;
    chars_per_line = (unsigned)(width & 0xff) / 6u;
    if (chars_per_line == 0u) {
        return;
    }
    line_count = (unsigned)(length / chars_per_line);
    if ((length % chars_per_line) != 0u) {
        line_count++;
    }
    if (line_count == 0u) {
        return;
    }
    if (line_count == 1u) {
        x_start += ((width & 0xff) - (int)length * 6) / 2;
    }
    y_pos = ((height & 0xff) +
             (int)(line_count - 1u) * (-12 - line_gap) - 12) / 2;
    for (line = 0u; line < line_count; line++) {
        const char *segment = text + (size_t)line * chars_per_line;
        unsigned limit = (unsigned)strlen(segment);
        unsigned idx = 0u;
        int y = y_pos + (int)line * (12 + line_gap);

        if (limit > chars_per_line) {
            limit = chars_per_line;
        }
        while (idx < limit) {
            uint8_t ch = (uint8_t)segment[idx];

            if (ch >= 0x20u && ch <= 0x7eu) {
                (void)rm_canvas_char(canvas, x_start + (int)(idx * 6u), y,
                                     ch, RM_UI_FONT_6X12, 0);
                idx++;
            } else if (segment[idx + 1u] != '\0') {
                (void)rm_canvas_gb_char(canvas, x_start + (int)(idx * 6u),
                                        y, ch, (uint8_t)segment[idx + 1u],
                                        0);
                idx += 2u;
            } else {
                break;
            }
        }
    }
}

static void pages_draw_home_status(rm_ui_pages_t *pages, rm_canvas_t *canvas)
{
    static const rm_ui_text_id_t usb[] = {
        RM_UI_TEXT_API_USB_DOWN, RM_UI_TEXT_API_USB_NO_IP, RM_UI_TEXT_API_USB_UP
    };
    static const rm_ui_text_id_t api[] = {
        RM_UI_TEXT_API_WAIT, RM_UI_TEXT_API_START, RM_UI_TEXT_API_ON, RM_UI_TEXT_API_ERR
    };
    rm_api_status_t status;
    char line[24];

    if (pages->cfg.api_status == NULL) {
        return;
    }
    status = pages->cfg.api_status(pages->cfg.user);
    (void)snprintf(line, sizeof(line), "USB:%s API:%s",
                   pages_str(pages, usb[status.usb]),
                   pages_str(pages, status.enabled || status.error[0] != '\0'
                             ? api[status.service] : RM_UI_TEXT_API_OFF));
    (void)rm_canvas_gb_line(canvas, 2, 0, line, 0, RM_UI_WIDTH - 1);
}

static void pages_draw_logo(rm_canvas_t *canvas, int center_x, int center_y, int scale)
{
    static const char wordmark[][24] = {
        "#...# .#### .###. .###.",
        "##.## #.... #...# #...#",
        "#.#.# #.... #...# #...#",
        "#...# #.... #..## ....#",
        "#...# #.... ##..# ..#..",
        "#...# #.... #...# .#...",
        "#...# .#### .###. #####",
    };
    const int left = (2 * center_x - ((int)sizeof(wordmark[0]) - 1) * scale) / 2;
    const int top = (2 * center_y - (int)RM_ARRAY_SIZE(wordmark) * scale) / 2;
    unsigned row;

    for (row = 0u; row < RM_ARRAY_SIZE(wordmark); row++) {
        unsigned col;
        int y = top + (int)row * scale;

        for (col = 0u; col < sizeof(wordmark[row]) - 1u; col++) {
            if (wordmark[row][col] == '#') {
                int x = left + (int)col * scale;

                rm_canvas_fill_rect(canvas, x, y, x + scale - 1, y + scale - 1, 1);
            }
        }
    }
}

static void pages_draw_faults(rm_ui_pages_t *pages, rm_canvas_t *canvas,
                              unsigned count, uint64_t offline_mask, uint64_t fault_mask)
{
    const uint64_t affected = offline_mask | fault_mask;
    const unsigned step = pages->fault_dir == 0 ? 1u : RM_MODULE_COUNT - 1u;
    unsigned idx = pages->fault_index;
    unsigned scanned;
    const char *module_name;
    uint8_t code;
    char line[24];

    pages_draw_logo(canvas, 31, 29, 2);
    (void)snprintf(line, sizeof(line), pages_str(pages, count == 1u
                   ? RM_UI_TEXT_MAIN_SINGLE_MODULE : RM_UI_TEXT_MAIN_MULTI_MODULE), count);
    (void)rm_canvas_gb_line(canvas, 56, 16, line, 0, RM_UI_WIDTH - 1);
    (void)rm_canvas_gb_line(canvas, 56, 30, pages_str(pages, RM_UI_TEXT_MAIN_MODULE_FAULT),
                            0, RM_UI_WIDTH - 1);

    /* Keep the selected module on redraw so its detail has time to scroll. */
    for (scanned = 0u; scanned < RM_MODULE_COUNT; scanned++) {
        if (((affected >> idx) & 1u) != 0u) {
            break;
        }
        idx = (idx + step) % RM_MODULE_COUNT;
    }
    if (scanned == RM_MODULE_COUNT) {
        return;
    }
    pages->fault_index = (uint8_t)idx;
    module_name = rm_module_name_str(idx);
    code = rm_errno_db_get(pages->cfg.errno_db, idx);
    if (code == RM_ERRNO_OFFLINE || ((offline_mask >> idx) & 1u) != 0u) {
        (void)snprintf(pages->fault_text, sizeof(pages->fault_text),
                       pages_str(pages, RM_UI_TEXT_MAIN_MODULE_OFFLINE), module_name);
    } else {
        const char *status = rm_errno_db_get_str(pages->cfg.errno_db, code);

        (void)snprintf(pages->fault_text, sizeof(pages->fault_text),
                       pages_str(pages, RM_UI_TEXT_MAIN_MODULE_FAULT_FMT),
                       module_name, (int)code, status);
    }
    if (pages->fault_scroll.active &&
        strcmp(pages->fault_scroll.text, pages->fault_text) == 0) {
        (void)rm_scroll_text_refresh(&pages->fault_scroll, canvas, pages->now_ms);
    } else {
        rm_scroll_text_set(&pages->fault_scroll, canvas, 0, 52, RM_UI_WIDTH,
                           2, 100, "%s", pages->fault_text);
        pages->fault_scroll.last_ms = pages->now_ms;
    }
}

void rm_ui_pages_draw_main(rm_ui_page_t *page, rm_canvas_t *canvas,
                           void *user)
{
    rm_ui_pages_t *pages = (rm_ui_pages_t *)user;
    uint8_t offline_count = 0u;
    uint64_t offline_mask = 0u;
    uint8_t fault_info[16];
    unsigned count;

    if (pages == NULL || canvas == NULL) {
        return;
    }
    rm_canvas_clear(canvas, 0);

    /*
     * FUN_00417828() renders only MAIN_FACTORY_TIP while the controller
     * needs its configuration table and beginning_flag is still set.
     */
    if (pages_main_factory_pending(pages)) {
        pages_show_wrapped_text(canvas, 0, RM_UI_WIDTH, RM_UI_HEIGHT, 2,
                                pages_str(pages, RM_UI_TEXT_MAIN_FACTORY_TIP));
        return;
    }

    rm_game_state_module_get_real_offline(pages->cfg.game_state,
                                          &offline_count, &offline_mask);
    rm_errno_db_fault_inuse_get(pages->cfg.errno_db, fault_info);
    count = (unsigned)fault_info[0] + offline_count;
    pages_draw_home_status(pages, canvas);
    if (count == 0u) {
        rm_scroll_text_clear(&pages->fault_scroll);
        pages_draw_logo(canvas, RM_UI_WIDTH / 2, (RM_UI_HEIGHT + 12) / 2, 3);
    } else {
        uint64_t fault_mask = ((uint64_t)rm_get_be32(fault_info + 8u) << 32) |
                              rm_get_be32(fault_info + 12u);

        pages_draw_faults(pages, canvas, count, offline_mask, fault_mask);
    }
    rm_ui_page_clean_event(page, 3u);
}

static const uint8_t k_robot_type_map[12] = {
    1u, 2u, 3u, 4u, 5u, 6u, 7u, 0x80u, 8u, 0x41u, 0x42u, 0x43u
};

/* ------------------------------------------------------------------ */
/* Real-time data                                                     */
/* ------------------------------------------------------------------ */

static unsigned pages_sync_realtime_count(rm_ui_pages_t *pages)
{
    rm_sysparam_t *sp = pages->cfg.sysparam;
    uint8_t type = sp != NULL ? rm_sysparam_get_robot_type(sp) : 0u;
    int extended = sp != NULL && (rm_sysparam_get_fun_mask(sp) & 8u) != 0u &&
                   ((type >= 1u && type <= 3u) || type == 5u);
    uint8_t count = extended ? 4u : 3u;

    /* The original fourth screen follows get_ext_speed_mon_en(). */
    pages->real_time_page.child_count = count;
    pages->real_time_page.line_count = count;
    if (pages->real_time_page.selected > count) {
        pages->real_time_page.selected = 1u;
    }
    return count;
}

static void pages_realtime_move(rm_ui_page_t *page, rm_ui_action_t action,
                                void *user)
{
    rm_ui_pages_t *pages = (rm_ui_pages_t *)user;
    unsigned count = pages_sync_realtime_count(pages);

    if (action == RM_UI_ACT_SHORT_UP || action == RM_UI_ACT_LONG_UP) {
        page->selected = (uint8_t)(page->selected <= 1u || page->selected > count
                                       ? count : page->selected - 1u);
    } else {
        page->selected = (uint8_t)(page->selected >= count
                                       ? 1u : page->selected + 1u);
    }
    page->flags |= 1u;
}

static void pages_realtime_enter(rm_ui_page_t *page, rm_ui_action_t action,
                                 void *user)
{
    RM_UNUSED(action);
    RM_UNUSED(user);
    rm_ui_page_set_event(page, 1u);
}

static void realtime_line(rm_canvas_t *canvas, int y, const char *fmt, ...)
{
    char text[128];
    va_list args;

    va_start(args, fmt);
    (void)vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    (void)rm_canvas_gb_line(canvas, 2, y, text, 0, RM_UI_WIDTH - 1);
}

static const char *realtime_robot_type(rm_ui_pages_t *pages, uint8_t type)
{
    unsigned i;

    for (i = 0u; i < RM_ARRAY_SIZE(k_robot_type_map); i++) {
        if (type == k_robot_type_map[i]) {
            const char *name = pages_str(pages, k_robot_type_names[i]);

            return strncmp(name, "Robot  ", 7u) == 0 ? name + 7 : name;
        }
    }
    return "--";
}

static void realtime_speed(rm_ui_pages_t *pages, rm_canvas_t *canvas,
                           unsigned source, int y, int compact)
{
    int zh = rm_ui_i18n_lang(pages->i18n) == RM_UI_LANG_ZH;
    const char *speed_label = zh ? "\xcb\xd9\xb6\xc8" : "Speed";
    const char *heat_label = zh ? "\xc8\xc8\xc1\xbf" : "Heat";
    const char *rate_label = zh ? "\xc6\xb5\xc2\xca" : "Rate";
    float limit = pages_cur_speed(pages, source);
    float heat = rm_game_state_get_shoot_heat(pages->cfg.game_state, source);
    float heat_limit = rm_game_state_get_shoot_heat_threshold(pages->cfg.game_state, source);
    int valid = pages->speed_src_valid[source];
    if (compact && valid) {
        realtime_line(canvas, y, "%s %.1f/%.0f %.1fHz", speed_label,
                      (double)pages->speed_src_a[source], (double)limit,
                      (double)pages->speed_src_b[source]);
    } else if (valid) {
        realtime_line(canvas, y, "%s %.1f/%.0f m/s", speed_label,
                      (double)pages->speed_src_a[source], (double)limit);
        realtime_line(canvas, y + 24, "%s %.1f Hz", rate_label,
                      (double)pages->speed_src_b[source]);
    } else {
        realtime_line(canvas, y, "%s --/%.0f", speed_label, (double)limit);
        if (!compact) {
            realtime_line(canvas, y + 24, "%s --", rate_label);
        }
    }
    if (!compact) {
        realtime_line(canvas, y + 12, "%s %.0f/%.0f", heat_label,
                      (double)heat, (double)heat_limit);
    }
}

static void realtime_robot(rm_ui_pages_t *pages, rm_canvas_t *canvas)
{
    rm_sysparam_t *sp = pages->cfg.sysparam;
    const char *type = realtime_robot_type(pages, sp != NULL ? rm_sysparam_get_robot_type(sp) : 0u);
    unsigned id = sp != NULL ? rm_sysparam_get_robot_id(sp) : 0u;
    uint8_t color = rm_sysparam_get_robot_color(sp);
    const char *team = color == 1u ? pages_str(pages, RM_UI_TEXT_ROBOT_RED) :
                       color == 2u ? pages_str(pages, RM_UI_TEXT_ROBOT_BLUE) : "";
    char identity[48];
    int32_t hp = 0;
    int32_t max_hp = 0;
    rm_api_status_t status = pages->cfg.api_status != NULL
                                ? pages->cfg.api_status(pages->cfg.user)
                                : (rm_api_status_t){0};

    if (snprintf(identity, sizeof(identity), "%s%s#%u %s", team,
                 team[0] != '\0' ? " " : "", id, type) > (RM_UI_WIDTH - 2) / 6) {
        (void)snprintf(identity, sizeof(identity), "%c#%u %s", color == 2u ? 'B' : 'R', id, type);
    }
    if (pages->cfg.game_state != NULL) {
        rm_game_state_get_hp(pages->cfg.game_state, &hp, &max_hp);
    }
    if (status.enabled) {
        const char *ip = status.usb == RM_API_USB_UP ? RM_CFG_API_USB_ADDR : "--";
        float heat = rm_game_state_get_shoot_heat(pages->cfg.game_state, 0u);
        float heat_limit = rm_game_state_get_shoot_heat_threshold(pages->cfg.game_state, 0u);
        char health[32];
        char combined[64];

        (void)snprintf(health, sizeof(health), "HP%ld/%ld", (long)hp, (long)max_hp);
        if (snprintf(combined, sizeof(combined), "%s H%.0f/%.0f", health,
                     (double)heat, (double)heat_limit) <= (RM_UI_WIDTH - 2) / 6) {
            realtime_line(canvas, 0, "IP %s", ip);
            realtime_line(canvas, 12, "HTTP %u / WS %u", RM_CFG_HTTP_API_PORT, RM_CFG_WS_API_PORT);
            realtime_line(canvas, 24, "%s", identity);
            realtime_speed(pages, canvas, 0u, 36, 1);
            realtime_line(canvas, 48, "%s", combined);
        } else {
            realtime_line(canvas, 0, "%s:%u", ip, RM_CFG_HTTP_API_PORT);
            realtime_line(canvas, 12, "%s", identity);
            realtime_speed(pages, canvas, 0u, 24, 1);
            realtime_line(canvas, 36, "%s WS %u", health, RM_CFG_WS_API_PORT);
            realtime_line(canvas, 48, "H%.0f/%.0f", (double)heat, (double)heat_limit);
        }
    } else {
        realtime_line(canvas, 0, "%s", identity);
        realtime_speed(pages, canvas, 0u, 12, 0);
        realtime_line(canvas, 48, "HP %ld/%ld", (long)hp, (long)max_hp);
    }
}

static void realtime_location(rm_ui_pages_t *pages, rm_canvas_t *canvas)
{
    uint32_t version = pages->cfg.sysparam != NULL
                           ? rm_sysparam_get_app_version(pages->cfg.sysparam) : 0u;

    if (pages->uwb_valid) {
        realtime_line(canvas, 0, "UWB %.1f,%.1f S%u", (double)pages->uwb_x,
                      (double)pages->uwb_y, (unsigned)pages->uwb_status);
    } else {
        realtime_line(canvas, 0, "UWB --");
    }
    realtime_speed(pages, canvas, 1u, 12, 0);
    if (pages->cfg.camera != NULL) {
        realtime_line(canvas, 48, "CH %u/%u Ver:%u.%u",
                      (unsigned)rm_camera_get_cur_channel(pages->cfg.camera),
                      (unsigned)rm_camera_get_setted_channel(pages->cfg.camera),
                      (unsigned)(version >> 24), (unsigned)((version >> 16) & 0xffu));
    } else {
        realtime_line(canvas, 48, "CH -- Ver:%u.%u", (unsigned)(version >> 24),
                      (unsigned)((version >> 16) & 0xffu));
    }
}

static void realtime_power_network(rm_ui_pages_t *pages, rm_canvas_t *canvas)
{
    rm_power_shooter_t *power = pages->cfg.power;
    int zh = rm_ui_i18n_lang(pages->i18n) == RM_UI_LANG_ZH;
    const char *power_label = zh ? "\xb9\xa6\xc2\xca" : "Power";
    const char *buffer_label = zh ? "\xbb\xba\xb3\xe5" : "Buffer";
    const char *angle_label = zh ? "\xbd\xc7\xb6\xc8" : "Angle";
    const char *buff = pages->buff_text[0] != '\0' ? pages->buff_text : "--";
    uint8_t ip[4];
    char line[128];

    if (power != NULL) {
        realtime_line(canvas, 0, "%s %.1f/%dW", power_label,
                      (double)rm_power_get_power(power), rm_power_get_threshold(power));
        realtime_line(canvas, 12, "%s %.1fJ", buffer_label,
                      (double)rm_power_get_powerbuffer(power));
    } else {
        realtime_line(canvas, 0, "%s --", power_label);
        realtime_line(canvas, 12, "%s --", buffer_label);
    }
    if (pages->cfg.wifi_get_ip != NULL && pages->cfg.wifi_get_ip(pages->cfg.user, ip) == 0 &&
        (ip[0] | ip[1] | ip[2] | ip[3]) != 0u) {
        realtime_line(canvas, 24, "WiFi %u.%u.%u.%u", ip[0], ip[1], ip[2], ip[3]);
    } else {
        realtime_line(canvas, 24, "WiFi --");
    }
    if (pages->angle_valid) {
        realtime_line(canvas, 36, "%s %.2f", angle_label, (double)pages->angle);
    } else {
        realtime_line(canvas, 36, "%s --", angle_label);
    }
    (void)snprintf(line, sizeof(line), "%s: %.120s", zh ? "\xd4\xf6\xd2\xe6" : "Buff", buff);
    if (!pages->realtime_buff.active || strcmp(pages->realtime_buff.text, line) != 0) {
        rm_canvas_fill_rect(canvas, 0, 48, RM_UI_WIDTH - 1, RM_UI_HEIGHT - 1, 0);
        rm_scroll_text_set(&pages->realtime_buff, canvas, 2, 48,
                           RM_UI_WIDTH - 2, 0, 30, "%s", line);
    } else {
        (void)rm_scroll_text_refresh(&pages->realtime_buff, canvas, pages_now(pages));
    }
}

static void pages_draw_realtime(rm_ui_page_t *page, rm_canvas_t *canvas,
                                void *user)
{
    rm_ui_pages_t *pages = (rm_ui_pages_t *)user;
    (void)pages_sync_realtime_count(pages);
    if (page->selected == 0u) {
        page->selected = 1u;
    }
    if (page->selected == 3u) {
        if (rm_ui_page_get_event(page, 0x10u) != 0u) {
            rm_scroll_text_clear(&pages->realtime_buff);
        }
        rm_canvas_fill_rect(canvas, 0, 0, RM_UI_WIDTH - 1, 47, 0);
        realtime_power_network(pages, canvas);
    } else {
        rm_canvas_clear(canvas, 0);
        rm_scroll_text_clear(&pages->realtime_buff);
        if (page->selected == 1u) {
            realtime_robot(pages, canvas);
        } else if (page->selected == 2u) {
            realtime_location(pages, canvas);
        } else {
            int zh = rm_ui_i18n_lang(pages->i18n) == RM_UI_LANG_ZH;

            realtime_line(canvas, 0, "%s", zh ? "\xc0\xa9\xd5\xb9\xb2\xe2\xcb\xd9" : "External speed");
            realtime_speed(pages, canvas, 2u, 12, 0);
        }
    }
    rm_ui_page_clean_event(page, 0x10u);
}

static const rm_ui_page_ops_t k_realtime_ops = {
    .draw = pages_draw_realtime,
    .short_enter = pages_realtime_enter,
    .short_up = pages_realtime_move,
    .short_down = pages_realtime_move,
    .long_up = pages_realtime_move,
    .long_down = pages_realtime_move,
};

/* ------------------------------------------------------------------ */
/* Robot ID / robot type                                               */
/* ------------------------------------------------------------------ */

static void pages_identity_finish(rm_ui_pages_t *pages)
{
    if (pages->cfg.wifi_connect_type != NULL) {
        pages->cfg.wifi_connect_type(pages->cfg.user, 0u);
    }
    if (pages->cfg.sync_identity != NULL) {
        pages->cfg.sync_identity(pages->cfg.user);
    }
    if (pages->cfg.restart != NULL) {
        pages->cfg.restart(pages->cfg.user);
    }
}

static void pages_apply_robot_id(rm_ui_pages_t *pages, page_kind_t kind,
                                 unsigned line)
{
    uint8_t robot_id;

    if (pages->cfg.sysparam == NULL) {
        return;
    }
    switch (kind) {
    case PG_ROBOT_ID_RED:
        robot_id = (uint8_t)line;
        break;
    case PG_ROBOT_ID_BLUE:
        robot_id = (uint8_t)(line + 100u);
        break;
    case PG_ROBOT_ID_NEUTRAL:
        robot_id = (uint8_t)(line - 0x38u);
        break;
    default:
        return;
    }
    pages_note_action(pages, UI_PAGE_ROBOT_ID + (int)kind);
    pages_tip_id(pages, RM_UI_TEXT_TIPS_REBOOT, 1u, 0);
    rm_sysparam_set_robot_id(pages->cfg.sysparam, robot_id);
    (void)rm_sysparam_save(pages->cfg.sysparam);
    pages->last_robot_id = rm_sysparam_get_robot_id(pages->cfg.sysparam);
    pages->last_robot_type = rm_sysparam_get_robot_type(pages->cfg.sysparam);
    pages_identity_finish(pages);
}

static void pages_apply_robot_type(rm_ui_pages_t *pages, unsigned line)
{
    uint8_t robot_type;

    if (pages->cfg.sysparam == NULL || line < 1u || line > 12u) {
        return;
    }
    robot_type = k_robot_type_map[line - 1u];
    pages_note_action(pages, UI_PAGE_ROBOT_TYPE);
    pages_tip_id(pages, RM_UI_TEXT_TIPS_REBOOT, 1u, 0);
    if (robot_type != 1u && robot_type != 2u && robot_type != 3u) {
        uint32_t mask = rm_sysparam_get_fun_mask(pages->cfg.sysparam);

        rm_sysparam_set_fun_mask(pages->cfg.sysparam, mask & 0xfffffff7u);
    }
    rm_sysparam_set_robot_type(pages->cfg.sysparam, robot_type);
    (void)rm_sysparam_save(pages->cfg.sysparam);
    /*
     * Golden ui_page_robot_type_setup_cb(): only fun-mask reset, sysparam
     * robot type, Wi-Fi disconnect and exit.  There is no RobotCfgTab
     * load/save and no camera update on this page.
     */
    pages->last_robot_type = robot_type;
    pages->last_robot_id = rm_sysparam_get_robot_id(pages->cfg.sysparam);
    pages_identity_finish(pages);
}

/* ------------------------------------------------------------------ */
/* Armor / shooter                                                     */
/* ------------------------------------------------------------------ */

static void pages_armor_action(rm_ui_pages_t *pages, unsigned line)
{
    uint8_t payload;
    unsigned module;

    if (line < 1u || line > 11u) {
        return;
    }
    if (line == 1u && pages->cfg.errno_db != NULL &&
        (rm_errno_db_fault_mask(pages->cfg.errno_db) & 0x7feu) != 0u) {
        for (module = 1u; module <= 10u; module++) {
            if (rm_errno_db_get(pages->cfg.errno_db, module) == 0x52u) {
                break;
            }
        }
        if (module > 10u) {
            pages_tip_id(pages, RM_UI_TEXT_TIPS_ARMOR_CONFLICT, 2000u, 1);
            return;
        }
    }
    pages_note_action(pages, UI_PAGE_ARMOR);
    payload = (uint8_t)(line == 1u ? 0xffu : line - 2u);
    pages_send(pages, RM_PROTO_VERSION_V1, 0x1005u, 2u, 7u, 0x1fu, 1u,
               0u, 0u, &payload, 1u);
    if (pages->cfg.armor != NULL) {
        rm_armon_set_autoid_state(pages->cfg.armor, RM_ARMOR_AUTOID_RETRY);
    }
    pages_tip_id(pages, RM_UI_TEXT_TIPS_ARMOR_ID_RESET,
                 line == 1u ? 5000u : 2000u, 1);
}

static void pages_shooter_action(rm_ui_pages_t *pages, unsigned line,
                                 rm_ui_action_t action)
{
    uint8_t payload = 0u;

    /*
     * Golden ui_page_shooter_setup_cb() reacts on short Enter only.
     */
    if (action != RM_UI_ACT_SHORT_ENTER) {
        return;
    }
    pages_note_action(pages, UI_PAGE_SHOOTER + (int)line);
    /*
     * Golden ui_page_shooter_setup_cb(): row 1 starts the IMU calibration
     * (0x1203, one-byte zero payload) and row 2 cancels it (0x1206,
     * payload 0xff).  Both use receiver 3/7/0x1f, retry 2 and a 500 ms
     * interval.  Rows 1/2 never touch the heat thresholds.
     */
    switch (line) {
    case 1u:
        pages_send(pages, RM_PROTO_VERSION_V1, 0x1203u, 3u, 7u, 0x1fu, 2u,
                   500u, 1u, &payload, 1u);
        pages->calib_pending = 1;
        pages_tip_id(pages, RM_UI_TEXT_TIPS_COMPASS_CALIBRATING, 5000u, 1);
        break;
    case 2u:
        payload = 0xffu;
        pages_send(pages, RM_PROTO_VERSION_V1, 0x1206u, 3u, 7u, 0x1fu, 2u,
                   500u, 1u, &payload, 1u);
        pages->calib_pending = 0;
        pages_tip_id(pages, RM_UI_TEXT_TIPS_SPEED_MON_RESET, 7000u, 0);
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Capacitance measure                                                 */
/* ------------------------------------------------------------------ */

static void pages_cap_action(rm_ui_pages_t *pages, unsigned line)
{
    uint8_t payload[8];

    pages_note_action(pages, UI_PAGE_CAP + (int)line);
    if (line == 1u) {
        rm_put_be32(payload, 0x78000000u);
        rm_put_be32(payload + 4u, 0xc8000000u);
        pages_send(pages, RM_PROTO_VERSION_V0, 0x1a03u, 0x10u, 0u, 0u, 1u,
                   0u, 0u, payload, sizeof(payload));
        if (pages->cap_info_page != NULL) {
            (void)rm_ui_nav_set_current(pages->nav,
                                        &pages->cap_info_page->page);
        }
    } else if (line == 2u) {
        pages_send(pages, RM_PROTO_VERSION_V0, 0x1a05u, 0x10u, 0u, 0u, 1u,
                   0u, 0u, NULL, 0u);
        if (pages->cap_info_page != NULL) {
            (void)rm_ui_nav_set_current(pages->nav,
                                        &pages->cap_info_page->page);
        }
    }
}

/* ------------------------------------------------------------------ */
/* Game setup                                                          */
/* ------------------------------------------------------------------ */

static const char *pages_game_opt_prefix(int opt)
{
    switch (opt) {
    case 0:
        return "MaxHP";
    case 1:
        return "MaxPower";
    case 2:
        return "MaxSpeed0";
    case 3:
        return "MaxSpeed1";
    case 4:
        return "MaxHeat0";
    case 5:
        return "MaxHeat1";
    default:
        return "Value";
    }
}

static void pages_game_apply(rm_ui_pages_t *pages, int opt, unsigned index)
{
    rm_robot_cfg_t *rc = pages->cfg.robot_cfg;
    rm_power_shooter_t *ps = pages->cfg.power;
    rm_game_state_t *gs = pages->cfg.game_state;
    unsigned count = 0u;

    switch (opt) {
    case 0:
        count = RM_ARRAY_SIZE(k_max_hp_values);
        break;
    case 1:
        count = RM_ARRAY_SIZE(k_max_power_values);
        break;
    case 2:
        count = RM_ARRAY_SIZE(k_speed17_values);
        break;
    case 3:
        count = RM_ARRAY_SIZE(k_speed42_values);
        break;
    case 4:
        count = RM_ARRAY_SIZE(k_heat17_values);
        break;
    case 5:
        count = RM_ARRAY_SIZE(k_heat42_values);
        break;
    default:
        return;
    }
    if (index >= count) {
        return;
    }
    pages_note_action(pages, UI_PAGE_GAME + opt);
    /*
     * Golden max-* callbacks apply the selected table entry verbatim,
     * including the trailing -1 "Unlimit" sentinel: max HP only updates
     * the live game state, max power additionally persists the power
     * limit, and the speed/heat rows only poke the shooter/game state.
     */
    switch (opt) {
    case 0:
        if (gs != NULL) {
            /*
             * P0-2: game state HP is a signed 32-bit value; the -1
             * "Unlimit" sentinel must survive verbatim (100..600 and -1),
             * never be truncated through uint16_t to 65535.
             */
            (void)rm_game_state_set_cur_hp(gs, k_max_hp_values[index]);
            (void)rm_game_state_set_max_hp(gs, k_max_hp_values[index]);
        }
        break;
    case 1: {
        int16_t threshold = k_max_power_values[index];

        if (ps != NULL) {
            rm_power_set_threshold(ps, threshold);
        }
        if (rc != NULL) {
            rm_robot_power_cfg_t power;

            /*
             * Golden ui_page_max_power_cb() updates the in-memory
             * RobotCfgTab power-limit field only; persistence happens on
             * the normal save path, never as an immediate disk write.
             */
            memset(&power, 0, sizeof(power));
            rm_robot_cfg_get_power_limit(rc, &power);
            power.threshold = (uint16_t)threshold;
            rm_robot_cfg_set_power_limit(rc, &power);
        }
        break;
    }
    case 2:
        if (ps != NULL) {
            rm_shooter_set_speed_threshold(ps, 0u,
                                           (float)k_speed17_values[index]);
        }
        break;
    case 3:
        if (ps != NULL) {
            rm_shooter_set_speed_threshold(ps, 1u,
                                           k_speed42_values[index]);
        }
        break;
    case 4:
        if (ps != NULL) {
            rm_shooter_set_heat_threshold(
                ps, 0u, (uint16_t)k_heat17_values[index]);
        }
        if (gs != NULL) {
            rm_game_state_set_shoot_heat_threshold(
                gs, 0u, (float)k_heat17_values[index]);
        }
        break;
    case 5:
        if (ps != NULL) {
            rm_shooter_set_heat_threshold(
                ps, 1u, (uint16_t)k_heat42_values[index]);
        }
        if (gs != NULL) {
            rm_game_state_set_shoot_heat_threshold(
                gs, 1u, (float)k_heat42_values[index]);
        }
        break;
    default:
        break;
    }
    pages_tip_id(pages, RM_UI_TEXT_TIPS_SETUP_SUCCESS, 1000u, 1);
}

/* ------------------------------------------------------------------ */
/* Wi-Fi                                                               */
/* ------------------------------------------------------------------ */

static void pages_wifi_action(rm_ui_pages_t *pages, unsigned line)
{
    pages_note_action(pages, UI_PAGE_WIFI + (int)line);
    switch (line) {
    case 1u:
        if (pages->cfg.wifi_scan_start != NULL) {
            pages->cfg.wifi_scan_start(pages->cfg.user);
        }
        if (pages->cfg.wifi_scan_status != NULL &&
            pages->cfg.wifi_scan_status(pages->cfg.user) == 2 &&
            pages->wifi_scan_page != NULL) {
            (void)rm_ui_nav_set_current(pages->nav, &pages->wifi_scan_page->page);
        } else {
            pages_tip_id(pages, RM_UI_TEXT_TIPS_WIFI_SCAN_TIMEOUT, 1000u, 0);
        }
        break;
    case 2u:
        if (pages->cfg.sysparam != NULL) {
            rm_sysparam_set_remember_ssid(pages->cfg.sysparam,
                                          RM_SYSPARAM_DEFAULT_SSID);
        }
        if (pages->cfg.wifi_connect_type != NULL) {
            pages->cfg.wifi_connect_type(pages->cfg.user, 0u);
        }
        if (pages->cfg.sysparam != NULL &&
            rm_sysparam_save(pages->cfg.sysparam) == RM_OK) {
            pages_tip_id(pages, RM_UI_TEXT_TIPS_WIFI_FORGET, 1000u, 1);
        }
        break;
    default:
        break;
    }
}

static void pages_wifi_result(rm_ui_pages_t *pages, rm_ui_text_id_t result)
{
    if (rm_ui_nav_current(pages->nav) != &pages->wifi_scan_page->page) {
        return;
    }
    pages->wifi_return_pending = 1;
    pages_tip_id(pages, result, 1000u, 1);
    if (pages->cfg.tips == NULL) {
        rm_ui_pages_tip_finished(pages);
    }
}

static void pages_poll_wifi_connection(rm_ui_pages_t *pages)
{
    const char *current;
    int matched;
    rm_ui_text_id_t result;

    if (pages->wifi_connect_deadline_ms == 0u) {
        return;
    }
    current = pages->cfg.wifi_cur_ssid != NULL
                  ? pages->cfg.wifi_cur_ssid(pages->cfg.user) : NULL;
    matched = current != NULL && strcmp(current, pages->wifi_requested_ssid) == 0;
    if (!matched && pages->now_ms < pages->wifi_connect_deadline_ms) {
        return;
    }

    pages->wifi_connect_deadline_ms = 0u;
    result = matched ? RM_UI_TEXT_TIPS_WIFI_CONNECT_SUCCESS
                     : RM_UI_TEXT_TIPS_WIFI_CONNECT_TIMEOUT;
    if (pages->wifi_remember_requested && pages->cfg.sysparam != NULL) {
        rm_sysparam_set_remember_ssid(pages->cfg.sysparam,
                                      pages->wifi_requested_ssid);
        if (rm_sysparam_save(pages->cfg.sysparam) == RM_OK && matched) {
            result = RM_UI_TEXT_TIPS_WIFI_REMEMBER;
        }
    }
    pages_wifi_result(pages, result);
}

static void pages_wifi_scan_action(rm_ui_pages_t *pages, unsigned line,
                                   rm_ui_action_t action)
{
    const char *ssid;

    if (pages->cfg.wifi_scan_ssid == NULL || line == 0u ||
        pages->wifi_connect_deadline_ms != 0u) {
        return;
    }
    ssid = pages->cfg.wifi_scan_ssid(pages->cfg.user, line - 1u);
    if (ssid == NULL || ssid[0] == '\0') {
        return;
    }
    if (strlen(ssid) >= sizeof(pages->wifi_requested_ssid)) {
        pages_wifi_result(pages, RM_UI_TEXT_TIPS_WIFI_INVALID_SSID);
        return;
    }
    if (pages->cfg.wifi_connect_ssid == NULL) {
        return;
    }
    pages_note_action(pages, action == RM_UI_ACT_LONG_ENTER
                                ? UI_PAGE_WIFI_SCAN + UI_ACT_LONG_VARIANT
                                : UI_PAGE_WIFI_SCAN);
    (void)snprintf(pages->wifi_requested_ssid, sizeof(pages->wifi_requested_ssid),
                   "%s", ssid);
    pages->wifi_remember_requested = action == RM_UI_ACT_LONG_ENTER;
    pages->cfg.wifi_connect_ssid(pages->cfg.user, pages->wifi_requested_ssid);
    if (pages->cfg.game_state != NULL) {
        rm_game_state_set_area(pages->cfg.game_state, 7u);
    }
    if (pages->cfg.sysparam != NULL && rm_sysparam_get_fun_en(pages->cfg.sysparam, 0u)) {
        rm_sysparam_set_fun_en(pages->cfg.sysparam, 0u, 0);
        (void)rm_sysparam_save(pages->cfg.sysparam);
    }
    pages->wifi_connect_deadline_ms = pages_now(pages) + PAGES_WIFI_CONNECT_TIMEOUT_MS;
    pages_tip_id(pages, RM_UI_TEXT_MAIN_WIFI_CONNECTING, PAGES_WIFI_CONNECT_TIMEOUT_MS, 0);
    pages_poll_wifi_connection(pages);
}

/* ------------------------------------------------------------------ */
/* Module error list / debug / ext-mon                                 */
/* ------------------------------------------------------------------ */

static void pages_module_error_action(rm_ui_pages_t *pages,
                                      page_ctx_t *ctx, unsigned line)
{
    uint8_t module;
    const char *status;

    if (ctx->err_count == 0u) {
        pages_tip_id(pages, RM_UI_TEXT_TIPS_NOT_EXCEPT_MODULE, 5000u, 1);
        return;
    }
    if (line < 1u || line > ctx->err_count) {
        return;
    }
    module = ctx->err_ids[line - 1u];
    pages_note_action(pages, UI_PAGE_MODULE_ERROR + module);
    status = pages->cfg.errno_db != NULL
                 ? rm_module_status_code_str_get(pages->cfg.errno_db, module)
                 : NULL;
    pages_tip(pages, status != NULL ? status : "module fault", 10000u, 1);
}

static void pages_debug_action(rm_ui_pages_t *pages, page_ctx_t *ctx,
                               unsigned line, int game_variant)
{
    uint8_t payload[3] = {0};
    rm_sysparam_t *sp = pages->cfg.sysparam;

    pages_note_action(pages, UI_PAGE_DEBUG + (int)line);
    if (game_variant) {
        if (line == 2u) {
            line = 3u;
        } else if (line == 4u) {
            line = 9u;
        } else {
            return;
        }
    }
    switch (line) {
    case 3u: /* Mobile barrel option. */
        if (sp != NULL) {
            rm_sysparam_set_fun_mask(sp, rm_sysparam_get_fun_mask(sp) ^ 0x08u);
            (void)rm_sysparam_save(sp);
        }
        if (pages->cfg.robot_cfg != NULL) {
            rm_robot_cfg_set_valid(pages->cfg.robot_cfg, 0u);
        }
        break;
    case 4u: /* Offline module detection. */
        ctx->module_detection = !ctx->module_detection;
        if (pages->cfg.game_state != NULL) {
            if (ctx->module_detection && pages->cfg.robot_cfg != NULL) {
                uint8_t cfg_bytes[6];

                rm_robot_cfg_get_module_num(pages->cfg.robot_cfg, cfg_bytes);
                rm_game_state_module_in_use_update(pages->cfg.game_state,
                                                   cfg_bytes);
            } else {
                rm_game_state_set_module_in_use(pages->cfg.game_state, 0u, 0u);
            }
        }
        break;
    case 5u: /* Offline mode. */
        if (sp != NULL) {
            int enabled = !rm_sysparam_get_fun_en(sp, 0u);

            rm_sysparam_set_fun_en(sp, 0u, enabled);
            (void)rm_sysparam_save(sp);
            if (enabled && pages->cfg.enter_offline_mode != NULL) {
                pages->cfg.enter_offline_mode(pages->cfg.user);
            }
        }
        break;
    case 6u:
        ctx->light_on = !ctx->light_on;
        if (pages->cfg.light_on != NULL) {
            pages->cfg.light_on(pages->cfg.user, ctx->light_on);
        }
        break;
    case 7u:
        ctx->bullet_test = !ctx->bullet_test;
        if (pages->cfg.bullet_test != NULL) {
            pages->cfg.bullet_test(pages->cfg.user, ctx->bullet_test);
        }
        break;
    case 9u:
        ctx->base_shield_open = !ctx->base_shield_open;
        payload[0] = ctx->base_shield_open ? 1u : 2u;
        pages_send(pages, RM_PROTO_VERSION_V0, 0x2003u, 0x93u, 0u, 0u,
                   1u, 0u, 0u, payload, sizeof(payload));
        pages_tip(pages, ctx->base_shield_open ? "Base shield on"
                                                 : "Base shield off", 2000u, 1);
        break;
    default:
        break;
    }
}

static void pages_emit_ext_query(rm_ui_pages_t *pages)
{
    pages_send(pages, RM_PROTO_VERSION_V1, 0x39a0u, 0xffu, 7u, 0x1fu, 1u,
               0u, 0u, NULL, 0u);
}

/*
 * Golden ext-mon entry: raw[0..0x11] carries the module record, with the
 * textual name starting at +4 (packet +0x13).  Extract the printable
 * run instead of dumping raw bytes.
 */
static void pages_ext_name(const ext_mon_entry_t *e, char *buf, size_t cap)
{
    size_t used = 0u;
    unsigned i;

    if (cap == 0u) {
        return;
    }
    for (i = 4u; i < sizeof(e->raw) && used + 1u < cap; i++) {
        uint8_t ch = e->raw[i];

        if (ch == '\0') {
            break;
        }
        if (ch < 0x20u || ch > 0x7eu) {
            continue;
        }
        buf[used++] = (char)ch;
    }
    buf[used] = '\0';
}

static char *pages_ext_mon_text(rm_ui_pages_t *pages, unsigned index,
                                char *buf, size_t cap)
{
    const ext_mon_entry_t *e = &pages->ext[index];
    char name[24];

    if (e->used == 0u) {
        buf[0] = '\0';
        return buf;
    }
    pages_ext_name(e, name, sizeof(name));
    if (pages->ext_display_version) {
        /* LINE_NAME_SET_DISPLAY_VERSION: decoded name + version byte. */
        (void)snprintf(buf, cap, "%02X-%X-%X:%s", (unsigned)e->status,
                       (unsigned)(e->version >> 5),
                       (unsigned)(e->version & 0x1fu),
                       name[0] != '\0' ? name : "-");
    } else {
        /*
         * Golden display order (cluster_05_ui_pages.c:1098-1102): the
         * 32-bit serial word is loaded big-endian and printed low byte
         * first, i.e. raw[3]:raw[2]:raw[1]:raw[0].
         */
        (void)snprintf(buf, cap, "%02X-%X-%X:V%u:%u:%u:%u",
                       (unsigned)e->status, (unsigned)(e->version >> 5),
                       (unsigned)(e->version & 0x1fu),
                       (unsigned)e->raw[3], (unsigned)e->raw[2],
                       (unsigned)e->raw[1], (unsigned)e->raw[0]);
    }
    return buf;
}

/* ------------------------------------------------------------------ */
/* Read version / developer pages                                      */
/* ------------------------------------------------------------------ */

static void pages_read_version_query(rm_ui_pages_t *pages, int show_tip)
{
    if (pages->version_query_sent) {
        return;
    }
    /*
     * Golden ui_page_read_version_cb(): clear the 16-word version table,
     * then send a v0 0x0080 query addressed to the selected module type
     * with retry 1 and accept replies only during the 500 ms tip window.
     * The window is enforced against each event's PUBLICATION time (the
     * bus meta timestamp), not the drain time: a reply queued at +2 ms
     * and drained at +517 ms was accepted by the golden
     * event_msg_process() after its blocking 500 ms UiTips, while a
     * reply published after the window must be rejected.
     */
    pages->version_query_sent = 1;
    pages->version_query_active = 1;
    pages->version_query_start_us = rm_now_realtime_us();
    pages->version_query_end_ms =
        pages_now(pages) + PAGES_READ_VERSION_WINDOW_MS;
    memset(pages->version_by_id, 0, sizeof(pages->version_by_id));
    pages->version_count = 0u;
    pages_send(pages, RM_PROTO_VERSION_V0, 0x0080u,
               pages->version_filter_type, 7u, 0x1fu, 1u, 0u, 0u, NULL,
               0u);
    if (show_tip) {
        pages_tip_id(pages, RM_UI_TEXT_TIPS_FOR_READ_VERSION, 500u, 0);
    }
}

static void pages_rfid_send_write(rm_ui_pages_t *pages,
                                  const uint8_t payload[8])
{
    pages_send(pages, RM_PROTO_VERSION_V1, 0x1605u, 4u, 7u, 0x1fu, 1u, 0u,
               0u, payload, 8u);
}

static void pages_rfid_queue_team_write(rm_ui_pages_t *pages,
                                        page_ctx_t *ctx,
                                        const uint8_t payload[8])
{
    pages_rfid_send_write(pages, payload);
    /*
     * Golden team path: no tip; sleep 500 ms between 0x1605 and 0x1606.
     * The done frame is emitted by the next page refresh after the
     * interval elapsed.
     */
    ctx->rfid_done_pending = 1;
    ctx->rfid_done_ms = pages_now(pages) + PAGES_RFID_WRITE_DELAY_MS;
}

static void pages_rfid_write_action(rm_ui_pages_t *pages, page_ctx_t *ctx,
                                    unsigned line, rm_ui_action_t action)
{
    uint8_t payload[8];

    /* Golden ui_page_rfid_write_cb()/edit callback: short Enter only. */
    if (action != RM_UI_ACT_SHORT_ENTER) {
        return;
    }
    pages_note_action(pages, UI_PAGE_RFID_WRITE + (int)line);
    if (ctx->arg == 4) { /* Developer RFID write: 4 editable fields */
        if (line >= 1u && line <= 4u) {
            pages->rfid_digit_target = (uint8_t)(line - 1u);
            if (pages->rfid_digit_page != NULL) {
                (void)rm_ui_nav_set_current(pages->nav,
                                            &pages->rfid_digit_page->page);
            }
            return;
        }
        if (line != 5u) {
            return;
        }
        memset(payload, 0, sizeof(payload));
        payload[0] = pages->rfid_fields[0];
        payload[1] = pages->rfid_fields[1];
        payload[2] = pages->rfid_fields[2];
        payload[3] = pages->rfid_fields[3];
        /*
         * Golden developer path (cluster_05_ui_pages.c:2124-2127):
         *   protocol_send(0x1605); UiTips(TIPS_COMMAND_SENT, 500, 1);
         *   protocol_send(0x1606);
         * UiTips() is modal, so 0x1606 must wait until the tip is
         * dismissed by a key or its 500 ms timeout expires.
         */
        pages_rfid_send_write(pages, payload);
        pages_tip_id(pages, RM_UI_TEXT_TIPS_COMMAND_SENT, 500u, 1);
        ctx->rfid_tip_done_pending = 1;
        ctx->rfid_tip_done_ms =
            pages_now(pages) + PAGES_RFID_WRITE_DELAY_MS;
        return;
    }
    /*
     * Team / ICRA card pages (golden ui_page_rfid_write_cb): the 8-byte
     * 0x1605 record is [mode, color, area, id, 0, 0, 0, 0].
     */
    memset(payload, 0, sizeof(payload));
    if (ctx->arg == 3) { /* ICRA */
        if (line < 1u || line > 6u) {
            return;
        }
        payload[0] = 1u; /* mode: ICRA */
        payload[1] = 0u;
        payload[2] = (uint8_t)(line + 0x0fu);
        payload[3] = (uint8_t)line;
    } else { /* red (1) / blue (2) */
        if (line < 1u || line > 13u) {
            return;
        }
        payload[0] = 0u;
        payload[1] = (uint8_t)ctx->arg;
        payload[2] = k_rfid_team_map[line - 1u][1];
        payload[3] = k_rfid_team_map[line - 1u][0];
    }
    pages_rfid_queue_team_write(pages, ctx, payload);
}

static void pages_rfid_digit_action(rm_ui_pages_t *pages, unsigned line)
{
    pages_note_action(pages, UI_PAGE_RFID_DIGIT + (int)line);
    if (pages->rfid_digit_target < PAGES_RFID_FIELDS &&
        line >= 1u && line <= PAGES_RFID_DIGITS) {
        pages->rfid_fields[pages->rfid_digit_target] =
            (uint8_t)(line - 1u);
    }
    pages_tip_id(pages, RM_UI_TEXT_TIPS_SETUP_SUCCESS, 500u, 0);
    (void)rm_ui_nav_pop(pages->nav);
}

static void pages_vtm_action(rm_ui_pages_t *pages, unsigned line)
{
    uint8_t code;

    pages_note_action(pages, UI_PAGE_VTM + (int)line);
    /*
     * Golden ui_page_vtm_country_code_cb(): row 1/2/3 select country
     * codes 0/1/2 and any other row selects 0xff.  Only the one-byte
     * 0x1406 remote command is sent: no local country-code persistence
     * and no local Wi-Fi reload.
     */
    if (line == 1u) {
        code = 0u;
    } else if (line == 2u) {
        code = 1u;
    } else if (line == 3u) {
        code = 2u;
    } else {
        code = 0xffu;
    }
    pages_send(pages, RM_PROTO_VERSION_V1, 0x1406u, 4u, 7u, 0x1fu, 1u, 0u,
               0u, &code, 1u);
    pages_tip_id(pages, RM_UI_TEXT_TIPS_COMMAND_SENT, 2000u, 1);
}

static void pages_special_action(rm_ui_pages_t *pages, unsigned line)
{
    pages_note_action(pages, UI_PAGE_SPECIAL + (int)line);
    if (line < 1u || line > 5u) {
        return;
    }
    /*
     * Golden ui_page_special_mode_cb(): the only side effect is
     * prepare_work_mode(line); there is no persistent feature-bit write.
     */
    if (pages->cfg.prepare_work_mode != NULL) {
        pages->cfg.prepare_work_mode(pages->cfg.user, (uint8_t)line);
    }
    pages_tip_id(pages, RM_UI_TEXT_TIPS_SETUP_SUCCESS, 1000u, 1);
}

static void pages_coredump_action(rm_ui_pages_t *pages, page_ctx_t *ctx,
                                  unsigned line, rm_ui_action_t action)
{
    /* Golden ui_page_coredump_cb(): short Enter only. */
    if (action != RM_UI_ACT_SHORT_ENTER) {
        return;
    }
    pages_note_action(pages, UI_PAGE_COREDUMP + (int)line);
    if (line == 1u) {
        int enabled = pages->cfg.coredump_enable_get != NULL
                          ? pages->cfg.coredump_enable_get(pages->cfg.user)
                          : 0;

        if (pages->cfg.coredump_enable_set != NULL) {
            pages->cfg.coredump_enable_set(pages->cfg.user, !enabled);
        }
        pages_tip(pages, !enabled ? "CoreDump enabled" : "CoreDump disabled",
                  1000u, 1);
    } else if (line == 2u) {
        if (pages->cfg.coredump_clear != NULL) {
            pages->cfg.coredump_clear(pages->cfg.user);
        }
        pages_tip(pages, "CoreDump cleared", 1000u, 1);
    } else if (line == 3u) {
        /*
         * Golden cluster_05_ui_pages.c:1929-1931:
         *   UiTips(page, ..., 1000, 1); coredump_test();
         * UiTips() blocks until a key dismisses it or the 1000 ms
         * timeout expires, so the terminating hook must be deferred
         * until the tip finishes instead of running while it is shown.
         */
        pages_tip(pages, "CoreDump test", 1000u, 1);
        if (ctx != NULL) {
            ctx->coredump_test_pending = 1;
            ctx->coredump_test_ms = pages_now(pages) + 1000u;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Custom page controller                                              */
/* ------------------------------------------------------------------ */

static void pages_refresh_custom(page_ctx_t *ctx);
static void pages_custom_action(rm_ui_page_t *page, rm_ui_action_t action,
                                void *user);
static void pages_custom_draw(rm_ui_page_t *page, rm_canvas_t *canvas,
                              void *user);

static const rm_ui_page_ops_t k_custom_ops = {
    pages_custom_draw, pages_custom_action, pages_custom_action,
    pages_custom_action, pages_custom_action, pages_custom_action,
    pages_custom_action, pages_custom_action, pages_custom_action
};

static void pages_custom_draw(rm_ui_page_t *page, rm_canvas_t *canvas,
                              void *user)
{
    rm_ui_list_page_t *list = (rm_ui_list_page_t *)user;
    page_ctx_t *ctx = list != NULL ? (page_ctx_t *)list->user : NULL;

    if (ctx == NULL) {
        rm_ui_list_draw(page, canvas, list);
        return;
    }
    pages_refresh_custom(ctx);
    rm_ui_list_draw(page, canvas, list);
}

static void pages_execute(page_ctx_t *ctx, unsigned line,
                          rm_ui_action_t action)
{
    rm_ui_pages_t *pages = ctx->pages;

    switch (ctx->kind) {
    case PG_ROBOT_ID_RED:
    case PG_ROBOT_ID_BLUE:
    case PG_ROBOT_ID_NEUTRAL:
        /* Golden ui_page_robot_id_*_cb(): k_ui_event_short_enter only. */
        if (action == RM_UI_ACT_SHORT_ENTER) {
            pages_apply_robot_id(pages, ctx->kind, line);
        }
        break;
    case PG_ROBOT_TYPE:
        /* Golden ui_page_robot_type_setup_cb(): short Enter only. */
        if (action == RM_UI_ACT_SHORT_ENTER) {
            pages_apply_robot_type(pages, line);
        }
        break;
    case PG_MODULE_SETUP:
        if (action == RM_UI_ACT_SHORT_ENTER) {
            if (line == 1u) {
                pages_armor_action(pages, 1u);
            } else if (line == 2u || line == 3u) {
                pages_shooter_action(pages, line == 2u ? 2u : 1u, action);
            }
        }
        break;
    case PG_ARMOR_ID:
        if (action == RM_UI_ACT_SHORT_ENTER) {
            pages_armor_action(pages, line);
        }
        break;
    case PG_SHOOTER:
        pages_shooter_action(pages, line, action);
        break;
    case PG_CAP:
        if (action == RM_UI_ACT_SHORT_ENTER) {
            pages_cap_action(pages, line);
        }
        break;
    case PG_GAME:
        if (action == RM_UI_ACT_SHORT_ENTER && line == 1u &&
            pages->cfg.game_state != NULL) {
            int max_hp = rm_game_state_get_max_hp(pages->cfg.game_state);

            rm_game_state_set_cur_hp(pages->cfg.game_state, max_hp);
            pages_note_action(pages, UI_PAGE_GAME + UI_ACT_GAME_CUSTOM);
            pages_tip_id(pages, RM_UI_TEXT_TIPS_RESET_HP_SUCCESS, 1000u, 1);
        }
        break;
    case PG_GAME_OPT:
        if (action == RM_UI_ACT_SHORT_ENTER) {
            pages_game_apply(pages, ctx->arg, line - 1u);
        }
        break;
    case PG_WIFI:
        if (action == RM_UI_ACT_SHORT_ENTER && line <= ctx->list->count &&
            ctx->arg == 0) {
            pages_wifi_action(pages, line);
        }
        break;
    case PG_WIFI_SCAN:
        pages_wifi_scan_action(pages, line, action);
        break;
    case PG_LANGUAGE:
        if (action == RM_UI_ACT_SHORT_ENTER && (line == 1u || line == 2u)) {
            if (pages->cfg.sysparam != NULL) {
                rm_sysparam_set_fun_en(pages->cfg.sysparam, 2u, line == 2u);
                (void)rm_sysparam_save(pages->cfg.sysparam);
            }
            rm_ui_i18n_language_update(pages->i18n, line == 2u);
            rm_ui_pages_relabel(pages);
            pages_note_action(pages, UI_PAGE_CUSTOM_0 + (int)line);
            pages_tip_id(pages, RM_UI_TEXT_TIPS_SETUP_SUCCESS, 2000u, 0);
        }
        break;
    case PG_DEBUG:
    case PG_DEBUG_GAME:
        if (action == RM_UI_ACT_SHORT_ENTER && line <= ctx->list->count) {
            pages_debug_action(pages, ctx, line, ctx->kind == PG_DEBUG_GAME);
        }
        break;
    case PG_MODULE_ERROR:
        if (action == RM_UI_ACT_SHORT_ENTER) {
            pages_module_error_action(pages, ctx, line);
        }
        break;
    case PG_EXT_MON:
        if (line == 1u) {
            /*
             * Golden ui_page_inquire_ext_mon_cb(): row 1 toggles the
             * version/name display mode, clears the cached table and
             * re-issues the 0x39A0 inquiry.
             */
            pages->ext_display_version = !pages->ext_display_version;
            memset(pages->ext, 0, sizeof(pages->ext));
            pages->ext_count = 0u;
            pages->ext_dirty = 0;
            ctx->query_sent = 0;
            pages_note_action(pages, UI_PAGE_CUSTOM_1 + UI_ACT_CUSTOM0_B);
        } else if (line > 1u) {
            /*
             * Golden ui_page_inquire_ext_mon_cb() sets the refresh event
             * for every short Enter, so selecting a result row clears
             * the cache and issues a fresh 0x39A0 inquiry instead of
             * showing a static tip.
             */
            pages_note_action(pages, UI_PAGE_CUSTOM_1 + (int)line);
            memset(pages->ext, 0, sizeof(pages->ext));
            pages->ext_count = 0u;
            pages->ext_dirty = 0;
            ctx->query_sent = 1;
            pages_emit_ext_query(pages);
        }
        break;
    case PG_EXT_INFO:
        if (line >= 1u) {
            char text[40];

            pages_note_action(pages, UI_PAGE_CUSTOM_2 + (int)line);
            pages_ext_mon_text(pages, line - 1u, text, sizeof(text));
            pages_tip(pages, text[0] != '\0' ? text : "Ext module",
                      10000u, 1);
        }
        break;
    case PG_READ_VERSION:
        if (line >= 1u && line <= PAGES_READ_VERSION_TYPES) {
            pages_note_action(pages, UI_PAGE_CUSTOM_3 + (int)line);
            if (line == 1u) {
                /* Golden Main Control row shows the local APP block. */
                if (pages->version_app_page != NULL) {
                    (void)rm_ui_nav_set_current(pages->nav,
                                                &pages->version_app_page->page);
                }
            } else {
                pages->version_filter_type =
                    k_read_version_type_map[line - 1u];
                pages->version_query_sent = 0;
                pages_read_version_query(pages, 1);
                if (pages->version_list_page != NULL) {
                    (void)rm_ui_nav_set_current(
                        pages->nav, &pages->version_list_page->page);
                }
            }
        }
        break;
    case PG_VERSION_LIST:
    case PG_VERSION_APP:
        break;
    case PG_RFID_WRITE:
        pages_rfid_write_action(pages, ctx, line, action);
        break;
    case PG_RFID_DIGIT:
        pages_rfid_digit_action(pages, line);
        break;
    case PG_VTM:
        pages_vtm_action(pages, line);
        break;
    case PG_SPECIAL:
        pages_special_action(pages, line);
        break;
    case PG_COREDUMP:
        pages_coredump_action(pages, ctx, line, action);
        break;
    default:
        break;
    }
}

static void pages_custom_action(rm_ui_page_t *page, rm_ui_action_t action,
                                void *user)
{
    rm_ui_list_page_t *list = (rm_ui_list_page_t *)user;
    page_ctx_t *ctx = list != NULL ? (page_ctx_t *)list->user : NULL;
    unsigned requested;

    if (page == NULL || list == NULL || ctx == NULL) {
        rm_ui_list_action(page, action, user);
        return;
    }
    /*
     * Capture the row chosen by the key BEFORE the dynamic rebuild:
     * golden UiPageEnterPageLine() hands the event the selected line,
     * and a refresh event (e.g. the Ext-Mon inquiry clearing its cached
     * table) must not clamp that line down to the new short list.
     */
    requested = page->selected;
    /* Rebuild dynamic item labels/values before any key decision so an
     * empty page never swallows ESC/UP/DOWN. */
    pages_refresh_custom(ctx);
    list_keep_selection(list);
    if (action == RM_UI_ACT_SHORT_ENTER || action == RM_UI_ACT_LONG_ENTER) {
        rm_ui_page_t *target = NULL;
        unsigned index = requested;

        if (index >= 1u && index <= list->count &&
            index <= page->child_count &&
            list->items[index - 1u].kind == RM_UI_ITEM_TEXT) {
            target = action == RM_UI_ACT_LONG_ENTER
                         ? page->child_long_pages[index - 1u]
                         : page->child_short[index - 1u];
        }
        if (target != NULL) {
            (void)rm_ui_nav_set_current(page->nav, target);
            return;
        }
        pages_execute(ctx, requested, action);
        page->flags = (uint8_t)(page->flags | 1u);
        return;
    }
    rm_ui_list_action(page, action, user);
}

/* ------------------------------------------------------------------ */
/* Custom page live refresh                                            */
/* ------------------------------------------------------------------ */

static int pages_active_game_opt(page_ctx_t *ctx, unsigned index)
{
    rm_ui_pages_t *pages = ctx->pages;
    int32_t value;

    switch (ctx->arg) {
    case 0:
        value = pages_cur_max_hp(pages);
        return value == k_max_hp_values[index];
    case 1:
        value = pages->cfg.power != NULL ? rm_power_get_threshold(
                                               pages->cfg.power)
                                         : 0;
        return value == k_max_power_values[index];
    case 2:
        return pages_cur_speed(pages, 0u) == (float)k_speed17_values[index];
    case 3:
        return pages_cur_speed(pages, 1u) == k_speed42_values[index];
    case 4:
        return pages_cur_heat(pages, 0u) == (uint16_t)k_heat17_values[index];
    case 5:
        return pages_cur_heat(pages, 1u) == (uint16_t)k_heat42_values[index];
    default:
        return 0;
    }
}

static void pages_rebuild_game_opt(page_ctx_t *ctx)
{
    rm_ui_list_page_t *list = ctx->list;
    char text[48];
    unsigned i;
    unsigned count = 0u;

    list_clear(list);
    switch (ctx->arg) {
    case 0:
        count = RM_ARRAY_SIZE(k_max_hp_values);
        for (i = 0u; i < count; i++) {
            if (k_max_hp_values[i] < 1) {
                (void)snprintf(text, sizeof(text), "%s:  Unlimit",
                               pages_game_opt_prefix(ctx->arg));
            } else {
                (void)snprintf(text, sizeof(text), "%s:  %d",
                               pages_game_opt_prefix(ctx->arg),
                               (int)k_max_hp_values[i]);
            }
            list_add_text(list, text);
        }
        break;
    case 1:
        count = RM_ARRAY_SIZE(k_max_power_values);
        for (i = 0u; i < count; i++) {
            if (k_max_power_values[i] < 1) {
                (void)snprintf(text, sizeof(text), "%s:  Unlimit",
                               pages_game_opt_prefix(ctx->arg));
            } else {
                (void)snprintf(text, sizeof(text), "%s:  %d",
                               pages_game_opt_prefix(ctx->arg),
                               (int)k_max_power_values[i]);
            }
            list_add_text(list, text);
        }
        break;
    case 2:
        count = RM_ARRAY_SIZE(k_speed17_values);
        for (i = 0u; i < count; i++) {
            if (k_speed17_values[i] < 1) {
                (void)snprintf(text, sizeof(text), "%s: Unlimit",
                               pages_game_opt_prefix(ctx->arg));
            } else {
                (void)snprintf(text, sizeof(text), "%s: %d",
                               pages_game_opt_prefix(ctx->arg),
                               (int)k_speed17_values[i]);
            }
            list_add_text(list, text);
        }
        break;
    case 3:
        count = RM_ARRAY_SIZE(k_speed42_values);
        for (i = 0u; i < count; i++) {
            float value = k_speed42_values[i];

            if (value < 1.0f) {
                (void)snprintf(text, sizeof(text), "%s: Unlimit",
                               pages_game_opt_prefix(ctx->arg));
            } else {
                int whole = (int)value;
                int frac = (int)(value * 10.0f) % 10;

                (void)snprintf(text, sizeof(text), "%s: %d.%d",
                               pages_game_opt_prefix(ctx->arg), whole,
                               frac);
            }
            list_add_text(list, text);
        }
        break;
    case 4:
        count = RM_ARRAY_SIZE(k_heat17_values);
        for (i = 0u; i < count; i++) {
            if (k_heat17_values[i] < 1) {
                (void)snprintf(text, sizeof(text), "%s: Unlimit",
                               pages_game_opt_prefix(ctx->arg));
            } else {
                (void)snprintf(text, sizeof(text), "%s: %d",
                               pages_game_opt_prefix(ctx->arg),
                               (int)k_heat17_values[i]);
            }
            list_add_text(list, text);
        }
        break;
    case 5:
        count = RM_ARRAY_SIZE(k_heat42_values);
        for (i = 0u; i < count; i++) {
            if (k_heat42_values[i] < 1) {
                (void)snprintf(text, sizeof(text), "%s: Unlimit",
                               pages_game_opt_prefix(ctx->arg));
            } else {
                (void)snprintf(text, sizeof(text), "%s: %d",
                               pages_game_opt_prefix(ctx->arg),
                               (int)k_heat42_values[i]);
            }
            list_add_text(list, text);
        }
        break;
    default:
        break;
    }
    for (i = 0u; i < count && i < list->count; i++) {
        if (i < list->count && pages_active_game_opt(ctx, i)) {
            char active[52];

            (void)snprintf(active, sizeof(active), "*%.45s",
                           list->items[i].label);
            list_set_label(list, i, active);
        }
    }
    list_keep_selection(list);
}

static void pages_refresh_custom(page_ctx_t *ctx)
{
    rm_ui_pages_t *pages = ctx->pages;
    rm_ui_list_page_t *list = ctx->list;
    char text[64];
    unsigned i;

    switch (ctx->kind) {
    case PG_CAP_INFO: {
        int energy;
        unsigned time_s;

        /*
         * Golden ui_page_cap_measure_info_cb(): the push handlers set the
         * 1.0f freshness sentinel; the page consumes it exactly once to
         * request a redraw, then treats data older than the freshness
         * window as invalid.
         */
        if (pages->cap_fresh) {
            pages->cap_fresh = 0;
            rm_ui_page_set_event(&list->page, 1u);
        }
        if (pages->cap_valid &&
            (uint64_t)(pages_now(pages) - pages->cap_last_ms) >
                PAGES_CAP_STALE_MS) {
            pages->cap_valid = 0;
            pages->cap_fresh = 0;
        }
        energy = (int)(pages->cap_cap * 0.5f * pages->cap_voltage *
                           pages->cap_voltage +
                       0.5f);
        if (energy > 99999) {
            energy = 99999;
        }
        if (energy < 0) {
            energy = 0;
        }
        time_s = (unsigned)(pages->cap_time + 0.5f);
        list_clear(list);
        if (pages->cap_valid) {
            (void)snprintf(text, sizeof(text), "Time: %3u/%3u ", time_s,
                           120u);
            list_add_text(list, text);
            (void)snprintf(text, sizeof(text),
                           "Cap:     %4.1f / %4.1f",
                           (double)pages->cap_cap,
                           (double)pages->cap_cap_rated);
            list_add_text(list, text);
            (void)snprintf(text, sizeof(text),
                           "Voltage: %4.1f / %4.1f",
                           (double)pages->cap_voltage,
                           (double)pages->cap_voltage_rated);
            list_add_text(list, text);
            (void)snprintf(text, sizeof(text),
                           "Current: %5.2f/%5.2f",
                           (double)pages->cap_current,
                           (double)pages->cap_current_rated);
            list_add_text(list, text);
            (void)snprintf(text, sizeof(text), "Charge i:%4d o:%4d ",
                           (int)pages->cap_charge_in,
                           (int)pages->cap_charge_out);
            list_add_text(list, text);
            (void)snprintf(text, sizeof(text), "%6dJ", energy);
            list_add_text(list, text);
        } else {
            list_add_text(list, "Time: n/a");
            list_add_text(list, "Cap:     n/a");
            list_add_text(list, "Voltage: n/a");
            list_add_text(list, "Current: n/a");
            list_add_text(list, "Charge: n/a");
            list_add_text(list, "     0J");
        }
        list_keep_selection(list);
        break;
    }
    case PG_GAME_OPT:
        pages_rebuild_game_opt(ctx);
        break;
    case PG_WIFI_SCAN:
        list_clear(list);
        if (pages->cfg.wifi_scan_count != NULL &&
            pages->cfg.wifi_scan_ssid != NULL) {
            uint32_t count = pages->cfg.wifi_scan_count(pages->cfg.user);

            for (i = 0u; i < count && i < 16u; i++) {
                const char *ssid =
                    pages->cfg.wifi_scan_ssid(pages->cfg.user, i);

                (void)snprintf(text, sizeof(text), "%u: %.32s", i + 1u,
                               ssid != NULL ? ssid : "");
                if (ssid == NULL || ssid[0] == '\0') {
                    break;
                }
                list_add_text(list, text);
            }
        }
        list_keep_selection(list);
        break;
    case PG_WIFI_INFO: {
        int connected = pages->cfg.wifi_connected != NULL
                            ? pages->cfg.wifi_connected(pages->cfg.user)
                            : 0;
        int cur_type = pages->cfg.wifi_cur_ssid_type != NULL
                           ? pages->cfg.wifi_cur_ssid_type(pages->cfg.user)
                           : 0;
        const char *ssid = pages->cfg.wifi_cur_ssid != NULL
                               ? pages->cfg.wifi_cur_ssid(pages->cfg.user)
                               : "";
        int signal = pages->cfg.wifi_cur_signal != NULL
                         ? pages->cfg.wifi_cur_signal(pages->cfg.user)
                         : 0;
        int rssi = pages->cfg.wifi_rssi != NULL
                       ? pages->cfg.wifi_rssi(pages->cfg.user)
                       : 0;
        int rate = pages->cfg.wifi_cur_rate != NULL
                       ? pages->cfg.wifi_cur_rate(pages->cfg.user)
                       : 0;

        list_clear(list);
        if (!connected && (cur_type == 0 || cur_type == 5)) {
            (void)snprintf(text, sizeof(text), "SSID:%.32s", ssid);
        } else if (cur_type != 0 && cur_type != 5) {
            (void)snprintf(text, sizeof(text), "SSID:********");
        } else {
            (void)snprintf(text, sizeof(text), "SSID:%.32s", ssid);
        }
        list_add_text(list, text);
        (void)snprintf(text, sizeof(text), "Signal:%d dBm", signal);
        list_add_text(list, text);
        (void)snprintf(text, sizeof(text), "Rssi:%.2f", (double)rssi / 2.0);
        list_add_text(list, text);
        (void)snprintf(text, sizeof(text), "Rate:%d MBit/s", rate);
        list_add_text(list, text);
        list_keep_selection(list);
        break;
    }
    case PG_DEBUG:
        if (pages->cfg.sysparam != NULL) {
            list->items[2].checked =
                (rm_sysparam_get_fun_mask(pages->cfg.sysparam) & 0x08u) != 0u;
            list->items[4].checked = rm_sysparam_get_fun_en(pages->cfg.sysparam, 0u);
        }
        list->items[3].checked = (uint8_t)ctx->module_detection;
        list->items[5].checked = (uint8_t)ctx->light_on;
        list->items[6].checked = (uint8_t)ctx->bullet_test;
        break;
    case PG_DEBUG_GAME:
        if (pages->cfg.sysparam != NULL) {
            list->items[1].checked =
                (rm_sysparam_get_fun_mask(pages->cfg.sysparam) & 0x08u) != 0u;
        }
        break;
    case PG_MODULE_ERROR:
        list_clear(list);
        ctx->err_count = 0u;
        if (pages->cfg.errno_db != NULL) {
            uint32_t module;

            for (module = 0u; module < RM_MODULE_COUNT &&
                               ctx->err_count < PAGES_ERR_MAX;
                 module++) {
                uint8_t code = rm_errno_db_get(pages->cfg.errno_db, module);

                if (code == 0u || code == RM_ERRNO_OFFLINE) {
                    continue;
                }
                (void)snprintf(text, sizeof(text), "%s: %u",
                               rm_module_name_str(module), (unsigned)code);
                list_add_text(list, text);
                ctx->err_ids[ctx->err_count++] = (uint8_t)module;
            }
        }
        if (list->count == 0u) {
            list_add_text(list, "No error module");
        }
        list_keep_selection(list);
        break;
    case PG_EXT_MON: {
        unsigned results;
        int entry;

        /*
         * HMI row 8: golden ui_page_inquire_ext_mon_cb() runs its
         * inquiry when the page's 0x10 refresh-request event is set.
         * Every navigation into the page (CommonShortPressEnter /
         * UiPageSetCurrent) sets 0x11, and the handler consumes 0x10
         * after sending.  Using the event (instead of a one-shot
         * query_sent latch) guarantees a fresh 0x39A0 inquiry every
         * time the page is left and reopened.
         */
        entry = rm_ui_page_get_event(&list->page, 0x10u) != 0u;
        if (entry) {
            rm_ui_page_clean_event(&list->page, 0x10u);
        }
        if (entry || !ctx->query_sent) {
            ctx->query_sent = 1;
            memset(pages->ext, 0, sizeof(pages->ext));
            pages->ext_count = 0u;
            pages->ext_dirty = 0;
            pages_emit_ext_query(pages);
        }
        results = pages->ext_count;
        list_clear(list);
        list_add_text(list, pages->ext_display_version
                               ? pages_str(pages, RM_UI_TEXT_EXT_DISPLAY_SN)
                               : pages_str(pages, RM_UI_TEXT_EXT_DISPLAY_VERSION));
        for (i = 0u; i < results && i < PAGES_EXT_MAX; i++) {
            if (pages->ext[i].used == 0u) {
                continue;
            }
            pages_ext_mon_text(pages, i, text, sizeof(text));
            list_add_text(list, text);
        }
        list_keep_selection(list);
        break;
    }
    case PG_EXT_INFO: {
        unsigned results = pages->ext_count;

        list_clear(list);
        for (i = 0u; i < results && i < PAGES_EXT_MAX; i++) {
            if (pages->ext[i].used == 0u) {
                continue;
            }
            pages_ext_mon_text(pages, i, text, sizeof(text));
            list_add_text(list, text);
        }
        if (list->count == 0u) {
            list_add_text(list, "Ext module n/a");
        }
        list_keep_selection(list);
        break;
    }
    case PG_READ_VERSION:
        /* Golden scrollable list: 12 module-type rows. */
        list_clear(list);
        for (i = 0u; i < PAGES_READ_VERSION_TYPES; i++) {
            list_add_text(list, pages_str(pages, k_read_version_names[i]));
        }
        list_keep_selection(list);
        break;
    case PG_VERSION_LIST:
        list_clear(list);
        if (!pages->version_query_sent) {
            /* Directly opened: use the golden query window now. */
            pages_read_version_query(pages, 0);
        }
        if (pages->version_count == 0u) {
            list_add_text(list, "Module: n/a");
        } else {
            for (i = 0u; i < PAGES_VERSION_MAX; i++) {
                uint32_t word = pages->version_by_id[i];

                if (word == 0u) {
                    continue;
                }
                if (word == 0xffffffffu) {
                    (void)snprintf(text, sizeof(text),
                                   "Module%u: Firmware Damaged",
                                   (unsigned)i);
                } else {
                    /* Word decoded little-endian from wire +0x13. */
                    (void)snprintf(text, sizeof(text),
                                   "Module%u: %u.%u.%u.%u", (unsigned)i,
                                   (unsigned)(word >> 24),
                                   (unsigned)((word >> 16) & 0xffu),
                                   (unsigned)((word >> 8) & 0xffu),
                                   (unsigned)(word & 0xffu));
                }
                list_add_text(list, text);
            }
        }
        list_keep_selection(list);
        break;
    case PG_VERSION_APP: {
        uint32_t app = pages->cfg.sysparam != NULL
                           ? rm_sysparam_get_app_version(pages->cfg.sysparam)
                           : 0xffffffffu;
        uint32_t loader =
            pages->cfg.sysparam != NULL
                ? rm_sysparam_get_loader_version(pages->cfg.sysparam)
                : 0xffffffffu;
        uint8_t ip[4] = {0, 0, 0, 0};
        uint8_t mac[6] = {0, 0, 0, 0, 0, 0};

        list_clear(list);
        (void)snprintf(text, sizeof(text), "APP:%u.%u.%u.%u",
                       (unsigned)(app >> 24), (unsigned)((app >> 16) & 0xff),
                       (unsigned)((app >> 8) & 0xff),
                       (unsigned)(app & 0xff));
        list_add_text(list, text);
        (void)snprintf(text, sizeof(text), "Loader:%u.%u.%u.%u",
                       (unsigned)(loader >> 24),
                       (unsigned)((loader >> 16) & 0xff),
                       (unsigned)((loader >> 8) & 0xff),
                       (unsigned)(loader & 0xff));
        list_add_text(list, text);
        if (pages->cfg.wifi_get_ip != NULL) {
            (void)pages->cfg.wifi_get_ip(pages->cfg.user, ip);
        }
        (void)snprintf(text, sizeof(text), "IP  %u.%u.%u.%u", ip[0], ip[1],
                       ip[2], ip[3]);
        list_add_text(list, text);
        if (pages->cfg.wifi_get_mac != NULL) {
            (void)pages->cfg.wifi_get_mac(pages->cfg.user, mac);
        }
        (void)snprintf(text, sizeof(text),
                       "MAC%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1],
                       mac[2], mac[3], mac[4], mac[5]);
        list_add_text(list, text);
        list_keep_selection(list);
        break;
    }
    case PG_RFID_WRITE: {
        static const char *const k_names[PAGES_RFID_FIELDS] = {
            "Type", "Area", "ID", "Sub ID", "Write"
        };

        if (ctx->rfid_done_pending &&
            pages_now(pages) >= ctx->rfid_done_ms) {
            /* Golden 500 ms write-completion interval elapsed. */
            ctx->rfid_done_pending = 0;
            pages_send(pages, RM_PROTO_VERSION_V1, 0x1606u, 4u, 7u,
                       0x1fu, 1u, 0u, 0u, NULL, 0u);
        }
        if (ctx->arg == 4) { /* developer page: 4 editable fields */
            for (i = 0u; i < PAGES_RFID_FIELDS && i < list->count; i++) {
                if (i == PAGES_RFID_FIELDS - 1u) {
                    list_set_label(list, i, k_names[i]);
                } else {
                    (void)snprintf(text, sizeof(text), "%s: %u",
                                   k_names[i],
                                   (unsigned)pages->rfid_fields[i]);
                    list_set_label(list, i, text);
                }
            }
        }
        break;
    }
    case PG_RFID_DIGIT:
        break;
    case PG_COREDUMP: {
        int enabled = pages->cfg.coredump_enable_get != NULL
                          ? pages->cfg.coredump_enable_get(pages->cfg.user)
                          : 0;
        uint32_t count = 0u;
        uint32_t size_mb = 0u;
        uint64_t free_bytes = 0u;

        if (pages->cfg.coredump_info != NULL) {
            (void)pages->cfg.coredump_info(pages->cfg.user, &count,
                                           &size_mb);
        }
        if (pages->cfg.coredump_free_space != NULL) {
            free_bytes =
                pages->cfg.coredump_free_space(pages->cfg.user);
        }
        list->items[0].checked = (uint8_t)(enabled ? 1u : 0u);
        (void)snprintf(text, sizeof(text), "State: %u file %u MB %u MB free",
                       (unsigned)count, (unsigned)size_mb,
                       (unsigned)(free_bytes >> 20));
        list_set_label(list, 3u, text);
        break;
    }
    case PG_MODULE_SETUP:
    case PG_GAME:
    case PG_ARMOR_ID:
    case PG_SHOOTER:
    case PG_CAP:
    case PG_WIFI:
    case PG_LANGUAGE:
    case PG_DEVELOPER:
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Language relabel                                                    */
/* ------------------------------------------------------------------ */

static void pages_robot_id_label(rm_ui_pages_t *pages, page_kind_t kind,
                                 unsigned number, char *label, size_t size)
{
    static const rm_ui_text_id_t role[] = {
        RM_UI_TEXT_ROBOT_HERO, RM_UI_TEXT_ROBOT_ENGINEER,
        RM_UI_TEXT_ROBOT_STANDARD, RM_UI_TEXT_ROBOT_STANDARD,
        RM_UI_TEXT_ROBOT_STANDARD, RM_UI_TEXT_ROBOT_AERIAL, RM_UI_TEXT_ROBOT_SENTRY,
        RM_UI_TEXT_ROBOT_DART, RM_UI_TEXT_ROBOT_RADAR, RM_UI_TEXT_ROBOT_BASE,
        RM_UI_TEXT_ROBOT_OUTPOST
    };
    const char *team;
    const char *type;

    if (kind == PG_ROBOT_ID_NEUTRAL) {
        team = rm_ui_i18n_lang(pages->i18n) == RM_UI_LANG_ZH
                   ? "\xd6\xd0\xc1\xa2" : "Neutral";
        (void)snprintf(label, size, "%s %u", team, number);
        return;
    }
    team = pages_str(pages, kind == PG_ROBOT_ID_RED
                                ? RM_UI_TEXT_ROBOT_RED : RM_UI_TEXT_ROBOT_BLUE);
    if (rm_ui_i18n_lang(pages->i18n) == RM_UI_LANG_ZH) {
        team = kind == PG_ROBOT_ID_RED ? "\xba\xec" : "\xc0\xb6";
    }
    if (number <= RM_ARRAY_SIZE(role)) {
        type = pages_str(pages, role[number - 1u]);
        if (rm_ui_i18n_lang(pages->i18n) == RM_UI_LANG_EN && strncmp(type, "Robot  ", 7u) == 0) {
            type += 7u;
        }
        (void)snprintf(label, size, "%s%-5u%s", team, number, type);
    } else {
        (void)snprintf(label, size, "%s%u", team, number);
    }
}

static void pages_relabel_list(rm_ui_pages_t *pages, rm_ui_list_page_t *list,
                               const rm_ui_text_id_t *ids, unsigned count)
{
    unsigned i;

    if (list == NULL) {
        return;
    }
    for (i = 0u; i < count && i < list->count; i++) {
        list_set_label(list, i, pages_str(pages, ids[i]));
    }
}

void rm_ui_pages_relabel(rm_ui_pages_t *pages)
{
    static const rm_ui_text_id_t k_function_ids[] = {
        RM_UI_TEXT_ROBOT_ID_SETUP, RM_UI_TEXT_ROBOT_TYPE_SETUP,
        RM_UI_TEXT_MODULE_SETUP, RM_UI_TEXT_GAME_SETUP,
        RM_UI_TEXT_WIFI_SETUP, RM_UI_TEXT_DEBUG_OPTIONS,
        RM_UI_TEXT_READ_VERSION, RM_UI_TEXT_LANGUAGE_SETUP,
        RM_UI_TEXT_DEVELOPER_OPTION
    };
    static const rm_ui_text_id_t k_robot_id_ids[] = {
        RM_UI_TEXT_ROBOT_RED, RM_UI_TEXT_ROBOT_BLUE,
        RM_UI_TEXT_ROBOT_NEUTRAL
    };
    static const rm_ui_text_id_t k_developer_ids[] = {
        RM_UI_TEXT_RFID_WRITE_SETUP, RM_UI_TEXT_VTM_COUNTRY_CODE_TITLE,
        RM_UI_TEXT_SPECIAL_MODE_TITLE, RM_UI_TEXT_COREDUMP_TITLE
    };
    static const rm_ui_text_id_t k_language_ids[] = {
        RM_UI_TEXT_LANG_ENGLISH, RM_UI_TEXT_LANG_CHINESE
    };

    if (pages == NULL) {
        return;
    }
    pages_relabel_list(pages, pages->function_page, k_function_ids,
                       pages->api_page != NULL && !pages->developer_enabled ?
                           8u : RM_ARRAY_SIZE(k_function_ids));
    pages_relabel_list(pages, pages->robot_id_menu, k_robot_id_ids,
                       RM_ARRAY_SIZE(k_robot_id_ids));
    {
        unsigned team;

        for (team = 0u; team < RM_ARRAY_SIZE(k_robot_id_ids); team++) {
            rm_ui_page_t *child = pages->robot_id_menu->page.child_short[team];
            rm_ui_list_page_t *list;
            page_ctx_t *ctx;
            unsigned i;

            if (child == NULL) {
                continue;
            }
            list = child->user;
            ctx = list->user;
            for (i = 0u; i < list->count; i++) {
                char label[32];

                pages_robot_id_label(pages, ctx->kind, i + 1u, label, sizeof(label));
                list_set_label(list, i, label);
            }
        }
    }
    pages_relabel_list(pages, pages->module_menu, k_module_names,
                       RM_ARRAY_SIZE(k_module_names));
    pages_relabel_list(pages, pages->game_menu, k_game_names,
                       RM_ARRAY_SIZE(k_game_names));
    pages_relabel_list(pages, pages->wifi_menu, k_wifi_names,
                       RM_ARRAY_SIZE(k_wifi_names));
    pages_relabel_list(pages, pages->debug_menu, k_debug_names,
                       RM_ARRAY_SIZE(k_debug_names));
    pages_relabel_list(pages, pages->game_debug_page, k_game_debug_names,
                       RM_ARRAY_SIZE(k_game_debug_names));
    pages_relabel_list(pages, pages->ext_module_menu, k_ext_module_names,
                       RM_ARRAY_SIZE(k_ext_module_names));
    pages_relabel_list(pages, pages->cap_menu, k_cap_names, RM_ARRAY_SIZE(k_cap_names));
    pages_relabel_list(pages, pages->shooter_menu, k_shooter_names,
                       RM_ARRAY_SIZE(k_shooter_names));
    pages_relabel_list(pages, pages->read_version_page, k_read_version_names,
                       RM_ARRAY_SIZE(k_read_version_names));
    list_set_label(pages->game_wifi_page, 0u,
                   pages_str(pages, RM_UI_TEXT_WIFI_CONNECTION_INFO));
    pages_relabel_list(pages, pages->developer_page, k_developer_ids,
                       RM_ARRAY_SIZE(k_developer_ids));
    pages_relabel_list(pages, pages->language_menu, k_language_ids,
                       RM_ARRAY_SIZE(k_language_ids));
    pages_relabel_list(pages, pages->robot_type_menu, k_robot_type_names,
                       RM_ARRAY_SIZE(k_robot_type_names));
    if (pages->armor_menu != NULL) {
        unsigned i;

        list_set_label(pages->armor_menu, 0u, pages_str(pages, RM_UI_TEXT_ARMOR_ID_RESET));
        for (i = 0u; i < 10u; i++) {
            char label[32];

            (void)snprintf(label, sizeof(label), "%s:%u",
                           pages_str(pages, RM_UI_TEXT_ARMOR_ID), i);
            list_set_label(pages->armor_menu, i + 1u, label);
        }
    }
    if (pages->api_page != NULL) {
        const char *api_label = pages_str(pages, RM_UI_TEXT_API_MODE);

        list_set_label(pages->function_page, pages->developer_enabled ? 9u : 8u,
                       api_label);
        list_set_label(pages->game_function_page, 6u, api_label);
    }
    if (pages->game_function_page != NULL) {
        static const rm_ui_text_id_t k_game_function_ids[] = {
            RM_UI_TEXT_ROBOT_ID_SETUP, RM_UI_TEXT_ROBOT_TYPE_SETUP,
            RM_UI_TEXT_MODULE_SETUP, RM_UI_TEXT_WIFI_SETUP,
            RM_UI_TEXT_DEBUG_OPTIONS, RM_UI_TEXT_READ_VERSION
        };

        pages_relabel_list(pages, pages->game_function_page,
                           k_game_function_ids,
                           RM_ARRAY_SIZE(k_game_function_ids));
    }
}

/* ------------------------------------------------------------------ */
/* HMI data consumers                                                  */
/* ------------------------------------------------------------------ */

static void pages_store_cap_common(rm_ui_pages_t *pages, uint32_t topic,
                                   const uint8_t *p)
{
    if (topic == 0x1a07u) {
        pages->cap_voltage_rated = rm_get_le_f32(p);
        pages->cap_voltage = rm_get_le_f32(p + 4u);
        pages->cap_current = 0.0f;
        pages->cap_current_rated = 0.0f;
        pages->cap_time = rm_get_le_f32(p + 8u);
        pages->cap_charge_out = rm_get_le_f32(p + 0x0cu);
        pages->cap_charge_in = rm_get_le_f32(p + 0x10u);
        pages->cap_cap = rm_get_le_f32(p + 0x14u);
        pages->cap_cap_rated = rm_get_le_f32(p + 0x18u);
    } else {
        pages->cap_voltage = rm_get_le_f32(p);
        pages->cap_current_rated = rm_get_le_f32(p + 4u);
        pages->cap_current = rm_get_le_f32(p + 8u);
        pages->cap_voltage_rated = rm_get_le_f32(p + 0x0cu);
        pages->cap_time = rm_get_le_f32(p + 0x10u);
        pages->cap_cap = rm_get_le_f32(p + 0x14u);
        pages->cap_charge_in = rm_get_le_f32(p + 0x18u);
        pages->cap_charge_out = rm_get_le_f32(p + 0x1cu);
    }
    pages->cap_valid = 1;
}

int rm_ui_pages_handle_hmi_data_meta(rm_ui_pages_t *pages, uint32_t topic,
                                     const uint8_t *frame, size_t len,
                                     const rm_event_meta_t *meta)
{
    const uint8_t *p;
    size_t payload_len;
    size_t declared;

    if (pages == NULL || frame == NULL || len < 0x0fu) {
        return 0;
    }
    /*
     * P1-4: event dispatch pads the published buffer to the command spec
     * size, so len alone says nothing about how many payload bytes the
     * sender actually wrote.  The canonical v0/v1 header carries the
     * declared payload length in bytes [1] and [2]; every consumer must
     * validate that declaration against both the required minimum and
     * the delivered buffer before decoding.
     */
    declared = ((size_t)(frame[1] & 0x0fu) << 8) | (size_t)frame[2];
    if (declared > len - 0x0fu) {
        return 0;
    }
    p = frame + 0x0fu;
    payload_len = declared;
    switch (topic) {
    case 0x1200u:
        if (payload_len >= 9u) {
            uint8_t kind = p[0];
            uint8_t attr = (uint8_t)(frame[9] & 0x1fu);

            pages->speed_kind = kind;
            pages->speed_attr = attr;
            /*
             * Use the sender channel, as the module monitor does for the
             * same report, so speed and referee limits share an index.
             */
            if (attr < RM_GAME_SHOOTER_COUNT && (kind == 1u || kind == 2u)) {
                pages->speed_src_a[attr] = rm_get_le_f32(p + 1u);
                pages->speed_src_b[attr] = rm_get_le_f32(p + 5u);
                pages->speed_src_valid[attr] = 1u;
            }
            pages->speed_a = rm_get_le_f32(p + 1u);
            pages->speed_b = rm_get_le_f32(p + 5u);
            pages->speed_valid = 1;
        }
        return 1;
    case 0x1204u:
        if (payload_len >= 4u) {
            uint8_t attr = (uint8_t)(frame[9] & 0x1fu);
            uint64_t online = pages->cfg.game_state != NULL
                                  ? rm_game_state_get_module_online_mask(
                                        pages->cfg.game_state)
                                  : 0u;

            /*
             * Golden menu_get_angle_info_handle(): accept attr 1 while
             * module 0x0C is online, attr 0 while module 0x0B is online,
             * and ignore the sample when neither module is present.
             */
            if (((online >> 0x0cu) & 1u) != 0u) {
                if (attr != 1u) {
                    return 1;
                }
            } else if (((online >> 0x0bu) & 1u) != 0u) {
                if (attr != 0u) {
                    return 1;
                }
            } else {
                return 1;
            }
            pages->angle = rm_get_le_f32(p);
            pages->angle_attr = attr;
            pages->angle_valid = 1;
        }
        return 1;
    case 0x1700u:
        if (payload_len >= 0x13u) {
            pages->uwb_x = rm_get_le_f32(p);
            pages->uwb_y = rm_get_le_f32(p + 4u);
            pages->uwb_status = p[0x12u];
            pages->uwb_valid = 1;
        }
        return 1;
    case 0x1416u: {
        unsigned count;
        unsigned i;
        size_t used = 0u;

        if (payload_len == 0u) {
            return 1;
        }
        count = p[0];
        if (count > 8u) {
            count = 8u;
        }
        if (payload_len < 1u + count * 0x10u) {
            return 1;
        }
        pages->buff_text[0] = '\0';
        for (i = 0u; i < count; i++) {
            int written = snprintf(pages->buff_text + used,
                                   sizeof(pages->buff_text) - used,
                                   "%u.%.15s ", i + 1u,
                                   (const char *)(p + 1u + i * 0x10u));
            if (written < 0) {
                break;
            }
            used += (size_t)written;
            if (used >= sizeof(pages->buff_text)) {
                break;
            }
        }
        pages->buff_rev++;
        return 1;
    }
    case 0x1a07u:
        /*
         * HMI row 5: the 0x1A07 record is seven little-endian floats (28
         * bytes).  The last field ends at payload +0x1b, so requiring
         * 29 bytes rejected a complete report.
         */
        if (payload_len >= 0x1cu) {
            pages_store_cap_common(pages, topic, p);
            pages->cap_valid = 1;
            pages->cap_fresh = 1;
            pages->cap_last_ms = pages_now(pages);
        }
        return 1;
    case 0x1a08u:
        /*
         * The 0x1A08 record's last float ends at payload byte 32
         * (packet +0x2f), i.e. offsets +0x1c..+0x1f.  Requiring a full
         * 32-byte payload rejects 29..31-byte short inputs cleanly
         * instead of reading past the event buffer.
         */
        if (payload_len >= 0x20u) {
            pages_store_cap_common(pages, topic, p);
            pages->cap_valid = 1;
            pages->cap_fresh = 1;
            pages->cap_last_ms = pages_now(pages);
        }
        return 1;
    case 0x39a0u: {
        unsigned i;

        for (i = 0u; i < PAGES_EXT_MAX; i++) {
            if (pages->ext[i].used == 0u) {
                memset(&pages->ext[i], 0, sizeof(pages->ext[i]));
                memcpy(pages->ext[i].raw, p,
                       sizeof(pages->ext[i].raw) < payload_len
                           ? sizeof(pages->ext[i].raw)
                           : payload_len);
                pages->ext[i].status = frame[8];
                pages->ext[i].version = frame[9];
                pages->ext[i].used = 1u;
                if (i + 1u > pages->ext_count) {
                    pages->ext_count = (uint8_t)(i + 1u);
                }
                pages->ext_dirty = 1;
                break;
            }
        }
        return 1;
    }
    case 0x0080u: {
        uint8_t module_type = frame[8];
        uint8_t module_id = (uint8_t)(frame[9] & 0x1fu);
        uint32_t word;

        /*
         * Golden ui_page_read_version_cb()/read_version_module_info_
         * handle(): the subscription only lives for the 500 ms
         * TIPS_FOR_READ_VERSION window and is removed afterwards.
         * HMI row 10: the decision is based on when the reply was
         * PUBLISHED, not when the HMI drains it.  A frame queued 2 ms
         * after the query and processed at +517 ms is still inside the
         * window; one published after query_start + 500 ms is not.
         */
        if (!pages->version_query_active) {
            return 1;
        }
        if (meta != NULL) {
            uint64_t pub = meta->pub_ts_us;
            uint64_t start = pages->version_query_start_us;

            if (pub < start ||
                pub > start + (uint64_t)PAGES_READ_VERSION_WINDOW_MS *
                                  1000u) {
                return 1;
            }
        } else if (pages_now(pages) > pages->version_query_end_ms) {
            /*
             * Legacy/direct callers carry no publication timestamp;
             * keep the conservative drain-time window.
             */
            pages->version_query_active = 0;
            return 1;
        }
        if (module_id >= PAGES_VERSION_MAX || payload_len < 8u) {
            return 1;
        }
        /*
         * read_version_module_info_handle(): accept only replies from
         * the selected module type, then decode the version word at
         * +0x13 little-endian (the golden byte-swaps the big-endian
         * load).  0xffffffff displays as "Firmware Damaged".
         */
        if (pages->version_filter_type != 0xffu &&
            module_type != pages->version_filter_type) {
            return 1;
        }
        word = rm_get_le32(frame + 0x13u);
        if (pages->version_by_id[module_id] == 0u) {
            pages->version_count++;
        }
        pages->version_by_id[module_id] = word;
        return 1;
    }
    case 0x1203u:
        /*
         * imu_calib_ack_handle(): the acknowledgement and its result tip
         * are only meaningful while a calibration started from the
         * Shooter page is outstanding.  HMI row 3: an unsolicited
         * 0x1203 must return BEFORE touching the cached ACK, so the
         * readable acknowledgement stays -1 until a real calibration.
         */
        if (!pages->calib_pending) {
            return 1;
        }
        if (payload_len >= 1u) {
            pages->calib_ack = p[0];
            pages->calib_ack_valid = 1;
            switch (p[0]) {
            case 1u:
                pages_tip_id(pages, RM_UI_TEXT_TIPS_COMPASS_SUCCESS, 1000u, 1);
                pages->calib_pending = 0;
                break;
            case 2u:
                pages_tip_id(pages, RM_UI_TEXT_TIPS_COMPASS_FAILURE, 1000u, 1);
                pages->calib_pending = 0;
                break;
            case 3u:
                pages_tip(pages, "Calibrate Timeout", 1000u, 1);
                pages->calib_pending = 0;
                break;
            default:
                /* 0 = calibration started, no result yet. */
                break;
            }
        }
        return 1;
    default:
        return 0;
    }
}

int rm_ui_pages_handle_hmi_data(rm_ui_pages_t *pages, uint32_t topic,
                                const uint8_t *frame, size_t len)
{
    return rm_ui_pages_handle_hmi_data_meta(pages, topic, frame, len, NULL);
}

/* ------------------------------------------------------------------ */
/* Menu construction                                                   */
/* ------------------------------------------------------------------ */

static rm_ui_list_page_t *make_custom_page(rm_ui_pages_t *pages,
                                           const char *name, page_kind_t kind,
                                           int arg)
{
    rm_ui_list_page_t *list = list_alloc(pages, name);
    page_ctx_t *ctx;

    if (list == NULL) {
        return NULL;
    }
    ctx = ctx_alloc(pages, list, kind, arg);
    if (ctx == NULL) {
        return NULL;
    }
    list->page.ops = &k_custom_ops;
    list->user = ctx;
    return list;
}

static rm_ui_list_page_t *make_robot_id_list(rm_ui_pages_t *pages,
                                             const char *name,
                                             page_kind_t kind, int max_id)
{
    rm_ui_list_page_t *list = make_custom_page(pages, name, kind, 0);
    char item[24];
    int i;

    if (list == NULL) {
        return NULL;
    }
    for (i = 1; i <= max_id; i++) {
        pages_robot_id_label(pages, kind, (unsigned)i, item, sizeof(item));
        list_add_text(list, item);
    }
    return list;
}

/*
 * mode: 1 red team, 2 blue team, 3 ICRA, 4 developer editor.
 * Team pages are golden action lists (13 / 13 / 6 card rows); the
 * developer page keeps the four editable values plus "Write".
 */
static rm_ui_list_page_t *make_rfid_write_page(rm_ui_pages_t *pages,
                                               const char *name, int mode)
{
    rm_ui_list_page_t *list =
        make_custom_page(pages, name, PG_RFID_WRITE, mode);
    unsigned i;

    if (list == NULL) {
        return NULL;
    }
    if (mode == 4) {
        list_add_text(list, "Type");
        list_add_text(list, "Area");
        list_add_text(list, "ID");
        list_add_text(list, "Sub ID");
        list_add_text(list, "Write");
        return list;
    }
    if (mode == 3) {
        for (i = 1u; i <= 6u; i++) {
            char row[24];

            (void)snprintf(row, sizeof(row), "ICRA %u", i);
            list_add_text(list, row);
        }
        return list;
    }
    for (i = 0u; i < RM_ARRAY_SIZE(k_rfid_team_names); i++) {
        list_add_text(list, k_rfid_team_names[i]);
    }
    return list;
}

int rm_ui_pages_in_game_area(const rm_ui_pages_t *pages)
{
    return pages->game_area;
}

static void pages_limit_debug_menu(rm_ui_pages_t *pages, rm_ui_list_page_t *menu,
                                   unsigned base_count)
{
    unsigned type = pages->cfg.sysparam != NULL
                        ? rm_sysparam_get_robot_type(pages->cfg.sysparam) : 0u;
    unsigned count = base_count + (type == 8u ? 1u : type == 0x80u ? 2u : 0u);

    menu->count = (uint8_t)count;
    menu->page.child_count = (uint8_t)count;
    menu->page.line_count = (uint8_t)count;
    list_keep_selection(menu);
}

static void pages_select_function_tree(rm_ui_pages_t *pages, int game_area)
{
    rm_ui_page_t *function;
    unsigned i;

    pages->game_area = game_area != 0;
    if (pages->game_function_page == NULL) {
        return;
    }
    function = game_area ? &pages->game_function_page->page : &pages->function_page->page;
    pages->main_page.child_long_pages[0] = function;
    for (i = 0u; i < 4u; i++) {
        pages->real_time_page.child_long_pages[i] = function;
    }
    (void)snprintf(pages->function_page->page.name, sizeof(pages->function_page->page.name),
                   "%s", game_area ? "FunctionPageFull" : "FunctionPage");
    (void)snprintf(pages->game_function_page->page.name, sizeof(pages->game_function_page->page.name),
                   "%s", game_area ? "FunctionPage" : "FunctionPageGame");
    (void)snprintf(pages->wifi_menu->page.name, sizeof(pages->wifi_menu->page.name),
                   "%s", game_area ? "WIFISetupPageFull" : "WIFISetupPage");
    (void)snprintf(pages->game_wifi_page->page.name, sizeof(pages->game_wifi_page->page.name),
                   "%s", game_area ? "WIFISetupPage" : "WIFISetupPageGame");
    (void)snprintf(pages->debug_menu->page.name, sizeof(pages->debug_menu->page.name),
                   "%s", game_area ? "DebugOptionPageFull" : "DebugOptionPage");
    (void)snprintf(pages->game_debug_page->page.name, sizeof(pages->game_debug_page->page.name),
                   "%s", game_area ? "DebugOptionPage" : "DebugOptionPageGame");
}

static void pages_build_game_tree(rm_ui_pages_t *pages)
{
    rm_ui_list_page_t *function_game;
    rm_ui_list_page_t *wifi_game;
    rm_ui_list_page_t *debug_game;

    if (pages == NULL || pages->game_tree_built) {
        return;
    }
    pages->game_tree_built = 1;
    pages->game_area = 1;

    function_game = list_alloc(pages, "FunctionPageGame");
    wifi_game = make_custom_page(pages, "WIFISetupPageGame", PG_WIFI, 1);
    debug_game = make_custom_page(pages, "DebugOptionPageGame", PG_DEBUG_GAME, 0);
    if (function_game == NULL || wifi_game == NULL || debug_game == NULL) {
        return;
    }
    pages->game_function_page = function_game;
    pages->game_wifi_page = wifi_game;
    pages->game_debug_page = debug_game;
    list_add_text(function_game, pages_str(pages, RM_UI_TEXT_ROBOT_ID_SETUP));
    list_add_text(function_game,
                  pages_str(pages, RM_UI_TEXT_ROBOT_TYPE_SETUP));
    list_add_text(function_game, pages_str(pages, RM_UI_TEXT_MODULE_SETUP));
    list_add_text(function_game, pages_str(pages, RM_UI_TEXT_WIFI_SETUP));
    list_add_text(function_game, pages_str(pages, RM_UI_TEXT_DEBUG_OPTIONS));
    list_add_text(function_game, pages_str(pages, RM_UI_TEXT_READ_VERSION));
    (void)attach(pages, &function_game->page, "MainPage", "MainPage", 0);
    /* All real-time screens target the game-area FunctionPage. */
    (void)attach(pages, &function_game->page, "RealTimeDataPage", "Line 1",
                 0);
    (void)attach(pages, &function_game->page, "RealTimeDataPage", "Line 2",
                 0);
    (void)attach(pages, &function_game->page, "RealTimeDataPage", "Line 3",
                 0);
    (void)attach(pages, &function_game->page, "RealTimeDataPage", "Line 4",
                 0);
    (void)attach_item(pages, function_game, 0u, &pages->robot_id_menu->page,
                      1);
    (void)attach_item(pages, function_game, 1u,
                      &pages->robot_type_menu->page, 1);
    (void)attach_item(pages, function_game, 2u, &pages->module_menu->page, 1);
    (void)attach_item(pages, function_game, 3u, &wifi_game->page, 1);
    (void)attach_item(pages, function_game, 4u, &debug_game->page, 1);
    (void)attach_item(pages, function_game, 5u,
                      &pages->read_version_page->page, 1);

    if (pages->api_page != NULL) {
        list_add_text(function_game, pages_str(pages, RM_UI_TEXT_API_MODE));
        function_game->page.child_short[6] = &pages->api_page->page;
    }

    /* Game-area Wi-Fi page: only the live connection information. */
    list_add_text(wifi_game, pages_str(pages, RM_UI_TEXT_WIFI_CONNECTION_INFO));
    if (pages->wifi_info_page == NULL) {
        pages->wifi_info_page = make_custom_page(pages, "WIFIInfoPage",
                                                 PG_WIFI_INFO, 0);
    }
    if (pages->wifi_info_page != NULL) {
        (void)attach_item(pages, wifi_game, 0u,
                          &pages->wifi_info_page->page, 1);
    }

    pages_add_labels(pages, debug_game, k_game_debug_names,
                     RM_ARRAY_SIZE(k_game_debug_names));
    debug_game->items[1].kind = RM_UI_ITEM_CHECKBOX;
    if (pages->module_error_page == NULL) {
        pages->module_error_page = make_custom_page(
            pages, "ModuleErrorListPage", PG_MODULE_ERROR, 0);
    }
    if (pages->ext_mon_page == NULL) {
        pages->ext_mon_page =
            make_custom_page(pages, "InquireExtMonPage", PG_EXT_MON, 0);
    }
    if (pages->module_error_page != NULL) {
        (void)attach_item(pages, debug_game, 0u,
                          &pages->module_error_page->page, 1);
    }
    if (pages->ext_mon_page != NULL) {
        (void)attach_item(pages, debug_game, 2u,
                          &pages->ext_mon_page->page, 1);
    }
    pages_limit_debug_menu(pages, debug_game, 2u);
}

/* ------------------------------------------------------------------ */
/* Create / destroy                                                    */
/* ------------------------------------------------------------------ */

rm_ui_pages_t *rm_ui_pages_create(const rm_ui_pages_cfg_t *cfg)
{
    rm_ui_pages_t *pages;
    rm_ui_list_page_t *red_ids;
    rm_ui_list_page_t *blue_ids;
    rm_ui_list_page_t *neutral_ids;
    rm_ui_list_page_t *armor_menu;
    rm_ui_list_page_t *shooter_menu;
    rm_ui_list_page_t *rfid_menu;
    rm_ui_list_page_t *cap_menu;
    rm_ui_list_page_t *ext_module_menu;
    rm_ui_list_page_t *rfid_write_menu;
    rm_ui_list_page_t *rfid_red;
    rm_ui_list_page_t *rfid_blue;
    rm_ui_list_page_t *rfid_icra;
    rm_ui_list_page_t *vtm_menu;
    rm_ui_list_page_t *special_menu;
    rm_ui_list_page_t *coredump_menu;
    char line[64];
    unsigned i;
    int opt;

    if (cfg == NULL || cfg->nav == NULL || cfg->i18n == NULL) {
        return NULL;
    }
    pages = (rm_ui_pages_t *)calloc(1u, sizeof(*pages));
    if (pages == NULL) {
        return NULL;
    }
    pages->cfg = *cfg;
    pages->nav = cfg->nav;
    pages->i18n = cfg->i18n;
    pages->developer_enabled = 0;
    pages->factory_beginning = 1; /* golden beginning_flag initial value */
    pages->last_action = -1;
    pages->version_filter_type = 0xffu; /* broadcast until a row is picked */

    /* Root page. */
    memset(&pages->main_page, 0, sizeof(pages->main_page));
    (void)snprintf(pages->main_page.name, sizeof(pages->main_page.name),
                   "%s", "MainPage");
    pages->main_page.ops = &k_main_ops;
    pages->main_page.user = pages;
    if (rm_ui_nav_register(pages->nav, &pages->main_page, NULL, NULL, 0) !=
        RM_OK) {
        free(pages);
        return NULL;
    }

    pages->function_page = list_alloc(pages, "FunctionPage");
    if (pages->function_page == NULL) {
        list_destroy(pages);
        free(pages);
        return NULL;
    }
    (void)snprintf(pages->real_time_page.name, sizeof(pages->real_time_page.name),
                   "%s", "RealTimeDataPage");
    pages->real_time_page.ops = &k_realtime_ops;
    pages->real_time_page.user = pages;
    (void)attach(pages, &pages->real_time_page, "MainPage", "MainPage", 1);
    (void)attach(pages, &pages->function_page->page, "MainPage",
                 "MainPage", 0);
    /* All real-time screens open FunctionPage on long ENTER. */
    (void)attach(pages, &pages->function_page->page, "RealTimeDataPage",
                 "Line 1", 0);
    (void)attach(pages, &pages->function_page->page, "RealTimeDataPage",
                 "Line 2", 0);
    (void)attach(pages, &pages->function_page->page, "RealTimeDataPage",
                 "Line 3", 0);
    (void)attach(pages, &pages->function_page->page, "RealTimeDataPage",
                 "Line 4", 0);

    /* ---- second level pages ------------------------------------- */
    pages->robot_id_menu = list_alloc(pages, "RobotIDSetupPage");
    pages->robot_type_menu = make_custom_page(pages, "RobotTypeSetupPage",
                                              PG_ROBOT_TYPE, 0);
    pages->module_menu = make_custom_page(pages, "ModuleSetupPage", PG_MODULE_SETUP, 0);
    pages->game_menu = make_custom_page(pages, "GameSetupPage", PG_GAME, 0);
    pages->wifi_menu = make_custom_page(pages, "WIFISetupPage", PG_WIFI, 0);
    pages->language_menu = make_custom_page(pages, "LanguageSetupPage",
                                            PG_LANGUAGE, 0);
    pages->debug_menu = make_custom_page(pages, "DebugOptionPage", PG_DEBUG,
                                         0);
    pages->developer_page = list_alloc(pages, "DeveloperOptionPage");
    pages->read_version_page = make_custom_page(
        pages, "ReadVersionPage", PG_READ_VERSION, 0);
    if (pages->robot_id_menu == NULL || pages->robot_type_menu == NULL ||
        pages->module_menu == NULL || pages->game_menu == NULL ||
        pages->wifi_menu == NULL || pages->language_menu == NULL ||
        pages->debug_menu == NULL || pages->developer_page == NULL ||
        pages->read_version_page == NULL) {
        list_destroy(pages);
        free(pages);
        return NULL;
    }
    pages_add_labels(pages, pages->read_version_page, k_read_version_names,
                     RM_ARRAY_SIZE(k_read_version_names));

    /* FunctionPage lines (golden 9-line table). */
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_ROBOT_ID_SETUP));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_ROBOT_TYPE_SETUP));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_MODULE_SETUP));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_GAME_SETUP));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_WIFI_SETUP));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_DEBUG_OPTIONS));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_READ_VERSION));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_LANGUAGE_SETUP));
    list_add_text(pages->function_page,
                  pages_str(pages, RM_UI_TEXT_DEVELOPER_OPTION));
    (void)attach_item(pages, pages->function_page, 0u,
                      &pages->robot_id_menu->page, 1);
    (void)attach_item(pages, pages->function_page, 1u,
                      &pages->robot_type_menu->page, 1);
    (void)attach_item(pages, pages->function_page, 2u,
                      &pages->module_menu->page, 1);
    (void)attach_item(pages, pages->function_page, 3u,
                      &pages->game_menu->page, 1);
    (void)attach_item(pages, pages->function_page, 4u,
                      &pages->wifi_menu->page, 1);
    (void)attach_item(pages, pages->function_page, 5u,
                      &pages->debug_menu->page, 1);
    (void)attach_item(pages, pages->function_page, 6u,
                      &pages->read_version_page->page, 1);
    (void)attach_item(pages, pages->function_page, 7u,
                      &pages->language_menu->page, 1);
    (void)attach_item(pages, pages->function_page, 8u,
                      &pages->developer_page->page, 1);
    /* UI_Init() hides line 9 until developer_option_cmd(1). */
    pages->function_page->count = 8u;
    pages->function_page->page.line_count = 8u;
    pages->function_page->page.child_count = 8u;
    pages->function_page->page.selected = 1u;

    if (cfg->api_status != NULL) {
        pages->api_page = list_alloc(pages, "ApiModePage");
        if (pages->api_page == NULL) {
            rm_ui_pages_destroy(pages);
            return NULL;
        }
        list_add_text(pages->function_page, pages_str(pages, RM_UI_TEXT_API_MODE));
        if (attach_item(pages, pages->function_page, 8u, &pages->api_page->page, 1) != RM_OK) {
            rm_ui_pages_destroy(pages);
            return NULL;
        }
    }

    /* ---- robot ID / type ---------------------------------------- */
    list_add_text(pages->robot_id_menu,
                  pages_str(pages, RM_UI_TEXT_ROBOT_RED));
    list_add_text(pages->robot_id_menu,
                  pages_str(pages, RM_UI_TEXT_ROBOT_BLUE));
    list_add_text(pages->robot_id_menu,
                  pages_str(pages, RM_UI_TEXT_ROBOT_NEUTRAL));
    red_ids = make_robot_id_list(pages, "RedRobotIDSetupPage",
                                 PG_ROBOT_ID_RED, 17);
    blue_ids = make_robot_id_list(pages, "BlueRobotIDSetupPage",
                                  PG_ROBOT_ID_BLUE, 17);
    neutral_ids = make_robot_id_list(pages, "NeutralRobotIDSetupPage",
                                     PG_ROBOT_ID_NEUTRAL, 10);
    if (red_ids == NULL || blue_ids == NULL || neutral_ids == NULL) {
        list_destroy(pages);
        free(pages);
        return NULL;
    }
    (void)attach_item(pages, pages->robot_id_menu, 0u, &red_ids->page, 1);
    (void)attach_item(pages, pages->robot_id_menu, 1u, &blue_ids->page, 1);
    (void)attach_item(pages, pages->robot_id_menu, 2u, &neutral_ids->page,
                      1);

    pages_add_labels(pages, pages->robot_type_menu, k_robot_type_names,
                     RM_ARRAY_SIZE(k_robot_type_names));

    /* Module setup executes the first three rows on the current page. */
    pages_add_labels(pages, pages->module_menu, k_module_names,
                     RM_ARRAY_SIZE(k_module_names));
    armor_menu = make_custom_page(pages, "ArmorIDSetupPage", PG_ARMOR_ID, 0);
    shooter_menu = make_custom_page(pages, "ShooterSetupPage", PG_SHOOTER,
                                    0);
    rfid_menu = list_alloc(pages, "RFIDSetupPage");
    cap_menu = make_custom_page(pages, "CapMeasurePage", PG_CAP, 0);
    if (armor_menu == NULL || shooter_menu == NULL || rfid_menu == NULL ||
        cap_menu == NULL) {
        list_destroy(pages);
        free(pages);
        return NULL;
    }
    pages->armor_menu = armor_menu;
    pages->shooter_menu = shooter_menu;
    pages->cap_menu = cap_menu;
    (void)attach_item(pages, pages->module_menu, 3u, &cap_menu->page, 1);
    list_add_text(armor_menu, pages_str(pages, RM_UI_TEXT_ARMOR_ID_RESET));
    for (i = 0u; i < 10u; i++) {
        (void)snprintf(line, sizeof(line), "%s:%u",
                       pages_str(pages, RM_UI_TEXT_ARMOR_ID), i);
        list_add_text(armor_menu, line);
    }
    pages_add_labels(pages, shooter_menu, k_shooter_names,
                     RM_ARRAY_SIZE(k_shooter_names));
    list_add_text(rfid_menu, "Red RFID Card Write");
    list_add_text(rfid_menu, "Blue RFID Card Write");
    list_add_text(rfid_menu, "ICRA RFID Card Write");
    rfid_red = make_rfid_write_page(pages, "RFIDWriteRedSetupPage", 1);
    rfid_blue = make_rfid_write_page(pages, "RFIDWriteBlueSetupPage", 2);
    rfid_icra = make_rfid_write_page(pages, "RFIDWriteICRASetupPage", 3);
    pages_add_labels(pages, cap_menu, k_cap_names, RM_ARRAY_SIZE(k_cap_names));
    pages->cap_info_page = make_custom_page(pages, "CapMeasureInfoPage",
                                            PG_CAP_INFO, 0);
    if (pages->cap_info_page != NULL) {
        (void)attach_item(pages, cap_menu, 2u,
                          &pages->cap_info_page->page, 1);
    }

    /* Game settings open the selected value list on short Enter. */
    pages_add_labels(pages, pages->game_menu, k_game_names,
                     RM_ARRAY_SIZE(k_game_names));
    for (opt = 0; opt < 6; opt++) {
        char name[32];

        (void)snprintf(name, sizeof(name), "GameOptionPage%d", opt);
        pages->game_opt_pages[opt] = make_custom_page(
            pages, name, PG_GAME_OPT, opt);
        if (pages->game_opt_pages[opt] != NULL) {
            (void)attach_item(pages, pages->game_menu,
                              (unsigned)opt + 1u,
                              &pages->game_opt_pages[opt]->page, 1);
            pages->game_opt_count++;
        }
    }

    /* ---- Wi-Fi setup -------------------------------------------- */
    pages_add_labels(pages, pages->wifi_menu, k_wifi_names,
                     RM_ARRAY_SIZE(k_wifi_names));
    pages->wifi_scan_page = make_custom_page(pages, "WIFIScanListPage",
                                             PG_WIFI_SCAN, 0);
    pages->wifi_info_page = make_custom_page(pages, "WIFIInfoPage",
                                             PG_WIFI_INFO, 0);
    if (pages->wifi_scan_page != NULL) {
        /*
         * The golden scan list is opened by the Scan action, not by a
         * visible menu line.  Register it (so remote page selection can
         * find it) and then hide the synthetic line again.
         */
        (void)attach(pages, &pages->wifi_scan_page->page, "WIFISetupPage",
                     "ScanList", 1);
        pages->wifi_menu->page.child_count =
            (uint8_t)pages->wifi_menu->count;
        pages->wifi_menu->page.line_count = pages->wifi_menu->count;
    }
    if (pages->wifi_info_page != NULL) {
        (void)attach_item(pages, pages->wifi_menu, 2u,
                          &pages->wifi_info_page->page, 1);
    }

    /* ---- language ----------------------------------------------- */
    list_add_text(pages->language_menu,
                  pages_str(pages, RM_UI_TEXT_LANG_ENGLISH));
    list_add_text(pages->language_menu,
                  pages_str(pages, RM_UI_TEXT_LANG_CHINESE));

    /* Debug items 8 and 9 are exposed by the robot type. */
    pages_add_labels(pages, pages->debug_menu, k_debug_names,
                     RM_ARRAY_SIZE(k_debug_names));
    {
        page_ctx_t *debug = pages->debug_menu->user;

        debug->light_on = 1;
        debug->module_detection = 1;
        for (i = 2u; i < 7u; i++) {
            pages->debug_menu->items[i].kind = RM_UI_ITEM_CHECKBOX;
        }
    }
    ext_module_menu = list_alloc(pages, "ExtModuleSetupPage");
    pages->ext_module_menu = ext_module_menu;
    pages->ext_mon_page =
        make_custom_page(pages, "InquireExtMonPage", PG_EXT_MON, 0);
    pages->module_error_page = make_custom_page(
        pages, "ModuleErrorListPage", PG_MODULE_ERROR, 0);
    if (pages->ext_mon_page != NULL) {
        /* Golden order: the Inquire menu item exists before the results
         * page is attached to it. */
        list_add_text(pages->ext_mon_page, pages_str(pages, RM_UI_TEXT_EXT_DISPLAY_VERSION));
        pages->ext_info_page =
            make_custom_page(pages, "ExtMonInfoPage", PG_EXT_INFO, 0);
        if (pages->ext_info_page != NULL) {
            (void)attach_item(pages, pages->ext_mon_page, 0u,
                              &pages->ext_info_page->page, 1);
        }
    }
    if (pages->module_error_page != NULL) {
        (void)attach_item(pages, pages->debug_menu, 0u,
                          &pages->module_error_page->page, 1);
    }
    if (pages->ext_mon_page != NULL) {
        (void)attach_item(pages, pages->debug_menu, 7u,
                          &pages->ext_mon_page->page, 1);
    }
    if (ext_module_menu != NULL) {
        (void)attach_item(pages, pages->debug_menu, 1u,
                          &ext_module_menu->page, 1);
        pages_add_labels(pages, ext_module_menu, k_ext_module_names,
                         RM_ARRAY_SIZE(k_ext_module_names));
        if (armor_menu != NULL) {
            (void)attach_item(pages, ext_module_menu, 0u,
                              &armor_menu->page, 1);
        }
        if (shooter_menu != NULL) {
            (void)attach_item(pages, ext_module_menu, 1u,
                              &shooter_menu->page, 1);
        }
        if (rfid_menu != NULL) {
            (void)attach_item(pages, ext_module_menu, 2u,
                              &rfid_menu->page, 1);
        }
    }

    if (rfid_red != NULL) {
        (void)attach_item(pages, rfid_menu, 0u, &rfid_red->page, 1);
    }
    if (rfid_blue != NULL) {
        (void)attach_item(pages, rfid_menu, 1u, &rfid_blue->page, 1);
    }
    if (rfid_icra != NULL) {
        (void)attach_item(pages, rfid_menu, 2u, &rfid_icra->page, 1);
    }

    pages_limit_debug_menu(pages, pages->debug_menu, 7u);

    /* ---- developer options -------------------------------------- */
    list_add_text(pages->developer_page,
                  pages_str(pages, RM_UI_TEXT_RFID_WRITE_SETUP));
    list_add_text(pages->developer_page,
                  pages_str(pages, RM_UI_TEXT_VTM_COUNTRY_CODE_TITLE));
    list_add_text(pages->developer_page,
                  pages_str(pages, RM_UI_TEXT_SPECIAL_MODE_TITLE));
    list_add_text(pages->developer_page,
                  pages_str(pages, RM_UI_TEXT_COREDUMP_TITLE));
    rfid_write_menu = make_rfid_write_page(pages, "DeveloperRFIDWritePage",
                                           4);
    pages->rfid_write_page = rfid_write_menu;
    vtm_menu = make_custom_page(pages, "DeveloperVTMCodePage", PG_VTM, 0);
    special_menu = make_custom_page(pages, "DeveloperSpecialModePage",
                                    PG_SPECIAL, 0);
    coredump_menu = make_custom_page(pages, "DeveloperCoredumpPage",
                                     PG_COREDUMP, 0);
    if (rfid_write_menu == NULL || vtm_menu == NULL ||
        special_menu == NULL || coredump_menu == NULL) {
        list_destroy(pages);
        free(pages);
        return NULL;
    }
    (void)attach_item(pages, pages->developer_page, 0u,
                      &rfid_write_menu->page, 1);
    (void)attach_item(pages, pages->developer_page, 1u, &vtm_menu->page, 1);
    (void)attach_item(pages, pages->developer_page, 2u, &special_menu->page,
                      1);
    (void)attach_item(pages, pages->developer_page, 3u,
                      &coredump_menu->page, 1);
    pages->rfid_digit_page = make_custom_page(pages, "RFIDDigitEditPage",
                                              PG_RFID_DIGIT, 0);
    if (pages->rfid_digit_page != NULL) {
        for (i = 0u; i < PAGES_RFID_DIGITS; i++) {
            (void)snprintf(line, sizeof(line), "%u", i);
            list_add_text(pages->rfid_digit_page, line);
        }
        if (rfid_write_menu != NULL) {
            (void)attach(pages, &pages->rfid_digit_page->page,
                         "DeveloperRFIDWritePage", "DigitEdit", 1);
            rfid_write_menu->page.child_count =
                (uint8_t)rfid_write_menu->count;
            rfid_write_menu->page.line_count = rfid_write_menu->count;
        }
    }
    list_add_text(vtm_menu, "VTM Ready");
    list_add_text(vtm_menu, "Unofficial Ready");
    list_add_text(vtm_menu, "Country Code");
    for (i = 0u; i < 5u; i++) {
        (void)snprintf(line, sizeof(line), "Work Mode %u", i + 1u);
        list_add_text(special_menu, line);
    }
    list_add_checkbox(coredump_menu, "CoreDump Enable", 0);
    list_add_text(coredump_menu, "CoreDump Clear");
    list_add_text(coredump_menu, "CoreDump Test");
    list_add_text(coredump_menu, "CoreDump State");

    /* ---- version list ------------------------------------------- */
    pages->version_list_page = make_custom_page(pages, "VersionListPage",
                                                PG_VERSION_LIST, 0);
    pages->version_app_page = make_custom_page(pages, "VersionAppInfoPage",
                                               PG_VERSION_APP, 0);

    if (cfg->game_area) {
        pages_build_game_tree(pages);
        pages_select_function_tree(pages, 1);
    }
    (void)pages_sync_realtime_count(pages);
    return pages;
}

void rm_ui_pages_destroy(rm_ui_pages_t *pages)
{
    if (pages == NULL) {
        return;
    }
    list_destroy(pages);
    free(pages);
}

rm_err_t rm_ui_pages_enter(rm_ui_pages_t *pages, int game_area)
{
    if (pages == NULL) {
        return RM_ERR_PARAM;
    }
    if (game_area && !pages->game_tree_built) {
        pages_build_game_tree(pages);
    }
    pages_select_function_tree(pages, game_area);
    (void)pages_sync_realtime_count(pages);
    pages_limit_debug_menu(pages, pages->debug_menu, 7u);
    if (pages->game_debug_page != NULL) {
        pages_limit_debug_menu(pages, pages->game_debug_page, 2u);
    }
    rm_ui_i18n_language_update(
        pages->i18n,
        pages->cfg.sysparam != NULL
            ? (int)rm_sysparam_get_fun_en(pages->cfg.sysparam, 2)
            : 0);
    rm_ui_pages_relabel(pages);
    return rm_ui_nav_resume_main(pages->nav);
}

void rm_ui_pages_developer_option(rm_ui_pages_t *pages, int enabled)
{
    if (pages == NULL || pages->function_page == NULL) {
        return;
    }
    pages->developer_enabled = enabled != 0;
    if (pages->api_page != NULL) {
        rm_ui_list_page_t *menu = pages->function_page;

        menu->count = 8u;
        if (enabled) {
            list_add_text(menu, pages_str(pages, RM_UI_TEXT_DEVELOPER_OPTION));
            menu->page.child_short[8] = &pages->developer_page->page;
        }
        list_add_text(menu, pages_str(pages, RM_UI_TEXT_API_MODE));
        menu->page.child_short[menu->count - 1u] = &pages->api_page->page;
        menu->page.line_count = menu->count;
        menu->page.child_count = menu->count;
        list_keep_selection(menu);
        return;
    }
    pages->function_page->count = enabled ? 9u : 8u;
    pages->function_page->page.line_count = pages->function_page->count;
    pages->function_page->page.child_count = pages->function_page->count;
    if (pages->function_page->page.selected >
        pages->function_page->page.child_count) {
        pages->function_page->page.selected =
            pages->function_page->page.child_count;
    }
}

int rm_ui_pages_developer_option_enabled(const rm_ui_pages_t *pages)
{
    return pages == NULL ? 0 : pages->developer_enabled;
}

rm_ui_page_t *rm_ui_pages_find(rm_ui_pages_t *pages, const char *name)
{
    rm_ui_page_t *found;
    unsigned i;

    if (pages == NULL || name == NULL) {
        return NULL;
    }
    found = rm_ui_nav_find(pages->nav, name);
    if (found != NULL) {
        return found;
    }
    /* Dynamic pages opened programmatically (scan list, digit editor)
     * are not parented into the tree but still belong to this page set. */
    for (i = 0u; i < pages->slot_count; i++) {
        if (strcmp(pages->slots[i].list->page.name, name) == 0) {
            return &pages->slots[i].list->page;
        }
    }
    return NULL;
}

unsigned rm_ui_pages_action_count(const rm_ui_pages_t *pages)
{
    return pages == NULL ? 0u : pages->action_count;
}

int rm_ui_pages_last_action(const rm_ui_pages_t *pages)
{
    return pages == NULL ? -1 : pages->last_action;
}

const char *rm_ui_pages_last_tip(const rm_ui_pages_t *pages)
{
    return pages == NULL ? "" : pages->last_tip;
}

int rm_ui_pages_last_robot_id(const rm_ui_pages_t *pages)
{
    return pages == NULL ? -1 : pages->last_robot_id;
}

int rm_ui_pages_last_robot_type(const rm_ui_pages_t *pages)
{
    return pages == NULL ? -1 : pages->last_robot_type;
}

unsigned rm_ui_pages_fault_index(const rm_ui_pages_t *pages)
{
    return pages == NULL ? 0u : pages->fault_index;
}

int rm_ui_pages_speed_source(const rm_ui_pages_t *pages, unsigned source,
                             float *a, float *b)
{
    if (pages == NULL || source > 2u) {
        return 0;
    }
    if (a != NULL) {
        *a = pages->speed_src_a[source];
    }
    if (b != NULL) {
        *b = pages->speed_src_b[source];
    }
    return (int)pages->speed_src_valid[source];
}

int rm_ui_pages_calib_ack(const rm_ui_pages_t *pages)
{
    return pages == NULL || !pages->calib_ack_valid ? -1
                                                    : pages->calib_ack;
}

int rm_ui_pages_cap_fresh(const rm_ui_pages_t *pages)
{
    return pages == NULL ? 0 : pages->cap_fresh;
}
