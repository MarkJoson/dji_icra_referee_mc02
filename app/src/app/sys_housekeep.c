/*
 * RM MC02 v2 - Wi-Fi manager, NTP supervision and 100 ms housekeeping.
 *
 * The Wi-Fi state machine follows the golden cluster_07_comm.c:
 *   wifi_get_link_info_pre()  runs "iwinfo" and stores the complete output
 *                             in /tmp/wifi.info (required by qemu_smoke.sh)
 *   wifi_get_link_info()      parses Link Quality, Signal, SSID and
 *                             Bit Rate from that file
 *   WIFI_UpdateConnStat()     refreshes RSSI/signal/rate and classifies
 *                             the SSID into the golden type values 0..5
 *
 * The loop cadence and counters are those of app_main_loop():
 *   Wi-Fi pre at counter 10, status at counter 0 (2 s cycle; -2 re-arms
 *   after 1.1 s), USB and 0x2e progress every 11 ticks, IR every 200 ms.
 */
#include "rm/app/housekeep.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#include "rm/config.h"
#include "rm/core/endian.h"
#include "rm/osal/osal.h"
#include "rm/osal/proc_exec.h"
#include "rm/api/api_mode.h"

#define HK_SSID_UNKNOWN "uNkNoWn1297nxiFwp2Lk"
#define HK_SSID_GAME_AREA "RM-GAME-AREA"
#define HK_SSID_READY_AREA "RM-READY-AREA"
#define HK_SSID_GAME_AP "Game_AP"
#define HK_SSID_READY_AP "Ready_AP"
#define HK_PSK_OFFICIAL "rmRM2016"
#define HK_PSK_UNOFFICIAL "rmRM12345678"
#define HK_PSK_CUSTOMER "12345678"
#define HK_WIFI_INFO_CAP 1024u
#define HK_WIFI_FILE_CAP 2048u
#define HK_WIFI_SCAN_MAX 32u
#define HK_WIFI_SSID_MAX 33u
#define HK_WIFI_SCAN_CAP 8192u

struct rm_housekeep {
    rm_housekeep_cfg_t cfg;
    rm_thread_t thread;
    int running;
    uint32_t tick_ms;

    rm_mutex_t wifi_lock;
    int wifi_events_started;
    uint8_t setup_type;
    uint8_t cur_type;
    uint8_t rssi;
    uint8_t signal;
    uint16_t rate;
    char setup_ssid[32];
    char cur_ssid[32];
    char force_ssid[32];
    int force_state;
    int force_connected;
    uint8_t force_setup;
    uint8_t force_cur;
    uint8_t force_rssi;
    int wifi_info_fresh;
    int scan_status;
    uint8_t scan_test_mode; /* wifi_scan_ssid_test_set() canned scan */
    uint32_t scan_count;
    char scan_ssid[HK_WIFI_SCAN_MAX][HK_WIFI_SSID_MAX];

    /* Retained "iw event" diagnostics (golden wifi_event_catch_deamon). */
    uint32_t event_reason;
    uint32_t event_status;
    uint32_t event_reason_count;
    uint32_t event_status_count;

    uint16_t wifi_tick;
    uint16_t usb_tick;
    uint16_t progress_tick;
    uint16_t startup_tick;
    int ir_toggle;
    int usb_latched;

    uint32_t ntp_main;
    uint32_t ntp_backup;
    int ntp_active;
    uint32_t ntp_grace; /* remaining 1 s monitor grace ticks */
    uint64_t ntp_next_ms; /* next 1 s monitor deadline */
    uint32_t ntp_restarts;
    int ntp_started;

    uint32_t wifi_pre_count;
    uint32_t wifi_stat_count;
    uint32_t progress_count;
    uint32_t usb_count;
    uint32_t ir_count;
    uint32_t wifi_writes;
    uint64_t now_ms;
};

/* ------------------------------------------------------------------ */
/* Text helpers                                                        */
/* ------------------------------------------------------------------ */

static int ci_find(const char *haystack, const char *needle)
{
    size_t nlen = strlen(needle);
    const char *p;

    for (p = haystack; *p != '\0'; p++) {
        size_t i;
        int match = 1;

        for (i = 0u; i < nlen; i++) {
            unsigned char a = (unsigned char)p[i];
            unsigned char b = (unsigned char)needle[i];

            if (a == 0u) {
                match = 0;
                break;
            }
            if (tolower(a) != tolower(b)) {
                match = 0;
                break;
            }
        }
        if (match) {
            return (int)(p - haystack);
        }
    }
    return -1;
}

/* Split a line into whitespace tokens; returns the token count (max max). */
static unsigned tokenize(char *line, char *tokens[], unsigned max)
{
    unsigned count = 0u;
    char *save = NULL;
    char *tok;

    for (tok = strtok_r(line, " \t\r\n", &save); tok != NULL;
         tok = strtok_r(NULL, " \t\r\n", &save)) {
        if (count < max) {
            tokens[count] = tok;
        }
        count++;
    }
    return count;
}

/*
 * find_token(): copy the whitespace token at `index` of the first line
 * containing `key` (case-insensitive) into out.  Returns 1 on success.
 * The input buffer is modified by tokenization.
 */
