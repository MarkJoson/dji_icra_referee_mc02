/*
 * RM MC02 v2 - module monitor service and module error-code registry.
 */
#include "rm/api/api_mode.h"
#include "rm/domain/module_mon.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/config.h"
#include "rm/core/endian.h"
#include "rm/domain/module_bits.h"
#include "rm/osal/osal.h"
#include "rm/osal/proc_exec.h"

/*
 * Sent-only wire commands used here (see the sent-only section of
 * cmd_ids.h): 0x0004 robot type+id reply, 0x0005 robot colour reply,
 * 0x0033 mark timestamp reply, 0x1202 robot config report, 0x1705/0x1706
 * locator state/pose pushes, 0x1802 power-manager switch push,
 * 0x2001/0x2002 robot info reports to the server.
 */

/*
 * P1-1: the inbox must hold the sum of every per-topic queue cap
 * (mon_attach_all() depths total 470 including the ATSHA topics, all of
 * which can be attached concurrently).  A smaller global depth lets one
 * bursty topic fill the shared FIFO and reject another topic's first
 * event even though that topic is far below its own cap.  512 rounds the
 * bound up.
 */
#define MON_EVENT_QUEUE_DEPTH 512u
#define MON_MAX_PAYLOAD 0x112u

struct rm_errno_db {
    rm_errno_db_cfg_t cfg;
    rm_mutex_t lock;
    int loaded; /* -1 = load failed / not loaded, 0 = loaded */
    uint8_t code[RM_ERRNO_MODULES];
    char names[RM_ERRNO_ENTRIES][RM_ERRNO_NAME_MAX + 1u];
    uint8_t fault_count;
    uint8_t fault_flags;
    uint32_t fault_mask_hi;
    uint32_t fault_mask_lo;
    uint8_t self_code;
};

struct rm_module_mon {
    rm_module_mon_cfg_t cfg;
    rm_mutex_t lock;
    rm_event_inbox_t *inbox;
    rm_thread_t thread;
    int running;
    int stopping;

    uint64_t now_ms;
    uint32_t tick_ms;
    uint64_t next_poll_ms;
    uint32_t poll_count;
    uint32_t game_start_count;
    int kick_active;
    uint8_t kick_stash;

    uint32_t ir_toggle;
    uint32_t power_cnt;
    uint32_t camera_cnt;
    uint32_t armor_cnt;
    uint32_t module_cnt;

    int server_if_fd;
    uint64_t server_if_deadline;
    int kick_out_request; /* pending send_kick_out_state(1) from 0x1700 */
    uint32_t version_sn[16];
};

/* ------------------------------------------------------------------ */
/* Error-code registry                                                 */
/* ------------------------------------------------------------------ */

static void errno_apply_game_state(rm_errno_db_t *db, uint32_t idx,
                                   uint8_t code)
{
    if (db->cfg.game_state != NULL && idx < RM_MODULE_COUNT) {
        rm_game_state_module_errno_set(db->cfg.game_state, idx, code);
    }
}

rm_errno_db_t *rm_errno_db_create(const rm_errno_db_cfg_t *cfg)
{
    rm_errno_db_t *db;

    db = (rm_errno_db_t *)calloc(1u, sizeof(*db));
    if (db == NULL) {
        return NULL;
    }
    if (cfg != NULL) {
        db->cfg = *cfg;
    }
    if (rm_mutex_init(&db->lock) != RM_OK) {
        free(db);
        return NULL;
    }
    memset(db->code, 0xff, sizeof(db->code));
    db->loaded = -1;
    db->self_code = 0u;
    return db;
}

void rm_errno_db_destroy(rm_errno_db_t *db)
{
    if (db == NULL) {
        return;
    }
    (void)rm_mutex_destroy(&db->lock);
    free(db);
}

static void errno_parse_line(rm_errno_db_t *db, const char *line, size_t len)
{
    char buf[RM_ERRNO_NAME_MAX + 32u];
    char *comma;
    char *text;
    long code;
    size_t copy;
    size_t i;

    if (len == 0u || len >= sizeof(buf)) {
        return;
    }
    memcpy(buf, line, len);
    buf[len] = '\0';
    /* Strip trailing CR/LF. */
    while (len > 0u &&
           (buf[len - 1u] == '\n' || buf[len - 1u] == '\r')) {
        buf[--len] = '\0';
    }
    comma = strchr(buf, ',');
    if (comma == NULL) {
        return;
    }
    *comma = '\0';
    text = comma + 1;
    code = strtol(buf, NULL, 10);
    if (code < 0 || code > 255) {
        return;
    }
    copy = strlen(text);
    if (copy > RM_ERRNO_NAME_MAX) {
        copy = RM_ERRNO_NAME_MAX;
    }
    for (i = 0u; i < copy; i++) {
        db->names[code][i] = text[i];
    }
    db->names[code][copy] = '\0';
}

rm_err_t rm_errno_db_load_text(rm_errno_db_t *db, const char *csv, size_t len)
{
    size_t start = 0u;
    size_t i;

    if (db == NULL || (csv == NULL && len != 0u)) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&db->lock);
    memset(db->names, 0, sizeof(db->names));
    for (i = 0u; i <= len; i++) {
        if (i == len || csv[i] == '\n') {
            errno_parse_line(db, csv + start, i - start);
            start = i + 1u;
        }
    }
    db->loaded = 0;
    (void)rm_mutex_unlock(&db->lock);
    return RM_OK;
}

rm_err_t rm_errno_db_load_file(rm_errno_db_t *db, const char *path)
{
    char *buf;
    size_t got = 0u;
    rm_err_t rc;

    if (db == NULL || path == NULL) {
        return RM_ERR_PARAM;
    }
    buf = (char *)malloc(0x8000u);
    if (buf == NULL) {
        return RM_ERR_NOMEM;
    }
    rc = rm_file_read(path, buf, 0x8000u, &got);
    if (rc != RM_OK) {
        free(buf);
        (void)rm_mutex_lock(&db->lock);
        db->loaded = -1;
        (void)rm_mutex_unlock(&db->lock);
        return RM_ERR_IO;
    }
    rc = rm_errno_db_load_text(db, buf, got);
    free(buf);
    return rc;
}

int rm_errno_db_loaded(const rm_errno_db_t *db)
{
    return db == NULL ? -1 : db->loaded;
}

const char *rm_errno_db_get_str(rm_errno_db_t *db, uint8_t code)
{
    if (db == NULL) {
        return "";
    }
    return db->names[code];
}

void rm_errno_db_set(rm_errno_db_t *db, uint32_t module_idx, uint8_t code)
{
    if (db == NULL) {
        return;
    }
    (void)rm_mutex_lock(&db->lock);
    if (module_idx < RM_ERRNO_MODULES) {
        db->code[module_idx] = code;
    }
    (void)rm_mutex_unlock(&db->lock);
    errno_apply_game_state(db, module_idx, code);
}

uint8_t rm_errno_db_get(rm_errno_db_t *db, uint32_t module_idx)
{
    uint8_t value;

    if (db == NULL) {
        return RM_ERRNO_OFFLINE;
    }
    (void)rm_mutex_lock(&db->lock);
    if (module_idx < RM_ERRNO_MODULES) {
        value = db->code[module_idx];
    } else {
        value = RM_ERRNO_OFFLINE;
    }
    (void)rm_mutex_unlock(&db->lock);
    return value;
}

static int errno_mask_bit(uint32_t bit, uint32_t *hi, uint32_t *lo)
{
    int set;

    if (bit >= RM_ERRNO_FAULT_BITS) {
        return 0;
    }
    if (bit < 32u) {
        set = (int)((*lo >> bit) & 1u);
        *lo |= 1u << bit;
    } else {
        set = (int)((*hi >> (bit - 32u)) & 1u);
        *hi |= 1u << (bit - 32u);
    }
    return set;
}

static int errno_mask_clear(uint32_t bit, uint32_t *hi, uint32_t *lo)
{
    int set;

    if (bit >= RM_ERRNO_FAULT_BITS) {
        return 0;
    }
    if (bit < 32u) {
        set = (int)((*lo >> bit) & 1u);
        *lo &= ~(1u << bit);
    } else {
        set = (int)((*hi >> (bit - 32u)) & 1u);
        *hi &= ~(1u << (bit - 32u));
    }
    return set;
}

void rm_errno_db_fault_add(rm_errno_db_t *db, uint8_t fault_bit)
{
    if (db == NULL) {
        return;
    }
    (void)rm_mutex_lock(&db->lock);
    if (!errno_mask_bit(fault_bit, &db->fault_mask_hi, &db->fault_mask_lo)) {
        db->fault_count++;
    }
    (void)rm_mutex_unlock(&db->lock);
}

void rm_errno_db_fault_del(rm_errno_db_t *db, uint8_t fault_bit)
{
    if (db == NULL) {
        return;
    }
    (void)rm_mutex_lock(&db->lock);
    if (errno_mask_clear(fault_bit, &db->fault_mask_hi, &db->fault_mask_lo)) {
        db->fault_count--;
    }
    (void)rm_mutex_unlock(&db->lock);
}

void rm_errno_db_fault_get(rm_errno_db_t *db, rm_errno_fault_t *out)
{
    if (db == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&db->lock);
    memset(out, 0, sizeof(*out));
    out->count = db->fault_count;
    out->flags = db->fault_flags;
    out->mask_hi = db->fault_mask_hi;
    out->mask_lo = db->fault_mask_lo;
    (void)rm_mutex_unlock(&db->lock);
}

