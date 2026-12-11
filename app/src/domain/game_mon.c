/*
 * RM MC02 v2 - game monitor service.
 */
#include "rm/domain/game_mon.h"

#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"
#include "rm/api/api_mode.h"
#include "rm/core/log.h"

/* Game-control parameter sentinel: 0xffff = parameter omitted. */
#define GM_PARAM_NONE 0xffffu


#define GM_OFF_PAYLOAD 0x0fu
#define GM_TIMER_COUNT 7u
#define GM_DUP_ARMOR_SLOTS 10u
#define GM_DUP_SPEED_SLOTS 3u
#define GM_DUP_SAMPLES 50u
#define GM_DUP_LAST_INDEX 0x31u

enum gm_timer_id {
    GM_TMR_FIND_ROBOT = 0,
    GM_TMR_CHASSIS_POWER,
    GM_TMR_GIMBAL_POWER,
    GM_TMR_SHOOTER_POWER,
    GM_TMR_ATTACK_17MM,
    GM_TMR_ATTACK_42MM,
    GM_TMR_KICK_OUT
};

typedef struct gm_timer {
    int active;
    uint64_t deadline_ms;
} gm_timer_t;

/*
 * Golden per-slot duplicate suppression: the last 50 16-bit sample ids of
 * each armor/speed source are remembered; a repeat is dropped before the
 * 0x0025/0x0026 forward.  The first packet fills the whole history with
 * its own id.
 */
typedef struct gm_dup_hist {
    uint16_t samples[50];
    uint32_t index;
    uint8_t used;
} gm_dup_hist_t;

struct rm_game_mon {
    rm_event_bus_t *bus;
    rm_proto_engine_t *engine;
    rm_hal_t *hal;
    rm_game_state_t *state;
    rm_robot_cfg_t *robot_cfg;
    rm_sysparam_t *sysparam;
    rm_power_shooter_t *power;
    rm_game_ctx_t ctx;
    int (*wifi_connected)(void *user);
    uint8_t (*wifi_rssi)(void *user);
    int (*wifi_cur_type)(void *user);
    int (*wifi_setup_type)(void *user);

    rm_event_inbox_t *inbox;
    gm_timer_t timers[GM_TIMER_COUNT];
    uint64_t now_ms;
    uint64_t last_heartbeat_ms;
    uint64_t last_app_info_ms;
    uint64_t last_telemetry_ms;
    uint64_t last_cfg_query_ms;
    uint64_t last_ntp_query_ms;
    uint64_t last_lang_query_ms;
    int ntp_configured;
    int ui_lang_loaded;
    int wifi_cfg_ready;
    int wifi_connect_test;
    uint32_t module_mon_event_count;
    unsigned cfg_queries;
    uint8_t telemetry[RM_GAME_MON_TELEMETRY_SIZE];
    uint8_t uwb_payload[20];
    float last_heat[3];
    float last_threshold[3];
    /*
     * Golden game_mon_loop snapshots mac[2..5] once at loop entry; the
     * 0x0001 telemetry keeps using that cached suffix even if a later HAL
     * read fails, while 0x0020 still reads the live MAC every time.
     */
    uint8_t mac_suffix[4];
    int mac_cached;
    gm_dup_hist_t armor_hist[GM_DUP_ARMOR_SLOTS];
    gm_dup_hist_t speed_hist[GM_DUP_SPEED_SLOTS];

    rm_mutex_t lock;
    rm_thread_t thread;
    int running;
    uint32_t tick_ms;
};

static const uint8_t *gm_payload(const void *event)
{
    return (const uint8_t *)event + GM_OFF_PAYLOAD;
}

/* ------------------------------------------------------------------ */
/* Send helpers                                                        */
/* ------------------------------------------------------------------ */

static void gm_send_cfg(rm_game_mon_t *mon, uint8_t receiver_robot_type,
                        uint8_t receiver_module_type,
                        uint8_t receiver_module_attr, uint8_t version,
                        uint8_t retry, uint16_t period_ms, uint8_t band,
                        uint8_t crypto, uint16_t cmd_id, const void *payload,
                        size_t len)
{
    rm_proto_sendcfg_t cfg;

    if (mon->engine == NULL) {
        return;
    }
    if (rm_api_mode_enabled() && receiver_module_type == 0x80u) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = receiver_robot_type;
    cfg.receiver_module_type = receiver_module_type;
    cfg.receiver_module_attr = receiver_module_attr;
    cfg.retry = retry;
    cfg.period_ms = period_ms;
    cfg.band = band;
    cfg.crypto = crypto;
    if (version == RM_PROTO_VERSION_V0) {
        (void)rm_proto_send_v0(mon->engine, &cfg, cmd_id, payload, len);
    } else {
        (void)rm_proto_send(mon->engine, &cfg, cmd_id, payload, len);
    }
}

static void gm_send_server(rm_game_mon_t *mon, uint8_t retry,
                           uint16_t period_ms, uint8_t band, uint8_t crypto,
                           uint16_t cmd_id, const void *payload, size_t len)
{
    if (mon->engine == NULL || mon->state == NULL || mon->robot_cfg == NULL) {
        return;
    }
    if (!rm_game_state_module_is_online(mon->state, RM_MODULE_SERVER_ID) ||
        !rm_robot_cfg_get_valid(mon->robot_cfg)) {
        return;
    }
    gm_send_cfg(mon, 0x80u, 0u, 0u, RM_PROTO_VERSION_V1, retry, period_ms,
                band, crypto, cmd_id, payload, len);
}

/* ------------------------------------------------------------------ */
/* Timers                                                              */
/* ------------------------------------------------------------------ */

static void gm_timer_set(rm_game_mon_t *mon, enum gm_timer_id id,
                         uint32_t delay_ms)
{
    mon->timers[id].active = 1;
    mon->timers[id].deadline_ms = mon->now_ms + delay_ms;
}