static int find_token(char *text, const char *key, unsigned index,
                      char *out, size_t cap)
{
    char line[512];
    char *p = text;

    while (*p != '\0') {
        size_t len = 0u;

        while (p[len] != '\0' && p[len] != '\n' && len + 1u < sizeof(line)) {
            len++;
        }
        memcpy(line, p, len);
        line[len] = '\0';
        if (ci_find(line, key) >= 0) {
            char *tokens[12];
            unsigned count = tokenize(line, tokens, 12u);

            if (index < count) {
                (void)snprintf(out, cap, "%s", tokens[index]);
                return 1;
            }
            return 0;
        }
        p += len;
        if (*p == '\n') {
            p++;
        }
    }
    return 0;
}

static int find_ssid(char *text, char *out, size_t cap)
{
    char *p = text;
    int offset;

    while (*p != '\0') {
        size_t len = 0u;

        while (p[len] != '\0' && p[len] != '\n') {
            len++;
        }
        if (ci_find(p, "ssid") >= 0) {
            offset = ci_find(p, "ssid:");
            if (offset < 0) {
                offset = ci_find(p, "essid:");
            }
            if (offset >= 0) {
                char *value = p + offset;
                size_t used = 0u;

                while (*value != '\0' && *value != '\n' && *value != ':') {
                    value++;
                }
                if (*value == ':') {
                    value++;
                }
                while (*value == ' ' || *value == '\t' ||
                       *value == '"') {
                    value++;
                }
                while (*value != '\0' && *value != '\n' &&
                       *value != '"' && used + 1u < cap) {
                    out[used++] = *value++;
                }
                while (used > 0u && (out[used - 1u] == ' ' ||
                                     out[used - 1u] == '\r')) {
                    used--;
                }
                out[used] = '\0';
                return 1;
            }
        }
        p += len;
        if (*p == '\n') {
            p++;
        }
    }
    out[0] = '\0';
    return 0;
}

/* ------------------------------------------------------------------ */
/* Wi-Fi                                                               */
/* ------------------------------------------------------------------ */

static void hk_set_ssid(char *dst, const char *src)
{
    (void)snprintf(dst, 32u, "%.31s", src != NULL ? src : "");
}

void rm_housekeep_wifi_init(rm_housekeep_t *hk)
{
    const char *ssid;

    if (hk == NULL) {
        return;
    }
    ssid = hk->cfg.sysparam != NULL
               ? rm_sysparam_get_remember_ssid(hk->cfg.sysparam)
               : HK_SSID_UNKNOWN;
    (void)rm_mutex_lock(&hk->wifi_lock);
    hk->setup_type = 0u;
    hk->cur_type = 0u;
    hk->rssi = 0u;
    hk->signal = 0u;
    hk->rate = 0u;
    hk_set_ssid(hk->setup_ssid, ssid != NULL ? ssid : HK_SSID_UNKNOWN);
    hk->cur_ssid[0] = '\0';
    hk->scan_status = 0;
    hk->scan_count = 0u;
    memset(hk->scan_ssid, 0, sizeof(hk->scan_ssid));
    hk->force_state = 0;
    (void)rm_mutex_unlock(&hk->wifi_lock);
}

static int hk_write_wifi_info(rm_housekeep_t *hk, const char *text)
{
    if (rm_file_write_str(RM_CFG_PATH_WIFI_INFO, text) != RM_OK) {
        return -1;
    }
    hk->wifi_writes++;
    return 0;
}

static void hk_wifi_clear_locked(rm_housekeep_t *hk)
{
    hk->cur_type = 0u;
    hk->rssi = 0u;
    hk->signal = 0u;
    hk->rate = 0u;
    hk->cur_ssid[0] = '\0';
}

static void hk_wifi_mark_disconnected(rm_housekeep_t *hk)
{
    (void)rm_mutex_lock(&hk->wifi_lock);
    hk_wifi_clear_locked(hk);
    (void)rm_mutex_unlock(&hk->wifi_lock);
}

int rm_housekeep_wifi_pre(rm_housekeep_t *hk)
{
    char *capture = NULL;
    size_t captured = 0u;
    const char *argv[] = {"iwinfo", NULL};
    int rc;

    if (hk == NULL) {
        return -1;
    }
    if (hk->cfg.skip_iwinfo) {
        rc = RM_ERR_NOENT;
    } else {
        capture = (char *)malloc(HK_WIFI_INFO_CAP);
        if (capture == NULL) {
            return -1;
        }
        rc = rm_proc_capture(argv, capture, HK_WIFI_INFO_CAP, &captured, 1,
                             HK_WIFI_INFO_CAP, NULL);
    }
    if (rc == RM_OK && captured > 0u) {
        int write_rc = hk_write_wifi_info(hk, capture);

        free(capture);
        /*
         * The update path re-reads /tmp/wifi.info, so freshness is only
         * honest when the capture was actually persisted.  A failed
         * write leaves the link explicitly stale/disconnected instead of
         * inventing state from an unwritten buffer.
         */
        hk->wifi_info_fresh = write_rc == 0 ? 1 : 0;
        hk->wifi_pre_count++;
        if (write_rc != 0) {
            hk_wifi_mark_disconnected(hk);
            return -1;
        }
        return 0;
    }
    free(capture);
    /*
     * No synthetic Linux association: when iwinfo fails (or the host test
     * explicitly skips it) the link is explicitly disconnected.  mock HAL
     * users drive Wi-Fi through rm_housekeep_wifi_set_state() instead.
     */
    hk->wifi_info_fresh = 0;
    hk_wifi_mark_disconnected(hk);
    hk->wifi_pre_count++;
    return -1;
}

