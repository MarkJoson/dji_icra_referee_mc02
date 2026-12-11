/*
 * RM MC02 v2 - data-link test service.
 *
 * Golden reference: server_test_* (cluster_08_sysparam.c 2014-2422),
 * test_thread (cluster_22_misc_2.c 622-822), ServerTestDownlinkRetryHook,
 * ServerTestDownlinkRetryAckCallBack and print_data_link_bw.
 *
 * Counters are loop-iteration counts, exactly like the golden: the 0x99
 * config supplies both the inter-report iteration interval and the number
 * of reports; 0x100 records carry the probe sequence/delay/interval and
 * are aggregated per (robot id, module type, module attr).
 */
#include "rm/app/linktest.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/app/hmi.h"
#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/osal/osal.h"

#define LT_MAX_MODULES 32u
#define LT_REPORT_HEADER 0x1cu
#define LT_REPORT_MAX 0x21cu
#define LT_RESULT_SIZE 0x180u
#define LT_LOST_MAX 187u
#define LT_SEND_94_LEN 0x1efu

struct rm_linktest {
    rm_linktest_cfg_t cfg;
    rm_hmi_t *hmi; /* optional shared OLED bus guard */
    rm_event_inbox_t *inbox;
    rm_thread_t thread;
    int running;
    uint32_t tick_ms;
    uint32_t tick;
    uint64_t now_ms;

    int32_t interval;
    int32_t countdown;
    uint16_t send_len;
    uint16_t payload_len_cfg;
    uint32_t status_tick;
    int report_active;
    uint32_t report_count;
    uint32_t report_seq;
    uint32_t last_seq;

    uint8_t report[LT_REPORT_MAX];
    uint8_t result[LT_RESULT_SIZE];
    uint16_t lost_seq[LT_LOST_MAX];
    uint8_t lost_cnt;
    unsigned lost_ranges;
    unsigned stats_records;

    rm_linktest_module_t modules[LT_MAX_MODULES];
    uint32_t module_count;

    uint32_t robot_id;
    uint32_t robot_type;
    uint32_t fun_en;
    uint8_t scan_test_mode;
    int language_update_count;
    uint32_t bandwidth;
    unsigned reboot_count;
    unsigned exit_count;
    unsigned retry_ack_count;
};

/* ------------------------------------------------------------------ */
/* Send helpers                                                        */
/* ------------------------------------------------------------------ */

static void lt_send_cfg(rm_linktest_t *lt, rm_proto_sendcfg_t *cfg,
                        uint16_t cmd, const void *payload, size_t len,
                        int v0)
{
    if (lt->cfg.engine == NULL) {
        return;
    }
    if (v0) {
        (void)rm_proto_send_v0(lt->cfg.engine, cfg, cmd, payload, len);
    } else {
        (void)rm_proto_send(lt->cfg.engine, cfg, cmd, payload, len);
    }
}

static void lt_reply_requester(rm_linktest_t *lt, const uint8_t *frame,
                               uint16_t cmd, const void *payload, size_t len,
                               uint8_t retry, uint16_t period)
{
    rm_proto_sendcfg_t cfg;

    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = frame[8];
    cfg.receiver_module_type = (uint8_t)(frame[9] >> 5);
    cfg.receiver_module_attr = (uint8_t)(frame[9] & 0x1fu);
    cfg.retry = retry;
    cfg.period_ms = period;
    cfg.band = 1u;
    cfg.crypto = 0u;
    lt_send_cfg(lt, &cfg, cmd, payload, len, 0);
}

static void lt_reply_server(rm_linktest_t *lt, uint16_t cmd,
                            const void *payload, size_t len)
{
    rm_proto_sendcfg_t cfg;

    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = 0x80u;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    lt_send_cfg(lt, &cfg, cmd, payload, len, 0);
}

/* ------------------------------------------------------------------ */
/* Lost range table                                                    */
/* ------------------------------------------------------------------ */

