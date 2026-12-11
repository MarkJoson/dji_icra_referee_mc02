/*
 * RM MC02 v2 - HMI aggregate.
 *
 * Owns the canvas, language tables, navigator and page hierarchy and
 * reproduces the golden gui_loop cadence:
 *   - drain the UI inbox (0x1410 current-page query, 0x1412 set page,
 *     0x1418 dynamic language block and the menu data topics);
 *   - scan the four GPIO keys through rm_hal_key_read();
 *   - bump the key idle timer when no key event arrived (2999 ticks);
 *   - refresh the current page every ten 10 ms ticks (100 ms).
 */
#include "rm/app/hmi.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"

#define HMI_TICK_MS 10u
#define HMI_REFRESH_TICKS 10u
#define HMI_TIP_TEXT_MAX 128u
#define HMI_LANG_KV_ID 0x0Bu
#define HMI_LANG_KV_MAGIC 0x8712ba01u
#define HMI_LANG_BLOCK_SIZE 0x90u
#define HMI_LANG_KV_SIZE (HMI_LANG_BLOCK_SIZE + 4u)

struct rm_hmi {
    uint64_t api_logo_until;
    int api_seen;
    int api_confirm;
    rm_hmi_cfg_t cfg;
    rm_canvas_t *canvas;
    rm_ui_i18n_t *i18n;
    rm_ui_nav_t *nav;
    rm_ui_pages_t *pages;
    rm_event_inbox_t *inbox;
    rm_thread_t thread;
    int running;
    int thread_started;
    int started;
    uint32_t tick_ms;
    uint32_t refresh_ticks;
    uint64_t now_ms;
    unsigned page_queries;
    int last_enter_result;

    int tip_active;
    int tip_wait_key;
    uint64_t tip_until_ms;
    char tip_text[HMI_TIP_TEXT_MAX];
    rm_ui_bitmap_t tip_picture;
    int tip_has_picture;
    rm_scroll_text_t tip_scroll;
    unsigned tip_scroll_mode;
    rm_mutex_t lock;
    rm_mutex_t oled_lock; /* shared with the ATSHA service pause hook */

    uint32_t atsha_period_ms;
    uint32_t atsha_threshold;
    uint64_t atsha_next_ms;
    int atsha_anchored; /* first deadline = first HMI step + period */
    uint32_t atsha_err_count;
    uint32_t atsha_watchdog_runs;
    uint32_t atsha_clear_mode;
    int atsha_fault;
    uint32_t refresh_runs;
};

/* ------------------------------------------------------------------ */
/* Inbox callbacks                                                     */
/* ------------------------------------------------------------------ */

static void hmi_page_tips(void *user, const char *text, uint32_t duration_ms,
                          int wait_key)
{
    rm_hmi_tips((rm_hmi_t *)user, NULL, text, duration_ms, wait_key);
}

/*
 * ui_lang_init_dynamicy_str()/ui_lang_set_dynamicy_str(): the dynamic
 * language block lives under KV key 0x0B preceded by magic 0x8712BA01.
 */
static void hmi_language_kv_load(rm_hmi_t *hmi)
{
    uint8_t record[HMI_LANG_KV_SIZE];
    ssize_t got;

    if (hmi == NULL || hmi->cfg.kv == NULL) {
        return;
    }
    got = rm_kv_get(hmi->cfg.kv, HMI_LANG_KV_ID, record, sizeof(record));
    if (got != (ssize_t)HMI_LANG_KV_SIZE ||
        rm_get_be32(record) != HMI_LANG_KV_MAGIC) {
        return;
    }
    (void)rm_ui_i18n_load_block(hmi->i18n, record + 4u,
                                HMI_LANG_BLOCK_SIZE);
}

static void hmi_language_kv_save(rm_hmi_t *hmi, const uint8_t *block)
{
    uint8_t record[HMI_LANG_KV_SIZE];

    if (hmi == NULL || hmi->cfg.kv == NULL || block == NULL) {
        return;
    }
    rm_put_be32(record, HMI_LANG_KV_MAGIC);
    memcpy(record + 4u, block, HMI_LANG_BLOCK_SIZE);
    (void)rm_kv_put(hmi->cfg.kv, HMI_LANG_KV_ID, record, sizeof(record));
}