static uint8_t hk_classify_ssid(rm_housekeep_t *hk, const char *ssid)
{
    uint8_t area = 0u;

    if (hk->cfg.game_state != NULL) {
        area = rm_game_state_get_area(hk->cfg.game_state);
    }
    if (ssid[0] == '\0' || strcmp(ssid, HK_SSID_UNKNOWN) == 0 ||
        strcmp(ssid, "unknown") == 0) {
        return 0u;
    }
    if (strcmp(ssid, HK_SSID_GAME_AREA) == 0 && area == 1u) {
        return 1u;
    }
    if (strcmp(ssid, HK_SSID_READY_AREA) == 0 &&
        (area == 2u || area == 3u)) {
        return 2u;
    }
    if (strcmp(ssid, HK_SSID_GAME_AP) == 0 && area == 4u) {
        return 3u;
    }
    if (strcmp(ssid, HK_SSID_READY_AP) == 0 &&
        (area == 5u || area == 6u)) {
        return 4u;
    }
    return 5u;
}

int rm_housekeep_wifi_update(rm_housekeep_t *hk)
{
    char *text;
    size_t length = 0u;
    char link[32];
    char signal[32];
    char rate[32];
    char ssid_copy[32];
    int rssi;
    int sig;
    int rate_val;
    int changed;

    if (hk == NULL) {
        return RM_WIFI_CONN_AGAIN;
    }
    (void)rm_mutex_lock(&hk->wifi_lock);
    if (hk->force_state) {
        hk->cur_type = hk->force_connected ? hk->force_cur : 0u;
        hk->setup_type = hk->force_setup;
        hk->rssi = hk->force_rssi;
        (void)snprintf(hk->cur_ssid, sizeof(hk->cur_ssid), "%.31s",
                       hk->force_ssid);
        (void)rm_mutex_unlock(&hk->wifi_lock);
        hk->wifi_stat_count++;
        return RM_OK;
    }
    (void)rm_mutex_unlock(&hk->wifi_lock);

    if (!hk->wifi_info_fresh) {
        /* No captured iwinfo output: leave the link explicitly disconnected. */
        hk_wifi_mark_disconnected(hk);
        hk->wifi_stat_count++;
        return RM_WIFI_CONN_AGAIN;
    }
    text = (char *)malloc(HK_WIFI_FILE_CAP);
    if (text == NULL) {
        return RM_WIFI_CONN_AGAIN;
    }
    if (rm_file_read(RM_CFG_PATH_WIFI_INFO, text, HK_WIFI_FILE_CAP - 1u,
                     &length) != RM_OK) {
        free(text);
        hk->wifi_info_fresh = 0;
        hk_wifi_mark_disconnected(hk);
        hk->wifi_stat_count++;
        return RM_WIFI_CONN_AGAIN;
    }
    text[length] = '\0';
    if (!find_token(text, "link", 5u, link, sizeof(link)) ||
        !find_token(text, "signal", 1u, signal, sizeof(signal)) ||
        !find_token(text, "bit rate", 2u, rate, sizeof(rate))) {
        free(text);
        hk->wifi_info_fresh = 0;
        hk_wifi_mark_disconnected(hk);
        hk->wifi_stat_count++;
        return RM_WIFI_CONN_AGAIN;
    }
    (void)find_ssid(text, ssid_copy, sizeof(ssid_copy));
    rssi = atoi(link);
    sig = atoi(signal);
    rate_val = atoi(rate);
    free(text);

    (void)rm_mutex_lock(&hk->wifi_lock);
    hk->rssi = (uint8_t)(rssi < 0 ? 0 : (rssi > 255 ? 255 : rssi));
    hk->signal = (uint8_t)(sig < 0 ? (uint8_t)(sig & 0xff)
                                   : (sig > 255 ? 255 : sig));
    hk->rate = (uint16_t)(rate_val < 0 ? 0
                                       : (rate_val > 65535 ? 65535
                                                           : rate_val));
    changed = hk->cur_ssid[0] == '\0' ||
              strncmp(hk->cur_ssid, ssid_copy, sizeof(hk->cur_ssid)) != 0;
    if (!changed) {
        (void)rm_mutex_unlock(&hk->wifi_lock);
        hk->wifi_stat_count++;
        return RM_OK;
    }
    hk_set_ssid(hk->cur_ssid, ssid_copy);
    hk->cur_type = hk_classify_ssid(hk, hk->cur_ssid);
    if (hk->cur_type == 0u) {
        hk->rssi = 0u;
        hk->signal = 0u;
        hk->rate = 0u;
    }
    (void)rm_mutex_unlock(&hk->wifi_lock);
    hk->wifi_stat_count++;
    return RM_OK;
}