static void lt_lost_add(rm_linktest_t *lt, uint32_t first, uint32_t last)
{
    int64_t span = (int64_t)(int32_t)(last - first) - 1;
    int64_t i;

    if (span > 0) {
        lt->lost_ranges++;
        for (i = 0; i < span; i++) {
            unsigned index =
                (unsigned)((lt->lost_cnt + (uint8_t)i) & 0xffu);

            if (index < LT_LOST_MAX) {
                lt->lost_seq[index] =
                    (uint16_t)(first + 1u + (uint32_t)i);
            }
        }
        lt->lost_cnt = (uint8_t)(lt->lost_cnt + (uint8_t)span);
    } else if (span < -1) {
        lt->lost_cnt--;
    }
}

/* ------------------------------------------------------------------ */
/* Golden handlers                                                     */
/* ------------------------------------------------------------------ */

void rm_linktest_config_cb(rm_linktest_t *lt, const uint8_t *frame,
                           size_t len)
{
    const uint8_t *p;

    if (lt == NULL || frame == NULL || len < 0x0fu + 8u) {
        return;
    }
    p = frame + 0x0fu;
    lt->interval = (int32_t)rm_get_le32(p);
    lt->countdown = (int32_t)rm_get_le32(p + 4u);
    lt->send_len = rm_get_le16(p + 8u);
    lt->payload_len_cfg = lt->send_len;
    if (lt->send_len > RM_PROTO_MAX_PAYLOAD) {
        lt->send_len = RM_PROTO_MAX_PAYLOAD;
    }
    lt->last_seq = UINT32_MAX;
}

void rm_linktest_rx_stats_cb(rm_linktest_t *lt, const uint8_t *frame,
                             size_t len)
{
    const uint8_t *p;
    size_t payload_len;
    uint32_t prev;
    uint32_t seq;

    if (lt == NULL || frame == NULL || len < 0x0fu + 12u) {
        return;
    }
    p = frame + 0x0fu;
    payload_len = ((size_t)(frame[1] & 0x0fu) << 8) | (size_t)frame[2];
    if (payload_len > len - 0x0fu) {
        payload_len = len - 0x0fu;
    }
    prev = lt->last_seq;
    seq = rm_get_le32(p);
    lt_lost_add(lt, prev, seq);
    if ((int32_t)seq >= (int32_t)prev) {
        lt->last_seq = seq;
    }
    lt_reply_server(lt, RM_CMD_TEST_DELAY_DOWN_ACK, p, payload_len);
}

void rm_linktest_lost_report_cb(rm_linktest_t *lt, const uint8_t *frame,
                                size_t len)
{
    uint8_t report[LT_SEND_94_LEN];
    uint32_t peer_seq;
    unsigned i;

    if (lt == NULL || frame == NULL || len < 0x0fu + 4u) {
        return;
    }
    peer_seq = rm_get_le32(frame + 0x0fu);
    lt_lost_add(lt, lt->last_seq, peer_seq - 1u);
    lt->last_seq = UINT32_MAX;

    memset(report, 0, sizeof(report));
    report[9] = lt->lost_cnt;
    for (i = 0u; i < LT_LOST_MAX; i++) {
        rm_put_le16(report + 10u + i * 2u, lt->lost_seq[i]);
    }
    lt_reply_server(lt, RM_CMD_TEST_DELAY_DOWN_RECORD, report, sizeof(report));
    memset(lt->result, 0, sizeof(lt->result));
    memset(lt->lost_seq, 0, sizeof(lt->lost_seq));
    lt->lost_cnt = 0u;
}

static rm_linktest_module_t *lt_module_find(rm_linktest_t *lt,
                                            uint8_t robot_id,
                                            uint8_t module_type,
                                            uint8_t module_attr)
{
    uint32_t i;

    for (i = 0u; i < lt->module_count; i++) {
        rm_linktest_module_t *m = &lt->modules[i];

        if (m->robot_id == robot_id && m->robot_type == module_type &&
            m->module_attr == module_attr) {
            return m;
        }
    }
    if (lt->module_count >= LT_MAX_MODULES) {
        return NULL;
    }
    {
        rm_linktest_module_t *m = &lt->modules[lt->module_count++];

        memset(m, 0, sizeof(*m));
        m->robot_id = robot_id;
        m->robot_type = module_type;
        m->module_attr = module_attr;
        m->delay_min = UINT32_MAX;
        m->interval_min = UINT32_MAX;
        m->in_use = 1;
        return m;
    }
}