static void hmi_event_dispatch(rm_hmi_t *hmi, uint32_t topic,
                               const void *payload, size_t len,
                               const rm_event_meta_t *meta)
{
    if (hmi == NULL) {
        return;
    }
    switch (topic) {
    case RM_CMD_UI_PAGE_QUERY:
        if (rm_ui_nav_current_page_req(hmi->nav, hmi->cfg.engine, payload,
                                       len)) {
            hmi->page_queries++;
        }
        break;
    case RM_CMD_UI_PAGE_ENTER:
        hmi->api_confirm = 0;
        if (rm_ui_nav_set_page_req(hmi->nav, hmi->cfg.engine, payload,
                                   len)) {
            hmi->last_enter_result =
                rm_ui_nav_last_enter_result(hmi->nav);
        }
        break;
    case RM_CMD_UI_LANG_BLOCK:
        if (rm_ui_i18n_load_dynamic(hmi->i18n, payload, len) == RM_OK &&
            len >= 0x0fu + HMI_LANG_BLOCK_SIZE) {
            hmi_language_kv_save(hmi,
                                 (const uint8_t *)payload + 0x0fu);
        }
        /*
         * ui_lang_dynamic_str_load_handle(): reload the X/Y/Z equipment
         * names and the extended-module names, then refresh every menu
         * title/item that was created before the update.
         */
        rm_ui_i18n_language_update(
            hmi->i18n,
            hmi->cfg.sysparam != NULL
                ? (int)rm_sysparam_get_fun_en(hmi->cfg.sysparam, 2)
                : 0);
        rm_ui_pages_relabel(hmi->pages);
        rm_ui_page_set_event(rm_ui_nav_current(hmi->nav), 1u);
        break;
    default:
        /*
         * Every subscribed live-data topic is consumed by the page model:
         * 0x1200 speed, 0x1204 angle, 0x1700 UWB, 0x1416 buff,
         * 0x39A0 ext-monitor, 0x1A07/0x1A08 capacitance and 0x0080 module
         * version.  None of them may fall through unhandled.
         */
        if (rm_ui_pages_handle_hmi_data_meta(hmi->pages, topic, payload,
                                             len, meta)) {
            if (topic == RM_CMD_CAP_INFO || topic == RM_CMD_CAP_RT_INFO ||
                topic == RM_CMD_UI_MENU_DATA || topic == RM_CMD_QUERY_INFO) {
                rm_ui_page_set_event(rm_ui_nav_current(hmi->nav), 1u);
            }
        }
        break;
    }
}

static void hmi_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                         const void *payload, size_t len, void *user)
{
    RM_UNUSED(inbox);
    hmi_event_dispatch((rm_hmi_t *)user, topic, payload, len, NULL);
}

static void hmi_event_cb_ex(rm_event_inbox_t *inbox, uint32_t topic,
                            const void *payload, size_t len,
                            const rm_event_meta_t *meta, void *user)
{
    RM_UNUSED(inbox);
    hmi_event_dispatch((rm_hmi_t *)user, topic, payload, len, meta);
}

