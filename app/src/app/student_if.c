/*
 * RM MC02 v2 - student/robot serial interface.
 *
 * Byte layouts and timing are taken from the golden user_interface_thread
 * (0x0042be5c) and the cluster_05 handlers.  All multi-byte packet fields
 * are little-endian; the wire frame headers are produced by the L2 engine.
 */
#include "rm/app/student_if.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#include "rm/core/endian.h"
#include "rm/domain/module_bits.h"
#include "rm/osal/osal.h"

#define STU_0201_LEN 0x1bu
#define STU_0202_LEN 0x10u
#define STU_0203_LEN 0x10u
#define STU_0207_LEN 0x07u
#define STU_POLL_MS 10u
#define STU_FRAME_DATA_OFF RM_PROTO_V1_HEADER_LEN

/*
 * 0x1801 student-interface sub-commands (sent under RM_CMD_STUDENT_UI):
 *   0x0201 robot status report     0x0202 offline scratch image
 *   0x0203 power report            0x0206 warning event push
 *   0x0207 shooter report
 */
#define STU_SUB_ROBOT_STATUS 0x0201u
#define STU_SUB_SCRATCH      0x0202u
#define STU_SUB_POWER_REPORT 0x0203u
#define STU_SUB_EVENT_PUSH   0x0206u
#define STU_SUB_SHOOTER_RPT  0x0207u

/* 0x0206 warning codes. */
#define STU_EVT_MODULE_OFFLINE 0x10u /* a vital module went offline      */
#define STU_EVT_OVER_SPEED     0x20u /* shooter over speed threshold     */
#define STU_EVT_OVER_HEAT_2X   0x30u /* heat above 2x threshold          */
#define STU_EVT_POWER_EMPTY    0x40u /* power buffer drained             */
#define STU_EVT_CLASS3_BASE    0x50u /* event class 3 base code          */

/*
 * Student data-link ports (0x1800 sub-command 0x0301): red robots 1..20
 * are addressed at 0x0101..0x0106, blue robots 101..120 at 0x0165..0x016A
 * (local alias range 0x65..0x78).  The 0x100..0x104 / 0x110 range selects
 * the video-transmission (VT) ports; 0x200..0x2ff is the forward range.
 */
#define STU_PORT_ROBOT_MIN     1u
#define STU_PORT_ROBOT_MAX     20u
#define STU_PORT_RED_MIN       0x101u
#define STU_PORT_RED_MAX       0x106u
#define STU_PORT_BLUE_ALIAS_MIN 0x65u
#define STU_PORT_BLUE_ALIAS_MAX 0x78u
#define STU_PORT_BLUE_MIN      0x165u
#define STU_PORT_BLUE_MAX      0x16au
#define STU_PORT_VT_MIN        0x100u
#define STU_PORT_VT_MAX        0x104u
#define STU_PORT_VT_SINGLE     0x110u
#define STU_PORT_FORWARD_MIN   0x200u
#define STU_PORT_FORWARD_MAX   0x2ffu
#define STU_RED_ID_BASE        0x65u /* blue robot ids start at 101     */

/* 0x1800 sub-command: configure the forward route (ports + 0x0029). */
#define STU_SUB_FORWARD_CFG 0x0301u

struct rm_student_if {
    rm_student_if_cfg_t cfg;
    rm_event_inbox_t *inbox;
    rm_thread_t thread;
    int running;
    uint32_t tick_ms;

    /* Golden stack state that survives loop iterations. */
    int poll_toggle;
    int send_power_flag;
    uint16_t report_tick;
    uint16_t offline_tick;
    uint16_t power_tick;
    /*
     * Golden user_interface_thread() shares one scratch image (info_pkt)
     * between 0x0201, 0x0202, the 0x1700 last-value fetch, the offline
     * mask fetch and the power warning byte.  0x0202 bytes 0..9 are that
     * scratch residue, not necessarily the last 0x0201 build.
     */
    uint8_t info_pkt[0x25u];
    uint8_t frame1700[0x25u];
    size_t frame1700_len;
    uint8_t pkt1700[12];
    int pkt1700_valid;
    uint8_t angle[3][12];