void rm_linktest_stats_record_cb(rm_linktest_t *lt, const uint8_t *frame,
                                 size_t len)
{
    const uint8_t *p;
    rm_linktest_module_t *m;
    uint8_t robot_id;
    uint8_t module_attr;
    uint8_t module_type;
    uint16_t seq;
    uint16_t delay;
    uint16_t interval;
    uint32_t now;
    uint32_t ts;
    uint32_t rev_a;
    uint32_t rev_b;

    if (lt == NULL || frame == NULL || len < 0x0fu + 0x1cu) {
        return;
    }
    p = frame + 0x0fu;
    robot_id = p[0x19];
    module_attr = (uint8_t)(p[0x1a] & 0x07u);
    module_type = (uint8_t)(p[0x1b] & 0x1fu);
    if (robot_id == 0u && module_attr == 0u && module_type == 0u) {
        return;
    }
    m = lt_module_find(lt, robot_id, module_type, module_attr);
    if (m == NULL) {
        return;
    }
    now = (uint32_t)(lt->now_ms != 0u ? lt->now_ms : rm_now_ms());
    seq = (uint16_t)(rm_get_be32(p) & 0xffffu);
    ts = rm_get_be32(p + 0x0au);
    delay = (uint16_t)(now - ts);
    rev_a = rm_bswap32(rm_get_be32(p + 0x0eu));
    rev_b = rm_bswap32(rm_get_be32(p + 0x12u));
    interval = (uint16_t)(rev_b - rev_a);

    if (m->recv_count != 0u) {
        uint16_t delta = (uint16_t)(seq - m->last_seq);

        if (delta >= 2u) {
            m->lost_count += (uint32_t)(delta - 1u);
        }
    }
    m->last_seq = seq;
    m->recv_count++;
    m->delay_sum += delay;
    m->interval_sum += interval;
    if (delay < m->delay_min) {
        m->delay_min = delay;
    }
    if (delay > m->delay_max) {
        m->delay_max = delay;
    }
    if (interval < m->interval_min) {
        m->interval_min = interval;
    }
    if (interval > m->interval_max) {
        m->interval_max = interval;
    }
    lt->stats_records++;
}

static void lt_retry_hook_cb(void *user, uint8_t *frame, size_t frame_len,
                             uint8_t attempt)
{
    RM_UNUSED(attempt);
    rm_linktest_downlink_retry_hook((rm_linktest_t *)user, frame, frame_len);
}

static void lt_retry_ack_cb(void *user)
{
    rm_linktest_downlink_retry_ack((rm_linktest_t *)user);
}