void rm_housekeep_connect_type(rm_housekeep_t *hk, uint8_t ssid_type)
{
    const char *ssid;
    const char *psk;
    int scan_ssid = 1;
    char hostname[32];

    if (rm_api_mode_enabled() || hk == NULL) {
        return;
    }
    switch (ssid_type) {
    case 0u:
        ssid = HK_SSID_UNKNOWN;
        psk = "whatever";
        break;
    case 1u:
        ssid = HK_SSID_GAME_AREA;
        psk = HK_PSK_OFFICIAL;
        break;
    case 2u:
        ssid = HK_SSID_READY_AREA;
        psk = HK_PSK_OFFICIAL;
        break;
    case 3u:
        ssid = HK_SSID_GAME_AP;
        psk = HK_PSK_UNOFFICIAL;
        break;
    case 4u:
        ssid = HK_SSID_READY_AP;
        psk = HK_PSK_UNOFFICIAL;
        break;
    default:
        return;
    }
    (void)rm_mutex_lock(&hk->wifi_lock);
    hk->setup_type = ssid_type;
    hk_set_ssid(hk->setup_ssid, ssid);
    hk->force_state = 0;
    (void)rm_mutex_unlock(&hk->wifi_lock);
    if (hk->cfg.hal != NULL) {
        (void)hk->cfg.hal->ops->wifi_connect(hk->cfg.hal, ssid, psk,
                                             scan_ssid);
        (void)snprintf(hostname, sizeof(hostname), "Robot_%d",
                       hk->cfg.sysparam != NULL
                           ? (int)rm_sysparam_get_robot_id(hk->cfg.sysparam)
                           : 0);
        (void)hk->cfg.hal->ops->wifi_set_ip_dhcp(hk->cfg.hal, hostname);
    }
}

void rm_housekeep_connect_ssid(rm_housekeep_t *hk, const char *ssid)
{
    char hostname[32];

    if (rm_api_mode_enabled() || hk == NULL || ssid == NULL) {
        return;
    }
    (void)rm_mutex_lock(&hk->wifi_lock);
    hk->setup_type = RM_WIFI_SSID_OTHER;
    hk_set_ssid(hk->setup_ssid, ssid);
    hk->force_state = 0;
    (void)rm_mutex_unlock(&hk->wifi_lock);
    if (hk->cfg.hal != NULL) {
        (void)hk->cfg.hal->ops->wifi_connect(hk->cfg.hal, ssid,
                                             HK_PSK_CUSTOMER, 0);
        (void)snprintf(hostname, sizeof(hostname), "Robot_%d",
                       hk->cfg.sysparam != NULL
                           ? (int)rm_sysparam_get_robot_id(hk->cfg.sysparam)
                           : 0);
        (void)hk->cfg.hal->ops->wifi_set_ip_dhcp(hk->cfg.hal, hostname);
    }
}

void rm_housekeep_wifi_set_state(rm_housekeep_t *hk, int connected,
                                 uint8_t setup_type, uint8_t cur_type,
                                 uint8_t rssi, const char *ssid)
{
    if (hk == NULL) {
        return;
    }
    (void)rm_mutex_lock(&hk->wifi_lock);
    hk->force_state = 1;
    hk->force_connected = connected != 0;
    hk->force_setup = setup_type;
    hk->force_cur = cur_type;
    hk->force_rssi = rssi;
    hk_set_ssid(hk->force_ssid, ssid != NULL ? ssid : "");
    if (connected) {
        hk->setup_type = setup_type;
        hk->cur_type = cur_type;
        hk->rssi = rssi;
        hk_set_ssid(hk->setup_ssid, ssid);
        hk_set_ssid(hk->cur_ssid, ssid);
    } else {
        hk->cur_type = 0u;
        hk->rssi = 0u;
    }
    (void)rm_mutex_unlock(&hk->wifi_lock);
}