static void gm_expire_timers(rm_game_mon_t *mon)
{
    uint32_t i;

    for (i = 0; i < GM_TIMER_COUNT; i++) {
        if (!mon->timers[i].active || mon->now_ms < mon->timers[i].deadline_ms) {
            continue;
        }
        mon->timers[i].active = 0;
        if (rm_api_mode_enabled() && i >= GM_TMR_CHASSIS_POWER &&
            i <= GM_TMR_SHOOTER_POWER) {
            continue;
        }
        switch ((enum gm_timer_id)i) {
        case GM_TMR_FIND_ROBOT:
            rm_game_state_clear_light_effect_bits(mon->state,
                                                  RM_LIGHT_BIT_FIND_ROBOT);
            break;
        case GM_TMR_CHASSIS_POWER:
            rm_power_mgr_config(mon->power, 0, 2u);
            break;
        case GM_TMR_GIMBAL_POWER:
            rm_power_mgr_config(mon->power, 1, 2u);
            break;
        case GM_TMR_SHOOTER_POWER:
            rm_power_mgr_config(mon->power, 2, 2u);
            break;
        case GM_TMR_ATTACK_17MM:
            rm_game_state_clear_light_effect_bits(mon->state,
                                                  RM_LIGHT_BIT_ARMOR_17MM);
            break;
        case GM_TMR_ATTACK_42MM:
            rm_game_state_clear_light_effect_bits(mon->state,
                                                  RM_LIGHT_BIT_ARMOR_42MM);
            break;
        case GM_TMR_KICK_OUT:
            rm_game_leave_kick_out_mode(&mon->ctx);
            rm_game_state_clear_light_effect_bits(mon->state,
                                                  RM_LIGHT_BIT_KICK_OUT);
            break;
        default:
            break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* 0x0024 game state update                                            */
/* ------------------------------------------------------------------ */

static void gm_handle_game_state(rm_game_mon_t *mon, const uint8_t *frame,
                                 size_t len)
{
    const uint8_t *d = gm_payload(frame);
    uint8_t progress;
    uint8_t prev_progress;
    uint32_t raw_hp;
    uint16_t speed_limits[3];
    unsigned i;

    if (len < 0x55u) {
        return;
    }
    prev_progress = rm_game_state_get_progress(mon->state);
    progress = d[0x00];
    {
        uint16_t threshold = rm_get_le16(d + 0x3c);

        if ((int)threshold != rm_power_get_threshold(mon->power)) {
            rm_power_set_threshold(mon->power, (int16_t)threshold);
        }
    }
    if (progress == 5u && prev_progress != 5u) {
        rm_power_reset_power_buffer(mon->power);
    }
    if (progress == 6u && prev_progress != 6u) {
        gm_send_cfg(mon, 2u, 7u, 0x1fu, RM_PROTO_VERSION_V1, 2u, 500u, 1u,
                    0u, RM_CMD_GAME_FINISHED, NULL, 0u);
    }
    rm_game_state_set_progress(mon->state, progress);
    rm_game_state_set_remain_time(mon->state, rm_get_le16(d + 0x01));
    rm_game_state_set_utc_time(mon->state, rm_get_le32(d + 0x03));
    rm_game_state_set_level(mon->state, d[0x0f]);
    rm_game_state_set_max_hp(mon->state, (int32_t)rm_get_le32(d + 0x0b));
    rm_game_state_set_server_light_effect(mon->state,
                                          rm_get_le32(d + 0x10));
    for (i = 0; i < RM_GAME_SHOOTER_COUNT; i++) {
        rm_game_state_set_shoot_heat(mon->state, i,
                                     rm_get_le_f32(d + 0x14u + i * 4u));
        rm_game_state_set_shoot_heat_threshold(
            mon->state, i, rm_get_le_f32(d + 0x20u + i * 4u));
        rm_game_state_set_shoot_heat_cd(mon->state, i,
                                        rm_get_le_f32(d + 0x2cu + i * 4u));
    }
    rm_game_state_set_alive_state(mon->state, rm_get_le16(d + 0x38));
    rm_game_state_set_base_inverted_shield(mon->state,
                                           rm_get_le16(d + 0x3a));
    for (i = 0; i < 3u; i++) {
        speed_limits[i] = rm_get_le16(d + 0x3eu + i * 2u);
    }
    for (i = 0; i < 3u; i++) {
        float speed = (float)speed_limits[i];
        float heat = rm_game_state_get_shoot_heat(mon->state, i);
        float threshold =
            rm_game_state_get_shoot_heat_threshold(mon->state, i);

        if (rm_shooter_get_speed_threshold(mon->power, i) != speed) {
            rm_shooter_set_speed_threshold(mon->power, i, speed);
        }
        if (heat != mon->last_heat[i] ||
            threshold != mon->last_threshold[i]) {
            uint8_t report[12];
            uint8_t module_type = (uint8_t)(i == 1u ? 1u : 0u);
            uint8_t module_attr = (uint8_t)(i == 1u ? 1u : i);

            rm_put_le_f32(report, heat);
            rm_put_le_f32(report + 4u, threshold);
            rm_put_le_f32(report + 8u,
                          rm_shooter_get_speed_threshold(mon->power, i));
            gm_send_cfg(mon, 3u, module_type, module_attr,
                        RM_PROTO_VERSION_V0, 1u, 0u, 0u, 0u, RM_CMD_ROBOT_CFG,
                        report, sizeof(report));
            mon->last_heat[i] = heat;
            mon->last_threshold[i] = threshold;
        }
    }
    raw_hp = rm_get_le32(d + 0x07);
    if (raw_hp == 0u) {
        if (rm_game_state_get_cur_hp(mon->state) < 1) {
            return;
        }
        rm_game_enter_dead_state(&mon->ctx);
        rm_game_state_set_cur_hp(mon->state, 0);
    } else {
        if (rm_game_state_get_cur_hp(mon->state) == 0) {
            rm_game_enter_live_state(&mon->ctx);
        }
        rm_game_state_set_cur_hp(mon->state, (int32_t)raw_hp);
    }
}

/* ------------------------------------------------------------------ */
/* 0x0023 config update + commit                                       */
/* ------------------------------------------------------------------ */

static void gm_handle_cfg_update(rm_game_mon_t *mon, const uint8_t *frame,
                                 size_t len)
{
    uint8_t pkt[RM_ROBOT_CFG_UPDATE_LEN];
    uint8_t work[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t cfg_bytes[6];
    rm_robot_power_cfg_t power_cfg;
    uint8_t robot_type;

    /*
     * The real RMServer wire frame is 0x0f + 0x147 bytes.  The event
     * dispatcher may hand us a zero-padded max_len buffer, but never read
     * past the 0x147-byte payload: copy it into a local image whose CRC16
     * tail is explicitly zeroed, and let rm_robot_cfg_update() append it.
     * This keeps the const frame untouched on every path.
     */
    if (len < RM_ROBOT_CFG_UPDATE_WIRE_LEN + GM_OFF_PAYLOAD) {
        return;
    }
    rm_robot_cfg_set_valid(mon->robot_cfg, 1u);
    memset(pkt, 0, sizeof(pkt));
    memcpy(pkt, frame + GM_OFF_PAYLOAD, RM_ROBOT_CFG_UPDATE_WIRE_LEN);
    if (rm_robot_cfg_update(mon->robot_cfg, pkt, sizeof(pkt)) != RM_OK) {
        return;
    }
    memcpy(work, pkt + RM_ROBOT_CFG_UPDATE_BODY, sizeof(work));
    rm_robot_cfg_get_module_num(mon->robot_cfg, cfg_bytes);
    rm_game_state_module_in_use_update(mon->state, cfg_bytes);
    mon->wifi_cfg_ready = 1;
    /* Golden robot_cfg_tab_commit(): armor_reset_cfg() on every commit. */
    if (mon->ctx.armor_reset_cfg != NULL) {
        mon->ctx.armor_reset_cfg(mon->ctx.user);
    }
    robot_type = frame[4];
    (void)rm_robot_cfg_save(mon->robot_cfg, robot_type, work);
    rm_sysparam_set_factory_pending(mon->sysparam, 2u);
    rm_robot_cfg_get_power_limit(mon->robot_cfg, &power_cfg);
    rm_power_mgr_calc_init(mon->power, &power_cfg);
}

/* ------------------------------------------------------------------ */
/* 0x0002 game control                                                 */
/* ------------------------------------------------------------------ */

static void gm_handle_control(rm_game_mon_t *mon, const uint8_t *frame,
                              size_t len)
{
    const uint8_t *d = gm_payload(frame);
    uint16_t command;
    uint16_t param;

    if (len < 0x15u) {
        return;
    }
    command = rm_get_le16(d);
    param = rm_get_le16(d + 2u);
    switch (command) {
    case 1:
        if (param == 0u) {
            rm_game_state_clear_light_effect_bits(mon->state,
                                                  RM_LIGHT_BIT_FIND_ROBOT);
        } else {
            rm_game_state_set_light_effect_bits(mon->state,
                                                RM_LIGHT_BIT_FIND_ROBOT);
            gm_timer_set(mon, GM_TMR_FIND_ROBOT, (uint32_t)param * 1000u);
        }
        break;
    case 2:
    case 3:
    case 4: {
        int channel = command - 2;

        if (param != 0u) {
            rm_power_mgr_config(mon->power, channel, 1u);
            if (param != GM_PARAM_NONE) {
                gm_timer_set(mon,
                             (enum gm_timer_id)(GM_TMR_CHASSIS_POWER + channel),
                             param);
            }
        } else {
            rm_power_mgr_config(mon->power, channel, 2u);
        }
        break;
    }
    case 5:
        rm_game_state_set_light_effect_bits(mon->state, RM_LIGHT_BIT_REVIVE);
        if (mon->ctx.revive_progress != NULL) {
            mon->ctx.revive_progress(mon->ctx.user, param);
        }
        break;
    case 6:
        rm_game_enter_kick_out_mode(&mon->ctx);
        rm_game_state_set_light_effect_bits(mon->state, RM_LIGHT_BIT_KICK_OUT);
        if (param != GM_PARAM_NONE) {
            gm_timer_set(mon, GM_TMR_KICK_OUT, (uint32_t)param * 1000u);
        }
        break;
    case 7: {
        rm_robot_power_cfg_t cfg;
        uint16_t value;

        rm_robot_cfg_get_power_limit(mon->robot_cfg, &cfg);
        value = (param == 0u) ? cfg.limit : cfg.field16;
        rm_power_set_l2_power_buffer(mon->power, (float)(int16_t)value);
        break;
    }
    case 8: {
        uint32_t mask = rm_sysparam_get_fun_mask(mon->sysparam);
        int toggle;

        if (param == 0u) {
            toggle = (mask & 8u) != 0u;
        } else {
            toggle = (mask & 8u) == 0u;
        }
        if (toggle) {
            rm_sysparam_set_fun_mask(mon->sysparam, mask ^ 8u);
            (void)rm_sysparam_save(mon->sysparam);
        }
        rm_robot_cfg_set_valid(mon->robot_cfg, 0u);
        break;
    }
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Misc command handlers                                               */
/* ------------------------------------------------------------------ */

static void gm_handle_login(rm_game_mon_t *mon, const uint8_t *frame,
                            size_t len)
{
    const uint8_t *d = gm_payload(frame);
    uint32_t status;

    if (len < 0x15u) {
        return;
    }
    status = rm_get_le32(d);
    if (status == 1u) {
        rm_game_state_set_last_login_status(mon->state, 3u);
    } else if (status == 0u) {
        rm_robot_cfg_set_valid(mon->robot_cfg, 0u);
        mon->last_cfg_query_ms = 0u;
        mon->wifi_connect_test = 1;
        rm_game_state_set_last_login_status(mon->state, 1u);
    } else if (status == 2u) {
        rm_game_state_set_last_login_status(mon->state, d[0]);
    }
}

static void gm_handle_ntp_set(rm_game_mon_t *mon, const uint8_t *frame,
                              size_t len)
{
    const uint8_t *d = gm_payload(frame);

    if (len < 0x15u) {
        return;
    }
    rm_sysparam_set_ntp_ip(mon->sysparam, rm_get_be32(d));
    mon->ntp_configured = 1;
}

/* Armor/speed per-slot duplicate history (golden g_*_history tables). */
static int gm_dup_seen(gm_dup_hist_t *hist, uint16_t sample)
{
    uint32_t i;

    if (hist->used == 0u) {
        hist->used = 1u;
        for (i = 0u; i < GM_DUP_SAMPLES; i++) {
            hist->samples[i] = sample;
        }
        hist->index = 0u;
        return 0;
    }
    for (i = 0u; i < GM_DUP_SAMPLES; i++) {
        if (hist->samples[i] == sample) {
            return 1;
        }
    }
    hist->samples[hist->index] = sample;
    hist->index++;
    if (hist->index > GM_DUP_LAST_INDEX) {
        hist->index = 0u;
    }
    return 0;
}

static void gm_handle_armor_hit(rm_game_mon_t *mon, const uint8_t *frame,
                                size_t len, const rm_event_meta_t *meta)
{
    const uint8_t *d = gm_payload(frame);
    uint8_t armor_type;
    uint32_t damage;
    uint8_t report[16];
    uint64_t now_us = meta != NULL ? meta->pub_ts_us : 0u;

    if (len < 0x1au) {
        return;
    }
    /*
     * Golden armor_hit_forward_handle(): one 50-entry sample history per
     * armor slot (slots 0..9); a repeated 16-bit sample id is discarded
     * before the 0x0025 forward.
     */
    {
        uint32_t slot = frame[9] & 0x1fu;

        if (slot < GM_DUP_ARMOR_SLOTS &&
            gm_dup_seen(&mon->armor_hist[slot],
                        rm_get_be16(frame + 10u))) {
            return;
        }
    }
    armor_type = (uint8_t)(d[8] & 0x03u);
    /* Hit report word (wire BE32): [armor type][damage BE16][slot 5b];
     * the golden inserts the 16-bit hit value little-endian and swaps the
     * middle two bytes - the wire bytes below are identical. */
    damage = (uint32_t)rm_get_le_f32(d + 4u);
    report[0] = armor_type;
    report[1] = (uint8_t)(damage >> 8);
    report[2] = (uint8_t)damage;
    report[3] = (uint8_t)(frame[9] & 0x1fu);
    memcpy(report + 4u, d, 4u);
    /*
     * Golden bswaps each 32-bit half before storing into the big-endian
     * scratch image, so the wire bytes are little-endian 64-bit:
     * 0x0102030405060708 -> 08 07 06 05 04 03 02 01.
     */
    rm_put_le64(report + 8u, now_us);
    gm_send_server(mon, 2u, 500u, 1u, 0u, RM_CMD_ARMOR_HIT_FWD, report,
                   sizeof(report));
    if (armor_type == 2u) {
        rm_game_state_set_light_effect_bits(mon->state,
                                            RM_LIGHT_BIT_ARMOR_42MM);
        gm_timer_set(mon, GM_TMR_ATTACK_42MM, 300u);
    } else if (armor_type == 1u) {
        rm_game_state_set_light_effect_bits(mon->state,
                                            RM_LIGHT_BIT_ARMOR_17MM);
        gm_timer_set(mon, GM_TMR_ATTACK_17MM, 300u);
    }
}

static void gm_handle_rfid(rm_game_mon_t *mon, const uint8_t *frame,
                           size_t len, const rm_event_meta_t *meta)
{
    const uint8_t *d = gm_payload(frame);
    uint8_t report[16];
    uint64_t now_us = meta != NULL ? meta->pub_ts_us : 0u;

    if (len < 0x19u) {
        return;
    }
    memset(report, 0, sizeof(report));
    memcpy(report, d, 8u);
    /* RFID observation time: LE64 publication timestamp, per golden
     * rfid_push_forward_handle(). */
    rm_put_le64(report + 8u, now_us);
    gm_send_server(mon, 1u, 0u, 0u, 0u, RM_CMD_RFID_OBS, report, sizeof(report));
}

static void gm_handle_speed_mon(rm_game_mon_t *mon, const uint8_t *frame,
                                size_t len, const rm_event_meta_t *meta)
{
    const uint8_t *d = gm_payload(frame);
    uint8_t report[0x1e];
    uint64_t now_us = meta != NULL ? meta->pub_ts_us : 0u;

    if (len < 0x26u) {
        return;
    }
    /*
     * Golden speed_mon_data_forward_handle(): one history per speed slot
     * 0..2; duplicate 16-bit sample ids are suppressed before forwarding.
     */
    {
        uint32_t slot = frame[9] & 0x1fu;

        if (slot < GM_DUP_SPEED_SLOTS &&
            gm_dup_seen(&mon->speed_hist[slot],
                        rm_get_be16(frame + 10u))) {
            return;
        }
    }
    memset(report, 0, sizeof(report));
    report[0] = (uint8_t)(frame[9] & 0x1fu);
    report[1] = d[0];
    memcpy(report + 2u, d + 1u, 20u);
    /* LE64 publication timestamp (golden bswap of each 32-bit half). */
    rm_put_le64(report + 22u, now_us);
    gm_send_server(mon, 2u, 500u, 1u, 0u, RM_CMD_SPEEDMON_FWD, report,
                   sizeof(report));
}

static void gm_handle_angle(rm_game_mon_t *mon, const uint8_t *frame,
                            size_t len)
{
    const uint8_t *d = gm_payload(frame);
    uint32_t slot = frame[9] & 0x1fu;

    if (len < 0x1du || slot >= 3u) {
        return;
    }
    /*
     * Golden speed_mon_angle_info_handle() stores the three raw wire words
     * into (&g_game_chassis_pose_x)[pose_index * 3]; 0x1204 floats are
     * little-endian, so keep the bytes verbatim.
     */
    rm_game_state_set_pose_wire(mon->state, slot, d);
}

/* ------------------------------------------------------------------ */
/* Event inbox callback                                                */
/* ------------------------------------------------------------------ */

static void gm_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                        const void *payload, size_t len,
                        const rm_event_meta_t *meta, void *user)
{
    rm_game_mon_t *mon = (rm_game_mon_t *)user;
    const uint8_t *frame = (const uint8_t *)payload;

    RM_UNUSED(inbox);
    if (frame == NULL) {
        return;
    }
    if (rm_api_mode_enabled() &&
        (topic == RM_CMD_GAME_STATE_SYNC || topic == RM_CMD_CFG_TAB ||
         topic == RM_CMD_ROBOT_LOGIN || topic == RM_CMD_LURK_MODE_SET ||
         topic == RM_CMD_NTP_SERVER_IP || topic == RM_CMD_GAME_CONTROL ||
         (topic == RM_CMD_WILDCARD && len > 8u && frame[8] == 0x80u))) {
        rm_log_debug("API: ignored central topic %04x", (unsigned)topic);
        return;
    }
    switch (topic) {
    case RM_CMD_GAME_STATE_SYNC:
        gm_handle_game_state(mon, frame, len);
        break;
    case RM_CMD_CFG_TAB:
        gm_handle_cfg_update(mon, frame, len);
        break;
    case RM_CMD_ROBOT_LOGIN:
        gm_handle_login(mon, frame, len);
        break;
    case RM_CMD_LURK_MODE_SET:
        if (len >= 0x13u) {
            rm_game_state_set_lurk_state(mon->state, gm_payload(frame)[0]);
        }
        break;
    case RM_CMD_NTP_SERVER_IP:
        gm_handle_ntp_set(mon, frame, len);
        break;
    case RM_CMD_APP_UPDATE_MODE:
        /*
         * app_update_mode_enter_handle(): freeze the HMI refresh, paint the
         * updating tip, then reply with the empty v0 0x008F packet.
         */
        if (mon->ctx.app_update_mode != NULL) {
            mon->ctx.app_update_mode(mon->ctx.user);
        }
        gm_send_cfg(mon, 1u, 0u, 0u, RM_PROTO_VERSION_V0, 1u, 0u, 0u, 0u,
                    RM_CMD_APP_UPDATE_REPLY, NULL, 0u);
        break;
    case RM_CMD_GAME_CONTROL:
        gm_handle_control(mon, frame, len);
        break;
    case RM_CMD_ARMOR_HIT:
        gm_handle_armor_hit(mon, frame, len, meta);
        break;
    case RM_CMD_GAME_STATUS:
        gm_handle_rfid(mon, frame, len, meta);
        break;
    case RM_CMD_SHOOTER_DETECT:
        gm_handle_speed_mon(mon, frame, len, meta);
        break;
    case RM_CMD_ROBOT_POSE:
        gm_handle_angle(mon, frame, len);
        break;
    case RM_CMD_UI_LANG_BLOCK:
        mon->ui_lang_loaded = 1;
        break;
    case RM_CMD_GAME_START:
        if (len >= 0x25u) {
            memcpy(mon->uwb_payload, gm_payload(frame), 20u);
        }
        break;
    case RM_CMD_WILDCARD:
        if (len >= 0x11u && frame[8] == 0x80u) {
            mon->last_heartbeat_ms = mon->now_ms;
        }
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Telemetry                                                           */
/* ------------------------------------------------------------------ */

static int gm_ext_speed_mon_en(rm_game_mon_t *mon)
{
    uint32_t mask = rm_sysparam_get_fun_mask(mon->sysparam);
    uint8_t type = rm_sysparam_get_robot_type(mon->sysparam);

    if ((mask & 8u) == 0u) {
        return 0;
    }
    if ((uint8_t)(type - 1u) > 2u) {
        return type == 5u;
    }
    return 1;
}

/* Sign-extend the low 16 bits (MIPS sll/sra pair in the golden code). */
/* Sign-extension masks: bit 15 is the int16 sign bit, bits 16..31 are the
 * replicated sign bits. */
#define GM_SIGN16_BIT 0x8000u
#define GM_SIGN16_EXT 0xffff0000u
#define GM_U16_MASK 0xffffu
/* Bit 31 is the int32 sign bit. */
#define GM_SIGN32_BIT 0x80000000u
#define GM_SIGN32_EXT 0xffff0000u

static uint32_t gm_sext16(uint32_t value)
{
    return (value & GM_SIGN16_BIT) != 0u ? (value | GM_SIGN16_EXT)
                                         : (value & GM_U16_MASK);
}

/* MIPS sra rd, rs, 16 over a 32-bit value. */
static uint32_t gm_sra16(uint32_t value)
{
    uint32_t out = value >> 16;

    if ((value & GM_SIGN32_BIT) != 0u) {
        out |= GM_SIGN32_EXT;
    }
    return out;
}

static int32_t gm_round_pose(const uint8_t *wire)
{
    return (int32_t)(rm_get_le_f32(wire) + 0.5f);
}

/*
 * Golden telemetry pose packing.  The original compiler merged the three
 * byte stores into 32-bit read-modify-write sequences over the persistent
 * telemetry image; reproducing that instruction sequence exactly keeps the
 * bytes identical (including the interactions between adjacent fields).
 * t+36, t+40 and t+44 are the three overlapping windows.
 */
static void gm_pack_pose(rm_game_mon_t *mon, const uint8_t wire[12])
{
    uint8_t *t = mon->telemetry;
    uint32_t cc = rm_get_be32(t + 36u);
    uint32_t c8 = rm_get_be32(t + 40u);
    uint32_t c4 = rm_get_be32(t + 44u);
    uint32_t x16 = (uint32_t)gm_round_pose(wire) & 0xffffu;
    uint32_t y16 = (uint32_t)gm_round_pose(wire + 4u) & 0xffffu;
    uint32_t t16 = (uint32_t)gm_round_pose(wire + 8u) & 0xffffu;
    uint32_t t0;
    uint32_t a2;
    uint32_t v0;
    uint32_t a3;
    uint32_t v1;
    uint32_t a0;
    uint32_t a1;
    uint32_t s8;

    /* x */
    c8 = (c8 & 0xffffff00u) | (x16 >> 8);
    c4 = (c4 & 0x00ffffffu) | (x16 << 24);
    /* y */
    cc = (cc & 0xffffff00u) | (y16 >> 8);
    s8 = c8; /* AND s8,c8,0xffffffff */
    c8 = (c8 & 0xffffffffu) | (y16 << 24);
    /* theta */
    c8 = (c8 & 0xff0000ffu) | (t16 << 8);
    /* Final permutation */
    t0 = c8;
    a2 = c4;
    v0 = t0 & 0xffu;
    a3 = a2 >> 24;
    v0 = (v0 << 8) | a3;
    a3 = gm_sext16(v0);
    v0 >>= 8;
    a3 = (a3 << 8) | v0;
    v1 = s8 | 0xffffu;
    a3 &= 0xffffu;
    v0 = a3 >> 8;
    a2 &= v1;
    a3 <<= 24;
    a2 |= a3;
    a1 = 0xffffff00u;
    rm_put_be32(t + 44u, a2);
    a2 = cc;
    a0 = t0 & a1;
    a0 |= v0;
    v0 = a2 & 0xffu;
    a3 = a0 >> 24;
    v0 = (v0 << 8) | a3;
    a3 = gm_sext16(v0);
    v0 >>= 8;
    a3 = (a3 << 8) | v0;
    v0 |= a3;
    v0 &= 0xffffu;
    a3 = v0 >> 8;
    v1 = a0 & v1;
    v0 <<= 24;
    v0 = v1 | v0;
    v1 = v0 << 8;
    a0 = gm_sra16(v1);
    a0 <<= 8;
    v1 >>= 24;
    v1 |= a0;
    a0 = 0xff0000ffu;
    v1 &= 0xffffu;
    a1 = a2 & a1;
    v1 <<= 8;
    v0 &= a0;
    a1 |= a3;
    v0 |= v1;
    rm_put_be32(t + 36u, a1);
    rm_put_be32(t + 40u, v0);
}

static void gm_build_telemetry(rm_game_mon_t *mon)
{
    uint8_t *t = mon->telemetry;
    int32_t cur_hp = rm_game_state_get_cur_hp(mon->state);
    uint8_t wire[12];
    uint32_t slot;
    unsigned i;
    struct timeval tv;
    uint64_t now_us;
    uint8_t switch_state[3];

    t[0] = (uint8_t)((uint32_t)cur_hp & 0xffu);
    t[1] = (uint8_t)(((uint32_t)cur_hp >> 8) & 0xffu);
    rm_put_le_f32(t + 2u, rm_power_mgr_get_voltage(mon->power, 0));
    rm_put_le_f32(t + 6u, rm_power_mgr_get_current(mon->power, 0));
    rm_put_le_f32(t + 10u, rm_power_mgr_get_power(mon->power, 0));
    rm_put_le_f32(t + 14u, rm_power_mgr_get_powerbuffer(mon->power, 0));
    rm_put_le_f32(t + 18u, rm_power_mgr_get_voltage(mon->power, 1));
    rm_put_le_f32(t + 22u, rm_power_mgr_get_power(mon->power, 1));
    rm_put_le_f32(t + 26u, rm_power_mgr_get_voltage(mon->power, 2));
    rm_put_le_f32(t + 30u, rm_power_mgr_get_power(mon->power, 2));
    t[34] = mon->wifi_rssi != NULL ? mon->wifi_rssi(mon->ctx.user) : 0u;
    /*
     * MAC suffix: golden snapshots memcpy(&mac_tail_store, mac + 2, 4)
     * once at loop entry, so bytes 35..38 carry the cached MAC bytes 2..5.
     * A later transient HAL read failure cannot zero them.
     */
    memcpy(t + 35u, mon->mac_suffix, sizeof(mon->mac_suffix));
    /* 0x0C (SpeedMon1) online selects row 1 of the dual-row pose cache. */
    slot = rm_game_state_module_is_online(mon->state, 0x0cu) ? 1u : 0u;
    memset(wire, 0, sizeof(wire));
    rm_game_state_get_pose_wire(mon->state, slot, wire);
    gm_pack_pose(mon, wire);
    t[45] = rm_game_state_module_errno_get(mon->state, 0x11u);
    t[46] = rm_game_state_module_errno_get(mon->state, 0x0eu);
    t[47] = 0xffu;
    t[48] = rm_game_state_module_errno_get(mon->state, 0x0fu);
    t[49] = rm_game_state_module_errno_get(mon->state, 0x00u);
    t[50] = 0xffu;
    t[51] = rm_game_state_module_errno_get(mon->state, 0x0bu);
    t[52] = rm_game_state_module_errno_get(mon->state, 0x0cu);
    t[53] = rm_game_state_module_errno_get(mon->state, 0x0du);
    t[54] = rm_game_state_module_errno_get(mon->state, 0x10u);
    for (i = 1u; i <= 10u; i++) {
        t[54u + i] = rm_game_state_module_errno_get(mon->state, i);
    }
    t[65] = rm_game_state_module_errno_get(mon->state, 0x12u);
    t[66] = rm_game_state_module_errno_get(mon->state, 0x19u);
    t[67] = rm_game_state_module_errno_get(mon->state, 0x17u);
    t[68] = rm_game_state_module_errno_get(mon->state, 0x18u);
    t[69] = 0u;
    t[70] = 0u;
    t[71] = 0u;
    t[72] = 0u;
    t[73] = rm_game_state_module_errno_get(mon->state, 0x1au);
    t[74] = rm_game_state_module_errno_get(mon->state, 0x1bu);
    t[75] = rm_game_state_module_errno_get(mon->state, 0x1cu);
    t[76] = rm_game_state_module_errno_get(mon->state, 0x1du);
    t[77] = rm_game_state_module_errno_get(mon->state, 0x1eu);
    t[78] = rm_game_state_module_errno_get(mon->state, 0x1fu);
    t[79] = 0xffu;
    t[80] = 0xffu;
    t[81] = 0xffu;
    /*
     * Golden event_msg_get_last(&g_game_uwb_event_subscriber, 0x1700,
     * event_req_buf, 0): the 0x1700 subscription is latest-value, so read
     * the newest complete frame and copy its payload (event + 0x0f).
     */
    {
        uint8_t uwb_frame[0x25];
        size_t uwb_len = 0u;

        if (rm_event_inbox_get_last(mon->inbox, RM_CMD_GAME_START, uwb_frame,
                                    sizeof(uwb_frame), &uwb_len,
                                    NULL) == RM_OK &&
            uwb_len > GM_OFF_PAYLOAD) {
            size_t copy = uwb_len - GM_OFF_PAYLOAD;

            if (copy > sizeof(mon->uwb_payload)) {
                copy = sizeof(mon->uwb_payload);
            }
            memcpy(mon->uwb_payload, uwb_frame + GM_OFF_PAYLOAD, copy);
        }
    }
    memcpy(t + 82u, mon->uwb_payload, 20u);
    /* Raw X word at 94..97: the exact wire bytes of the selected cache row. */
    memcpy(t + 94u, wire, 4u);
    rm_power_mgr_get_switch_state_current(mon->power, switch_state);
    t[102] = switch_state[0];
    t[103] = switch_state[1];
    t[104] = switch_state[2];
    (void)gettimeofday(&tv, NULL);
    now_us = (uint64_t)tv.tv_sec * 1000000u + (uint64_t)tv.tv_usec;
    rm_put_le32(t + 105u, (uint32_t)now_us);
    rm_put_le32(t + 109u, (uint32_t)(now_us >> 32));
}

static void gm_send_app_info(rm_game_mon_t *mon)
{
    uint8_t report[8];
    uint8_t mac[6];

    memset(report, 0, sizeof(report));
    memset(mac, 0, sizeof(mac));
    if (mon->hal != NULL && mon->hal->ops->wifi_get_mac != NULL) {
        (void)mon->hal->ops->wifi_get_mac(mon->hal, mac);
    }
    /* Golden 0x0020 payload bytes 0..3 are MAC bytes 2..5 (0x413c50). */
    memcpy(report, mac + 2u, 4u);
    rm_put_le32(report + 4u, rm_sysparam_get_app_version(mon->sysparam));
    gm_send_cfg(mon, 0x80u, 0u, 0u, RM_PROTO_VERSION_V1, 1u, 0u, 0u, 0u,
                0x0020u, report, sizeof(report));
}

/* ------------------------------------------------------------------ */
/* Periodic loop                                                       */
/* ------------------------------------------------------------------ */

static size_t gm_step(rm_game_mon_t *mon, uint64_t now_ms)
{
    size_t drained;
    int server_online;
    int work_mode;

    if (mon == NULL) {
        return 0u;
    }
    /*
     * Golden game_mon_loop entry: wifi_get_mac() once before the loop,
     * then only the 4-byte suffix is kept.  The first step is the v2
     * equivalent of that loop entry.
     */
    if (!rm_api_mode_enabled() && !mon->mac_cached) {
        uint8_t mac[6];

        memset(mac, 0, sizeof(mac));
        if (mon->hal != NULL && mon->hal->ops->wifi_get_mac != NULL) {
            (void)mon->hal->ops->wifi_get_mac(mon->hal, mac);
        }
        memcpy(mon->mac_suffix, mac + 2u, sizeof(mon->mac_suffix));
        mon->mac_cached = 1;
    }
    mon->now_ms = now_ms;
    drained = rm_event_inbox_drain(mon->inbox, 128u, 0u);
    gm_expire_timers(mon);
    if (rm_api_mode_enabled()) {
        return drained;
    }
    server_online =
        rm_game_state_module_is_online(mon->state, RM_MODULE_SERVER_ID);
    work_mode = (int)rm_game_state_get_work_mode(mon->state);
    if (!server_online) {
        /*
         * Golden game_mon_loop predicate:
         *   (WIFI_GetCurConnSsidType() != 0 &&
         *    WIFI_GetSetupSsidType() != 0) || heartbeat fresh
         */
        int wifi_ok =
            mon->wifi_cur_type != NULL && mon->wifi_setup_type != NULL &&
            mon->wifi_cur_type(mon->ctx.user) != 0 &&
            mon->wifi_setup_type(mon->ctx.user) != 0;
        int heartbeat_ok =
            (uint32_t)(now_ms - mon->last_heartbeat_ms) <
            RM_GAME_MON_HEARTBEAT_TIMEOUT_MS;

        if ((wifi_ok || heartbeat_ok) && work_mode != 2 &&
            (now_ms - mon->last_app_info_ms) > 499u) {
            mon->last_app_info_ms = now_ms;
            gm_send_app_info(mon);
        }
        rm_game_state_set_server_light_effect(mon->state, 0u);
        return drained;
    }
    if (!rm_robot_cfg_get_valid(mon->robot_cfg)) {
        if ((now_ms - mon->last_cfg_query_ms) > 499u) {
            uint8_t report[12];

            memset(report, 0, sizeof(report));
            report[0] = (uint8_t)gm_ext_speed_mon_en(mon);
            mon->last_cfg_query_ms = now_ms;
            mon->cfg_queries++;
            gm_send_cfg(mon, 0x80u, 0u, 0u, RM_PROTO_VERSION_V1, 2u, 500u,
                        1u, 0u, 0x0022u, report, sizeof(report));
        }
    } else if ((now_ms - mon->last_telemetry_ms) > 99u) {
        mon->last_telemetry_ms = now_ms;
        gm_build_telemetry(mon);
        gm_send_server(mon, 1u, 0u, 0u, 0u, 0x0001u, mon->telemetry,
                       RM_GAME_MON_TELEMETRY_SIZE);
    }
    if (!mon->ntp_configured && (now_ms - mon->last_ntp_query_ms) > 499u) {
        uint8_t zero = 0u;

        mon->last_ntp_query_ms = now_ms;
        gm_send_cfg(mon, 0x80u, 0u, 0u, RM_PROTO_VERSION_V1, 2u, 500u, 0u,
                    0u, 0x0036u, &zero, 1u);
    }
    if (!mon->ui_lang_loaded &&
        (now_ms - mon->last_lang_query_ms) > 999u) {
        uint8_t zero = 0u;

        mon->last_lang_query_ms = now_ms;
        gm_send_cfg(mon, 0x80u, 0u, 0u, RM_PROTO_VERSION_V1, 2u, 500u, 0u,
                    0u, 0x1417u, &zero, 1u);
    }
    return drained;
}

size_t rm_game_mon_step(rm_game_mon_t *mon, uint64_t now_ms)
{
    size_t drained = 0u;

    if (mon != NULL) {
        (void)rm_mutex_lock(&mon->lock);
        drained = gm_step(mon, now_ms);
        (void)rm_mutex_unlock(&mon->lock);
    }
    return drained;
}

void rm_game_mon_enable_api(rm_game_mon_t *mon)
{
    (void)rm_mutex_lock(&mon->lock);
    rm_api_mode_set_enabled(1);
    rm_game_state_set_server_light_effect(mon->state, 0u);
    rm_game_state_module_forget(mon->state, RM_MODULE_SERVER_ID);
    mon->timers[GM_TMR_CHASSIS_POWER].active = 0;
    mon->timers[GM_TMR_GIMBAL_POWER].active = 0;
    mon->timers[GM_TMR_SHOOTER_POWER].active = 0;
    (void)rm_mutex_unlock(&mon->lock);
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_game_mon_t *rm_game_mon_create(const rm_game_mon_cfg_t *cfg)
{
    rm_game_mon_t *mon;

    if (cfg == NULL || cfg->bus == NULL || cfg->state == NULL ||
        cfg->robot_cfg == NULL || cfg->sysparam == NULL ||
        cfg->power == NULL) {
        return NULL;
    }
    mon = (rm_game_mon_t *)calloc(1u, sizeof(*mon));
    if (mon == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&mon->lock) != RM_OK) {
        free(mon);
        return NULL;
    }
    mon->bus = cfg->bus;
    mon->engine = cfg->engine;
    mon->hal = cfg->hal;
    mon->state = cfg->state;
    mon->robot_cfg = cfg->robot_cfg;
    mon->sysparam = cfg->sysparam;
    mon->power = cfg->power;
    mon->ctx = cfg->hooks;
    mon->ctx.state = cfg->state;
    mon->ctx.robot_cfg = cfg->robot_cfg;
    mon->ctx.sysparam = cfg->sysparam;
    mon->ctx.power = cfg->power;
    mon->wifi_connected = cfg->wifi_connected;
    mon->wifi_rssi = cfg->wifi_rssi;
    mon->wifi_cur_type = cfg->wifi_cur_type;
    mon->wifi_setup_type = cfg->wifi_setup_type;
    mon->tick_ms = cfg->tick_ms != 0u ? cfg->tick_ms : 1u;
    /*
     * Depth must accommodate the largest golden per-topic bound (0x15a
     * events for 0x0023) because attach_ex caps max_queued by it.
     */
    mon->inbox = rm_event_inbox_create(cfg->bus, 512u, 0x200u);
    if (mon->inbox == NULL) {
        rm_mutex_destroy(&mon->lock);
        free(mon);
        return NULL;
    }
    {
        /*
         * Exact golden per-topic bounds from
         * event_subscribe(&g_game_event_subscriber, id, size, depth, cb)
         * plus the latest-value UWB subscriber
         * (event_subscriber_init(&g_game_uwb_event_subscriber, 1)).
         */
        static const struct {
            uint32_t topic;
            size_t size;
            size_t depth;
            int latest;
        } k_topics[] = {
            {RM_CMD_GAME_STATE_SYNC, 0x55u, 0x10u, 0}, {RM_CMD_CFG_TAB, 0x15au, 2u, 0},
            {RM_CMD_ROBOT_LOGIN, 0x15u, 2u, 0}, {RM_CMD_LURK_MODE_SET, 0x13u, 8u, 0},
            {RM_CMD_NTP_SERVER_IP, 0x15u, 2u, 0}, {RM_CMD_APP_UPDATE_MODE, 0x11u, 2u, 0},
            {RM_CMD_GAME_CONTROL, 0x15u, 0x10u, 0}, {RM_CMD_ARMOR_HIT, 0x1au, 0x10u, 0},
            {RM_CMD_GAME_STATUS, 0x19u, 8u, 0}, {RM_CMD_SHOOTER_DETECT, 0x26u, 0x10u, 0},
            {RM_CMD_ROBOT_POSE, 0x1du, 0x10u, 0}, {RM_CMD_UI_LANG_BLOCK, 0xa1u, 2u, 0},
            {RM_CMD_GAME_START, 0x25u, 0u, 1}, {RM_CMD_WILDCARD, 0x12u, 1u, 0},
        };
        size_t i;

        for (i = 0u; i < sizeof(k_topics) / sizeof(k_topics[0]); i++) {
            rm_event_attach_opts_t opts;

            opts.max_queued = k_topics[i].depth;
            opts.latest = k_topics[i].latest;
            if (rm_event_inbox_attach_ex(mon->inbox, k_topics[i].topic,
                                         k_topics[i].size, &opts,
                                         gm_event_cb, mon) != RM_OK) {
                rm_event_inbox_destroy(mon->inbox);
                rm_mutex_destroy(&mon->lock);
                free(mon);
                return NULL;
            }
        }
    }
    memset(mon->telemetry, 0, sizeof(mon->telemetry));
    memset(mon->uwb_payload, 0, sizeof(mon->uwb_payload));
    memset(mon->mac_suffix, 0, sizeof(mon->mac_suffix));
    mon->mac_cached = 0;
    return mon;
}

void rm_game_mon_destroy(rm_game_mon_t *mon)
{
    if (mon == NULL) {
        return;
    }
    (void)rm_game_mon_stop(mon);
    if (mon->inbox != NULL) {
        rm_event_inbox_destroy(mon->inbox);
        mon->inbox = NULL;
    }
    rm_mutex_destroy(&mon->lock);
    free(mon);
}

static void *gm_thread_main(void *arg)
{
    rm_game_mon_t *mon = (rm_game_mon_t *)arg;

    while (1) {
        int running;

        (void)rm_mutex_lock(&mon->lock);
        running = mon->running;
        (void)rm_mutex_unlock(&mon->lock);
        if (!running) {
            break;
        }
        (void)rm_game_mon_step(mon, rm_now_ms());
        rm_sleep_ms(mon->tick_ms);
    }
    return NULL;
}

rm_err_t rm_game_mon_start(rm_game_mon_t *mon)
{
    rm_err_t rc;

    if (mon == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&mon->lock);
    if (mon->running) {
        (void)rm_mutex_unlock(&mon->lock);
        return RM_OK;
    }
    mon->running = 1;
    (void)rm_mutex_unlock(&mon->lock);
    rc = rm_thread_start(&mon->thread, gm_thread_main, mon, "rm_game_mon");
    if (rc != RM_OK) {
        (void)rm_mutex_lock(&mon->lock);
        mon->running = 0;
        (void)rm_mutex_unlock(&mon->lock);
        return rc;
    }
    return RM_OK;
}

rm_err_t rm_game_mon_stop(rm_game_mon_t *mon)
{
    if (mon == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&mon->lock);
    if (!mon->running) {
        (void)rm_mutex_unlock(&mon->lock);
        return RM_OK;
    }
    mon->running = 0;
    (void)rm_mutex_unlock(&mon->lock);
    return rm_thread_join(&mon->thread, NULL);
}

int rm_game_mon_is_running(rm_game_mon_t *mon)
{
    int running;

    if (mon == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&mon->lock);
    running = mon->running;
    (void)rm_mutex_unlock(&mon->lock);
    return running;
}

const uint8_t *rm_game_mon_telemetry(const rm_game_mon_t *mon)
{
    return mon != NULL ? mon->telemetry : NULL;
}

uint64_t rm_game_mon_last_heartbeat(const rm_game_mon_t *mon)
{
    return mon != NULL ? mon->last_heartbeat_ms : 0u;
}

int rm_game_mon_ntp_configured(const rm_game_mon_t *mon)
{
    return mon != NULL ? mon->ntp_configured : 0;
}

int rm_game_mon_ui_lang_loaded(const rm_game_mon_t *mon)
{
    return mon != NULL ? mon->ui_lang_loaded : 0;
}

int rm_game_mon_kick_out_active(const rm_game_mon_t *mon)
{
    return mon != NULL ? rm_game_get_kick_out_active(
                             (rm_game_ctx_t *)&mon->ctx)
                       : 0;
}

unsigned rm_game_mon_cfg_query_count(const rm_game_mon_t *mon)
{
    return mon != NULL ? mon->cfg_queries : 0u;
}

uint8_t rm_game_mon_kick_out_stash(const rm_game_mon_t *mon)
{
    return mon != NULL ? rm_game_get_kick_out_stash(
                             (rm_game_ctx_t *)&mon->ctx)
                       : 0u;
}