void rm_linktest_cmd_0x101_cb(rm_linktest_t *lt, const uint8_t *frame,
                              size_t len)
{
    size_t payload_len;
    rm_proto_sendcfg_t cfg;

    if (lt == NULL || frame == NULL || len < 0x0fu) {
        return;
    }
    payload_len = ((size_t)(frame[1] & 0x0fu) << 8) | (size_t)frame[2];
    if (payload_len > len - 0x0fu) {
        payload_len = len - 0x0fu;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = frame[8];
    cfg.receiver_module_type = (uint8_t)(frame[9] >> 5);
    cfg.receiver_module_attr = (uint8_t)(frame[9] & 0x1fu);
    cfg.retry = 5u;
    cfg.period_ms = 1000u;
    cfg.band = 1u;
    cfg.retry_hook = lt_retry_hook_cb;
    cfg.ack_cb = lt_retry_ack_cb;
    cfg.user = lt;
    lt_send_cfg(lt, &cfg, RM_CMD_SERVERTEST_CFG_ACK, frame + 0x0fu, payload_len, 0);
}

void rm_linktest_cmd_0x102_cb(rm_linktest_t *lt, const uint8_t *frame,
                              size_t len)
{
    size_t payload_len;
    rm_proto_sendcfg_t cfg;

    if (lt == NULL || frame == NULL || len < 0x0fu) {
        return;
    }
    payload_len = ((size_t)(frame[1] & 0x0fu) << 8) | (size_t)frame[2];
    if (payload_len > len - 0x0fu) {
        payload_len = len - 0x0fu;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V1;
    cfg.receiver_robot_type = frame[8];
    cfg.receiver_module_type = (uint8_t)(frame[9] >> 5);
    cfg.receiver_module_attr = (uint8_t)(frame[9] & 0x1fu);
    cfg.retry = 2u;
    cfg.period_ms = 500u;
    cfg.band = 1u;
    lt_send_cfg(lt, &cfg, RM_CMD_SERVERTEST_CFG_ACK, frame + 0x0fu, payload_len, 0);
}

static void lt_1414_reply(rm_linktest_t *lt, const uint8_t *frame,
                          uint8_t sub_cmd, uint8_t *reply)
{
    *reply = sub_cmd;
    lt_reply_requester(lt, frame, RM_CMD_SERVER_TEST, reply, 0x2cu, 2u, 500u);
}

void rm_linktest_cmd_0x1414_cb(rm_linktest_t *lt, const uint8_t *frame,
                               size_t len)
{
    const uint8_t *p;
    uint8_t reply[0x2cu];
    uint32_t sub_cmd;

    if (lt == NULL || frame == NULL || len < 0x0fu + 6u) {
        return;
    }
    p = frame + 0x0fu;
    sub_cmd = rm_get_le32(p);
    memset(reply, 0, sizeof(reply));
    switch (sub_cmd) {
    case 0u:
        lt->reboot_count++;
        if (lt->cfg.reboot != NULL) {
            lt->cfg.reboot(lt->cfg.user);
        }
        break;
    case 1u:
        lt->exit_count++;
        if (lt->cfg.exit_app != NULL) {
            lt->cfg.exit_app(lt->cfg.user);
        }
        break;
    case 2u:
        if (p[4] != 0u && lt->cfg.sysparam != NULL) {
            rm_sysparam_set_robot_id(lt->cfg.sysparam, p[4]);
        }
        if (p[5] != 0u && lt->cfg.sysparam != NULL) {
            rm_sysparam_set_robot_type(lt->cfg.sysparam, p[5]);
        }
        if (lt->cfg.camera != NULL) {
            rm_camera_update_channel(lt->cfg.camera);
        }
        if (lt->cfg.sync_identity != NULL) {
            lt->cfg.sync_identity(lt->cfg.user);
        }
        if (lt->cfg.sysparam != NULL) {
            (void)rm_sysparam_save(lt->cfg.sysparam);
        }
        break;
    case 3u:
        reply[0] = 0x03u;
        if (lt->cfg.sysparam != NULL) {
            reply[4] = rm_sysparam_get_robot_id(lt->cfg.sysparam);
            reply[5] = rm_sysparam_get_robot_type(lt->cfg.sysparam);
        }
        lt_1414_reply(lt, frame, 0x03u, reply);
        break;
    case 4u: {
        int fun = lt->cfg.sysparam != NULL
                      ? rm_sysparam_get_fun_en(lt->cfg.sysparam, 0)
                      : 0;

        if (fun == 0 && p[4] != 0u) {
            if (lt->cfg.sysparam != NULL) {
                rm_sysparam_set_fun_en(lt->cfg.sysparam, 0u, 1);
            }
            if (lt->cfg.game_ctx != NULL) {
                rm_game_enter_offline_mode(lt->cfg.game_ctx);
            }
        } else if (fun != 0 && p[4] == 0u) {
            if (lt->cfg.sysparam != NULL) {
                rm_sysparam_set_fun_en(lt->cfg.sysparam, 0u, 0);
            }
        }
        break;
    }
    case 5u:
        reply[0] = 0x05u;
        reply[4] = lt->cfg.sysparam != NULL
                       ? (uint8_t)rm_sysparam_get_fun_en(lt->cfg.sysparam, 0)
                       : 0u;
        lt_1414_reply(lt, frame, 0x05u, reply);
        break;
    case 6u:
        if (lt->cfg.sysparam != NULL) {
            rm_sysparam_set_remember_ssid(lt->cfg.sysparam,
                                          "kamin_test_ap");
        }
        if (lt->cfg.game_ctx != NULL) {
            rm_game_prepare_work_mode(lt->cfg.game_ctx, 7u);
        }
        break;
    case 7u:
        /*
         * Golden server_test_cmd_0x1414_cb() case 7:
         * wifi_scan_ssid_test_set(pkt[0x13]) stores the enable/disable
         * byte.  p[4] is the byte at packet offset 0x13.
         */
        lt->scan_test_mode = p[4];
        if (lt->cfg.wifi_scan_ssid_test_set != NULL) {
            lt->cfg.wifi_scan_ssid_test_set(lt->cfg.user, p[4]);
        }
        break;
    case 8u: {
        const char *ssid = "";
        int scan_status;
        int signal = 0;
        int rssi = 0;
        int ssid_type = 0;

        reply[0] = 0x08u;
        if (lt->cfg.wifi_scan_status != NULL) {
            scan_status = lt->cfg.wifi_scan_status(lt->cfg.user);
            reply[4] = (uint8_t)(scan_status < 0 ? 0 : scan_status);
        }
        if (lt->cfg.wifi_signal != NULL) {
            signal = lt->cfg.wifi_signal(lt->cfg.user);
            reply[5] = (uint8_t)(signal < 0 ? 0 : (signal > 255 ? 255
                                                               : signal));
        }
        if (lt->cfg.wifi_rssi != NULL) {
            rssi = lt->cfg.wifi_rssi(lt->cfg.user);
            reply[6] = (uint8_t)(rssi < 0 ? 0 : (rssi > 255 ? 255 : rssi));
        }
        if (lt->cfg.wifi_ssid_type != NULL) {
            ssid_type = lt->cfg.wifi_ssid_type(lt->cfg.user);
            reply[7] = (uint8_t)(ssid_type < 0 ? 0 : ssid_type);
        }
        if (lt->cfg.wifi_ssid != NULL) {
            ssid = lt->cfg.wifi_ssid(lt->cfg.user);
        }
        (void)snprintf((char *)reply + 8u, 32u, "%.31s",
                       ssid != NULL ? ssid : "");
        lt_1414_reply(lt, frame, 0x08u, reply);
        break;
    }
    case 9u: {
        static const unsigned pins[4] = {0x10u, 0x0eu, 0x0cu, 0x0bu};
        unsigned i;

        reply[0] = 0x09u;
        for (i = 0u; i < 4u; i++) {
            reply[4u + i] =
                lt->cfg.hal != NULL &&
                        rm_hal_key_read_raw(lt->cfg.hal, pins[i]) == 0
                    ? 1u
                    : 0u;
        }
        lt_1414_reply(lt, frame, 0x09u, reply);
        break;
    }
    case 10u:
        reply[0] = 0x0au;
        reply[4] = lt->cfg.armor != NULL
                       ? (uint8_t)(rm_ir_get_code_verify(lt->cfg.armor) &
                                   0xffu)
                       : 0u;
        lt_1414_reply(lt, frame, 0x0au, reply);
        break;
    case 11u:
        if (lt->cfg.hal != NULL) {
            rm_hal_oled_t *oled = NULL;

            /* Serialize with the HMI renderer / ATSHA pause hook. */
            if (lt->hmi != NULL) {
                rm_hmi_oled_lock(lt->hmi);
            }
            if (lt->cfg.hal->ops->oled_open(lt->cfg.hal, &oled) == RM_OK) {
                uint8_t frame_buf[RM_CFG_OLED_FRAME_SIZE];

                memset(frame_buf, p[4] != 0u ? 0xff : 0x00,
                       sizeof(frame_buf));
                (void)lt->cfg.hal->ops->oled_write_frame(oled, frame_buf);
                (void)lt->cfg.hal->ops->oled_close(oled);
            }
            if (lt->hmi != NULL) {
                rm_hmi_oled_unlock(lt->hmi);
            }
        }
        break;
    case 12u:
        if (lt->cfg.engine != NULL) {
            rm_proto_engine_set_server_port(lt->cfg.engine, p[4]);
        }
        break;
    case 13u:
        if (p[4] < 2u && lt->cfg.sysparam != NULL &&
            rm_sysparam_get_fun_en(lt->cfg.sysparam, 2) != (int)p[4]) {
            int fun_en_ret;

            /* Golden always clears flag 2, then applies language_update(). */
            rm_sysparam_set_fun_en(lt->cfg.sysparam, 2u, 0);
            (void)rm_sysparam_save(lt->cfg.sysparam);
            fun_en_ret = rm_sysparam_get_fun_en(lt->cfg.sysparam, 2);
            lt->language_update_count++;
            if (lt->cfg.language_update != NULL) {
                lt->cfg.language_update(lt->cfg.user, fun_en_ret);
            }
        }
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Downlink retry hook                                                 */
/* ------------------------------------------------------------------ */

void rm_linktest_downlink_retry_hook(rm_linktest_t *lt, uint8_t *frame,
                                     size_t frame_len)
{
    uint16_t counter;
    size_t payload_len;
    size_t total;

    RM_UNUSED(lt);
    if (frame == NULL || frame_len < 0x1eu) {
        return;
    }
    /*
     * ServerTestDownlinkRetryHook(): the 0x0102 downlink retry counter is a
     * little-endian u16 at wire offset 0x1b (payload + 0x0c).  Increment it
     * in place, then refresh the header CRC8 and the trailing frame CRC16.
     */
    counter = (uint16_t)(frame[0x1bu] | ((uint16_t)frame[0x1cu] << 8));
    counter++;
    frame[0x1bu] = (uint8_t)(counter & 0xffu);
    frame[0x1cu] = (uint8_t)(counter >> 8);
    frame[3] = rm_crc8_dji(frame, 3u);
    payload_len = (size_t)frame[1] | ((size_t)(frame[2] & 0x0fu) << 8);
    total = RM_PROTO_V1_HEADER_LEN + payload_len + 2u;
    if (total <= frame_len) {
        rm_crc16_append(frame, total);
    }
}

void rm_linktest_downlink_retry_ack(rm_linktest_t *lt)
{
    if (lt != NULL) {
        lt->retry_ack_count++;
    }
}

/* ------------------------------------------------------------------ */
/* Periodic 0x100 report                                               */
/* ------------------------------------------------------------------ */

static void lt_send_report(rm_linktest_t *lt)
{
    uint8_t packet[LT_REPORT_HEADER + RM_PROTO_MAX_PAYLOAD];
    size_t len;
    uint64_t now;
    rm_proto_sendcfg_t cfg;

    memset(packet, 0, sizeof(packet));
    rm_put_be32(packet, lt->report_seq);
    lt->report_seq++;
    packet[4] = (uint8_t)(lt->send_len & 0xffu);
    packet[5] = (uint8_t)((lt->send_len >> 16) & 0xffu);
    now = (uint64_t)(lt->now_ms != 0u ? lt->now_ms : rm_now_ms());
    rm_put_be32(packet + 6u, (uint32_t)(now >> 32));
    rm_put_be32(packet + 10u, (uint32_t)(now & UINT32_MAX));
    packet[0x16] = 0xffu;
    packet[0x17] = 0xffu;
    packet[0x18] = 0x1fu;
    len = LT_REPORT_HEADER + lt->send_len;
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V0;
    cfg.receiver_robot_type = 0x0fu;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    lt_send_cfg(lt, &cfg, RM_CMD_SERVERTEST_REPORT, packet, len, 1);
    lt->report_count++;
}

static void lt_summary(rm_linktest_t *lt)
{
    uint32_t i;

    for (i = 0u; i < lt->module_count; i++) {
        rm_linktest_module_t *m = &lt->modules[i];

        if (m->recv_count != 0u) {
            lt->bandwidth = m->interval_sum / m->recv_count;
        }
    }
    lt->report_active = 0;
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

static void lt_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                        const void *payload, size_t len, void *user)
{
    rm_linktest_t *lt = (rm_linktest_t *)user;

    RM_UNUSED(inbox);
    switch (topic) {
    case RM_CMD_TEST_DELAY_DOWN_DATA:
        rm_linktest_rx_stats_cb(lt, (const uint8_t *)payload, len);
        break;
    case RM_CMD_TEST_DELAY_DOWN_COMPLETE:
        rm_linktest_lost_report_cb(lt, (const uint8_t *)payload, len);
        break;
    case RM_CMD_TEST_DELAY_ENV_DATA:
        rm_linktest_config_cb(lt, (const uint8_t *)payload, len);
        break;
    case RM_CMD_SERVERTEST_REPORT:
        rm_linktest_stats_record_cb(lt, (const uint8_t *)payload, len);
        break;
    case RM_CMD_SERVERTEST_CFG:
        rm_linktest_cmd_0x101_cb(lt, (const uint8_t *)payload, len);
        break;
    case RM_CMD_SERVERTEST_CFG_ACK:
        rm_linktest_cmd_0x102_cb(lt, (const uint8_t *)payload, len);
        break;
    case RM_CMD_SERVER_TEST:
        rm_linktest_cmd_0x1414_cb(lt, (const uint8_t *)payload, len);
        break;
    default:
        break;
    }
}

static rm_err_t lt_attach(rm_linktest_t *lt)
{
    if (rm_event_inbox_attach(lt->inbox, RM_CMD_TEST_DELAY_DOWN_DATA, 0x200u, lt_event_cb,
                              lt) != RM_OK ||
        rm_event_inbox_attach(lt->inbox, RM_CMD_TEST_DELAY_DOWN_COMPLETE, 0x200u, lt_event_cb,
                              lt) != RM_OK ||
        rm_event_inbox_attach(lt->inbox, RM_CMD_TEST_DELAY_ENV_DATA, 0x200u, lt_event_cb,
                              lt) != RM_OK ||
        rm_event_inbox_attach(lt->inbox, RM_CMD_SERVERTEST_REPORT, 0x200u, lt_event_cb,
                              lt) != RM_OK ||
        rm_event_inbox_attach(lt->inbox, RM_CMD_SERVERTEST_CFG, 0x1fu, lt_event_cb,
                              lt) != RM_OK ||
        rm_event_inbox_attach(lt->inbox, RM_CMD_SERVERTEST_CFG_ACK, 0x15u, lt_event_cb,
                              lt) != RM_OK ||
        rm_event_inbox_attach(lt->inbox, RM_CMD_SERVER_TEST, 0x3du, lt_event_cb,
                              lt) != RM_OK) {
        return RM_ERR_NOMEM;
    }
    return RM_OK;
}

rm_linktest_t *rm_linktest_create(const rm_linktest_cfg_t *cfg)
{
    rm_linktest_t *lt;

    if (cfg == NULL || cfg->bus == NULL) {
        return NULL;
    }
    lt = (rm_linktest_t *)calloc(1u, sizeof(*lt));
    if (lt == NULL) {
        return NULL;
    }
    lt->cfg = *cfg;
    lt->tick_ms = cfg->tick_ms != 0u ? cfg->tick_ms : 1u;
    lt->countdown = -1;
    lt->last_seq = UINT32_MAX;
    if (cfg->sysparam != NULL) {
        lt->robot_id = rm_sysparam_get_robot_id(cfg->sysparam);
        lt->robot_type = rm_sysparam_get_robot_type(cfg->sysparam);
        lt->fun_en = (uint32_t)rm_sysparam_get_fun_en(cfg->sysparam, 0);
    }
    lt->inbox = rm_event_inbox_create(cfg->bus, 512u, 0x200u);
    if (lt->inbox == NULL || lt_attach(lt) != RM_OK) {
        rm_linktest_destroy(lt);
        return NULL;
    }
    return lt;
}

void rm_linktest_set_hmi(rm_linktest_t *lt, rm_hmi_t *hmi)
{
    if (lt != NULL) {
        lt->hmi = hmi;
    }
}

void rm_linktest_destroy(rm_linktest_t *lt)
{
    if (lt == NULL) {
        return;
    }
    rm_linktest_stop(lt);
    if (lt->inbox != NULL) {
        rm_event_inbox_destroy(lt->inbox);
    }
    free(lt);
}

static void *lt_thread_main(void *arg)
{
    rm_linktest_t *lt = (rm_linktest_t *)arg;

    while (lt->running) {
        (void)rm_linktest_step(lt, rm_now_ms());
        rm_sleep_ms(lt->tick_ms);
    }
    return NULL;
}

rm_err_t rm_linktest_start(rm_linktest_t *lt)
{
    if (lt == NULL) {
        return RM_ERR_PARAM;
    }
    if (lt->running) {
        return RM_OK;
    }
    lt->running = 1;
    if (rm_thread_start(&lt->thread, lt_thread_main, lt, "rm_linktest") !=
        RM_OK) {
        lt->running = 0;
        return RM_ERR;
    }
    return RM_OK;
}

void rm_linktest_stop(rm_linktest_t *lt)
{
    if (lt == NULL || !lt->running) {
        return;
    }
    lt->running = 0;
    (void)rm_thread_join(&lt->thread, NULL);
}

int rm_linktest_is_running(const rm_linktest_t *lt)
{
    return lt != NULL && lt->running;
}

size_t rm_linktest_step(rm_linktest_t *lt, uint64_t now_ms)
{
    size_t drained;

    if (lt == NULL) {
        return 0u;
    }
    lt->now_ms = now_ms;
    drained = rm_event_inbox_drain(lt->inbox, 64u, 0u);
    lt->tick++;
    if ((uint32_t)lt->interval <= lt->tick) {
        if (lt->countdown >= 0) {
            if (lt->countdown == 0) {
                int expired = lt->status_tick > 500u;

                lt->status_tick++;
                if (expired) {
                    lt->status_tick = 0u;
                    lt->countdown = -1;
                    lt_summary(lt);
                }
            } else {
                lt->report_active = 1;
                lt_send_report(lt);
                lt->countdown--;
            }
        }
        lt->tick = 0u;
    }
    return drained;
}

/* ------------------------------------------------------------------ */
/* Configuration / diagnostics                                         */
/* ------------------------------------------------------------------ */

void rm_linktest_set_interval(rm_linktest_t *lt, uint16_t interval_ms)
{
    if (lt != NULL) {
        lt->interval = (int32_t)interval_ms;
    }
}

void rm_linktest_set_payload_len(rm_linktest_t *lt, uint16_t len)
{
    if (lt != NULL) {
        lt->send_len = len > RM_PROTO_MAX_PAYLOAD ? RM_PROTO_MAX_PAYLOAD
                                                  : len;
    }
}

void rm_linktest_set_countdown(rm_linktest_t *lt, int32_t countdown)
{
    if (lt != NULL) {
        lt->countdown = countdown;
    }
}

int32_t rm_linktest_countdown(const rm_linktest_t *lt)
{
    return lt == NULL ? -1 : lt->countdown;
}

int rm_linktest_report_active(const rm_linktest_t *lt)
{
    return lt == NULL ? 0 : lt->report_active;
}

uint32_t rm_linktest_report_count(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : lt->report_count;
}

uint32_t rm_linktest_module_count(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : lt->module_count;
}

const rm_linktest_module_t *rm_linktest_module_at(const rm_linktest_t *lt,
                                                  uint32_t index)
{
    if (lt == NULL || index >= lt->module_count) {
        return NULL;
    }
    return &lt->modules[index];
}

uint8_t rm_linktest_robot_type(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : (uint8_t)lt->robot_type;
}

uint8_t rm_linktest_robot_id(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : (uint8_t)lt->robot_id;
}

uint32_t rm_linktest_fun_en(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : lt->fun_en;
}

uint8_t rm_linktest_scan_test_mode(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : lt->scan_test_mode;
}

unsigned rm_linktest_lost_ranges(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : lt->lost_ranges;
}

unsigned rm_linktest_stats_records(const rm_linktest_t *lt)
{
    return lt == NULL ? 0u : lt->stats_records;
}