int rm_housekeep_wifi_cur_ssid_type(const rm_housekeep_t *hk)
{
    int value;

    if (hk == NULL) {
        return 0;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    value = hk->cur_type;
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return value;
}

int rm_housekeep_wifi_setup_ssid_type(const rm_housekeep_t *hk)
{
    int value;

    if (hk == NULL) {
        return 0;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    value = hk->setup_type;
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return value;
}

int rm_housekeep_wifi_rssi(const rm_housekeep_t *hk)
{
    int value;

    if (hk == NULL) {
        return 0;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    value = hk->rssi;
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return value;
}

int rm_housekeep_wifi_connected(const rm_housekeep_t *hk)
{
    return !rm_api_mode_enabled() && rm_housekeep_wifi_cur_ssid_type(hk) != 0;
}

const char *rm_housekeep_wifi_ssid(const rm_housekeep_t *hk)
{
    return hk == NULL ? "" : hk->cur_ssid;
}

int rm_housekeep_wifi_signal(const rm_housekeep_t *hk)
{
    int value;

    if (hk == NULL) {
        return 0;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    value = hk->signal;
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return value;
}

int rm_housekeep_wifi_rate(const rm_housekeep_t *hk)
{
    int value;

    if (hk == NULL) {
        return 0;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    value = hk->rate;
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return value;
}

void rm_housekeep_wifi_scan_test_set(rm_housekeep_t *hk, uint8_t mode)
{
    if (hk == NULL) {
        return;
    }
    (void)rm_mutex_lock(&hk->wifi_lock);
    hk->scan_test_mode = mode;
    (void)rm_mutex_unlock(&hk->wifi_lock);
}

uint8_t rm_housekeep_wifi_scan_test_mode(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->scan_test_mode;
}

int rm_housekeep_wifi_scan_start(rm_housekeep_t *hk)
{
    char *capture;
    size_t captured = 0u;
    char ssids[HK_WIFI_SCAN_MAX][HK_WIFI_SSID_MAX];
    uint32_t count = 0u;
    char *line;
    rm_err_t rc;

    if (rm_api_mode_enabled() || hk == NULL) {
        return RM_ERR_PARAM;
    }
    capture = (char *)malloc(HK_WIFI_SCAN_CAP);
    if (capture == NULL) {
        return RM_ERR_NOMEM;
    }
    memset(capture, 0, HK_WIFI_SCAN_CAP);
    if (hk->scan_test_mode != 0u) {
        /*
         * Golden WIFI_StartScanSsid() canned path:
         * g_wifi_scan_test_mode != 0 selects "Test1/Test2/Test3".
         */
        (void)snprintf(capture, HK_WIFI_SCAN_CAP,
                       "Test1\nTest2\nTest3\n");
    } else {
        if (hk->cfg.hal == NULL || hk->cfg.hal->ops->wifi_scan == NULL) {
            free(capture);
            return RM_ERR_NOENT;
        }
        rc = hk->cfg.hal->ops->wifi_scan(hk->cfg.hal, capture,
                                         HK_WIFI_SCAN_CAP - 1u,
                                         &captured);
        if (rc != RM_OK) {
            free(capture);
            (void)rm_mutex_lock(&hk->wifi_lock);
            hk->scan_status = 1;
            hk->scan_count = 0u;
            (void)rm_mutex_unlock(&hk->wifi_lock);
            return rc;
        }
    }
    line = capture;
    while (line != NULL && *line != '\0' && count < HK_WIFI_SCAN_MAX) {
        char *next = strchr(line, '\n');
        size_t length;

        if (next != NULL) {
            *next = '\0';
            next++;
        }
        while (*line == ' ' || *line == '\t' || *line == '\r') {
            line++;
        }
        length = strlen(line);
        while (length > 0u && (line[length - 1u] == '\r' ||
                               line[length - 1u] == ' ')) {
            line[--length] = '\0';
        }
        if (length > 0u) {
            (void)snprintf(ssids[count], sizeof(ssids[count]), "%s", line);
            count++;
        }
        line = next;
    }
    free(capture);
    (void)rm_mutex_lock(&hk->wifi_lock);
    memset(hk->scan_ssid, 0, sizeof(hk->scan_ssid));
    if (count > 0u) {
        memcpy(hk->scan_ssid, ssids, count * sizeof(ssids[0]));
    }
    hk->scan_count = count;
    hk->scan_status = count > 0u ? 2 : 1;
    (void)rm_mutex_unlock(&hk->wifi_lock);
    return count > 0u ? RM_OK : RM_ERR_NOENT;
}

int rm_housekeep_wifi_scan_status(const rm_housekeep_t *hk)
{
    int status;

    if (hk == NULL) {
        return 0;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    status = hk->scan_status;
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return status;
}

uint32_t rm_housekeep_wifi_scan_count(const rm_housekeep_t *hk)
{
    uint32_t count;

    if (hk == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    count = hk->scan_count;
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return count;
}

const char *rm_housekeep_wifi_scan_ssid(const rm_housekeep_t *hk,
                                       uint32_t index)
{
    const char *value = "";

    if (hk == NULL) {
        return "";
    }
    (void)rm_mutex_lock((rm_mutex_t *)&hk->wifi_lock);
    if (index < hk->scan_count) {
        value = hk->scan_ssid[index];
    }
    (void)rm_mutex_unlock((rm_mutex_t *)&hk->wifi_lock);
    return value;
}

int rm_housekeep_link_allowed(rm_housekeep_t *hk, uint8_t port)
{
    /* UART1, USB and IPC are never gated; the four network ports require a
     * classified SSID (WIFI_GetCurConnSsidType() != 0). */
    if (port == 0u || port == 1u || port == 4u) {
        return 1;
    }
    return !rm_api_mode_enabled() && rm_housekeep_wifi_cur_ssid_type(hk) != 0;
}

/* ------------------------------------------------------------------ */
/* USB / NTP / coredump                                                */
/* ------------------------------------------------------------------ */

void rm_housekeep_usb_tick(rm_housekeep_t *hk)
{
    int count = 0;

    if (hk == NULL || hk->cfg.hal == NULL) {
        return;
    }
    hk->usb_count++;
    if (hk->cfg.hal->ops->usb_pool_count(hk->cfg.hal, &count) != RM_OK) {
        return;
    }
    /*
     * Golden usb_loop_handler() hysteresis: latch once when the TD pool
     * reaches the high-water mark and release the latch below the low-water
     * mark.  There is exactly one recovery flag; it is consumed by
     * transport_mux, which clears it only after a successful USB reopen.
     */
    if (hk->usb_latched == 0) {
        /*
         * Golden: k_usb_pool_hi < pool_count, i.e. strictly count > 34
         * (35 or more); the release is strictly count < 35.  There is no
         * latch/unlatch toggling while the count stays at 34.
         */
        if (count > RM_CFG_USB_POOL_HIGH) {
            hk->usb_latched = 1;
            if (hk->cfg.engine != NULL) {
                rm_proto_engine_set_usb_reset_pending(hk->cfg.engine, 1);
            } else {
                (void)hk->cfg.hal->ops->usb_reset(hk->cfg.hal);
            }
        }
    } else if (count < RM_CFG_USB_POOL_LOW) {
        /*
         * Release only the housekeeping latch so a later high-water event
         * can request another recovery.  The pending flag itself belongs
         * to transport_mux and is cleared there solely after a successful
         * USB reopen (golden g_com_usb_reset_pending).
         */
        hk->usb_latched = 0;
    }
}

int rm_housekeep_usb_latched(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0 : hk->usb_latched;
}

void rm_housekeep_ntp_init(rm_housekeep_t *hk)
{
    uint32_t main_ip;

    if (hk == NULL) {
        return;
    }
    main_ip = hk->cfg.sysparam != NULL
                  ? rm_sysparam_get_ntp_ip(hk->cfg.sysparam)
                  : 0u;
    if (main_ip == 0u) {
        main_ip = RM_CFG_PEER_IP;
    }
    hk->ntp_main = main_ip;
    hk->ntp_backup = RM_IP4(192, 168, 1, 1);
    hk->ntp_grace = 0;
    hk->ntp_next_ms = 0u;
    hk->ntp_started = 0;
    hk->ntp_active = 0;
    if (hk->cfg.skip_ntp || hk->cfg.hal == NULL) {
        hk->ntp_active = 0;
        return;
    }
    if (hk->cfg.hal->ops->ntp_start(hk->cfg.hal, hk->ntp_main,
                                    hk->ntp_backup) == RM_OK) {
        hk->ntp_active = 1;
        hk->ntp_started = 1;
        hk->ntp_grace = 11; /* golden 11 s grace before monitoring */
    }
}

int rm_housekeep_ntp_running(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0 : hk->ntp_active;
}

static void hk_ntp_step(rm_housekeep_t *hk, uint64_t now_ms)
{
    uint32_t main_ip;

    if (hk == NULL || hk->cfg.hal == NULL || hk->cfg.skip_ntp) {
        return;
    }
    /*
     * Golden ntp_monitor_thread() runs once per second (sleep(1)), not on
     * the 100 ms housekeeping tick.  Use a monotonic phase-preserving 1 s
     * deadline: a late tick must not push every following deadline back.
     */
    if (hk->ntp_next_ms != 0u && now_ms < hk->ntp_next_ms) {
        return;
    }
    {
        /*
         * P2-2: advance by whole 1,000 ms periods measured from the old
         * deadline, preserving the grid.  Servicing a 2000 ms deadline
         * at 3250 ms schedules 4000 ms (not 4250 ms); only one catch-up
         * iteration runs, matching the golden sleep(1) loop.
         */
        uint64_t missed = (now_ms - hk->ntp_next_ms) / 1000u + 1u;

        hk->ntp_next_ms += missed * 1000u;
    }
    main_ip = hk->cfg.sysparam != NULL
                  ? rm_sysparam_get_ntp_ip(hk->cfg.sysparam)
                  : 0u;
    if (main_ip == 0u) {
        main_ip = RM_CFG_PEER_IP;
    }
    if (main_ip != hk->ntp_main) {
        hk->ntp_main = main_ip;
        (void)hk->cfg.hal->ops->ntp_stop(hk->cfg.hal);
        if (hk->cfg.hal->ops->ntp_start(hk->cfg.hal, hk->ntp_main,
                                        hk->ntp_backup) == RM_OK) {
            hk->ntp_started = 1;
            hk->ntp_active = 1;
            hk->ntp_grace = 11;
        } else {
            hk->ntp_started = 0;
            hk->ntp_active = 0;
        }
        hk->ntp_restarts++;
        return;
    }
    if (!hk->ntp_started) {
        /*
         * Golden monitor retries system(start_cmd) every iteration after
         * the grace period when the daemon is absent.  v2 has a real
         * start result, so retry the initial start on every 1 s tick.
         */
        if (hk->cfg.hal->ops->ntp_start(hk->cfg.hal, hk->ntp_main,
                                        hk->ntp_backup) == RM_OK) {
            hk->ntp_started = 1;
            hk->ntp_active = 1;
            hk->ntp_grace = 11;
        }
        return;
    }
    if (hk->ntp_grace > 0) {
        hk->ntp_grace--;
        return;
    }
    if (hk->ntp_started) {
        int running = 0;

        if (hk->cfg.hal->ops->ntp_is_running(hk->cfg.hal, hk->ntp_main,
                                             hk->ntp_backup,
                                             &running) == RM_OK &&
            !running) {
            (void)hk->cfg.hal->ops->ntp_stop(hk->cfg.hal);
            (void)hk->cfg.hal->ops->ntp_start(hk->cfg.hal, hk->ntp_main,
                                              hk->ntp_backup);
            hk->ntp_restarts++;
        }
    }
    hk->ntp_grace = 11;
}

void rm_housekeep_coredump_init(rm_housekeep_t *hk)
{
    int enable = 0;

    if (hk == NULL || hk->cfg.hal == NULL) {
        return;
    }
    if (hk->cfg.sysparam != NULL) {
        enable = rm_sysparam_get_coredump_enable(hk->cfg.sysparam) != 0;
    }
    (void)hk->cfg.hal->ops->coredump_enable(hk->cfg.hal, enable, 0);
}

/* ------------------------------------------------------------------ */
/* Wi-Fi event daemon                                                  */
/* ------------------------------------------------------------------ */

/* Parse "<key>[: ]<number>" from an "iw event" line. */
static int hk_event_number(const char *line, const char *key, uint32_t *out)
{
    int offset = ci_find(line, key);

    if (offset < 0) {
        return 0;
    }
    {
        const char *p = line + offset + strlen(key);
        int i;

        for (i = 0; i < 32 && *p != '\0'; i++) {
            if (*p >= '0' && *p <= '9') {
                *out = (uint32_t)strtoul(p, NULL, 10);
                return 1;
            }
            p++;
        }
    }
    return 0;
}

static void hk_wifi_events(rm_housekeep_t *hk, size_t *consumed)
{
    char line[256];
    int i;

    if (hk->cfg.hal == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        uint32_t value;
        int rc = hk->cfg.hal->ops->wifi_event_read(hk->cfg.hal, line,
                                                   sizeof(line));

        if (rc <= 0) {
            break;
        }
        (*consumed)++;
        /*
         * Retain the parsed disconnect reason and status codes instead of
         * discarding them (golden wifi_event_catch_deamon keeps the last
         * reason in g_wifi_auth_status).
         */
        if (hk_event_number(line, "reason", &value)) {
            hk->event_reason = value;
            hk->event_reason_count++;
        }
        if (hk_event_number(line, "status", &value)) {
            hk->event_status = value;
            hk->event_status_count++;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Startup work-mode trigger (module_mon 10 s countdown)               */
/* ------------------------------------------------------------------ */

static void hk_startup_work_mode(rm_housekeep_t *hk)
{
    int fun_en;
    uint8_t area;
    int work_mode;

    if (hk->cfg.game_ctx == NULL || hk->cfg.game_state == NULL) {
        return;
    }
    fun_en = hk->cfg.sysparam != NULL
                 ? rm_sysparam_get_fun_en(hk->cfg.sysparam, 0)
                 : 0;
    area = rm_game_state_get_area(hk->cfg.game_state);
    work_mode = (int)rm_game_state_get_work_mode(hk->cfg.game_state);
    if (rm_api_mode_enabled()) {
        return;
    }
    if (fun_en == 0) {
        if (area != 0u || work_mode != 0) {
            return;
        }
        rm_game_prepare_work_mode(hk->cfg.game_ctx, 7u);
    } else {
        rm_game_enter_offline_mode(hk->cfg.game_ctx);
    }
}

/* ------------------------------------------------------------------ */
/* Lifecycle and step                                                  */
/* ------------------------------------------------------------------ */

rm_housekeep_t *rm_housekeep_create(const rm_housekeep_cfg_t *cfg)
{
    rm_housekeep_t *hk;

    if (cfg == NULL || cfg->hal == NULL) {
        return NULL;
    }
    hk = (rm_housekeep_t *)calloc(1u, sizeof(*hk));
    if (hk == NULL) {
        return NULL;
    }
    hk->cfg = *cfg;
    hk->tick_ms = cfg->tick_ms != 0u ? cfg->tick_ms : 100u;
    if (rm_mutex_init(&hk->wifi_lock) != RM_OK) {
        free(hk);
        return NULL;
    }
    hk->wifi_tick = 0x14u;
    hk->usb_tick = 10u;
    hk->progress_tick = 10u;
    hk->startup_tick = 101u;
    hk->ntp_grace = 11;
    hk->usb_latched = 0;
    rm_housekeep_wifi_init(hk);
    return hk;
}

void rm_housekeep_destroy(rm_housekeep_t *hk)
{
    if (hk == NULL) {
        return;
    }
    rm_housekeep_stop(hk);
    if (hk->cfg.hal != NULL) {
        (void)hk->cfg.hal->ops->wifi_event_stop(hk->cfg.hal);
        if (hk->ntp_started) {
            (void)hk->cfg.hal->ops->ntp_stop(hk->cfg.hal);
        }
    }
    (void)rm_mutex_destroy(&hk->wifi_lock);
    free(hk);
}

static void *hk_thread_main(void *arg)
{
    rm_housekeep_t *hk = (rm_housekeep_t *)arg;

    while (hk->running) {
        (void)rm_housekeep_step(hk, rm_now_ms());
        rm_sleep_ms(hk->tick_ms);
    }
    return NULL;
}

rm_err_t rm_housekeep_start(rm_housekeep_t *hk)
{
    if (hk == NULL) {
        return RM_ERR_PARAM;
    }
    if (hk->running) {
        return RM_OK;
    }
    if (!rm_api_mode_enabled() && hk->cfg.hal != NULL) {
        hk->wifi_events_started =
            hk->cfg.hal->ops->wifi_event_start(hk->cfg.hal) == RM_OK;
    }
    if (!rm_api_mode_enabled()) {
        rm_housekeep_ntp_init(hk);
    }
    rm_housekeep_coredump_init(hk);
    hk->running = 1;
    if (rm_thread_start(&hk->thread, hk_thread_main, hk,
                        "rm_housekeep") != RM_OK) {
        hk->running = 0;
        return RM_ERR;
    }
    return RM_OK;
}

void rm_housekeep_stop(rm_housekeep_t *hk)
{
    if (hk == NULL || !hk->running) {
        return;
    }
    hk->running = 0;
    (void)rm_thread_join(&hk->thread, NULL);
    if (hk->cfg.hal != NULL) {
        (void)hk->cfg.hal->ops->wifi_event_stop(hk->cfg.hal);
        if (hk->ntp_started) {
            (void)hk->cfg.hal->ops->ntp_stop(hk->cfg.hal);
            hk->ntp_started = 0;
        }
    }
}

int rm_housekeep_is_running(const rm_housekeep_t *hk)
{
    return hk != NULL && hk->running;
}

static void hk_progress_send(rm_housekeep_t *hk)
{
    rm_proto_sendcfg_t cfg;
    uint8_t payload[1];

    if (hk->cfg.engine == NULL || hk->cfg.game_state == NULL) {
        return;
    }
    payload[0] = rm_game_state_get_progress(hk->cfg.game_state);
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V0;
    cfg.receiver_robot_type = 0xffu;
    cfg.receiver_module_type = 7u;
    cfg.receiver_module_attr = 0x1fu;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    (void)rm_proto_send_v0(hk->cfg.engine, &cfg, 0x002eu, payload, 1u);
    hk->progress_count++;
}

size_t rm_housekeep_step(rm_housekeep_t *hk, uint64_t now_ms)
{
    size_t consumed = 0u;
    rm_proto_sendcfg_t cfg;

    if (hk == NULL) {
        return 0u;
    }
    hk->now_ms = now_ms;

    if (!rm_api_mode_enabled()) {
        /* Wi-Fi pre/update counters (golden app_main_loop). */
        if (hk->wifi_tick == 10u) {
            hk->wifi_tick = 9u;
            (void)rm_housekeep_wifi_pre(hk);
        } else if (hk->wifi_tick == 0u) {
            (void)rm_housekeep_wifi_update(hk);
            if (rm_housekeep_wifi_update(hk) == RM_WIFI_CONN_AGAIN) {
                hk->wifi_tick = 10u;
            } else {
                hk->wifi_tick = 19u;
            }
        } else {
            hk->wifi_tick--;
        }
        hk_wifi_events(hk, &consumed);

    } else {
        if (hk->wifi_events_started) {
            (void)hk->cfg.hal->ops->wifi_event_stop(hk->cfg.hal);
            hk->wifi_events_started = 0;
        }
        if (hk->ntp_started) {
            (void)hk->cfg.hal->ops->ntp_stop(hk->cfg.hal);
            hk->ntp_started = 0;
            hk->ntp_active = 0;
        }
    }

    if (hk->usb_tick == 0u) {
        hk->usb_tick = 10u;
        rm_housekeep_usb_tick(hk);
    } else {
        hk->usb_tick--;
    }

    if (hk->progress_tick == 0u) {
        hk->progress_tick = 10u;
        hk_progress_send(hk);
    } else {
        hk->progress_tick--;
    }

    if (hk->startup_tick > 0u) {
        hk->startup_tick--;
        if (hk->startup_tick == 1u) {
            hk_startup_work_mode(hk);
        }
    }
    if (!rm_api_mode_enabled()) {
        hk_ntp_step(hk, now_ms);
    }

    hk->ir_toggle = !hk->ir_toggle;
    if (hk->ir_toggle) {
        if (hk->cfg.armor != NULL) {
            /*
             * Golden loop always runs IR_UpdateData() then IR_GetCode();
             * an empty poll therefore clears the verified code as well.
             */
            (void)rm_ir_update(hk->cfg.armor);
            (void)rm_ir_get_code(hk->cfg.armor);
            hk->ir_count++;
        }
    }
    RM_UNUSED(cfg);
    return consumed;
}

/* ------------------------------------------------------------------ */
/* Diagnostics                                                         */
/* ------------------------------------------------------------------ */

uint32_t rm_housekeep_wifi_pre_count(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->wifi_pre_count;
}

uint32_t rm_housekeep_wifi_stat_count(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->wifi_stat_count;
}

uint32_t rm_housekeep_progress_count(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->progress_count;
}

uint32_t rm_housekeep_usb_tick_count(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->usb_count;
}

uint32_t rm_housekeep_ir_tick_count(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->ir_count;
}

uint32_t rm_housekeep_wifi_info_writes(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->wifi_writes;
}

uint32_t rm_housekeep_ntp_restarts(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->ntp_restarts;
}

uint64_t rm_housekeep_ntp_next_ms(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->ntp_next_ms;
}

uint32_t rm_housekeep_wifi_event_reason(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->event_reason;
}

uint32_t rm_housekeep_wifi_event_status(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->event_status;
}

uint32_t rm_housekeep_wifi_event_reason_count(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->event_reason_count;
}

uint32_t rm_housekeep_wifi_event_status_count(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0u : hk->event_status_count;
}

int rm_housekeep_wifi_info_fresh(const rm_housekeep_t *hk)
{
    return hk == NULL ? 0 : hk->wifi_info_fresh;
}