    unsigned count_0201;
    unsigned count_0202;
    unsigned count_0203;
    unsigned count_0206;
    unsigned count_1800;
    unsigned count_timesync;
    unsigned count_events;
    uint32_t last_shoot_seq;
};

/* ------------------------------------------------------------------ */
/* Helpers                                                             */
/* ------------------------------------------------------------------ */

static uint16_t stu_u16(float value)
{
    if (!(value > 0.0f)) {
        return 0u;
    }
    if (value > 65535.0f) {
        return UINT16_MAX;
    }
    return (uint16_t)(unsigned)value;
}

static uint8_t stu_u8(float value)
{
    if (!(value > 0.0f)) {
        return 0u;
    }
    if (value > 255.0f) {
        return 0xffu;
    }
    return (uint8_t)(unsigned)value;
}

static uint64_t stu_wall_ms(void)
{
    struct timeval tv;

    if (gettimeofday(&tv, NULL) != 0) {
        return 0u;
    }
    return (uint64_t)tv.tv_sec * 1000u + (uint64_t)(tv.tv_usec / 1000);
}

static size_t stu_frame_payload_len(const uint8_t *frame)
{
    return ((size_t)(frame[1] & 0x0fu) << 8) | (size_t)frame[2];
}

static const uint8_t *stu_payload(const void *event)
{
    return (const uint8_t *)event + STU_FRAME_DATA_OFF;
}