static rm_err_t hmi_attach_topics(rm_hmi_t *hmi)
{
    static const struct {
        uint32_t topic;
        size_t size;
    } k_topics[] = {
        {RM_CMD_UI_PAGE_QUERY, 0x12u}, {RM_CMD_UI_PAGE_ENTER, 0x27u}, {RM_CMD_UI_LANG_BLOCK, 0xa1u},
        {0x1200u, 0x26u}, {0x1204u, 0x1du}, {0x1700u, 0x25u},
        {RM_CMD_POWER_DATA, 0x41u}, {RM_CMD_BUFF_INFO, 0x92u}, {RM_CMD_UI_MENU_DATA, 0x23u},
        {RM_CMD_CAP_INFO, 0x2du}, {RM_CMD_CAP_RT_INFO, 0x31u}, {RM_CMD_QUERY_INFO, 0x29u},
        {RM_CMD_IMU_CALIB, 0x12u}
    };
    unsigned i;

    for (i = 0u; i < RM_ARRAY_SIZE(k_topics); i++) {
        if (k_topics[i].topic == RM_CMD_QUERY_INFO) {
            /*
             * HMI row 10: the Read Version consumer needs the event's
             * publication timestamp to apply the golden 500 ms window.
             */
            if (rm_event_inbox_attach_ex(hmi->inbox, k_topics[i].topic,
                                         k_topics[i].size, NULL,
                                         hmi_event_cb_ex,
                                         hmi) != RM_OK) {
                return RM_ERR_NOMEM;
            }
            continue;
        }
        if (rm_event_inbox_attach(hmi->inbox, k_topics[i].topic,
                                  k_topics[i].size, hmi_event_cb,
                                  hmi) != RM_OK) {
            return RM_ERR_NOMEM;
        }
    }
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_hmi_t *rm_hmi_create(const rm_hmi_cfg_t *cfg)
{
    rm_hmi_t *hmi;
    rm_ui_pages_cfg_t pcfg;
    rm_ui_page_t *main_page;

    if (cfg == NULL || cfg->bus == NULL || cfg->hal == NULL) {
        return NULL;
    }
    hmi = (rm_hmi_t *)calloc(1u, sizeof(*hmi));
    if (hmi == NULL) {
        return NULL;
    }
    hmi->cfg = *cfg;
    hmi->tick_ms = cfg->tick_ms != 0u ? cfg->tick_ms : HMI_TICK_MS;
    hmi->atsha_period_ms = cfg->atsha_watchdog_period_ms != 0u
                               ? cfg->atsha_watchdog_period_ms
                               : 10000u; /* golden 1000 ticks x 10 ms */
    hmi->atsha_threshold = cfg->atsha_fault_threshold != 0u
                               ? cfg->atsha_fault_threshold
                               : 2u; /* golden: count > 1 */
    /*
     * P1-2: the first ATSHA deadline is anchored to the HMI loop entry
     * (first step timestamp + period), not to absolute uptime.
     */
    hmi->atsha_next_ms = 0u;
    hmi->atsha_anchored = 0;
    if (rm_mutex_init(&hmi->lock) != RM_OK) {
        free(hmi);
        return NULL;
    }
    if (rm_mutex_init(&hmi->oled_lock) != RM_OK) {
        (void)rm_mutex_destroy(&hmi->lock);
        free(hmi);
        return NULL;
    }
    hmi->canvas = rm_canvas_create(cfg->hal);
    hmi->i18n = rm_ui_i18n_create();
    if (hmi->canvas == NULL || hmi->i18n == NULL) {
        rm_hmi_destroy(hmi);
        return NULL;
    }
    hmi_language_kv_load(hmi);
    hmi->nav = rm_ui_nav_create(hmi->canvas, hmi->i18n);
    if (hmi->nav == NULL) {
        rm_hmi_destroy(hmi);
        return NULL;
    }
    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.nav = hmi->nav;
    pcfg.i18n = hmi->i18n;
    pcfg.sysparam = cfg->sysparam;
    pcfg.robot_cfg = cfg->robot_cfg;
    pcfg.game_state = cfg->game_state;
    pcfg.power = cfg->power;
    pcfg.module_mon = cfg->module_mon;
    pcfg.errno_db = cfg->errno_db;
    pcfg.armor = cfg->armor;
    pcfg.camera = cfg->camera;
    pcfg.game_mon = cfg->game_mon;
    pcfg.light = cfg->light;
    pcfg.engine = cfg->engine;
    pcfg.hal = cfg->hal;
    pcfg.game_area = cfg->game_area;
    pcfg.api_status = cfg->api_status;
    pcfg.wifi_connected = cfg->wifi_connected;
    pcfg.wifi_setup_ssid_type = cfg->wifi_setup_ssid_type;
    pcfg.wifi_cur_ssid_type = cfg->wifi_cur_ssid_type;
    pcfg.wifi_rssi = cfg->wifi_rssi;
    pcfg.wifi_scan_start = cfg->wifi_scan_start;
    pcfg.wifi_scan_status = cfg->wifi_scan_status;
    pcfg.wifi_scan_count = cfg->wifi_scan_count;
    pcfg.wifi_scan_ssid = cfg->wifi_scan_ssid;
    pcfg.wifi_cur_ssid = cfg->wifi_cur_ssid;
    pcfg.wifi_cur_signal = cfg->wifi_cur_signal;
    pcfg.wifi_cur_rate = cfg->wifi_cur_rate;
    pcfg.wifi_connect_ssid = cfg->wifi_connect_ssid;
    pcfg.wifi_connect_type = cfg->wifi_connect_type;
    pcfg.wifi_get_ip = cfg->wifi_get_ip;
    pcfg.wifi_get_mac = cfg->wifi_get_mac;
    pcfg.restart = cfg->restart;
    pcfg.sync_identity = cfg->sync_identity;
    pcfg.camera_update = cfg->camera_update;
    pcfg.prepare_work_mode = cfg->prepare_work_mode;
    pcfg.enter_offline_mode = cfg->enter_offline_mode;
    pcfg.light_on = cfg->light_on;
    pcfg.bullet_test = cfg->bullet_test;
    pcfg.coredump_enable_get = cfg->coredump_enable_get;
    pcfg.coredump_enable_set = cfg->coredump_enable_set;
    pcfg.coredump_clear = cfg->coredump_clear;
    pcfg.coredump_test = cfg->coredump_test;
    pcfg.coredump_info = cfg->coredump_info;
    pcfg.coredump_free_space = cfg->coredump_free_space;
    pcfg.country_code_get = cfg->country_code_get;
    pcfg.country_code_set = cfg->country_code_set;
    pcfg.tips = hmi_page_tips;
    pcfg.tips_user = hmi;
    pcfg.user = cfg->user;
    hmi->pages = rm_ui_pages_create(&pcfg);
    if (hmi->pages == NULL) {
        rm_hmi_destroy(hmi);
        return NULL;
    }
    main_page = rm_ui_nav_main(hmi->nav);
    RM_UNUSED(main_page);
    hmi->inbox = rm_event_inbox_create(cfg->bus, 64u, 0x200u);
    if (hmi->inbox == NULL || hmi_attach_topics(hmi) != RM_OK) {
        rm_hmi_destroy(hmi);
        return NULL;
    }
    rm_ui_i18n_language_update(
        hmi->i18n,
        cfg->sysparam != NULL ? (int)rm_sysparam_get_fun_en(cfg->sysparam, 2)
                              : 0);
    return hmi;
}

void rm_hmi_destroy(rm_hmi_t *hmi)
{
    if (hmi == NULL) {
        return;
    }
    (void)rm_hmi_stop(hmi);
    if (hmi->inbox != NULL) {
        rm_event_inbox_destroy(hmi->inbox);
        hmi->inbox = NULL;
    }
    if (hmi->pages != NULL) {
        rm_ui_pages_destroy(hmi->pages);
        hmi->pages = NULL;
    }
    if (hmi->nav != NULL) {
        rm_ui_nav_destroy(hmi->nav);
        hmi->nav = NULL;
    }
    if (hmi->i18n != NULL) {
        rm_ui_i18n_destroy(hmi->i18n);
        hmi->i18n = NULL;
    }
    if (hmi->canvas != NULL) {
        rm_canvas_destroy(hmi->canvas);
        hmi->canvas = NULL;
    }
    (void)rm_mutex_destroy(&hmi->oled_lock);
    (void)rm_mutex_destroy(&hmi->lock);
    free(hmi);
}

static void *hmi_thread_main(void *arg)
{
    rm_hmi_t *hmi = (rm_hmi_t *)arg;

    while (hmi->running) {
        (void)rm_hmi_step(hmi, rm_now_ms());
        rm_sleep_ms(hmi->tick_ms);
    }
    return NULL;
}

rm_err_t rm_hmi_start(rm_hmi_t *hmi)
{
    if (hmi == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&hmi->lock);
    if (hmi->started) {
        (void)rm_mutex_unlock(&hmi->lock);
        return RM_OK;
    }
    (void)rm_mutex_unlock(&hmi->lock);
    if (!hmi->cfg.skip_oled) {
        /* A missing OLED must not abort the application, exactly like the
         * golden oled_init() which leaves g_oled_fd at -1. */
        (void)rm_canvas_start(hmi->canvas);
    }
    if (hmi->cfg.hal != NULL) {
        (void)rm_hal_key_init(hmi->cfg.hal);
    }
    (void)rm_ui_pages_enter(hmi->pages, hmi->cfg.game_area);
    (void)rm_mutex_lock(&hmi->lock);
    hmi->started = 1;
    hmi->running = 1;
    (void)rm_mutex_unlock(&hmi->lock);
    if (!hmi->cfg.threadless &&
        rm_thread_start(&hmi->thread, hmi_thread_main, hmi,
                        "rm_hmi") != RM_OK) {
        (void)rm_mutex_lock(&hmi->lock);
        hmi->running = 0;
        hmi->started = 0;
        (void)rm_mutex_unlock(&hmi->lock);
        return RM_ERR;
    }
    (void)rm_mutex_lock(&hmi->lock);
    hmi->thread_started = 1;
    (void)rm_mutex_unlock(&hmi->lock);
    return RM_OK;
}

void rm_hmi_stop(rm_hmi_t *hmi)
{
    int join;

    if (hmi == NULL) {
        return;
    }
    (void)rm_mutex_lock(&hmi->lock);
    if (!hmi->running) {
        (void)rm_mutex_unlock(&hmi->lock);
        return;
    }
    hmi->running = 0;
    join = hmi->thread_started;
    hmi->thread_started = 0;
    (void)rm_mutex_unlock(&hmi->lock);
    if (join) {
        (void)rm_thread_join(&hmi->thread, NULL);
    }
    rm_canvas_stop(hmi->canvas);
    (void)rm_mutex_lock(&hmi->lock);
    hmi->started = 0;
    (void)rm_mutex_unlock(&hmi->lock);
}

int rm_hmi_is_running(const rm_hmi_t *hmi)
{
    int running;

    if (hmi == NULL) {
        return 0;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hmi->lock);
    running = hmi->running;
    (void)rm_mutex_unlock((rm_mutex_t *)&hmi->lock);
    return running;
}

/* ------------------------------------------------------------------ */
/* Tips                                                                */
/* ------------------------------------------------------------------ */

static void hmi_draw_tip(rm_hmi_t *hmi);

void rm_hmi_tips(rm_hmi_t *hmi, const rm_ui_bitmap_t *picture,
                 const char *text, uint32_t duration_ms, int wait_key)
{
    int draw;

    if (hmi == NULL) {
        return;
    }
    (void)rm_mutex_lock(&hmi->lock);
    hmi->tip_active = 1;
    hmi->tip_wait_key = wait_key != 0;
    hmi->tip_until_ms = hmi->now_ms + (duration_ms == 0u ? 1u : duration_ms);
    hmi->tip_has_picture = picture != NULL;
    if (picture != NULL) {
        hmi->tip_picture = *picture;
    }
    (void)snprintf(hmi->tip_text, sizeof(hmi->tip_text), "%s",
                   text != NULL ? text : "");
    rm_scroll_text_clear(&hmi->tip_scroll);
    draw = hmi->canvas != NULL;
    (void)rm_mutex_unlock(&hmi->lock);
    /*
     * Golden UiTips() draws the first frame synchronously.  Short tips
     * (e.g. the 1 ms reboot tip) would otherwise expire before the next
     * 10 ms HMI step and never be painted.  P1-2: this flush shares the
     * OLED bus guard with ATSHA transactions and periodic rendering so
     * the tip can never race either owner.
     */
    if (draw) {
        rm_hmi_oled_lock(hmi);
        hmi_draw_tip(hmi);
        rm_hmi_oled_unlock(hmi);
    }
}

int rm_hmi_tip_active(const rm_hmi_t *hmi)
{
    return hmi == NULL ? 0 : hmi->tip_active;
}

static void hmi_draw_tip(rm_hmi_t *hmi)
{
    rm_canvas_t *canvas = hmi->canvas;

    if (hmi->tip_has_picture) {
        int x = 0;
        int y = 0x0d;

        if (hmi->tip_picture.width < RM_UI_WIDTH) {
            x = (RM_UI_WIDTH - (int)hmi->tip_picture.width) / 2;
        }
        if (hmi->tip_picture.height < 0x33) {
            y = ((0x33 - (int)hmi->tip_picture.height) / 2) + 0x0d;
        }
        rm_canvas_clear(canvas, 0);
        (void)rm_canvas_bitmap(canvas, x, y, &hmi->tip_picture, 0);
        if (hmi->tip_scroll.active) {
            (void)rm_scroll_text_refresh(&hmi->tip_scroll, canvas,
                                         hmi->now_ms);
        } else {
            rm_scroll_text_set(&hmi->tip_scroll, canvas, 0, 0, RM_UI_WIDTH,
                               2, 100, "%s", hmi->tip_text);
        }
    } else {
        char *text = hmi->tip_text;
        int width = 0;
        const char *p;

        rm_canvas_clear(canvas, 0);
        for (p = text; *p != '\0';) {
            if ((uint8_t)*p >= 0x80u && p[1] != '\0') {
                width += 12;
                p += 2;
            } else {
                width += 6;
                p++;
            }
        }
        if (width > RM_UI_WIDTH) {
            text += 0x15;
        }
        (void)rm_canvas_gb_text(canvas, (RM_UI_WIDTH - width) / 2 > 0
                                            ? (RM_UI_WIDTH - width) / 2
                                            : 0,
                                0x18, text, 0);
        if (width > RM_UI_WIDTH) {
            (void)rm_canvas_gb_text(canvas, 0, 0x0c, hmi->tip_text, 0);
        }
    }
    (void)rm_canvas_flush(canvas);
}

/* ------------------------------------------------------------------ */
/* Step                                                                */
/* ------------------------------------------------------------------ */

/*
 * Periodic ATSHA watchdog: golden gui_loop runs atsha204a_watchdog() every
 * 1000 UI ticks (10 s), resets the consecutive error count on success and,
 * after more than one consecutive failure, toggles the OLED clear mode
 * every tenth failure (cluster_05_ui_pages.c:3556-3576).
 */
static void hmi_atsha_watchdog_step(rm_hmi_t *hmi, uint64_t now_ms)
{
    int status;

    if (hmi->cfg.atsha == NULL || now_ms < hmi->atsha_next_ms) {
        return;
    }
    status = rm_atsha_watchdog(hmi->cfg.atsha);
    hmi->atsha_watchdog_runs++;
    if (status == 0) {
        /*
         * Golden resets watchdog_tick only on success; the next watchdog
         * attempt is then a full 10 s away.
         */
        hmi->atsha_next_ms = now_ms + (uint64_t)hmi->atsha_period_ms;
        hmi->atsha_err_count = 0u;
        hmi->atsha_fault = 0;
        return;
    }
    /*
     * Golden failure path leaves watchdog_tick at its (wrapped) value, so
     * the next UI iteration retries immediately instead of waiting a
     * further 10 s.  Keep a small floor to avoid a tight retry spin when
     * the caller invokes step() with an unchanged timestamp.
     */
    hmi->atsha_next_ms = now_ms + 1u;
    hmi->atsha_err_count++;
    if (hmi->atsha_err_count >= hmi->atsha_threshold) {
        hmi->atsha_fault = 1;
        if ((hmi->atsha_err_count % 10u) == 0u) {
            rm_hmi_oled_lock(hmi);
            rm_canvas_clear(hmi->canvas, (int)hmi->atsha_clear_mode);
            (void)rm_canvas_flush(hmi->canvas);
            rm_hmi_oled_unlock(hmi);
            hmi->atsha_clear_mode = hmi->atsha_clear_mode == 0u ? 1u : 0u;
        }
    }
}

static int hmi_is_on_page(const rm_hmi_t *hmi, const char *name)
{
    rm_ui_page_t *page = rm_ui_nav_current(hmi->nav);

    return page != NULL && strcmp(page->name, name) == 0;
}

static int hmi_api_screen(rm_hmi_t *hmi, const rm_api_status_t *status)
{
    static const char *const usb[] = {"DOWN", "NO IP", "UP"};
    static const char *const api[] = {"WAIT", "START", "ON", "ERR"};
    rm_canvas_t *canvas = hmi->canvas;
    char line[48];
    int settings = hmi_is_on_page(hmi, "ApiModePage");
    int home = status->enabled && hmi_is_on_page(hmi, "MainPage");
    int logo = status->enabled && hmi->now_ms < hmi->api_logo_until;

    (void)snprintf(line, sizeof(line), "USB:%s API:%s", usb[status->usb],
                   status->enabled || status->error[0] != '\0'
                       ? api[status->service] : "OFF");
    rm_ui_nav_set_status(hmi->nav, status->enabled ? line : "");
    if (!settings && !home && !logo && status->restart_seconds == 0u) {
        return 0;
    }
    rm_canvas_clear(canvas, 0);
    rm_canvas_text(canvas, 0, 0, line, RM_UI_FONT_6X8, 0);
    rm_canvas_hline(canvas, 0, RM_UI_WIDTH - 1, 9, 1);
    if (status->restart_seconds != 0u) {
        (void)snprintf(line, sizeof(line), "Restarting in %us",
                       status->restart_seconds);
        rm_canvas_text(canvas, 0, 25, line, RM_UI_FONT_6X8, 0);
    } else if (logo) {
        rm_canvas_text(canvas, 26, 22, "MC02 API", RM_UI_FONT_8X16, 0);
        rm_canvas_text(canvas, 28, 45, "Referee v1.0", RM_UI_FONT_6X8, 0);
    } else if (settings && hmi->api_confirm) {
        rm_canvas_text(canvas, 0, 15, status->enabled ? "Enable WiFi?" :
                       "Enable API?", RM_UI_FONT_6X12, 0);
        rm_canvas_text(canvas, 0, 32, status->enabled ? "App will restart" :
                       "Stops WiFi control", RM_UI_FONT_6X8, 0);
        rm_canvas_text(canvas, 0, 48, "OK confirm / Back", RM_UI_FONT_6X8, 0);
    } else {
        (void)snprintf(line, sizeof(line), "IP %s", status->usb == RM_API_USB_UP
                       ? RM_CFG_API_USB_ADDR : "--");
        rm_canvas_text(canvas, 0, 12, line, RM_UI_FONT_6X8, 0);
        rm_canvas_text(canvas, 0, 22, "HTTP 8080 / WS 8081", RM_UI_FONT_6X8, 0);
        (void)snprintf(line, sizeof(line), "Clients:%u Mode:%u", status->clients,
                       (unsigned)rm_game_state_get_work_mode(hmi->cfg.game_state));
        rm_canvas_text(canvas, 0, 32, line, RM_UI_FONT_6X8, 0);
        (void)snprintf(line, sizeof(line), "HP %d/%d",
                       (int)rm_game_state_get_cur_hp(hmi->cfg.game_state),
                       (int)rm_game_state_get_max_hp(hmi->cfg.game_state));
        rm_canvas_text(canvas, 0, 42, line, RM_UI_FONT_6X8, 0);
        rm_canvas_text(canvas, 0, 53, status->error[0] != '\0' ? status->error :
                       settings ? (rm_ui_pages_in_game_area(hmi->pages)
                                   ? "Read only" : "OK change mode") : "",
                       RM_UI_FONT_6X8, 0);
    }
    (void)rm_canvas_flush(canvas);
    return 1;
}

size_t rm_hmi_step(rm_hmi_t *hmi, uint64_t now_ms)
{
    size_t drained;
    uint32_t keys = 0u;
    int refresh;
    int tip;
    int dismiss_refresh = 0;
    int tip_finished = 0;
    rm_api_status_t api = {0};

    if (hmi == NULL) {
        return 0u;
    }
    hmi->now_ms = now_ms;
    if (hmi->cfg.api_status != NULL) {
        api = hmi->cfg.api_status(hmi->cfg.user);
        if (!hmi->api_seen && rm_api_mode_enabled()) {
            hmi->api_logo_until = now_ms + 2000u;
            hmi->api_seen = 1;
        }
    }
    if (!hmi->atsha_anchored) {
        /* First loop iteration: the 10 s watchdog deadline starts here. */
        hmi->atsha_anchored = 1;
        hmi->atsha_next_ms = now_ms + (uint64_t)hmi->atsha_period_ms;
    }
    rm_ui_pages_set_now(hmi->pages, now_ms);
    rm_ui_pages_tick(hmi->pages, now_ms);
    hmi_atsha_watchdog_step(hmi, now_ms);
    drained = rm_event_inbox_drain(hmi->inbox, 32u, 0u);
    if (hmi->cfg.hal != NULL) {
        keys = rm_hal_key_read(hmi->cfg.hal);
    }
    /*
     * UiTips() is modal: a wait-key tip dismisses on the FIRST key or on
     * timeout expiry, and the dismissal key is consumed so it can never
     * leak to the underlying page.  Non-wait tips swallow keys while
     * visible, matching the golden ui_tips_pause() sleep.
     */
    (void)rm_mutex_lock(&hmi->lock);
    tip = hmi->tip_active;
    if (tip) {
        if (keys != 0u) {
            keys = 0u;
            if (hmi->tip_wait_key) {
                hmi->tip_active = 0;
                hmi->tip_wait_key = 0;
                tip = 0;
                dismiss_refresh = 1;
                tip_finished = 1;
            }
        }
        if (tip && now_ms >= hmi->tip_until_ms) {
            hmi->tip_active = 0;
            hmi->tip_wait_key = 0;
            tip = 0;
            dismiss_refresh = 1;
            tip_finished = 1;
        }
    }
    (void)rm_mutex_unlock(&hmi->lock);
    /*
     * Golden UiTips() is a blocking ui_tips_pause(): the statements after
     * the call (developer RFID 0x1606, coredump_test()) run only once the
     * modal tip has ended.  Notify the page model outside the HMI lock.
     */
    if (tip_finished && hmi->pages != NULL) {
        rm_ui_pages_tip_finished(hmi->pages);
    }
    if (!hmi_is_on_page(hmi, "ApiModePage") ||
        rm_ui_pages_in_game_area(hmi->pages) || (keys & RM_UI_KEY_ESC) != 0u) {
        hmi->api_confirm = 0;
    }
    if (!tip && hmi->cfg.api_request != NULL &&
        hmi_is_on_page(hmi, "ApiModePage") && !rm_ui_pages_in_game_area(hmi->pages) &&
        (keys & (RM_UI_KEY_ENTER | RM_UI_KEY_ESC | RM_UI_KEY_UP | RM_UI_KEY_DOWN)) ==
            RM_UI_KEY_ENTER && api.restart_seconds == 0u) {
        if (hmi->api_confirm) {
            hmi->cfg.api_request(hmi->cfg.user);
        }
        hmi->api_confirm = !hmi->api_confirm;
        rm_ui_nav_key_timeout_reset(hmi->nav);
        keys = 0u;
    }
    if (!tip && hmi->cfg.hal != NULL) {
        if (keys != 0u) {
            (void)rm_ui_nav_key(hmi->nav, keys);
        } else {
            (void)rm_ui_nav_idle_tick(hmi->nav);
        }
    }
    (void)rm_mutex_lock(&hmi->lock);
    refresh = 0;
    hmi->refresh_ticks++;
    if (hmi->refresh_ticks >= HMI_REFRESH_TICKS) {
        hmi->refresh_ticks = 0u;
        refresh = 1;
    }
    /*
     * P1-2: golden gui_loop resets refresh_tick on every failed ATSHA
     * watchdog pass, so an ordinary page refresh never runs while the
     * self-test is failing (cluster_05_ui_pages.c:3556-3576).  Once the
     * fault clears, the normal 100 ms cadence resumes.
     */
    if (hmi->atsha_fault) {
        hmi->refresh_ticks = 0u;
        refresh = 0;
    }
    (void)rm_mutex_unlock(&hmi->lock);
    refresh = refresh || dismiss_refresh;
    if (hmi->atsha_fault) {
        refresh = 0;
    }
    if (tip) {
        if (refresh) {
            rm_hmi_oled_lock(hmi);
            hmi_draw_tip(hmi);
            rm_hmi_oled_unlock(hmi);
        }
        return drained;
    }
    if (refresh) {
        rm_hmi_oled_lock(hmi);
        hmi->refresh_runs++;
        if (hmi->cfg.api_status == NULL || !hmi_api_screen(hmi, &api)) {
            rm_ui_nav_refresh(hmi->nav);
        }
        rm_hmi_oled_unlock(hmi);
    }
    return drained;
}

/* ------------------------------------------------------------------ */
/* Accessors and helpers                                               */
/* ------------------------------------------------------------------ */

rm_canvas_t *rm_hmi_canvas(rm_hmi_t *hmi)
{
    return hmi == NULL ? NULL : hmi->canvas;
}

rm_ui_i18n_t *rm_hmi_i18n(rm_hmi_t *hmi)
{
    return hmi == NULL ? NULL : hmi->i18n;
}

rm_ui_nav_t *rm_hmi_nav(rm_hmi_t *hmi)
{
    return hmi == NULL ? NULL : hmi->nav;
}

rm_ui_pages_t *rm_hmi_pages(rm_hmi_t *hmi)
{
    return hmi == NULL ? NULL : hmi->pages;
}

void rm_hmi_set_language(rm_hmi_t *hmi, int lang_index)
{
    if (hmi == NULL) {
        return;
    }
    rm_ui_i18n_language_update(hmi->i18n, lang_index);
    rm_ui_pages_relabel(hmi->pages);
    rm_ui_page_set_event(rm_ui_nav_current(hmi->nav), 1u);
}

void rm_hmi_inject_key(rm_hmi_t *hmi, uint32_t key_bits)
{
    int tip;
    int dismiss = 0;

    if (hmi == NULL) {
        return;
    }
    (void)rm_mutex_lock(&hmi->lock);
    tip = hmi->tip_active;
    if (tip && key_bits != 0u) {
        /* Modal tip: consume the key; a wait-key tip is dismissed. */
        if (hmi->tip_wait_key) {
            hmi->tip_active = 0;
            hmi->tip_wait_key = 0;
            dismiss = 1;
        }
        key_bits = 0u;
    }
    (void)rm_mutex_unlock(&hmi->lock);
    if (dismiss && hmi->pages != NULL) {
        rm_ui_pages_tip_finished(hmi->pages);
    }
    if (key_bits != 0u && rm_ui_nav_key(hmi->nav, key_bits) != 0) {
        (void)rm_mutex_lock(&hmi->lock);
        hmi->tip_wait_key = 0;
        (void)rm_mutex_unlock(&hmi->lock);
    }
    if (dismiss || key_bits != 0u) {
        rm_ui_nav_refresh(hmi->nav);
    }
}

void rm_hmi_set_refresh_stop(rm_hmi_t *hmi, int stop)
{
    if (hmi != NULL) {
        rm_canvas_set_refresh_stopped(hmi->canvas, stop);
    }
}

void rm_hmi_show_update_screen(rm_hmi_t *hmi)
{
    const char *text;
    int was_stopped;

    if (hmi == NULL || hmi->canvas == NULL) {
        return;
    }
    /*
     * Golden app_update_mode_enter_handle(): set_ui_refresh_stop(1);
     * oled_clear(0); buffer_TextPrintf(0,0,0,0,TIPS_UPDATING);
     * oled_enable(); oled_refresh().
     */
    rm_hmi_set_refresh_stop(hmi, 1);
    text = hmi->i18n != NULL
               ? rm_ui_i18n_str(hmi->i18n, RM_UI_TEXT_TIPS_UPDATING)
               : "Updating...";
    rm_hmi_oled_lock(hmi);
    /* Golden oled_enable(): the ATSHA pause hook may have disabled it. */
    if (hmi->cfg.hal != NULL && hmi->cfg.hal->ops->oled_enable != NULL) {
        (void)hmi->cfg.hal->ops->oled_enable(hmi->cfg.hal);
    }
    rm_canvas_clear(hmi->canvas, 0);
    (void)rm_canvas_gb_text(hmi->canvas, 0, 0, text, 0);
    rm_canvas_invalidate(hmi->canvas);
    /* The explicit golden oled_refresh() is not gated by the GUI flag. */
    was_stopped = rm_canvas_refresh_stopped(hmi->canvas);
    rm_canvas_set_refresh_stopped(hmi->canvas, 0);
    (void)rm_canvas_flush(hmi->canvas);
    rm_canvas_set_refresh_stopped(hmi->canvas, was_stopped);
    rm_hmi_oled_unlock(hmi);
}

void rm_hmi_get_key_raw_value(rm_hmi_t *hmi, int keys[4])
{
    static const unsigned k_pins[4] = {0x10u, 0x0eu, 0x0cu, 0x0bu};

    if (keys == NULL) {
        return;
    }
    keys[0] = 0;
    keys[1] = 0;
    keys[2] = 0;
    keys[3] = 0;
    if (hmi == NULL || hmi->cfg.hal == NULL) {
        return;
    }
    keys[0] = rm_hal_key_read_raw(hmi->cfg.hal, k_pins[0]) == 0;
    keys[1] = rm_hal_key_read_raw(hmi->cfg.hal, k_pins[1]) == 0;
    keys[2] = rm_hal_key_read_raw(hmi->cfg.hal, k_pins[2]) == 0;
    keys[3] = rm_hal_key_read_raw(hmi->cfg.hal, k_pins[3]) == 0;
}

uint32_t rm_hmi_last_set_page_rc(const rm_hmi_t *hmi)
{
    return hmi == NULL ? 0xffffffffu : (uint32_t)hmi->last_enter_result;
}

unsigned rm_hmi_page_query_count(const rm_hmi_t *hmi)
{
    return hmi == NULL ? 0u : hmi->page_queries;
}

void rm_hmi_oled_lock(rm_hmi_t *hmi)
{
    if (hmi != NULL) {
        (void)rm_mutex_lock(&hmi->oled_lock);
    }
}

void rm_hmi_oled_unlock(rm_hmi_t *hmi)
{
    if (hmi != NULL) {
        (void)rm_mutex_unlock(&hmi->oled_lock);
    }
}

uint32_t rm_hmi_atsha_err_count(const rm_hmi_t *hmi)
{
    return hmi == NULL ? 0u : hmi->atsha_err_count;
}

uint32_t rm_hmi_refresh_runs(const rm_hmi_t *hmi)
{
    return hmi == NULL ? 0u : hmi->refresh_runs;
}

int rm_hmi_atsha_fault(const rm_hmi_t *hmi)
{
    return hmi == NULL ? 0 : hmi->atsha_fault;
}

unsigned rm_hmi_atsha_watchdog_runs(const rm_hmi_t *hmi)
{
    return hmi == NULL ? 0u : hmi->atsha_watchdog_runs;
}