uint64_t rm_errno_db_fault_mask(rm_errno_db_t *db)
{
    uint64_t mask;

    if (db == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&db->lock);
    mask = ((uint64_t)db->fault_mask_hi << 32) | db->fault_mask_lo;
    (void)rm_mutex_unlock(&db->lock);
    return mask;
}

void rm_errno_db_fault_inuse_get(rm_errno_db_t *db, uint8_t out_info[16])
{
    uint64_t inuse;
    uint32_t hi;
    uint32_t lo;
    uint8_t count = 0u;
    uint32_t i;

    if (out_info == NULL) {
        return;
    }
    memset(out_info, 0, 16u);
    if (db == NULL) {
        return;
    }
    inuse = db->cfg.game_state != NULL
                ? rm_game_state_get_module_in_use_mask(db->cfg.game_state)
                : 0u;
    (void)rm_mutex_lock(&db->lock);
    hi = db->fault_mask_hi & (uint32_t)(inuse >> 32);
    lo = db->fault_mask_lo & (uint32_t)inuse;
    (void)rm_mutex_unlock(&db->lock);
    for (i = 0u; i < RM_ERRNO_FAULT_BITS; i++) {
        uint32_t bit = i < 32u ? (lo >> i) & 1u : (hi >> (i - 32u)) & 1u;

        if (bit != 0u) {
            count++;
        }
    }
    out_info[0] = count;
    rm_put_be32(out_info + 8u, hi);
    rm_put_be32(out_info + 12u, lo);
}

void rm_errno_db_self_set(rm_errno_db_t *db, uint8_t code)
{
    if (db == NULL) {
        return;
    }
    (void)rm_mutex_lock(&db->lock);
    db->self_code = code;
    (void)rm_mutex_unlock(&db->lock);
}

uint8_t rm_errno_db_self_get(rm_errno_db_t *db)
{
    uint8_t value;

    if (db == NULL) {
        return RM_ERRNO_OFFLINE;
    }
    (void)rm_mutex_lock(&db->lock);
    value = db->self_code;
    (void)rm_mutex_unlock(&db->lock);
    return value;
}

void rm_errno_db_self_loop(rm_errno_db_t *db)
{
    (void)db; /* golden module_state_errno_self_loop() is a no-op */
}

const char *rm_module_status_code_str_get(rm_errno_db_t *db,
                                          uint32_t module_idx)
{
    uint8_t code = rm_errno_db_get(db, module_idx);

    return rm_errno_db_get_str(db, code);
}

/* ------------------------------------------------------------------ */
/* Small helpers                                                       */
/* ------------------------------------------------------------------ */

static const uint8_t *mon_payload(const uint8_t *frame)
{
    return frame + RM_PROTO_V1_HEADER_LEN;
}