static void stu_send_1801(rm_student_if_t *stu, uint16_t msg_id,
                          const void *payload, size_t len)
{
    uint8_t buf[130];
    rm_proto_sendcfg_t cfg;

    if (stu->cfg.engine == NULL || len > sizeof(buf) - 2u) {
        return;
    }
    rm_put_be16(buf, msg_id);
    if (len > 0u && payload != NULL) {
        memcpy(buf + 2, payload, len);
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = 0x0fu;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    (void)rm_proto_send(stu->cfg.engine, &cfg, RM_STUDENT_MSG_1801, buf,
                        len + 2u);
}

static void stu_send_1801_byte(rm_student_if_t *stu, uint16_t msg_id,
                               uint8_t value)
{
    stu_send_1801(stu, msg_id, &value, 1u);
}

/* ------------------------------------------------------------------ */
/* Event handlers                                                      */
/* ------------------------------------------------------------------ */

static void stu_shoot_store(rm_student_if_t *stu, const uint8_t *frame)
{
    uint32_t idx = (uint32_t)(frame[9] & 0x1fu);

    /* Golden stores payload[0..3] in f0 and f2 and payload[4..7] in f1.
     * f2 is intentionally the same word as f0 (verified defect); writes
     * are bounded to the three real slots. */
    if (idx < 3u) {
        memcpy(stu->angle[idx], frame + STU_FRAME_DATA_OFF, 4u);
        memcpy(stu->angle[idx] + 4u, frame + STU_FRAME_DATA_OFF + 4u, 4u);
        memcpy(stu->angle[idx] + 8u, frame + STU_FRAME_DATA_OFF, 4u);
    }
}

static void stu_shoot_report(rm_student_if_t *stu, const uint8_t *frame)
{
    uint32_t idx = (uint32_t)(frame[9] & 0x1fu);
    const uint8_t *payload = stu_payload(frame);
    uint8_t report[STU_0207_LEN];
    float speed;
    float heat;
    float threshold;

    report[0] = payload[0];
    report[1] = (uint8_t)(idx == 0u ? 1u : (idx == 1u ? 3u : 2u));
    report[2] = stu_u8(rm_get_le_f32(payload + 5u));
    memcpy(report + 3, payload + 1u, 4u);
    stu->last_shoot_seq = payload[0];
    stu_send_1801(stu, STU_SUB_SHOOTER_RPT, report, sizeof(report));

    if (stu->cfg.power == NULL) {
        return;
    }
    speed = rm_get_le_f32(payload + 1u);
    if (idx < RM_SHOOTER_CHANNELS &&
        speed > rm_shooter_get_speed_threshold(stu->cfg.power, idx)) {
        stu_send_1801_byte(stu, STU_SUB_EVENT_PUSH, STU_EVT_OVER_SPEED);
    }
    if (stu->cfg.game_state != NULL && idx < RM_GAME_SHOOTER_COUNT) {
        heat = rm_game_state_get_shoot_heat(stu->cfg.game_state, idx);
        threshold =
            rm_game_state_get_shoot_heat_threshold(stu->cfg.game_state,
                                                   idx);
        if (heat > threshold + threshold) {
            stu_send_1801_byte(stu, STU_SUB_EVENT_PUSH, STU_EVT_OVER_HEAT_2X);
        }
    }
}

static void stu_event_notify(rm_student_if_t *stu, const uint8_t *frame)
{
    uint32_t event_class = (uint32_t)(stu_payload(frame)[8] & 0x03u);
    uint8_t code;

    if (event_class == 0u) {
        return;
    }
    code = (uint8_t)((event_class == 3u ? STU_EVT_CLASS3_BASE : 0u) |
                     (frame[9] & 0x0fu));
    stu_send_1801_byte(stu, STU_SUB_EVENT_PUSH, code);
}

static int stu_port_is_valid(rm_student_if_t *stu, uint32_t port)
{
    uint32_t rid;

    rid = stu->cfg.sysparam != NULL
              ? (uint32_t)rm_sysparam_get_robot_id(stu->cfg.sysparam)
              : 0u;
    if ((port >= STU_PORT_ROBOT_MIN && port <= STU_PORT_ROBOT_MAX) ||
        (port >= STU_PORT_RED_MIN && port <= STU_PORT_RED_MAX)) {
        return rid >= STU_PORT_ROBOT_MIN && rid <= STU_PORT_ROBOT_MAX;
    }
    if ((port >= STU_PORT_BLUE_ALIAS_MIN && port <= STU_PORT_BLUE_ALIAS_MAX) ||
        (port >= STU_PORT_BLUE_MIN && port <= STU_PORT_BLUE_MAX)) {
        return ((rid - STU_RED_ID_BASE) & 0xffu) < STU_PORT_ROBOT_MAX;
    }
    return 0;
}

static void stu_cmd_1800(rm_student_if_t *stu, uint8_t *frame)
{
    const uint8_t *payload = stu_payload(frame);
    size_t payload_len = stu_frame_payload_len(frame);
    uint16_t sub_cmd = rm_get_le16(payload);
    uint16_t port_val;
    rm_proto_sendcfg_t cfg;

    if (sub_cmd == STU_SUB_FORWARD_CFG) {
        port_val = rm_get_le16(payload + 2u);
        if (port_val > STU_PORT_FORWARD_MAX) {
            return;
        }
        if (port_val < STU_PORT_FORWARD_MIN) {
            if (!((port_val >= STU_PORT_VT_MIN && port_val < STU_PORT_VT_MAX) ||
                  port_val == STU_PORT_VT_SINGLE)) {
                return;
            }
        }
        if (!stu_port_is_valid(stu, rm_get_le16(payload + 4u)) ||
            !stu_port_is_valid(stu, rm_get_le16(payload + 6u))) {
            return;
        }
    }
    if (stu->cfg.engine == NULL || payload_len > RM_PROTO_MAX_PAYLOAD) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    /* Golden forward: addressed to the central (server) link, 0x80. */
    cfg.receiver_robot_type = RM_WIRE_MOD_SERVER;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    (void)rm_proto_send(stu->cfg.engine, &cfg, RM_CMD_STUDENT_FORWARD, payload,
                        payload_len);
    stu->count_1800++;
}

static void stu_time_sync(rm_student_if_t *stu, uint8_t *frame)
{
    const uint8_t *payload = stu_payload(frame);
    size_t payload_len = stu_frame_payload_len(frame);
    uint64_t now;
    rm_proto_sendcfg_t cfg;

    if (rm_get_le16(payload) == 1u) {
        now = stu_wall_ms();
        if (now < 0xd5119ee8c9ULL) {
            memset(frame + STU_FRAME_DATA_OFF + 5u, 0, 8u);
        } else {
            rm_put_le32(frame + STU_FRAME_DATA_OFF + 5u,
                        (uint32_t)(now & 0xffffffffu));
            rm_put_le32(frame + STU_FRAME_DATA_OFF + 9u,
                        (uint32_t)(now >> 32));
        }
    }
    if (stu->cfg.engine == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = 0x0fu;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    (void)rm_proto_send(stu->cfg.engine, &cfg, RM_STUDENT_MSG_1801,
                        payload, payload_len);
    stu->count_timesync++;
}

static void stu_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                         const void *payload, size_t len, void *user)
{
    rm_student_if_t *stu = (rm_student_if_t *)user;

    RM_UNUSED(inbox);
    if (stu == NULL || payload == NULL || len < STU_FRAME_DATA_OFF) {
        return;
    }
    stu->count_events++;
    switch (topic) {
    case RM_CMD_ROBOT_POSE:
        stu_shoot_store(stu, (const uint8_t *)payload);
        break;
    case RM_CMD_SHOOTER_DETECT:
        stu_shoot_report(stu, (const uint8_t *)payload);
        break;
    case RM_CMD_ARMOR_HIT:
        stu_event_notify(stu, (const uint8_t *)payload);
        break;
    case RM_CMD_STUDENT_CMD:
        stu_cmd_1800(stu, (uint8_t *)(uintptr_t)payload);
        break;
    case RM_CMD_TIME_SYNC:
    case RM_CMD_TIME_SYNC_ALT:
        stu_time_sync(stu, (uint8_t *)(uintptr_t)payload);
        break;
    case RM_CMD_GAME_START:
        memcpy(stu->pkt1700, stu_payload(payload), sizeof(stu->pkt1700));
        stu->pkt1700_valid = 1;
        /* event_msg_get_last() keeps the complete 0x25-byte event frame. */
        stu->frame1700_len = len < sizeof(stu->frame1700)
                                 ? len
                                 : sizeof(stu->frame1700);
        memcpy(stu->frame1700, payload, stu->frame1700_len);
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Packet builders                                                     */
/* ------------------------------------------------------------------ */

size_t rm_student_build_0201(rm_student_if_t *stu, uint8_t out[0x1b])
{
    uint8_t *p = stu->info_pkt;
    uint8_t old_flags = p[0x1a];
    float value;

    memset(p, 0, STU_0201_LEN);
    if (stu->cfg.sysparam != NULL) {
        p[0] = rm_sysparam_get_robot_id(stu->cfg.sysparam);
    }
    if (stu->cfg.game_state != NULL) {
        p[1] = rm_game_state_get_level(stu->cfg.game_state);
        rm_put_le16(p + 2,
                    (uint16_t)(uint32_t)rm_game_state_get_cur_hp(
                        stu->cfg.game_state));
        rm_put_le16(p + 4,
                    (uint16_t)(uint32_t)rm_game_state_get_max_hp(
                        stu->cfg.game_state));
        value = rm_game_state_get_shoot_heat_cd(stu->cfg.game_state, 0u);
        rm_put_le16(p + 6, stu_u16(value));
        value = rm_game_state_get_shoot_heat_threshold(stu->cfg.game_state,
                                                       0u);
        rm_put_le16(p + 8, stu_u16(value));
        value = rm_game_state_get_shoot_heat_cd(stu->cfg.game_state, 2u);
        rm_put_le16(p + 0x0c, stu_u16(value));
        value = rm_game_state_get_shoot_heat_threshold(stu->cfg.game_state,
                                                       2u);
        rm_put_le16(p + 0x0e, stu_u16(value));
        value = rm_game_state_get_shoot_heat_cd(stu->cfg.game_state, 1u);
        p[0x12] = stu_u8(value);
        p[0x13] = (uint8_t)(stu_u16(value) >> 8);
        value = rm_game_state_get_shoot_heat_threshold(stu->cfg.game_state,
                                                       1u);
        rm_put_le16(p + 0x14, stu_u16(value));
    }
    if (stu->cfg.power != NULL) {
        value = rm_shooter_get_speed_threshold(stu->cfg.power, 0u);
        rm_put_le16(p + 0x0a, stu_u16(value));
        value = rm_shooter_get_speed_threshold(stu->cfg.power, 2u);
        rm_put_le16(p + 0x10, stu_u16(value));
        value = rm_shooter_get_speed_threshold(stu->cfg.power, 1u);
        p[0x16] = stu_u8(value);
        p[0x17] = (uint8_t)(stu_u16(value) >> 8);
        rm_put_le16(p + 0x18,
                    (uint16_t)(uint32_t)rm_power_get_threshold(
                        stu->cfg.power));
        {
            uint8_t sw[3] = {0u, 0u, 0u};

            rm_power_mgr_get_switch_state_current(stu->cfg.power, sw);
            p[0x1a] = (uint8_t)((old_flags & 0xf8u) |
                                (sw[1] != 1u ? 0x01u : 0u) |
                                (sw[0] != 1u ? 0x02u : 0u) |
                                (sw[2] != 1u ? 0x04u : 0u));
        }
    }
    memcpy(out, p, STU_0201_LEN);
    return STU_0201_LEN;
}

size_t rm_student_build_0202(rm_student_if_t *stu, uint8_t out[0x10])
{
    /*
     * Golden 0x0202 payload = info_pkt[0..15], where bytes 0..9 are the
     * shared scratch residue and the heat fields are written back into the
     * same scratch image at +0x0a..+0x0f.
     */
    if (stu->cfg.game_state != NULL) {
        rm_put_le16(stu->info_pkt + 0x0a,
                    stu_u16(rm_game_state_get_shoot_heat(
                        stu->cfg.game_state, 0u)));
        rm_put_le16(stu->info_pkt + 0x0c,
                    stu_u16(rm_game_state_get_shoot_heat(
                        stu->cfg.game_state, 2u)));
        rm_put_le16(stu->info_pkt + 0x0e,
                    stu_u16(rm_game_state_get_shoot_heat(
                        stu->cfg.game_state, 1u)));
    } else {
        rm_put_le16(stu->info_pkt + 0x0a, 0u);
        rm_put_le16(stu->info_pkt + 0x0c, 0u);
        rm_put_le16(stu->info_pkt + 0x0e, 0u);
    }
    memcpy(out, stu->info_pkt, STU_0202_LEN);
    return STU_0202_LEN;
}

size_t rm_student_build_0203(rm_student_if_t *stu, uint8_t out[0x10])
{
    const uint8_t *angle;
    int online;

    memset(out, 0, STU_0203_LEN);
    if (stu->pkt1700_valid) {
        memcpy(out, stu->pkt1700, 12u);
    }
    online = stu->cfg.game_state != NULL
                 ? rm_game_state_module_is_online(stu->cfg.game_state, 0x0cu)
                 : 0;
    angle = online ? stu->angle[1] : stu->angle[0];
    memcpy(out + 12, angle, 4u);
    return STU_0203_LEN;
}

rm_err_t rm_student_send_msg(rm_student_if_t *stu, uint16_t cmd,
                             const void *payload, size_t len)
{
    rm_proto_sendcfg_t cfg;

    if (stu == NULL || stu->cfg.engine == NULL) {
        return RM_ERR_PARAM;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = 0x0fu;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    return rm_proto_send(stu->cfg.engine, &cfg, cmd, payload, len);
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

static void stu_event_cb_ex(rm_event_inbox_t *inbox, uint32_t topic,
                            const void *payload, size_t len,
                            const rm_event_meta_t *meta, void *user)
{
    RM_UNUSED(meta);
    stu_event_cb(inbox, topic, payload, len, user);
}

static rm_err_t stu_attach_one(rm_student_if_t *stu, uint32_t topic,
                               size_t size, size_t max_queued, int latest)
{
    rm_event_attach_opts_t opts;

    opts.max_queued = max_queued;
    opts.latest = latest;
    return rm_event_inbox_attach_ex(stu->inbox, topic, size, &opts,
                                    stu_event_cb_ex, stu);
}

static rm_err_t stu_attach(rm_student_if_t *stu)
{
    /*
     * Golden g_ui_event_subscriber depths (cluster_22_misc_2.c:884-890);
     * g_ui_info_subscriber (0x1700/0x1204) is latest-value
     * (event_subscriber_init(..., 1)).
     */
    if (stu_attach_one(stu, RM_CMD_SHOOTER_DETECT, 0x26u, 2u, 0) != RM_OK ||
        stu_attach_one(stu, 0x1000u, 0x1au, 6u, 0) != RM_OK ||
        stu_attach_one(stu, RM_CMD_TIME_SYNC, 0x93u, 0x10u, 0) != RM_OK ||
        stu_attach_one(stu, RM_CMD_TIME_SYNC_ALT, 0x93u, 0x10u, 0) != RM_OK ||
        stu_attach_one(stu, RM_CMD_STUDENT_CMD, 0x93u, 0x10u, 0) != RM_OK ||
        stu_attach_one(stu, 0x1204u, 0x1du, 2u, 0) != RM_OK ||
        stu_attach_one(stu, RM_CMD_GAME_START, 0x25u, 0u, 1) != RM_OK) {
        return RM_ERR_NOMEM;
    }
    return RM_OK;
}

rm_student_if_t *rm_student_if_create(const rm_student_if_cfg_t *cfg)
{
    rm_student_if_t *stu;

    if (cfg == NULL || cfg->bus == NULL) {
        return NULL;
    }
    stu = (rm_student_if_t *)calloc(1u, sizeof(*stu));
    if (stu == NULL) {
        return NULL;
    }
    stu->cfg = *cfg;
    stu->tick_ms = cfg->tick_ms != 0u ? cfg->tick_ms : STU_POLL_MS;
    stu->inbox = rm_event_inbox_create(cfg->bus, 64u, 0x200u);
    if (stu->inbox == NULL || stu_attach(stu) != RM_OK) {
        rm_student_if_destroy(stu);
        return NULL;
    }
    return stu;
}

void rm_student_if_destroy(rm_student_if_t *stu)
{
    if (stu == NULL) {
        return;
    }
    rm_student_if_stop(stu);
    if (stu->inbox != NULL) {
        rm_event_inbox_destroy(stu->inbox);
    }
    free(stu);
}

static void *stu_thread_main(void *arg)
{
    rm_student_if_t *stu = (rm_student_if_t *)arg;

    while (stu->running) {
        (void)rm_student_if_step(stu, rm_now_ms());
        rm_sleep_ms(stu->tick_ms);
    }
    return NULL;
}

rm_err_t rm_student_if_start(rm_student_if_t *stu)
{
    if (stu == NULL) {
        return RM_ERR_PARAM;
    }
    if (stu->running) {
        return RM_OK;
    }
    stu->running = 1;
    if (rm_thread_start(&stu->thread, stu_thread_main, stu,
                        "rm_student_if") != RM_OK) {
        stu->running = 0;
        return RM_ERR;
    }
    return RM_OK;
}

void rm_student_if_stop(rm_student_if_t *stu)
{
    if (stu == NULL || !stu->running) {
        return;
    }
    stu->running = 0;
    (void)rm_thread_join(&stu->thread, NULL);
}

int rm_student_if_is_running(const rm_student_if_t *stu)
{
    return stu != NULL && stu->running;
}

/* ------------------------------------------------------------------ */
/* Step                                                                */
/* ------------------------------------------------------------------ */

static void stu_check_offline(rm_student_if_t *stu)
{
    uint8_t count = 0u;
    uint64_t offline = 0u;
    uint64_t vital = 0u;

    if (stu->cfg.game_state == NULL) {
        return;
    }
    rm_game_state_module_get_real_offline(stu->cfg.game_state, &count,
                                          &offline);
    /*
     * RobotState_ModuleGetRealOffline(&info_pkt): byte 0 = offline count,
     * +8 = mask_hi, +12 = mask_lo, bytes 1..7 left untouched.
     */
    stu->info_pkt[0] = count;
    rm_put_be32(stu->info_pkt + 8u, (uint32_t)(offline >> 32));
    rm_put_be32(stu->info_pkt + 12u, (uint32_t)(offline & 0xffffffffu));
    if (stu->cfg.robot_cfg != NULL) {
        vital = rm_robot_cfg_get_vital_module_mask(stu->cfg.robot_cfg);
    }
    if ((offline & vital) != 0u) {
        stu_send_1801_byte(stu, STU_SUB_EVENT_PUSH, STU_EVT_MODULE_OFFLINE);
        stu->count_0206++;
    }
}

static void stu_check_power(rm_student_if_t *stu)
{
    int threshold;
    float power;
    float buffer;

    if (stu->cfg.power == NULL) {
        return;
    }
    threshold = rm_power_get_threshold(stu->cfg.power);
    if (threshold <= 0) {
        return;
    }
    power = rm_power_get_power(stu->cfg.power);
    if (!(power > (float)threshold)) {
        return;
    }
    buffer = rm_power_get_powerbuffer(stu->cfg.power);
    if (buffer <= 0.0f) {
        /*
         * Golden `info_pkt = 0x40' is a 1-byte store to the shared
         * scratch (info_pkt is a byte variable at 0x42c3f4).  Bytes 1..3
         * must survive a low-buffer warning before the next 0x0202.
         */
        stu->info_pkt[0] = 0x40u;
        stu_send_1801_byte(stu, STU_SUB_EVENT_PUSH, STU_EVT_POWER_EMPTY);
        stu->count_0206++;
    }
}

size_t rm_student_if_step(rm_student_if_t *stu, uint64_t now_ms)
{
    size_t drained;
    uint8_t pkt[STU_0201_LEN];

    RM_UNUSED(now_ms);
    if (stu == NULL) {
        return 0u;
    }
    drained = rm_event_inbox_drain(stu->inbox, 16u, 0u);

    stu->poll_toggle = !stu->poll_toggle;
    if (!stu->poll_toggle) {
        (void)rm_student_build_0202(stu, pkt);
        stu_send_1801(stu, STU_SUB_SCRATCH, pkt, STU_0202_LEN);
        stu->count_0202++;
    }
    if (stu->send_power_flag) {
        /*
         * Golden event_msg_get_last(&g_ui_info_subscriber, 0x1700,
         * &info_pkt, 0): the subscription holds only the newest complete
         * frame, so read it now before the 0x0203 packet is built.
         */
        {
            uint8_t uwb[0x25];
            size_t uwb_len = 0u;

            if (rm_event_inbox_get_last(stu->inbox, RM_CMD_GAME_START, uwb,
                                        sizeof(uwb), &uwb_len,
                                        NULL) == RM_OK &&
                uwb_len >= STU_FRAME_DATA_OFF + sizeof(stu->pkt1700)) {
                stu->frame1700_len = uwb_len < sizeof(stu->frame1700)
                                         ? uwb_len
                                         : sizeof(stu->frame1700);
                memcpy(stu->frame1700, uwb, stu->frame1700_len);
                memcpy(stu->pkt1700, uwb + STU_FRAME_DATA_OFF,
                       sizeof(stu->pkt1700));
                stu->pkt1700_valid = 1;
            }
        }
        if (stu->frame1700_len > 0u) {
            memcpy(stu->info_pkt, stu->frame1700, stu->frame1700_len);
        }
        (void)rm_student_build_0203(stu, pkt);
        stu_send_1801(stu, STU_SUB_POWER_REPORT, pkt, STU_0203_LEN);
        stu->count_0203++;
        stu->send_power_flag = 0;
    } else {
        stu->send_power_flag = 1;
    }
    stu->report_tick++;
    if (stu->report_tick > 9u) {
        stu->report_tick = 0u;
        (void)rm_student_build_0201(stu, pkt);
        stu_send_1801(stu, STU_SUB_ROBOT_STATUS, pkt, STU_0201_LEN);
        stu->count_0201++;
    }
    stu->offline_tick++;
    if (stu->offline_tick > 99u) {
        stu->offline_tick = 0u;
        stu_check_offline(stu);
    }
    stu->power_tick++;
    if (stu->power_tick > 9u) {
        stu->power_tick = 0u;
        stu_check_power(stu);
    }
    return drained;
}

/* ------------------------------------------------------------------ */
/* Diagnostics                                                         */
/* ------------------------------------------------------------------ */

unsigned rm_student_0201_count(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->count_0201;
}

unsigned rm_student_0202_count(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->count_0202;
}

unsigned rm_student_0203_count(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->count_0203;
}

unsigned rm_student_0206_count(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->count_0206;
}

unsigned rm_student_1800_count(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->count_1800;
}

unsigned rm_student_timesync_count(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->count_timesync;
}

unsigned rm_student_event_count(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->count_events;
}

uint32_t rm_student_last_shoot_seq(const rm_student_if_t *stu)
{
    return stu == NULL ? 0u : stu->last_shoot_seq;
}