static void mon_send(rm_module_mon_t *mon, uint8_t rt, uint8_t mt, uint8_t attr,
                     uint8_t version, int v0, uint16_t cmd,
                     const void *payload, size_t len, uint8_t retry,
                     uint16_t period, uint8_t band, uint8_t crypto)
{
    rm_proto_sendcfg_t cfg;

    if (mon->cfg.engine == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = rt;
    cfg.receiver_module_type = mt;
    cfg.receiver_module_attr = attr;
    cfg.version = version;
    cfg.retry = retry;
    cfg.period_ms = period;
    cfg.band = band;
    cfg.crypto = crypto;
    if (v0) {
        (void)rm_proto_send_v0(mon->cfg.engine, &cfg, cmd, payload, len);
    } else {
        (void)rm_proto_send(mon->cfg.engine, &cfg, cmd, payload, len);
    }
}

static void mon_send_reply(rm_module_mon_t *mon, const uint8_t *frame,
                           uint16_t cmd, const void *payload, size_t len)
{
    mon_send(mon, frame[8], (uint8_t)(frame[9] >> 5),
             (uint8_t)(frame[9] & 0x1fu), RM_PROTO_VERSION_V0, 1, cmd,
             payload, len, 1u, 0u, 0u, 0u);
}

static uint32_t mon_work_mode(rm_module_mon_t *mon)
{
    return mon->cfg.game_state != NULL
               ? rm_game_state_get_work_mode(mon->cfg.game_state)
               : 0u;
}

static int mon_robot_type(rm_module_mon_t *mon)
{
    return mon->cfg.sysparam != NULL
               ? (int)rm_sysparam_get_robot_type(mon->cfg.sysparam)
               : 0;
}

static int mon_robot_color(rm_module_mon_t *mon)
{
    return mon->cfg.sysparam != NULL
               ? (int)rm_sysparam_get_robot_color(mon->cfg.sysparam)
               : 0;
}

static void mon_prepare_mode(rm_module_mon_t *mon, uint8_t mode)
{
    rm_game_prepare_work_mode(&mon->cfg.game_ctx, mode);
}

static void mon_enter_offline(rm_module_mon_t *mon)
{
    rm_game_enter_offline_mode(&mon->cfg.game_ctx);
}

static void mon_detach_topic(rm_module_mon_t *mon, uint32_t topic)
{
    if (mon->inbox != NULL) {
        (void)rm_event_inbox_detach(mon->inbox, topic);
    }
}

/* Adapters handed to the armor/IR module (void *user == rm_module_mon_t). */
static void mon_armor_prepare(void *user, uint8_t mode)
{
    rm_module_mon_t *mon = (rm_module_mon_t *)user;

    if (mode == 1u) {
        /* Golden IR/game-status kick-out paths set this before prepare. */
        mon->kick_active = 1;
    }
    mon_prepare_mode(mon, mode);
}

static void mon_armor_offline(void *user)
{
    mon_enter_offline((rm_module_mon_t *)user);
}

static void mon_armor_detach(void *user, uint32_t topic)
{
    mon_detach_topic((rm_module_mon_t *)user, topic);
}

/*
 * The armor module is given the module_mon pointer as its hook user, while
 * the developer-option callback was configured with the supervisor's user
 * pointer; adapt between the two.
 */
static void mon_armor_developer_option(void *user, int enable)
{
    rm_module_mon_t *mon = (rm_module_mon_t *)user;

    if (mon != NULL && mon->cfg.developer_option_cmd != NULL) {
        mon->cfg.developer_option_cmd(mon->cfg.user, enable);
    }
}

/* ------------------------------------------------------------------ */
/* Golden helpers                                                      */
/* ------------------------------------------------------------------ */

void rm_module_mon_send_robot_info(rm_module_mon_t *mon, uint8_t recv_id,
                                   uint8_t recv_version, uint8_t recv_attr)
{
    uint8_t type_id[2];
    uint8_t color[4];
    uint32_t color_word;
    int robot_color;

    if (mon == NULL) {
        return;
    }
    type_id[0] = (uint8_t)mon_robot_type(mon);
    type_id[1] = mon->cfg.sysparam != NULL
                     ? rm_sysparam_get_robot_id(mon->cfg.sysparam)
                     : 0u;
    mon_send(mon, recv_id, recv_version, recv_attr, RM_PROTO_VERSION_V0, 1,
             RM_CMD_ROBOT_TYPE_ID, type_id, sizeof(type_id), 1u, 0u, 0u,
             0u);
    robot_color = mon_robot_color(mon);
    color_word = 0u;
    if (robot_color == 1) {
        color_word = RM_LIGHT_RGB_RED;
    } else if (robot_color == 2) {
        color_word = RM_LIGHT_RGB_BLUE;
    }
    rm_put_be32(color, color_word);
    mon_send(mon, recv_id, recv_version, recv_attr, RM_PROTO_VERSION_V0, 1,
             RM_CMD_ROBOT_COLOR, color, sizeof(color), 1u, 0u, 0u, 0u);
}

void rm_module_mon_send_kick_out_state(rm_module_mon_t *mon,
                                       uint8_t kick_state)
{
    uint8_t robot_id;
    uint8_t kick_robot_id;
    uint8_t state_byte;
    uint8_t cmd_payload[3];
    uint8_t pose[0x13];
    uint8_t kick_cfg = kick_state;

    if (mon == NULL) {
        return;
    }
    robot_id = mon->cfg.sysparam != NULL
                   ? rm_sysparam_get_robot_id(mon->cfg.sysparam)
                   : 0u;
    state_byte = kick_state;
    if ((uint8_t)(robot_id - 1u) < 7u) {
        kick_robot_id = (uint8_t)(robot_id - 1u);
    } else if ((uint8_t)(robot_id - 101u) < 7u) {
        kick_robot_id = (uint8_t)(robot_id - 94u);
    } else {
        state_byte = 3u;
        kick_robot_id = 0u;
    }
    cmd_payload[0] = state_byte;
    cmd_payload[1] = kick_robot_id;
    cmd_payload[2] = 0x0eu;
    mon_send(mon, 0x0eu, 0u, 0u, RM_PROTO_VERSION_V0, 1,
             RM_CMD_LOCATOR_STATE, cmd_payload, sizeof(cmd_payload), 1u,
             0u, 0u, 0u);

    memset(pose, 0, sizeof(pose));
    pose[0] = kick_cfg;
    rm_put_le_f32(pose + 3, 0.0f);
    rm_put_le_f32(pose + 7, 28.0f);
    rm_put_le_f32(pose + 11, 0.0f);
    rm_put_le_f32(pose + 15, 15.0f);
    mon_send(mon, 0x0eu, 1u, 0u, RM_PROTO_VERSION_V0, 1,
             RM_CMD_LOCATOR_POSE, pose, sizeof(pose), 1u, 0u, 0u, 0u);
}

static void mon_send_switch_current_update(rm_module_mon_t *mon)
{
    uint8_t payload[3] = {0u, 0u, 0u};

    mon_send(mon, 0x0fu, 0u, 0u, RM_PROTO_VERSION_V1, 0,
             RM_CMD_POWER_SWITCH, payload, sizeof(payload), 2u, 500u, 1u,
             0u);
}

void rm_module_mon_apply_work_mode(rm_module_mon_t *mon, int work_mode)
{
    uint32_t i;

    if (mon == NULL || mon->cfg.game_state == NULL) {
        return;
    }
    mon->cfg.game_ctx.state = mon->cfg.game_state;
    mon->cfg.game_ctx.sysparam = mon->cfg.sysparam;
    mon->cfg.game_ctx.robot_cfg = mon->cfg.robot_cfg;
    mon->cfg.game_ctx.power = mon->cfg.power;
    if (rm_game_state_get_cur_hp(mon->cfg.game_state) > 0) {
        rm_game_enter_live_state(&mon->cfg.game_ctx);
    }
    rm_game_state_set_work_mode(mon->cfg.game_state, work_mode);
    if (mon->cfg.power != NULL && mon->cfg.robot_cfg != NULL) {
        rm_robot_power_cfg_t power_cfg;

        rm_robot_cfg_get_power_limit(mon->cfg.robot_cfg, &power_cfg);
        rm_power_mgr_calc_init(mon->cfg.power, &power_cfg);
        for (i = 0u; i < 3u; i++) {
            rm_robot_heat_cfg_t heat;
            rm_robot_speed_cfg_t speed;
            rm_robot_speed_cfg_t freq;

            rm_robot_cfg_get_heat_limit(mon->cfg.robot_cfg, i, &heat);
            rm_robot_cfg_get_speed_limit(mon->cfg.robot_cfg, i, &speed);
            rm_robot_cfg_get_freq_limit(mon->cfg.robot_cfg, i, &freq);
            rm_shooter_calc_init(mon->cfg.power, i, &heat, &speed, &freq);
            rm_game_state_set_shoot_heat_threshold(
                mon->cfg.game_state, i,
                (float)rm_shooter_get_heat_threshold(mon->cfg.power, i));
        }
    }
    rm_module_mon_send_robot_info(mon, 0xffu, 7u, 0x1fu);
}

void rm_module_mon_forward_cmd_0x2f(rm_module_mon_t *mon,
                                    const uint8_t *frame, size_t len)
{
    size_t payload_len;

    if (mon == NULL || frame == NULL || len < 15u) {
        return;
    }
    if (frame[8] == 0x80u) {
        return;
    }
    payload_len = (size_t)frame[2] | ((size_t)(frame[1] & 0x0fu) << 8);
    if (payload_len > len - 15u) {
        payload_len = len - 15u;
    }
    mon_send(mon, 0x80u, 0u, 0u, RM_PROTO_VERSION_V1, 0, RM_CMD_MODULE_LIFE,
             mon_payload(frame), payload_len, 1u, 0u, 0u, 0u);
}

void rm_module_mon_poll_now(rm_module_mon_t *mon)
{
    uint8_t zero = 0u;

    if (mon == NULL) {
        return;
    }
    mon_send(mon, 0xffu, 7u, 0x1fu, RM_PROTO_VERSION_V0, 1, RM_CMD_ENV_HEARTBEAT,
             &zero, sizeof(zero), 1u, 0u, 0u, 0u);
    mon->poll_count++;
}

/*
 * server_if: g_com_server_if_fd normally points at g_com_svrsock_fd and
 * com_server_write() uses the UDP socket; server_if_tmp() swaps it to
 * g_com_usb_fd (ttyGS0) and a 1500 ms stimer restores the UDP socket.
 *
 * This physical selector is independent of g_protocol_server_port
 * (0x1414[12]): the timer callback restores only the interface fd and
 * must never clear an explicit protocol override.
 */
static void mon_server_if_select(rm_module_mon_t *mon, int on_usb)
{
    if (mon->cfg.engine != NULL) {
        rm_proto_engine_set_server_if_tmp(mon->cfg.engine, on_usb);
    }
}

void rm_module_mon_server_if_init(rm_module_mon_t *mon)
{
    if (mon == NULL) {
        return;
    }
    mon->server_if_fd = mon->cfg.server_sock_fd != NULL
                            ? mon->cfg.server_sock_fd(mon->cfg.user)
                            : -1;
    mon->server_if_deadline = 0u;
    mon_server_if_select(mon, 0);
}

void rm_module_mon_server_if_timer_cb(rm_module_mon_t *mon)
{
    if (mon == NULL) {
        return;
    }
    mon->server_if_fd = mon->cfg.server_sock_fd != NULL
                            ? mon->cfg.server_sock_fd(mon->cfg.user)
                            : -1;
    mon->server_if_deadline = 0u;
    mon_server_if_select(mon, 0);
}

void rm_module_mon_server_if_tmp(rm_module_mon_t *mon)
{
    if (mon == NULL) {
        return;
    }
    mon->server_if_fd = mon->cfg.usb_fd != NULL
                            ? mon->cfg.usb_fd(mon->cfg.user)
                            : -1;
    mon->server_if_deadline = mon->now_ms + RM_SERVER_IF_PERIOD_MS;
    mon_server_if_select(mon, 1);
}

int rm_module_mon_server_if_get(rm_module_mon_t *mon)
{
    return mon == NULL ? -1 : mon->server_if_fd;
}

/* ------------------------------------------------------------------ */
/* 0x1500 / 0x0024 module state                                        */
/* ------------------------------------------------------------------ */

static void mon_module_online_handler(rm_module_mon_t *mon, uint8_t module_idx,
                                      const uint8_t *frame)
{
    rm_module_mon_send_robot_info(mon, frame[8], (uint8_t)(frame[9] >> 5),
                                  (uint8_t)(frame[9] & 0x1fu));
    if (mon->cfg.light != NULL) {
        if (module_idx == RM_MODULE_LIGHT_IDX) {
            rm_light_manager_online(mon->cfg.light, 0u);
            rm_light_manager_online(mon->cfg.light, 1u);
        } else if (module_idx == RM_MODULE_RFID_IDX) {
            rm_light_manager_online(mon->cfg.light, 2u);
        } else if ((module_idx - RM_MODULE_ARMOR_FIRST) < 10u) {
            rm_light_manager_online(mon->cfg.light, 3u);
        } else if ((module_idx - RM_MODULE_SPEEDMON_FIRST) < 3u) {
            rm_light_manager_online(mon->cfg.light, 4u);
        }
    }
    if (module_idx == RM_MODULE_CAMERA_IDX) {
        if (mon->cfg.camera != NULL) {
            rm_camera_online_process(mon->cfg.camera);
        }
        return;
    }
    if (module_idx == RM_MODULE_POWERMGR_IDX) {
        mon_send_switch_current_update(mon);
        if (mon->cfg.power != NULL && mon->cfg.robot_cfg != NULL) {
            rm_robot_power_cfg_t power_cfg;

            rm_robot_cfg_get_power_limit(mon->cfg.robot_cfg, &power_cfg);
            rm_power_mgr_calc_init(mon->cfg.power, &power_cfg);
        }
        return;
    }
    if (module_idx == RM_MODULE_LOCATOR_IDX) {
        rm_module_mon_send_kick_out_state(mon, 1u);
    }
}

static void rm_module_mon_module_state_cb(rm_module_mon_t *mon,
                                   const uint8_t *frame, size_t len)
{
    int module_idx;
    uint8_t state;
    uint8_t errno_code;
    uint8_t type_byte;
    uint32_t work_mode;

    if (mon == NULL || frame == NULL || len < 0x12u) {
        return;
    }
    work_mode = mon_work_mode(mon);
    if (work_mode != 2u && frame[8] == 0x80u &&
        mon->cfg.robot_cfg != NULL && rm_robot_cfg_get_valid(mon->cfg.robot_cfg)) {
        rm_module_mon_apply_work_mode(mon, 2);
    }
    module_idx = rm_transform_idx_to_module_type(frame + 8u);
    if (module_idx < 0 || (uint32_t)module_idx >= RM_MODULE_COUNT) {
        return;
    }
    state = frame[15];
    if (mon->cfg.game_state != NULL) {
        rm_game_state_module_state_update(mon->cfg.game_state,
                                          (uint32_t)module_idx, state);
        if (!rm_game_state_module_is_online(mon->cfg.game_state,
                                            (uint8_t)module_idx)) {
            rm_game_state_module_online_add(mon->cfg.game_state,
                                            (uint8_t)module_idx);
            mon_module_online_handler(mon, (uint8_t)module_idx, frame);
        } else if (frame[4] == 0xffu && frame[5] == 0xffu) {
            rm_module_mon_send_robot_info(mon, frame[8],
                                          (uint8_t)(frame[9] >> 5),
                                          (uint8_t)(frame[9] & 0x1fu));
        }
        rm_game_state_module_cnt_set(mon->cfg.game_state,
                                     (uint32_t)module_idx,
                                     RM_MODULE_OFFLINE_CNT);
    }
    type_byte = frame[8];
    errno_code = frame[15];
    /* The camera (when not versioned yet) and the server never fault. */
    if ((mon->cfg.camera != NULL &&
         rm_camera_get_version(mon->cfg.camera) == 0 &&
         type_byte == RM_WIRE_MOD_CAMERA) ||
        type_byte == RM_WIRE_MOD_SERVER) {
        errno_code = 0u;
    }
    /* Locator fault code 0xb0 is transient; it is not stored. */
    if (type_byte == RM_WIRE_MOD_LOCATOR && errno_code == 0xb0u) {
        errno_code = 0u;
    }
    if (mon->cfg.errno_db != NULL) {
        if ((uint8_t)(errno_code - 1u) < 0x4fu) {
            /* Golden only logs codes 1..0x4f, it does not store them. */
        } else {
            rm_errno_db_set(mon->cfg.errno_db, (uint32_t)module_idx,
                            errno_code);
            if (errno_code == 0u) {
                rm_errno_db_fault_del(mon->cfg.errno_db,
                                      (uint8_t)module_idx);
            } else {
                rm_errno_db_fault_add(mon->cfg.errno_db,
                                      (uint8_t)module_idx);
            }
        }
    }
    /* Locator status frame with non-zero state bits: treat as online. */
    if (type_byte == RM_WIRE_MOD_LOCATOR && (frame[9] & 0xe0u) == 0x20u &&
        mon->cfg.engine != NULL) {
        uint8_t ltype = 0u;
        uint8_t lid = 0u;

        rm_proto_engine_get_local_info(mon->cfg.engine, &ltype, &lid, NULL,
                                       NULL);
        if (frame[4] != ltype || frame[5] != lid) {
            mon_module_online_handler(mon, (uint8_t)module_idx, frame);
        }
    }
}

static void mon_module_offline_cb(void *user, uint8_t module_idx)
{
    rm_module_mon_t *mon = (rm_module_mon_t *)user;

    if (mon == NULL) {
        return;
    }
    if (mon->cfg.errno_db != NULL) {
        rm_errno_db_fault_del(mon->cfg.errno_db, module_idx);
        rm_errno_db_set(mon->cfg.errno_db, module_idx, RM_ERRNO_OFFLINE);
    }
    if (mon->cfg.module_offline != NULL && rm_api_mode_enabled()) {
        mon->cfg.module_offline(mon->cfg.user, module_idx);
    }
    if (module_idx == RM_MODULE_CAMERA_IDX) {
        if (mon->cfg.camera != NULL) {
            rm_camera_offline_process(mon->cfg.camera);
        }
        return;
    }
    if (module_idx == RM_MODULE_POWERMGR_IDX) {
        if (mon->cfg.power != NULL) {
            rm_power_mgr_init(mon->cfg.power);
        }
        return;
    }
    if (module_idx == RM_MODULE_SERVER_IDX) {
        if (mon->cfg.game_state != NULL && !rm_api_mode_enabled()) {
            rm_game_state_set_work_mode(mon->cfg.game_state, 1);
        }
        return;
    }
    if (mon->cfg.light != NULL) {
        if (module_idx == RM_MODULE_LIGHT_IDX) {
            rm_light_manager_offline(mon->cfg.light, 0u);
            rm_light_manager_offline(mon->cfg.light, 1u);
        } else if (module_idx == RM_MODULE_RFID_IDX) {
            rm_light_manager_offline(mon->cfg.light, 2u);
        } else if ((module_idx - RM_MODULE_ARMOR_FIRST) < 10u) {
            rm_light_manager_offline(mon->cfg.light, 3u);
        } else if ((module_idx - RM_MODULE_SPEEDMON_FIRST) < 3u) {
            rm_light_manager_offline(mon->cfg.light, 4u);
        }
    }
}

/* ------------------------------------------------------------------ */
/* 0x1200 shooter detection                                            */
/* ------------------------------------------------------------------ */

static void rm_module_mon_shooter_detect_cb(rm_module_mon_t *mon,
                                     const uint8_t *frame, size_t len)
{
    uint32_t shooter_idx;
    int work_mode;
    uint8_t state[10];
    uint32_t flags;
    float hurt;

    if (mon == NULL || frame == NULL || len < 0x14u || mon->cfg.power == NULL) {
        return;
    }
    shooter_idx = frame[9] & 0x1fu;
    if (shooter_idx >= 3u) {
        return;
    }
    memset(state, 0, sizeof(state));
    state[1] = frame[15];
    {
        /* 0x1200 speed/frequency budgets are little-endian floats. */
        float speed = rm_get_le_f32(frame + 16);

        memcpy(state + 2, &speed, sizeof(speed));
    }
    flags = rm_shooter_detect_shoot(mon->cfg.power, shooter_idx, state);
    work_mode = mon_work_mode(mon);
    if (mon->cfg.game_state != NULL &&
        (work_mode == 1 || (work_mode == 2 && rm_api_mode_enabled()))) {
        rm_game_state_set_shoot_heat(mon->cfg.game_state, shooter_idx,
                                     rm_shooter_get_heat(mon->cfg.power, shooter_idx));
    }
    if (flags != 0u && (work_mode != 2 || rm_api_mode_enabled())) {
        uint8_t out[8];

        memset(out, 0, sizeof(out));
        out[0] = (uint8_t)shooter_idx;
        out[1] = rm_api_mode_enabled() ? (uint8_t)flags : 0u;
        hurt = rm_shooter_get_hurt_percent(mon->cfg.power, shooter_idx);
        memcpy(out + 4, &hurt, sizeof(hurt));
        if (mon->cfg.bus != NULL) {
            (void)rm_event_bus_publish(mon->cfg.bus, RM_EVT_SHOOTER_HURT, out,
                                       sizeof(out));
        }
    }
}

/* ------------------------------------------------------------------ */
/* 0x1805 / 0x1803 power                                               */
/* ------------------------------------------------------------------ */

static void rm_module_mon_power_data_cb(rm_module_mon_t *mon, const uint8_t *frame,
                                 size_t len)
{
    int updated;
    float hurt;

    if (mon == NULL || frame == NULL || len < 0x3fu || mon->cfg.power == NULL ||
        (((size_t)(frame[1] & 0x0fu) << 8) | frame[2]) < 0x30u) {
        return;
    }
    rm_power_mgr_data_update(mon->cfg.power, mon_payload(frame));
    updated = rm_power_mgr_calc_update(mon->cfg.power);
    if (updated != 0 && (mon_work_mode(mon) != 2u || rm_api_mode_enabled())) {
        hurt = rm_power_get_hurt_percent(mon->cfg.power);
        if (hurt > 0.0f && mon->cfg.bus != NULL) {
            (void)rm_event_bus_publish(mon->cfg.bus, RM_EVT_POWER_HURT, &hurt,
                                       sizeof(hurt));
        }
    }
}

static void rm_module_mon_switch_current_cb(rm_module_mon_t *mon,
                                     const uint8_t *frame, size_t len)
{
    if (mon == NULL || frame == NULL || len < 0x12u || mon->cfg.power == NULL) {
        return;
    }
    rm_power_mgr_set_switch_state_current(mon->cfg.power,
                                          mon_payload(frame)[0],
                                          mon_payload(frame)[1],
                                          mon_payload(frame)[2]);
}

/* ------------------------------------------------------------------ */
/* 0x0080 version info                                                 */
/* ------------------------------------------------------------------ */

static void rm_module_mon_version_info_cb(rm_module_mon_t *mon,
                                   const uint8_t *frame, size_t len)
{
    uint8_t reply[0x18];
    uint32_t loader;
    uint32_t app;
    uint8_t mac[6];

    if (mon == NULL || frame == NULL || len < 16u) {
        return;
    }
    if (((frame[8] ^ 0x80u) & 0xffu) >= 2u) {
        return;
    }
    memset(reply, 0, sizeof(reply));
    loader = mon->cfg.sysparam != NULL
                 ? rm_sysparam_get_loader_version(mon->cfg.sysparam)
                 : 0u;
    app = mon->cfg.sysparam != NULL
              ? rm_sysparam_get_app_version(mon->cfg.sysparam)
              : 0u;
    /*
     * Golden mon_version_info_cb(): each version word is byte-swapped
     * before being stored big-endian, i.e. the wire carries the
     * little-endian representation of the sysparam value.  The reply
     * tail is 6 x 0xff followed by 4 zero bytes (the golden scratch
     * buffer starts zeroed and only offsets 8..19 are preset to 0xff;
     * wifi_get_mac() overwrites 8..13).
     */
    loader = rm_bswap32(loader);
    app = rm_bswap32(app);
    rm_put_be32(reply, loader);
    rm_put_be32(reply + 4, app);
    memset(mac, 0xff, sizeof(mac));
    if (mon->cfg.hal != NULL) {
        (void)mon->cfg.hal->ops->wifi_get_mac(mon->cfg.hal, mac);
    }
    memcpy(reply + 8, mac, sizeof(mac));
    memset(reply + 14, 0xff, 6u);
    mon_send_reply(mon, frame, RM_CMD_QUERY_INFO, reply, sizeof(reply));
}

/* ------------------------------------------------------------------ */
/* 0x1000 robot type                                                   */
/* ------------------------------------------------------------------ */

static void rm_module_mon_robot_type_cb(rm_module_mon_t *mon, const uint8_t *frame,
                                 size_t len)
{
    uint8_t report[9];

    if (mon == NULL || frame == NULL || len < 0x1au) {
        return;
    }
    if (mon_robot_type(mon) != 0x80) {
        return;
    }
    memcpy(report, mon_payload(frame), sizeof(report));
    report[8] &= 0x03u;
    mon_send(mon, 0x93u, 0u, 0u, RM_PROTO_VERSION_V0, 1, RM_CMD_ROBOT_INFO_2,
             report, sizeof(report), 1u, 0u, 0u, 0u);
}

/* ------------------------------------------------------------------ */
/* 0x1600 game status / 0x1700 game start                              */
/* ------------------------------------------------------------------ */

static void mon_status_prepare(rm_module_mon_t *mon, uint8_t expected_area,
                               uint8_t target)
{
    uint8_t area = mon->cfg.game_state != NULL
                       ? rm_game_state_get_area(mon->cfg.game_state)
                       : 0u;
    uint8_t mode = (uint8_t)mon_work_mode(mon);

    if (area != expected_area || mode == 1u) {
        mon_prepare_mode(mon, target);
    }
}

static void rm_module_mon_game_status_cb(rm_module_mon_t *mon, const uint8_t *frame,
                                  size_t len)
{
    uint8_t status;
    uint8_t extra;

    if (mon == NULL || frame == NULL || len < 0x14u) {
        return;
    }
    if (frame[15] == 2u) {
        status = frame[17];
        switch (status) {
        case 1u:
            mon_detach_topic(mon, RM_CMD_GAME_STATUS);
            mon_detach_topic(mon, RM_EVT_IR_COMMAND);
            mon->kick_active = 1;
            mon_prepare_mode(mon, 1u);
            break;
        case 2u:
            mon_status_prepare(mon, 2u, 2u);
            break;
        case 3u:
            mon_status_prepare(mon, 4u, 4u);
            break;
        case 4u:
            mon_status_prepare(mon, 5u, 5u);
            break;
        case 5u:
            mon_status_prepare(mon, 3u, 3u);
            break;
        case 6u:
            mon_status_prepare(mon, 6u, 6u);
            break;
        case 7u:
            extra = frame[18];
            if (extra == 0u) {
                if (mon->cfg.camera != NULL) {
                    rm_camera_force_set_channel(mon->cfg.camera, 0x0bu);
                }
                mon_detach_topic(mon, RM_CMD_GAME_STATUS);
                mon_detach_topic(mon, RM_EVT_IR_COMMAND);
                mon->kick_active = 1;
                mon_prepare_mode(mon, 4u);
            }
            break;
        default:
            break;
        }
    }

    if ((uint8_t)(frame[15] - 1u) < 2u) {
        uint8_t a = frame[17];
        uint8_t b = frame[19];
        uint8_t code = 0xffu;

        if (a == 0xcdu || b == 0xcdu) {
            code = 0xcdu;
        } else if (a == 0xceu || b == 0xceu) {
            code = 0xceu;
        } else if (a == 0xcau || b == 0xcau) {
            code = 0xcau;
        } else if (a == 0xc9u || b == 0xc9u) {
            code = 0xc9u;
        } else if (a == 0xccu || b == 0xccu) {
            code = 0xccu;
        } else if (a == 0xcbu || b == 0xcbu) {
            code = 0xcbu;
        }
        switch (code) {
        case 0xcdu:
            mon_status_prepare(mon, 3u, 3u);
            break;
        case 0xceu:
            mon_status_prepare(mon, 6u, 6u);
            break;
        case 0xcau:
            mon_status_prepare(mon, 2u, 2u);
            break;
        case 0xc9u:
            mon_detach_topic(mon, RM_CMD_GAME_STATUS);
            mon_detach_topic(mon, RM_EVT_IR_COMMAND);
            mon->kick_active = 1;
            mon_prepare_mode(mon, 1u);
            break;
        case 0xccu:
            mon_status_prepare(mon, 5u, 5u);
            break;
        case 0xcbu:
            mon_status_prepare(mon, 4u, 4u);
            break;
        default:
            break;
        }
    }
}

static void rm_module_mon_game_start_cb(rm_module_mon_t *mon, const uint8_t *frame,
                                 size_t len)
{
    uint8_t area;

    if (mon == NULL || frame == NULL || len < 0x25u) {
        return;
    }
    area = mon->cfg.game_state != NULL
               ? rm_game_state_get_area(mon->cfg.game_state)
               : 0u;
    if (frame[0x20] != 0u && mon->kick_active == 0) {
        mon->kick_active = 1;
        mon_detach_topic(mon, RM_CMD_GAME_STATUS);
        mon_detach_topic(mon, RM_EVT_IR_COMMAND);
        mon_prepare_mode(mon, 1u);
    }
    if (area == 1u && (frame[9] & 0xe0u) == 0x20u && frame[0x21] == 3u) {
        mon->game_start_count++;
        if (mon->game_start_count == RM_MODULE_KICK_OUT_COUNT) {
            mon->kick_out_request = 1;
            mon->game_start_count = 0u;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Configuration commands                                              */
/* ------------------------------------------------------------------ */

static void rm_module_mon_set_wifi_mac_cb(rm_module_mon_t *mon,
                                   const uint8_t *frame, size_t len)
{
    char mac[20];
    uint8_t result = 0u;
    const uint8_t *d;

    if (mon == NULL || frame == NULL || len < 0x15u) {
        return;
    }
    d = mon_payload(frame);
    (void)snprintf(mac, sizeof(mac), "%02x:%02x:%02x:%02x:%02x:%02x", d[0],
                   d[1], d[2], d[3], d[4], d[5]);
    if (mon->cfg.hal != NULL) {
        (void)mon->cfg.hal->ops->wifi_set_mac(mon->cfg.hal, mac, 0);
        if (mon->cfg.hal->ops->wifi_set_mac(mon->cfg.hal, mac, 1) != RM_OK) {
            result = 1u;
        }
    } else {
        result = 1u;
    }
    mon_send_reply(mon, frame, RM_CMD_SET_WIFI_MAC, &result, sizeof(result));
}

static void rm_module_mon_get_wifi_mac_cb(rm_module_mon_t *mon,
                                   const uint8_t *frame, size_t len)
{
    uint8_t mac[6];

    if (mon == NULL || frame == NULL || len < 0x15u) {
        return;
    }
    memset(mac, 0, sizeof(mac));
    if (mon->cfg.hal != NULL) {
        (void)mon->cfg.hal->ops->wifi_get_mac(mon->cfg.hal, mac);
    }
    mon_send_reply(mon, frame, RM_CMD_GET_WIFI_MAC, mac, sizeof(mac));
}

static void rm_module_mon_set_country_code_cb(rm_module_mon_t *mon,
                                       const uint8_t *frame, size_t len)
{
    uint32_t code;
    uint32_t applied;
    uint8_t result = 0u;

    if (mon == NULL || frame == NULL || len < 0x14u) {
        return;
    }
    /* Golden module_mon_set_country_code_cb(): payload word is LE. */
    code = rm_get_le32(mon_payload(frame));
    applied = mon->cfg.set_country_code != NULL
                  ? mon->cfg.set_country_code(mon->cfg.user, code, 1)
                  : code;
    if (applied != code) {
        result = 1u;
    }
    if (mon->cfg.set_country_code != NULL) {
        (void)mon->cfg.set_country_code(mon->cfg.user, code, 0);
    }
    /* Golden replies with the single apply-status byte. */
    mon_send_reply(mon, frame, RM_CMD_SET_COUNTRY_CODE, &result, sizeof(result));
}

static void rm_module_mon_get_country_code_cb(rm_module_mon_t *mon,
                                       const uint8_t *frame, size_t len)
{
    uint8_t reply[4];
    uint32_t code;

    if (mon == NULL || frame == NULL || len < 0x14u) {
        return;
    }
    code = mon->cfg.get_country_code != NULL
               ? mon->cfg.get_country_code(mon->cfg.user)
               : 0u;
    /* Golden bswaps the code before protocol_send_v0 => LE wire order. */
    rm_put_le32(reply, code);
    mon_send_reply(mon, frame, RM_CMD_GET_COUNTRY_CODE, reply, sizeof(reply));
}

static void rm_module_mon_get_rootfs_version_cb(rm_module_mon_t *mon,
                                         const uint8_t *frame, size_t len)
{
    char version[16];
    int rc;

    if (mon == NULL || frame == NULL || len < 0x14u) {
        return;
    }
    memset(version, 0, sizeof(version));
    rc = mon->cfg.get_rootfs_version != NULL
             ? mon->cfg.get_rootfs_version(mon->cfg.user, version,
                                           sizeof(version))
             : -1;
    if (rc >= 0) {
        mon_send_reply(mon, frame, RM_CMD_GET_ROOTFS_VERSION, version,
                       sizeof(version));
    }
}

static void rm_module_mon_set_mark_timestamp_cb(rm_module_mon_t *mon,
                                         const uint8_t *frame, size_t len)
{
    if (mon == NULL || frame == NULL || len < 0x24u ||
        mon->cfg.sysparam == NULL) {
        return;
    }
    (void)rm_sysparam_set_mark_timestamp(mon->cfg.sysparam,
                                         mon_payload(frame));
    (void)rm_sysparam_save(mon->cfg.sysparam);
}

static void rm_module_mon_get_mark_timestamp_cb(rm_module_mon_t *mon,
                                         const uint8_t *frame, size_t len)
{
    uint8_t reply[RM_SYSPARAM_MARK_TS_SIZE];

    if (mon == NULL || frame == NULL || len < 0x10u ||
        mon->cfg.sysparam == NULL) {
        return;
    }
    if (rm_sysparam_get_mark_timestamp(mon->cfg.sysparam, reply) == NULL) {
        return;
    }
    mon_send_reply(mon, frame, RM_CMD_MARK_TS_REPLY, reply,
                   sizeof(reply));
}

static void rm_module_mon_update_vtm_tab_cb(rm_module_mon_t *mon,
                                     const uint8_t *frame, size_t len)
{
    if (mon == NULL || frame == NULL || len < 0x50u ||
        mon->cfg.robot_cfg == NULL) {
        return;
    }
    rm_robot_cfg_vtm_update(mon->cfg.robot_cfg, mon_payload(frame));
}

/* ------------------------------------------------------------------ */
/* IR command (0x20000003)                                             */
/* ------------------------------------------------------------------ */

static void mon_ir_cmd_cb(rm_module_mon_t *mon, const uint8_t *payload,
                          size_t len)
{
    uint32_t code;

    if (mon == NULL || payload == NULL || len < sizeof(code)) {
        return;
    }
    memcpy(&code, payload, sizeof(code));
    if (mon->cfg.armor != NULL) {
        rm_armor_ir_set_work_hooks(mon->cfg.armor, mon_armor_prepare,
                                   mon_armor_offline,
                                   mon_armor_developer_option,
                                   mon_armor_detach, mon);
        rm_armor_ir_cmd_cb(mon->cfg.armor, code);
        return;
    }
    if (mon->cfg.light != NULL) {
        rm_light_manager_ir_recv_handler(mon->cfg.light);
    }
    switch (code) {
    case 1u:
        mon_detach_topic(mon, RM_CMD_GAME_STATUS);
        mon_detach_topic(mon, RM_EVT_IR_COMMAND);
        mon->kick_active = 1;
        mon_prepare_mode(mon, 1u);
        break;
    case 2u:
        if (mon->cfg.game_state != NULL &&
            rm_game_state_get_area(mon->cfg.game_state) == 2u &&
            mon_work_mode(mon) == 1u) {
            mon_prepare_mode(mon, 2u);
        }
        break;
    case 3u:
        if (mon->cfg.game_state != NULL &&
            rm_game_state_get_area(mon->cfg.game_state) == 3u &&
            mon_work_mode(mon) == 1u) {
            mon_prepare_mode(mon, 3u);
        }
        break;
    case 4u:
        if (mon->cfg.game_state != NULL &&
            rm_game_state_get_area(mon->cfg.game_state) == 4u &&
            mon_work_mode(mon) == 1u) {
            mon_prepare_mode(mon, 4u);
        }
        break;
    case 5u:
        if (mon->cfg.game_state != NULL &&
            rm_game_state_get_area(mon->cfg.game_state) == 5u &&
            mon_work_mode(mon) == 1u) {
            mon_prepare_mode(mon, 5u);
        }
        break;
    case 6u:
        if (mon->cfg.game_state != NULL &&
            rm_game_state_get_area(mon->cfg.game_state) == 7u &&
            mon_work_mode(mon) == 1u) {
            mon_prepare_mode(mon, 7u);
        }
        break;
    case 10u:
        if (mon->cfg.game_state != NULL &&
            rm_game_state_get_area(mon->cfg.game_state) == 6u &&
            mon_work_mode(mon) == 1u) {
            mon_prepare_mode(mon, 6u);
        }
        break;
    case 7u:
        mon_enter_offline(mon);
        break;
    case 8u:
        if (mon->cfg.game_state != NULL) {
            rm_game_state_set_cur_hp(mon->cfg.game_state, 0);
        }
        break;
    case 9u:
        if (mon->cfg.game_state != NULL) {
            rm_game_state_set_cur_hp(
                mon->cfg.game_state,
                rm_game_state_get_max_hp(mon->cfg.game_state));
        }
        break;
    case 11u:
        if (mon->cfg.developer_option_cmd != NULL) {
            mon->cfg.developer_option_cmd(mon->cfg.user, 1);
        }
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Event dispatch                                                      */
/* ------------------------------------------------------------------ */

static void mon_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                         const void *payload, size_t len, void *user)
{
    rm_module_mon_t *mon = (rm_module_mon_t *)user;
    const uint8_t *frame = (const uint8_t *)payload;

    (void)inbox;
    if (mon == NULL || frame == NULL) {
        return;
    }
    if (rm_api_mode_enabled() &&
        (topic == RM_CMD_GAME_STATE_SYNC || (len > 8u && frame[8] == 0x80u))) {
        return;
    }
    switch (topic) {
    case RM_CMD_ENV_HEARTBEAT:
    case RM_CMD_GAME_STATE_SYNC:
        rm_module_mon_module_state_cb(mon, frame, len);
        break;
    case RM_CMD_QUERY_INFO:
        rm_module_mon_version_info_cb(mon, frame, len);
        break;
    case RM_CMD_ARMOR_HIT:
        rm_module_mon_robot_type_cb(mon, frame, len);
        break;
    case RM_CMD_GAME_STATUS:
        rm_module_mon_game_status_cb(mon, frame, len);
        break;
    case RM_CMD_GAME_START:
        rm_module_mon_game_start_cb(mon, frame, len);
        break;
    case RM_CMD_SHOOTER_DETECT:
        rm_module_mon_shooter_detect_cb(mon, frame, len);
        break;
    case RM_CMD_POWER_DATA:
        rm_module_mon_power_data_cb(mon, frame, len);
        break;
    case RM_CMD_SWITCH_CURRENT:
        rm_module_mon_switch_current_cb(mon, frame, len);
        break;
    case RM_CMD_VTM_DETECT:
        if (mon->cfg.camera != NULL) {
            rm_camera_country_handler(mon->cfg.camera, frame, len);
        }
        break;
    case RM_CMD_VTM_GET_CHANNEL_2018:
        if (mon->cfg.camera != NULL) {
            rm_camera_get_channel_2018_handler(mon->cfg.camera, frame, len);
        }
        break;
    case RM_CMD_VTM_GET_CHANNEL_2019:
        if (mon->cfg.camera != NULL) {
            rm_camera_get_channel_2019_handler(mon->cfg.camera, frame, len);
        }
        break;
    case RM_CMD_MODULE_STATE:
        if (mon->cfg.armor != NULL) {
            rm_armor_acq_id(mon->cfg.armor, frame, len);
        }
        break;
    case RM_CMD_ARMOR_CPUID_REQ:
        if (mon->cfg.armor != NULL) {
            rm_armor_get_cpuid_handler(mon->cfg.armor, frame, len);
        }
        break;
    case RM_EVT_IR_COMMAND:
        mon_ir_cmd_cb(mon, (const uint8_t *)payload, len);
        break;
    case RM_CMD_SET_WIFI_MAC:
        rm_module_mon_set_wifi_mac_cb(mon, frame, len);
        break;
    case RM_CMD_GET_WIFI_MAC:
        rm_module_mon_get_wifi_mac_cb(mon, frame, len);
        break;
    case RM_CMD_SET_COUNTRY_CODE:
        rm_module_mon_set_country_code_cb(mon, frame, len);
        break;
    case RM_CMD_GET_COUNTRY_CODE:
        rm_module_mon_get_country_code_cb(mon, frame, len);
        break;
    case RM_CMD_ATSHA_CHECK:
        if (mon->cfg.atsha != NULL) {
            (void)rm_atsha_svc_dispatch(mon->cfg.atsha, topic, frame, len);
        }
        break;
    case RM_CMD_GET_ROOTFS_VERSION:
        /* module_mon has exclusive ownership of 0x140E; ATSHA must not
         * produce a second reply for this request. */
        rm_module_mon_get_rootfs_version_cb(mon, frame, len);
        break;
    case RM_CMD_ATSHA_GET_CONFIG:
    case RM_CMD_ATSHA_SET_CONFIG:
    case RM_CMD_ATSHA_GET_DATA:
    case RM_CMD_ATSHA_SET_DATA:
    case RM_CMD_ATSHA_LOCK_CONFIG:
    case RM_CMD_ATSHA_LOCK_DATA:
        if (mon->cfg.atsha != NULL) {
            (void)rm_atsha_svc_dispatch(mon->cfg.atsha, topic, frame, len);
        }
        break;
    case RM_CMD_MODULE_LIFE:
        rm_module_mon_forward_cmd_0x2f(mon, frame, len);
        break;
    case RM_CMD_ARMOR_CFG_RESET:
        if (mon->cfg.armor != NULL) {
            rm_armor_get_cfg_handler(mon->cfg.armor, frame, len);
        }
        break;
    case RM_CMD_ARMOR_STATUS:
        if (mon->cfg.armor != NULL) {
            rm_armor_req_cfg_handler(mon->cfg.armor, frame, len);
        }
        break;
    case RM_CMD_GET_MARK_TIMESTAMP:
        rm_module_mon_get_mark_timestamp_cb(mon, frame, len);
        break;
    case RM_CMD_SET_MARK_TIMESTAMP:
        rm_module_mon_set_mark_timestamp_cb(mon, frame, len);
        break;
    case RM_CMD_VTM_TAB_UPDATE:
        rm_module_mon_update_vtm_tab_cb(mon, frame, len);
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Periodic loop                                                       */
/* ------------------------------------------------------------------ */

static void mon_heat_loop(rm_module_mon_t *mon)
{
    int work_mode;
    int api_mode;
    int local_referee;
    uint32_t i;

    if (mon->cfg.game_state == NULL || mon->cfg.power == NULL) {
        return;
    }
    work_mode = mon_work_mode(mon);
    api_mode = rm_api_mode_enabled();
    local_referee = work_mode == 1 || (work_mode == 2 && api_mode);
    for (i = 0u; i < 3u; i++) {
        float heat = rm_shooter_get_heat(mon->cfg.power, i);
        int32_t max_hp;
        int double_cd = 0;
        uint32_t flags;

        if (heat <= 0.0f) {
            if (local_referee && rm_game_state_get_shoot_heat(mon->cfg.game_state, i) > 0.0f) {
                rm_game_state_set_shoot_heat(mon->cfg.game_state, i, 0.0f);
            }
            continue;
        }
        max_hp = rm_game_state_get_max_hp(mon->cfg.game_state);
        if (max_hp >= 1) {
            int32_t cur = rm_game_state_get_cur_hp(mon->cfg.game_state);
            uint32_t pct = (uint32_t)((cur * 100) / max_hp) & 0xffu;

            if (pct <= 0x13u && mon_robot_type(mon) == 1) {
                double_cd = 1;
            }
        }
        flags = rm_shooter_heat_cd(mon->cfg.power, i, double_cd);
        if (flags != 0u && local_referee) {
            uint8_t out[8];
            float hurt;

            memset(out, 0, sizeof(out));
            out[0] = (uint8_t)i;
            out[1] = api_mode ? (uint8_t)flags : 0u;
            hurt = rm_shooter_get_hurt_percent(mon->cfg.power, i);
            memcpy(out + 4, &hurt, sizeof(hurt));
            if (mon->cfg.bus != NULL) {
                (void)rm_event_bus_publish(mon->cfg.bus, RM_EVT_SHOOTER_HURT,
                                           out, sizeof(out));
            }
        }
        if (local_referee) {
            uint8_t report[12];
            float threshold =
                rm_game_state_get_shoot_heat_threshold(mon->cfg.game_state,
                                                       i);
            float speed = rm_shooter_get_speed_threshold(mon->cfg.power, i);

            heat = rm_shooter_get_heat(mon->cfg.power, i);
            rm_game_state_set_shoot_heat(mon->cfg.game_state, i, heat);
            rm_put_le_f32(report, heat);
            rm_put_le_f32(report + 4, threshold);
            rm_put_le_f32(report + 8, speed);
            if (i == 1u) {
                mon_send(mon, 3u, 1u, 1u, RM_PROTO_VERSION_V0, 1,
                         RM_CMD_ROBOT_CFG,
                         report, sizeof(report), 1u, 0u, 0u, 0u);
            } else if ((i & 1u) == 0u) {
                mon_send(mon, 3u, 0u, (uint8_t)i, RM_PROTO_VERSION_V0, 1,
                         RM_CMD_ROBOT_CFG, report, sizeof(report), 1u, 0u,
                         0u, 0u);
            }
        }
    }
}

static void mon_base_telemetry(rm_module_mon_t *mon)
{
    uint8_t report[0x0b];
    int32_t max_hp;
    int32_t cur_hp;
    uint8_t hp_percent;

    if (mon_robot_type(mon) != 0x80 || mon->cfg.game_state == NULL) {
        return;
    }
    max_hp = rm_game_state_get_max_hp(mon->cfg.game_state);
    if (max_hp < 1) {
        hp_percent = 100u;
    } else {
        cur_hp = rm_game_state_get_cur_hp(mon->cfg.game_state);
        hp_percent = (uint8_t)((cur_hp * 100) / max_hp);
        if (hp_percent == 0u && cur_hp > 0) {
            hp_percent = 1u;
        }
    }
    memset(report, 0, sizeof(report));
    report[0] = rm_game_state_get_progress(mon->cfg.game_state);
    rm_put_le16(report + 1,
                rm_game_state_get_remain_time(mon->cfg.game_state));
    rm_put_le32(report + 3,
                rm_game_state_get_utc_time(mon->cfg.game_state));
    report[7] = hp_percent;
    report[8] = (uint8_t)rm_game_state_get_alive_state(mon->cfg.game_state) & 1u;
    mon_send(mon, 0x93u, 0u, 0u, RM_PROTO_VERSION_V0, 1, RM_CMD_ROBOT_INFO_1, report,
             sizeof(report), 1u, 0u, 0u, 0u);
}

size_t rm_module_mon_step(rm_module_mon_t *mon, uint64_t now_ms)
{
    size_t drained;

    if (mon == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&mon->lock);
    mon->now_ms = now_ms;
    (void)rm_mutex_unlock(&mon->lock);

    drained = rm_event_inbox_drain(mon->inbox, 32u, 0u);

    (void)rm_mutex_lock(&mon->lock);
    /*
     * IR polling is owned exclusively by sys_housekeep (golden IR cadence
     * lives in app_main_loop); module_mon must not produce a second reader.
     */
    if (now_ms >= mon->next_poll_ms) {
        rm_module_mon_poll_now(mon);
        mon->next_poll_ms = now_ms + RM_MODULE_POLL_PERIOD_MS;
    }

    /* server_if 1500 ms watchdog. */
    if (mon->server_if_deadline != 0u &&
        now_ms >= mon->server_if_deadline) {
        rm_module_mon_server_if_timer_cb(mon);
    }

    /* Heat / cooling loop runs every 100 ms iteration. */
    mon_heat_loop(mon);
    mon_base_telemetry(mon);

    if (mon->armor_cnt == 0u) {
        mon->armor_cnt = 5u;
        if (mon->cfg.armor != NULL) {
            rm_armor_loop_handler(mon->cfg.armor, now_ms);
        }
    } else {
        mon->armor_cnt--;
    }
    if (mon->camera_cnt == 0u) {
        mon->camera_cnt = 5u;
        if (mon->cfg.camera != NULL) {
            (void)rm_camera_loop_handle(mon->cfg.camera, now_ms);
        }
    } else {
        mon->camera_cnt--;
    }
    if (mon->power_cnt == 0u) {
        mon->power_cnt = 2u;
        if (mon->cfg.power != NULL) {
            rm_power_mgr_loop(mon->cfg.power);
        }
    } else {
        mon->power_cnt--;
    }
    if (mon->module_cnt == 0u) {
        mon->module_cnt = RM_ERRNO_SELF_LOOP_PERIOD;
        if (mon->cfg.errno_db != NULL) {
            rm_errno_db_self_loop(mon->cfg.errno_db);
        }
    } else {
        mon->module_cnt--;
    }
    if (mon->kick_out_request != 0) {
        mon->kick_out_request = 0;
        rm_module_mon_send_kick_out_state(mon, 1u);
    }
    if (mon->cfg.game_state != NULL) {
        rm_game_state_module_offline_cnt_dec(mon->cfg.game_state,
                                             mon_module_offline_cb, mon);
    }
    (void)rm_mutex_unlock(&mon->lock);
    return drained;
}

static void *mon_thread_main(void *arg)
{
    rm_module_mon_t *mon = (rm_module_mon_t *)arg;
    uint64_t next = rm_now_ms();

    while (!mon->stopping) {
        rm_module_mon_step(mon, rm_now_ms());
        next += mon->tick_ms;
        rm_sleep_until_ms(next);
    }
    return NULL;
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

/* Meta-aware trampoline for bounded (max_queued) attachments. */
static void mon_event_cb_ex(rm_event_inbox_t *inbox, uint32_t topic,
                            const void *payload, size_t len,
                            const rm_event_meta_t *meta, void *user)
{
    RM_UNUSED(meta);
    mon_event_cb(inbox, topic, payload, len, user);
}

static rm_err_t mon_attach_one(rm_module_mon_t *mon, uint32_t topic,
                               size_t size, size_t max_queued)
{
    rm_event_attach_opts_t opts;

    opts.max_queued = max_queued;
    opts.latest = 0;
    return rm_event_inbox_attach_ex(mon->inbox, topic, size, &opts,
                                    mon_event_cb_ex, mon);
}

static rm_err_t mon_attach_all(rm_module_mon_t *mon)
{
    /*
     * Exact golden per-topic depths from
     * event_subscribe(&g_module_mon_event_subscriber, id, size, depth, cb)
     * (cluster_08_sysparam.c:1688-1714).
     */
    static const struct {
        uint32_t topic;
        size_t size;
        size_t depth;
    } topics[] = {
        {RM_CMD_ENV_HEARTBEAT, 0x12u, 0x40u}, {RM_CMD_QUERY_INFO, 0x29u, 0x10u},
        {RM_CMD_ARMOR_HIT, 0x1au, 0x10u}, {RM_CMD_GAME_STATUS, 0x19u, 8u},
        {RM_CMD_GAME_START, 0x25u, 3u}, {RM_CMD_SHOOTER_DETECT, 0x26u, 0x10u},
        {RM_CMD_GAME_STATE_SYNC, 0x55u, 0x10u}, {RM_CMD_POWER_DATA, 0x41u, 0x40u},
        {RM_CMD_SWITCH_CURRENT, 0x14u, 8u}, {RM_CMD_VTM_DETECT, 0x12u, 8u},
        {RM_CMD_VTM_GET_CHANNEL_2018, 0x14u, 8u}, {RM_CMD_VTM_GET_CHANNEL_2019, 0x12u, 8u},
        {RM_CMD_MODULE_STATE, 0x22u, 0x40u}, {RM_CMD_ARMOR_CPUID_REQ, 0x1du, 0x40u},
        {RM_EVT_IR_COMMAND, 4u, 1u}, {RM_CMD_SET_WIFI_MAC, 0x17u, 2u},
        {RM_CMD_GET_WIFI_MAC, 0x17u, 2u}, {RM_CMD_SET_COUNTRY_CODE, 0x15u, 2u},
        {RM_CMD_GET_COUNTRY_CODE, 0x15u, 2u}, {RM_CMD_GET_ROOTFS_VERSION, 0x21u, 2u},
        {RM_CMD_MODULE_LIFE, 0x111u, 0x20u}, {RM_CMD_ARMOR_CFG_RESET, 0x1du, 0x10u},
        {RM_CMD_ARMOR_STATUS, 0x12u, 0x10u}, {RM_CMD_GET_MARK_TIMESTAMP, 0x12u, 8u},
        {RM_CMD_SET_MARK_TIMESTAMP, 0x26u, 8u}, {RM_CMD_VTM_TAB_UPDATE, 0x50u, 2u},
    };
    static const struct {
        uint32_t topic;
        size_t size;
        size_t depth;
    } atsha_topics[] = {
        {RM_CMD_ATSHA_GET_CONFIG, 0x12u, 2u}, {RM_CMD_ATSHA_SET_CONFIG, 0x31u, 2u},
        {RM_CMD_ATSHA_GET_DATA, 0x12u, 2u}, {RM_CMD_ATSHA_SET_DATA, 0x112u, 2u},
        {RM_CMD_ATSHA_LOCK_CONFIG, 0x12u, 2u}, {RM_CMD_ATSHA_LOCK_DATA, 0x12u, 2u},
        {RM_CMD_ATSHA_CHECK, 0x12u, 2u},
    };
    size_t i;
    rm_err_t rc;

    for (i = 0u; i < RM_ARRAY_SIZE(topics); i++) {
        rc = mon_attach_one(mon, topics[i].topic, topics[i].size,
                            topics[i].depth);
        if (rc != RM_OK) {
            return rc;
        }
    }
    if (mon->cfg.atsha != NULL) {
        for (i = 0u; i < RM_ARRAY_SIZE(atsha_topics); i++) {
            rc = mon_attach_one(mon, atsha_topics[i].topic,
                                atsha_topics[i].size,
                                atsha_topics[i].depth);
            if (rc != RM_OK) {
                return rc;
            }
        }
    }
    return RM_OK;
}

rm_module_mon_t *rm_module_mon_create(const rm_module_mon_cfg_t *cfg)
{
    rm_module_mon_t *mon;
    uint32_t i;

    if (cfg == NULL || cfg->bus == NULL) {
        return NULL;
    }
    mon = (rm_module_mon_t *)calloc(1u, sizeof(*mon));
    if (mon == NULL) {
        return NULL;
    }
    mon->cfg = *cfg;
    if (mon->cfg.tick_ms == 0u) {
        mon->cfg.tick_ms = RM_MODULE_TICK_MS;
    }
    mon->tick_ms = mon->cfg.tick_ms;
    if (rm_mutex_init(&mon->lock) != RM_OK) {
        free(mon);
        return NULL;
    }
    mon->inbox = rm_event_inbox_create(cfg->bus, MON_EVENT_QUEUE_DEPTH,
                                       MON_MAX_PAYLOAD);
    if (mon->inbox == NULL) {
        (void)rm_mutex_destroy(&mon->lock);
        free(mon);
        return NULL;
    }
    if (mon_attach_all(mon) != RM_OK) {
        rm_event_inbox_destroy(mon->inbox);
        (void)rm_mutex_destroy(&mon->lock);
        free(mon);
        return NULL;
    }
    mon->cfg.game_ctx.state = cfg->game_state;
    mon->cfg.game_ctx.sysparam = cfg->sysparam;
    mon->cfg.game_ctx.robot_cfg = cfg->robot_cfg;
    mon->cfg.game_ctx.power = cfg->power;
    mon->server_if_fd = -1;
    mon->power_cnt = 2u;
    mon->camera_cnt = 5u;
    mon->armor_cnt = 5u;
    mon->module_cnt = RM_ERRNO_SELF_LOOP_PERIOD;
    mon->next_poll_ms = 0u;

    if (mon->cfg.armor != NULL) {
        rm_armor_ir_set_work_hooks(mon->cfg.armor, mon_armor_prepare,
                                   mon_armor_offline,
                                   mon_armor_developer_option,
                                   mon_armor_detach, mon);
        rm_armor_ir_set_deps(mon->cfg.armor, mon->cfg.light,
                             mon->cfg.errno_db);
    }
    /* Golden thread initialisation. */
    if (mon->cfg.game_state != NULL) {
        rm_game_state_set_work_mode(mon->cfg.game_state, 0);
    }
    if (mon->cfg.robot_cfg != NULL && mon->cfg.sysparam != NULL) {
        uint8_t module_num[6];
        rm_robot_health_cfg_t health;

        (void)rm_robot_cfg_load(mon->cfg.robot_cfg,
                                rm_sysparam_get_robot_type(mon->cfg.sysparam));
        rm_robot_cfg_get_module_num(mon->cfg.robot_cfg, module_num);
        if (mon->cfg.game_state != NULL) {
            rm_game_state_module_in_use_update(mon->cfg.game_state,
                                               module_num);
            rm_robot_cfg_get_health(mon->cfg.robot_cfg, &health);
            rm_game_state_set_cur_hp(mon->cfg.game_state, health.cur_hp);
            rm_game_state_set_max_hp(mon->cfg.game_state, health.max_hp);
            rm_game_state_set_level(mon->cfg.game_state, 1);
        }
    }
    rm_module_mon_send_robot_info(mon, 0xffu, 7u, 0x1fu);
    if (mon->cfg.power != NULL && mon->cfg.robot_cfg != NULL) {
        rm_robot_power_cfg_t power_cfg;

        rm_robot_cfg_get_power_limit(mon->cfg.robot_cfg, &power_cfg);
        rm_power_mgr_calc_init(mon->cfg.power, &power_cfg);
        for (i = 0u; i < 3u; i++) {
            rm_robot_heat_cfg_t heat;
            rm_robot_speed_cfg_t speed;
            rm_robot_speed_cfg_t freq;

            rm_robot_cfg_get_heat_limit(mon->cfg.robot_cfg, i, &heat);
            rm_robot_cfg_get_speed_limit(mon->cfg.robot_cfg, i, &speed);
            rm_robot_cfg_get_freq_limit(mon->cfg.robot_cfg, i, &freq);
            rm_shooter_calc_init(mon->cfg.power, i, &heat, &speed, &freq);
            if (mon->cfg.game_state != NULL) {
                rm_game_state_set_shoot_heat_threshold(
                    mon->cfg.game_state, i,
                    (float)rm_shooter_get_heat_threshold(mon->cfg.power, i));
            }
        }
    }
    if (mon->cfg.errno_db != NULL && mon->cfg.errno_csv_path != NULL) {
        (void)rm_errno_db_load_file(mon->cfg.errno_db,
                                    mon->cfg.errno_csv_path);
    }
    rm_module_mon_server_if_init(mon);
    return mon;
}

void rm_module_mon_destroy(rm_module_mon_t *mon)
{
    if (mon == NULL) {
        return;
    }
    rm_module_mon_stop(mon);
    if (mon->inbox != NULL) {
        rm_event_inbox_destroy(mon->inbox);
        mon->inbox = NULL;
    }
    (void)rm_mutex_destroy(&mon->lock);
    free(mon);
}

rm_err_t rm_module_mon_start(rm_module_mon_t *mon)
{
    if (mon == NULL) {
        return RM_ERR_PARAM;
    }
    if (mon->running) {
        return RM_ERR_STATE;
    }
    mon->stopping = 0;
    /* Re-sample the transport descriptors now that the engine is up. */
    rm_module_mon_server_if_init(mon);
    if (rm_thread_start(&mon->thread, mon_thread_main, mon,
                        "module_mon") != RM_OK) {
        return RM_ERR;
    }
    mon->running = 1;
    return RM_OK;
}

void rm_module_mon_stop(rm_module_mon_t *mon)
{
    if (mon == NULL || !mon->running) {
        return;
    }
    mon->stopping = 1;
    (void)rm_thread_join(&mon->thread, NULL);
    mon->running = 0;
}

int rm_module_mon_is_running(rm_module_mon_t *mon)
{
    return mon == NULL ? 0 : mon->running;
}

/* ------------------------------------------------------------------ */
/* Diagnostics                                                         */
/* ------------------------------------------------------------------ */

uint32_t rm_module_mon_poll_count(rm_module_mon_t *mon)
{
    return mon == NULL ? 0u : mon->poll_count;
}

int rm_module_mon_kick_out_active(rm_module_mon_t *mon)
{
    return mon == NULL ? 0 : mon->kick_active;
}

uint8_t rm_module_mon_kick_out_stash(rm_module_mon_t *mon)
{
    if (mon == NULL) {
        return 0u;
    }
    mon->cfg.game_ctx.state = mon->cfg.game_state;
    return rm_game_get_kick_out_stash(&mon->cfg.game_ctx);
}

uint32_t rm_module_mon_game_start_count(rm_module_mon_t *mon)
{
    return mon == NULL ? 0u : mon->game_start_count;
}

uint32_t rm_module_mon_version_sn(rm_module_mon_t *mon, uint32_t module_id)
{
    if (mon == NULL || module_id >= 16u) {
        return 0u;
    }
    return mon->version_sn[module_id];
}

/*
 * Golden enter_kick_out_mode()/leave_kick_out_mode(): the 0x1600 game
 * status and 0x20000003 IR-command subscriptions are removed on entry and
 * restored on exit.  Called from the game-state kick_out_active hook.
 */
int rm_module_mon_topic_attached(rm_module_mon_t *mon, uint32_t topic)
{
    if (mon == NULL || mon->inbox == NULL) {
        return 0;
    }
    return rm_event_inbox_is_attached(mon->inbox, topic);
}

void rm_module_mon_set_kick_out(rm_module_mon_t *mon, int active)
{
    if (mon == NULL || mon->inbox == NULL) {
        return;
    }
    if (active != 0) {
        if (mon->kick_active != 0) {
            return;
        }
        mon_detach_topic(mon, RM_CMD_GAME_STATUS);
        mon_detach_topic(mon, RM_EVT_IR_COMMAND);
        mon->kick_active = 1;
    } else {
        if (mon->kick_active == 0) {
            return;
        }
        /*
         * P1-1: golden leave_kick_out_mode() re-subscribes 0x1600 and
         * 0x20000003 with max_queued = 1 (event_subscribe depth 1), not
         * with the default unbounded-per-topic options.
         */
        if (!rm_event_inbox_is_attached(mon->inbox, RM_CMD_GAME_STATUS)) {
            (void)mon_attach_one(mon, RM_CMD_GAME_STATUS, 0x19u, 1u);
        }
        if (!rm_event_inbox_is_attached(mon->inbox, RM_EVT_IR_COMMAND)) {
            (void)mon_attach_one(mon, RM_EVT_IR_COMMAND, 4u, 1u);
        }
        mon->kick_active = 0;
    }
}
