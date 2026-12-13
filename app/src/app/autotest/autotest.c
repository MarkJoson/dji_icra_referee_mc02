/*
 * RM MC02 v2 - production autotest service.
 *
 * Golden reference: cluster_15_autotest.c and the cluster_25_misc_5.c
 * registry helpers.  Request -> reply mapping (all replies are v0 and are
 * addressed back to the request sender module):
 *
 *   0xE1 -> 0xE2 observable item info    0xE3 -> 0xE4 case item info
 *   0xE5 -> 0xE6 group info              0xE7 -> 0xE8 module info
 *   0xE9 -> 0xEA module ok/fail counts   0xEB -> 0xEC enter/exit mode
 *   0xED -> 0xEE observable frequency    0xEF -> 0xF0 case data
 *   0x0030        protocol forward-mode switch
 *
 * The four golden test cases are registered with their exact names:
 * autotest_temp (power), protocol_auto (link), autotest_attr_id_type and
 * autotest_wifi; observable/case names come from the golden string table.
 */
#include "rm/app/autotest.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"
#include "rm/proto/link_test.h"

#define AT_MAX_MODULES 4u
#define AT_MAX_CASES 10u
#define AT_MAX_OBS 8u
#define AT_NAME_MAX 40u
#define AT_UNIT_MAX 12u
#define AT_OBS_PAYLOAD_MAX 0x126u
#define AT_OBS_HEADER 6u
#define AT_REPLY_MAX 0x100u
#define AT_TICK_MS 10u

typedef struct at_item {
    char key[AT_NAME_MAX];  /* group key (golden entry +4) */
    char name[AT_NAME_MAX];
    char unit[AT_UNIT_MAX]; /* golden display name / aux string */
    uint8_t type; /* 0 u8, 1 u16, 2 u32, 3 u64, 8 float, 10 string */
    uint8_t flag;
    uint32_t low;
    uint32_t high;
    uint8_t data[8];
    uint8_t data_len;
    uint32_t value;
    char text[32];
    uint8_t text_len;
} at_item_t;

typedef struct at_module {
    char name[AT_NAME_MAX];
    char group_name[AT_NAME_MAX];
    char obs_group_name[AT_NAME_MAX];
    at_item_t cases[AT_MAX_CASES];
    unsigned case_count;
    at_item_t obs[AT_MAX_OBS];
    unsigned obs_count;
    uint8_t status; /* 0 unknown, 1 passed, 2 failed */
    uint8_t freq;   /* observable reports per second (0 = disabled) */
    uint64_t last_send_ms;
} at_module_t;

struct rm_autotest {
    rm_autotest_cfg_t cfg;
    rm_event_inbox_t *inbox;
    rm_thread_t thread;
    int running;
    uint32_t tick_ms;
    uint16_t countdown;
    int send_toggle;
    int mode;
    uint8_t receiver_robot_type;
    uint8_t receiver_attr;
    uint64_t now_ms;

    at_module_t modules[AT_MAX_MODULES];
    uint32_t module_count;
    rm_at_entry_t module_entries[AT_MAX_MODULES];
    rm_at_entry_t group_entries[AT_MAX_MODULES];

    uint32_t link_send_cnt;
    uint32_t link_recv_cnt;
    uint32_t link_connect_ms;
    float temp_chassis;
    float temp_gimbal;
    float temp_shooter;
    float temp_seed[3];
    void *link_handle;
    uint32_t link_expected_code;
    rm_proto_link_test_results_t link_results;
    uint32_t case_exec_count;
    uint8_t last_case_status;
    uint8_t last_case_module;
    uint8_t last_case_index;
    uint32_t wifi_scan_count;
    int wifi_scan_status;
    int wifi_rssi;

    unsigned query_count;
    unsigned forward_switch_count;
};

/* ------------------------------------------------------------------ */
/* Registry                                                            */
/* ------------------------------------------------------------------ */

static at_item_t *at_add_item(at_item_t *table, unsigned *count,
                              const char *key, const char *name,
                              const char *unit, uint8_t type, uint8_t flag,
                              uint32_t low, uint32_t high)
{
    at_item_t *item;

    if (*count >= AT_MAX_CASES) {
        return NULL;
    }
    item = &table[*count];
    memset(item, 0, sizeof(*item));
    (void)snprintf(item->key, sizeof(item->key), "%s",
                   key != NULL ? key : "");
    (void)snprintf(item->name, sizeof(item->name), "%s", name);
    (void)snprintf(item->unit, sizeof(item->unit), "%s",
                   unit != NULL ? unit : "");
    item->type = type;
    item->flag = flag;
    item->low = low;
    item->high = high;
    (*count)++;
    return item;
}

static at_module_t *at_module(rm_autotest_t *at, uint32_t index)
{
    return index < at->module_count ? &at->modules[index] : NULL;
}

static void at_build_registry(rm_autotest_t *at)
{
    at_module_t *m;

    at->module_count = 4u;
    m = &at->modules[0];
    (void)snprintf(m->name, sizeof(m->name), "%s", "autotest_temp");
    (void)snprintf(m->group_name, sizeof(m->group_name), "%s",
                   "case_autotest_group");
    (void)snprintf(m->obs_group_name, sizeof(m->obs_group_name), "%s",
                   "power_ob");
    (void)at_add_item(m->cases, &m->case_count, "case_autotest_group",
                      "data1", "return_val", 0, 0x04, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "case_autotest_group",
                      "data2", "", 0, 0xff, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "case_autotest_group",
                      "data3", "", 0, 0xff, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "test_value_group",
                      "test_value", "", 8, 0xff, 0, 5000);
    (void)at_add_item(m->cases, &m->case_count, "test_value_group",
                      "test_str", "", 10, 0xff, 0, 255);
    (void)at_add_item(m->obs, &m->obs_count, "power_ob", "chassis_power",
                      "W", 8, 0xff, 0, 0xffffffffu);
    (void)at_add_item(m->obs, &m->obs_count, "power_ob", "gimbal_power",
                      "W", 8, 0xff, 0, 0xffffffffu);
    (void)at_add_item(m->obs, &m->obs_count, "power_ob", "shooter_power",
                      "W", 8, 0xff, 0, 0xffffffffu);
    {
        at_item_t *item = at_add_item(m->obs, &m->obs_count, "obse_str",
                                      "obse_str", "", 10, 0xff, 0, 255);

        if (item != NULL) {
            item->text_len = 20u;
        }
    }

    m = &at->modules[1];
    (void)snprintf(m->name, sizeof(m->name), "%s", "protocol_auto");
    (void)snprintf(m->group_name, sizeof(m->group_name), "%s",
                   "protocol_connect_test");
    (void)snprintf(m->obs_group_name, sizeof(m->obs_group_name), "%s",
                   "protocol_observables");
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "module_type", "", 0, 0xff, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "module_sub_type", "", 0, 0xff, 0, 7);
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "module_id", "", 0, 0xff, 0, 31);
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "protocol_type", "", 0, 0xff, 0, 1);
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "is_retry", "", 0, 0xff, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "encrypt_type", "", 0, 0xff, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "send_period", "", 2, 0xff, 0, 0xffffffffu);
    (void)at_add_item(m->cases, &m->case_count, "protocol_connect_test",
                      "test_cnt", "", 2, 0xff, 0, 0xffffffffu);
    (void)at_add_item(m->obs, &m->obs_count, "protocol_observables",
                      "send_cnt", "", 2, 0xff, 0, 0xffffffffu);
    (void)at_add_item(m->obs, &m->obs_count, "protocol_observables",
                      "recv_cnt", "", 2, 0xff, 0, 0xffffffffu);
    (void)at_add_item(m->obs, &m->obs_count, "protocol_observables",
                      "connect_average_time", "ms", 8, 0xff, 0,
                      0xffffffffu);

    m = &at->modules[2];
    (void)snprintf(m->name, sizeof(m->name), "%s", "autotest_attr_id_type");
    (void)snprintf(m->group_name, sizeof(m->group_name), "%s",
                   "attr_id_type");
    (void)snprintf(m->obs_group_name, sizeof(m->obs_group_name), "%s",
                   "attr_id_type_observables");
    (void)at_add_item(m->cases, &m->case_count, "attr_id_type", "id",
                      "return_val", 0, 0x04, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "attr_id_type", "type", "",
                      0, 0xff, 0, 255);
    (void)at_add_item(m->obs, &m->obs_count, "attr_id_type_observables",
                      "id", "", 0, 0xff, 0, 255);
    (void)at_add_item(m->obs, &m->obs_count, "attr_id_type_observables",
                      "type", "", 0, 0xff, 0, 255);

    m = &at->modules[3];
    (void)snprintf(m->name, sizeof(m->name), "%s", "autotest_wifi");
    (void)snprintf(m->group_name, sizeof(m->group_name), "%s",
                   "wifi_scan");
    (void)snprintf(m->obs_group_name, sizeof(m->obs_group_name), "%s",
                   "wifi_observables");
    (void)at_add_item(m->cases, &m->case_count, "wifi_scan", "scan",
                      "return_val", 0, 0x04, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "wifi_forget", "forget",
                      "return_val", 0, 0x04, 0, 255);
    (void)at_add_item(m->cases, &m->case_count, "wifi_connect",
                      "ssid_size", "return_val", 0, 0x04, 0, 32);
    (void)at_add_item(m->cases, &m->case_count, "wifi_connect",
                      "ssid_string", "", 10, 0xff, 0, 32);
    (void)at_add_item(m->cases, &m->case_count, "wifi_infomation", "get",
                      "", 0, 0xff, 0, 255);
    (void)at_add_item(m->obs, &m->obs_count, "wifi_observables", "test",
                      "", 0, 0xff, 0, 255);

    {
        uint32_t i;

        for (i = 0u; i < at->module_count; i++) {
            memset(&at->module_entries[i], 0, sizeof(at->module_entries[i]));
            at->module_entries[i].id = (uint8_t)i;
            (void)snprintf(at->module_entries[i].name,
                           sizeof(at->module_entries[i].name), "%s",
                           at->modules[i].name);
            memset(&at->group_entries[i], 0, sizeof(at->group_entries[i]));
            at->group_entries[i].id = (uint8_t)i;
            (void)snprintf(at->group_entries[i].name,
                           sizeof(at->group_entries[i].name), "%s",
                           at->modules[i].group_name);
        }
    }
}

/* ------------------------------------------------------------------ */
/* Replies                                                             */
/* ------------------------------------------------------------------ */

static void at_reply(rm_autotest_t *at, const uint8_t *frame, uint16_t cmd,
                     const void *payload, size_t len)
{
    rm_proto_sendcfg_t cfg;

    if (at->cfg.engine == NULL || frame == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V0;
    cfg.receiver_robot_type = frame[8];
    cfg.receiver_module_type = (uint8_t)(frame[9] >> 5);
    cfg.receiver_module_attr = (uint8_t)(frame[9] & 0x1fu);
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    cfg.band = 0u;
    cfg.crypto = 0u;
    (void)rm_proto_send_v0(at->cfg.engine, &cfg, cmd, payload, len);
}

static uint16_t at_req_u16(const uint8_t *p)
{
    return rm_get_be16(p);
}

/* ------------------------------------------------------------------ */
/* Request handlers                                                    */
/* ------------------------------------------------------------------ */

static size_t at_modules_num(rm_autotest_t *at, uint8_t *out, size_t cap)
{
    uint16_t ok = 0u;
    uint16_t fail = 0u;
    uint32_t i;

    for (i = 0u; i < at->module_count; i++) {
        if (at->modules[i].status == 1u) {
            ok++;
        } else if (at->modules[i].status == 2u) {
            fail++;
        }
    }
    if (cap < 4u) {
        return 0u;
    }
    rm_put_be16(out, ok);
    rm_put_be16(out + 2, fail);
    return 4u;
}

static size_t at_module_info(rm_autotest_t *at, uint8_t index, uint8_t *out,
                             size_t cap)
{
    at_module_t *m = at_module(at, index);
    size_t name_len;
    size_t len;

    if (cap < 8u) {
        return 0u;
    }
    memset(out, 0, cap);
    if (m == NULL) {
        out[0] = 2u;
        return 1u;
    }
    name_len = strlen(m->name);
    out[0] = m->status == 1u ? 0u : 1u;
    out[1] = index;
    out[3] = (uint8_t)name_len;
    rm_put_be16(out + 4, (uint16_t)m->case_count);
    rm_put_be16(out + 6, (uint16_t)m->obs_count);
    len = 8u + name_len;
    if (len > cap) {
        len = cap;
    }
    memcpy(out + 8, m->name, name_len);
    return len;
}

static size_t at_group_info(rm_autotest_t *at, uint8_t module,
                            uint8_t selector, uint16_t index, uint8_t *out,
                            size_t cap)
{
    at_module_t *m = at_module(at, module);
    const char *name;
    size_t name_len;
    size_t len;
    uint16_t count;
    uint16_t start;

    if (cap < 6u) {
        return 0u;
    }
    memset(out, 0, cap);
    if (m == NULL) {
        out[0] = 1u;
        return 1u;
    }
    if (selector == 0u) {
        count = (uint16_t)m->obs_count;
        name = m->obs_group_name;
    } else {
        count = (uint16_t)m->case_count;
        name = m->group_name;
    }
    if (index >= count) {
        out[0] = 2u;
        return 1u;
    }
    start = index;
    name_len = strlen(name);
    out[0] = 0u;
    rm_put_be16(out + 1, start);
    out[3] = (uint8_t)name_len;
    rm_put_be16(out + 4, (uint16_t)(count - start));
    len = 6u + name_len;
    if (len > cap) {
        len = cap;
    }
    memcpy(out + 6, name, name_len);
    return len;
}

static uint32_t at_float_bits(float value);

/* Golden case-item bound encoding (reply offsets 5..5+bounds). */
static size_t at_put_bounds(const at_item_t *item, uint8_t *out, size_t cap)
{
    uint32_t low_bits = item->low;
    uint32_t high_bits = item->high;
    size_t width;

    switch (item->type) {
    case 0u:
    case 4u:
    case 10u:
        width = 1u;
        break;
    case 1u:
    case 5u:
        width = 2u;
        break;
    case 2u:
    case 6u:
        width = 4u;
        break;
    case 3u:
    case 7u:
    case 9u:
        width = 8u;
        break;
    case 8u:
        width = 4u;
        low_bits = at_float_bits((float)item->low);
        high_bits = at_float_bits((float)item->high);
        break;
    default:
        return 0u;
    }
    if (cap < width * 2u) {
        return 0u;
    }
    if (width == 1u) {
        out[0] = (uint8_t)low_bits;
        out[1] = (uint8_t)high_bits;
    } else if (width == 2u) {
        rm_put_be16(out, (uint16_t)low_bits);
        rm_put_be16(out + 2, (uint16_t)high_bits);
    } else if (width == 4u) {
        rm_put_be32(out, low_bits);
        rm_put_be32(out + 4, high_bits);
    } else {
        rm_put_be32(out, 0u);
        rm_put_be32(out + 4, low_bits);
        rm_put_be32(out + 8, 0u);
        rm_put_be32(out + 12, high_bits);
    }
    return width * 2u;
}

static size_t at_case_item(rm_autotest_t *at, uint8_t module,
                           uint16_t index, uint16_t delta, uint8_t *out,
                           size_t cap)
{
    at_module_t *m = at_module(at, module);
    at_item_t *item;
    uint16_t next;
    size_t name_len;
    size_t unit_len;
    size_t bounds;
    size_t len;

    if (cap < 5u) {
        return 0u;
    }
    memset(out, 0, cap);
    if (m == NULL) {
        out[0] = 1u;
        return 1u;
    }
    if (index >= m->case_count) {
        out[0] = 2u;
        return 1u;
    }
    next = (uint16_t)(index + delta);
    if (next >= m->case_count ||
        (delta != 0u &&
         strcmp(m->cases[index].key, m->cases[next].key) != 0)) {
        out[0] = 3u;
        return 1u;
    }
    item = &m->cases[next];
    name_len = strlen(item->name);
    unit_len = strlen(item->unit);
    bounds = at_put_bounds(item, out + 5, cap - 5u);
    out[0] = 0u;
    out[1] = item->type;
    out[2] = (uint8_t)name_len;
    out[3] = item->flag;
    out[4] = (uint8_t)unit_len;
    len = 5u + bounds;
    if (len + name_len < cap) {
        memcpy(out + len, item->name, name_len);
        len += name_len;
    }
    if (len + unit_len < cap) {
        memcpy(out + len, item->unit, unit_len);
        len += unit_len;
    }
    return len;
}

static size_t at_obse_item(rm_autotest_t *at, uint8_t module,
                           uint16_t index, uint16_t delta, uint8_t *out,
                           size_t cap)
{
    at_module_t *m = at_module(at, module);
    at_item_t *item;
    uint16_t next;
    size_t name_len;
    size_t len;

    if (cap < 3u) {
        return 0u;
    }
    memset(out, 0, cap);
    if (m == NULL) {
        out[0] = 1u;
        return 1u;
    }
    if (index >= m->obs_count) {
        out[0] = 2u;
        return 1u;
    }
    next = (uint16_t)(index + delta);
    if (next >= m->obs_count ||
        (delta != 0u &&
         strcmp(m->obs[index].key, m->obs[next].key) != 0)) {
        out[0] = 3u;
        return 1u;
    }
    item = &m->obs[next];
    name_len = strlen(item->name);
    out[0] = 0u;
    out[1] = item->type;
    out[2] = (uint8_t)name_len;
    len = 3u + name_len;
    if (len > cap) {
        len = cap;
    }
    memcpy(out + 3, item->name, name_len);
    return len;
}

static uint8_t at_enter_exit(rm_autotest_t *at, int enter,
                             uint8_t *out, size_t cap)
{
    uint8_t status = 0u;
    uint32_t i;

    if (cap < 0x14u) {
        return 0xffu;
    }
    memset(out, 0, 0x14u);
    if (enter) {
        if (at->mode != 0) {
            status = 1u;
        } else {
            at->mode = 1;
            for (i = 0u; i < at->module_count; i++) {
                at->modules[i].status = 1u;
                at->modules[i].freq = 0u;
            }
        }
    } else {
        if (at->mode == 0) {
            status = 2u;
        } else {
            at->mode = 0;
        }
    }
    out[0] = status;
    rm_put_be32(out + 1, 3u);
    memcpy(out + 5, "RM_MC_AUTOTEST_", 15u);
    return 0u;
}

static uint8_t at_set_freq(rm_autotest_t *at, uint8_t module, uint8_t freq)
{
    at_module_t *m;

    if (at->mode == 0) {
        return 7u;
    }
    m = at_module(at, module);
    if (m == NULL) {
        return 1u;
    }
    if (m->obs_count == 0u) {
        return 9u;
    }
    if (freq > 0x32u) {
        freq = 0x32u;
    }
    m->freq = freq;
    return 0u;
}

static void at_run_link_test(rm_autotest_t *at, const uint8_t *data,
                             size_t len)
{
    rm_proto_link_test_t *lt;
    uint8_t module_type;
    uint8_t module_sub_type;
    uint8_t module_id;
    uint8_t is_retry;
    uint32_t send_period;
    uint32_t test_cnt;
    uint32_t target;

    RM_UNUSED(len);
    if (at->cfg.engine == NULL) {
        return;
    }
    lt = rm_proto_engine_link_test(at->cfg.engine);
    if (lt == NULL) {
        return;
    }
    module_type = data[0];
    module_sub_type = data[1];
    module_id = data[2];
    is_retry = data[4];
    send_period = rm_get_be32(data + 6u);
    test_cnt = rm_get_be32(data + 10u);
    /*
     * Golden case_autotest_set_case_data(): route word bytes are
     * [module_type, (sub_type & 7) << 5 | (module_id & 31)], and the
     * probe count is the case test_cnt ("expected code" in the golden
     * completion check).  The probe payload base is the fixed 100-byte
     * golden buffer and the resend limit is the constant 2.
     */
    target = ((uint32_t)module_type << 24) |
             ((uint32_t)(((module_sub_type & 0x07u) << 5) |
                         (module_id & 0x1fu))
              << 16);
    if (at->link_handle != NULL) {
        protocol_link_test_relase(lt, at->link_handle);
        at->link_handle = NULL;
    }
    at->link_expected_code = test_cnt;
    /*
     * Golden autotest caller: a1 = fixed 100-byte probe payload,
     * a2 = data[10..13] probe count, a3 = data[6..9] period,
     * a4 = resend limit 2.
     */
    at->link_handle = protocol_link_test_start(
        lt, target, 100u, test_cnt, send_period, 2u);
    RM_UNUSED(is_retry);
}

static uint8_t at_execute_case(rm_autotest_t *at, uint8_t module,
                               uint16_t index, const uint8_t *data,
                               size_t len)
{
    at->case_exec_count++;
    at->last_case_module = module;
    at->last_case_index = (uint8_t)index;
    switch (module) {
    case 0u: /* autotest_temp: data1..3 seed the live temperature ramp */
        if (index < at->modules[0].case_count) {
            if (len >= 1u) {
                at->temp_seed[0] = (float)data[0];
            }
            if (len >= 2u) {
                at->temp_seed[1] = (float)data[1];
            }
            if (len >= 3u) {
                at->temp_seed[2] = (float)data[2];
            }
            if (len >= 1u) {
                at->temp_chassis = at->temp_seed[0];
                at->temp_gimbal = at->temp_seed[1];
                at->temp_shooter = at->temp_seed[2];
            }
        }
        break;
    case 1u: /* protocol_auto: execute the protocol-level link test */
        if (len < 14u) {
            return 4u;
        }
        at_run_link_test(at, data, len);
        break;
    case 2u: /* attr_id_type: apply and persist sysparam identity */
        if (len < 2u) {
            return 4u;
        }
        if (at->cfg.sysparam != NULL) {
            rm_sysparam_set_robot_id(at->cfg.sysparam, data[0]);
            /* Golden applies type 0 too; it is not treated as "absent". */
            rm_sysparam_set_robot_type(at->cfg.sysparam, data[1]);
            rm_proto_engine_set_local_identity(at->cfg.engine, data[1], data[0]);
            /* Golden calls camera_update_channel() exactly once. */
            if (at->cfg.camera != NULL) {
                rm_camera_update_channel(at->cfg.camera);
            } else if (at->cfg.camera_update != NULL) {
                at->cfg.camera_update(at->cfg.user);
            }
            if (rm_sysparam_save(at->cfg.sysparam) != RM_OK) {
                return 0xffu;
            }
        }
        break;
    case 3u: /* autotest_wifi: run a real scan and check its status */
        if (at->cfg.wifi_scan_start != NULL) {
            at->cfg.wifi_scan_start(at->cfg.user);
        }
        at->wifi_scan_status = at->cfg.wifi_scan_status != NULL
                                   ? at->cfg.wifi_scan_status(at->cfg.user)
                                   : 0;
        /*
         * Golden case_autotest_wifi_scan(): success requires
         * WIFI_GetScanStatus() == 2; the scanned list is then walked so
         * the 16-entry cache is populated.  Never report success when
         * the scan failed or is still running.
         */
        if (at->wifi_scan_status != 2) {
            at->wifi_scan_count = 0u;
            return 1u;
        }
        at->wifi_scan_count =
            at->cfg.wifi_scan_count != NULL
                ? at->cfg.wifi_scan_count(at->cfg.user)
                : 0u;
        if (at->cfg.wifi_scan_ssid != NULL) {
            uint32_t i;

            for (i = 0u; i < 16u; i++) {
                (void)at->cfg.wifi_scan_ssid(at->cfg.user, i);
            }
        }
        at->wifi_rssi = at->cfg.wifi_rssi != NULL
                            ? at->cfg.wifi_rssi(at->cfg.user)
                            : 0;
        break;
    default:
        return 1u;
    }
    return 0u;
}

static uint8_t at_set_case_data(rm_autotest_t *at, uint8_t module,
                                uint16_t index, const uint8_t *data,
                                size_t len)
{
    at_module_t *m;
    uint8_t status;

    if (at->mode == 0) {
        return 7u;
    }
    m = at_module(at, module);
    if (m == NULL) {
        return 1u;
    }
    if (index >= m->case_count) {
        return 2u;
    }
    if (len > 0u && data != NULL) {
        size_t store = len < sizeof(m->cases[index].data)
                           ? len
                           : sizeof(m->cases[index].data);

        memcpy(m->cases[index].data, data, store);
    }
    m->cases[index].data_len =
        (uint8_t)(len < sizeof(m->cases[index].data)
                      ? len
                      : sizeof(m->cases[index].data));
    status = at_execute_case(at, module, index, data, len);
    at->last_case_status = status;
    return status;
}

/* ------------------------------------------------------------------ */
/* Observables                                                         */
/* ------------------------------------------------------------------ */

static uint32_t at_float_bits(float value)
{
    uint32_t bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void at_update_values(rm_autotest_t *at)
{
    at_module_t *m = &at->modules[0];
    float gimbal;
    float shooter;

    /*
     * Golden case_autotest_temp_loop(): the three live rails ramp by +0.5
     * every 50 ms.  The 0xEF temp case seeds the base value so the
     * observable reflects the data actually executed.
     */
    at->temp_chassis += 0.5f;
    at->temp_gimbal += 0.5f;
    at->temp_shooter += 0.5f;
    gimbal = at->temp_gimbal + 1.0f;
    shooter = at->temp_shooter + 2.0f;
    if (m->obs_count >= 4u) {
        m->obs[0].value = at_float_bits(at->temp_chassis);
        m->obs[1].value = at_float_bits(gimbal);
        m->obs[2].value = at_float_bits(shooter);
        memset(m->obs[3].text, 0, sizeof(m->obs[3].text));
        rm_put_be32(m->obs[3].text, at_float_bits(at->temp_chassis));
        rm_put_be32(m->obs[3].text + 4u, at_float_bits(gimbal));
        rm_put_be32(m->obs[3].text + 8u, at_float_bits(shooter));
        m->obs[3].text_len = 20u;
    }
    m = &at->modules[1];
    if (at->cfg.engine != NULL) {
        rm_proto_link_test_t *lt = rm_proto_engine_link_test(at->cfg.engine);

        if (lt != NULL) {
            /*
             * Locked snapshot; the engine tx thread updates the record
             * concurrently (protocol_link_test_step / resend hook).
             */
            (void)rm_proto_link_test_get_results_copy(lt,
                                                      &at->link_results);
            at->link_send_cnt = at->link_results.sent;
            at->link_recv_cnt = at->link_results.recv;
            at->link_connect_ms =
                (uint32_t)at->link_results.avg_delay_ms;
            /*
             * case_autotest_link_test_loop(): golden compares the probe
             * counter at record +0x24 with the case test count and
             * requires the outstanding-reply count at +0x3c to be zero.
             */
            if (at->link_handle != NULL &&
                at->link_results.sent == at->link_expected_code &&
                at->link_results.lost_total == 0u) {
                protocol_link_test_relase(lt, at->link_handle);
                at->link_handle = NULL;
            }
        }
    }
    if (m->obs_count >= 3u) {
        m->obs[0].value = at->link_send_cnt;
        m->obs[1].value = at->link_recv_cnt;
        m->obs[2].value = at_float_bits((float)at->link_connect_ms);
    }
    m = &at->modules[2];
    if (m->obs_count >= 2u) {
        m->obs[0].value = at->cfg.sysparam != NULL
                              ? rm_sysparam_get_robot_id(at->cfg.sysparam)
                              : 0u;
        m->obs[1].value = at->cfg.sysparam != NULL
                              ? rm_sysparam_get_robot_type(at->cfg.sysparam)
                              : 0u;
    }
    m = &at->modules[3];
    if (m->obs_count >= 1u) {
        if (at->cfg.wifi_scan_count != NULL) {
            at->wifi_scan_count = at->cfg.wifi_scan_count(at->cfg.user);
        }
        if (at->cfg.wifi_rssi != NULL) {
            at->wifi_rssi = at->cfg.wifi_rssi(at->cfg.user);
        }
        m->obs[0].value = at->wifi_scan_count & 0xffu;
    }
}

static size_t at_obs_item_bytes(const at_item_t *item, uint8_t *out,
                                size_t cap)
{
    size_t width;

    switch (item->type) {
    case 0u:
    case 4u:
        width = 1u;
        break;
    case 1u:
    case 5u:
        width = 2u;
        break;
    case 2u:
    case 6u:
    case 8u:
        width = 4u;
        break;
    case 3u:
    case 7u:
    case 9u:
        width = 8u;
        break;
    case 10u: {
        size_t text_len = item->text_len != 0u ? item->text_len
                                               : strlen(item->text);

        if (text_len > sizeof(item->text)) {
            text_len = sizeof(item->text);
        }
        if (cap < text_len + 1u) {
            return 0u;
        }
        out[0] = (uint8_t)text_len;
        memcpy(out + 1, item->text, text_len);
        return text_len + 1u;
    }
    default:
        return 0u;
    }
    if (cap < width) {
        return 0u;
    }
    memset(out, 0, width);
    if (width == 1u) {
        out[0] = (uint8_t)item->value;
    } else if (width == 2u) {
        rm_put_be16(out, (uint16_t)item->value);
    } else if (width == 4u) {
        rm_put_be32(out, item->value);
    } else {
        rm_put_be32(out, 0u);
        rm_put_be32(out + 4, item->value);
    }
    return width;
}

static void at_send_observable(rm_autotest_t *at, at_module_t *m,
                               uint32_t index)
{
    uint8_t payload[AT_OBS_PAYLOAD_MAX];
    size_t used = AT_OBS_HEADER;
    unsigned i;
    uint32_t ticks;
    rm_proto_sendcfg_t cfg;

    memset(payload, 0, sizeof(payload));
    rm_put_be16(payload, (uint16_t)index);
    ticks = (uint32_t)((at->now_ms != 0u ? at->now_ms : rm_now_ms()) / 20u);
    rm_put_be32(payload + 2, ticks);
    for (i = 0u; i < m->obs_count; i++) {
        size_t written = at_obs_item_bytes(
            &m->obs[i], payload + used, sizeof(payload) - used);

        if (written == 0u) {
            break;
        }
        used += written;
    }
    if (at->cfg.engine == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V0;
    cfg.receiver_robot_type = at->receiver_robot_type;
    cfg.receiver_module_type = (uint8_t)((at->receiver_attr >> 5) & 0x07u);
    cfg.receiver_module_attr = (uint8_t)(at->receiver_attr & 0x1fu);
    cfg.retry = 1u;
    (void)rm_proto_send_v0(at->cfg.engine, &cfg, RM_CMD_AUTOTEST_OBS, payload, used);
}

size_t rm_autotest_send_observables(rm_autotest_t *at, uint8_t *out,
                                    size_t cap)
{
    size_t total = 0u;
    uint32_t i;

    RM_UNUSED(out);
    RM_UNUSED(cap);
    if (at == NULL || at->mode == 0) {
        return 0u;
    }
    for (i = 0u; i < at->module_count; i++) {
        at_module_t *m = &at->modules[i];
        uint32_t period_ms;

        if (m->status != 1u || m->obs_count == 0u || m->freq == 0u) {
            continue;
        }
        period_ms = 1000u / m->freq;
        if (m->last_send_ms != 0u &&
            at->now_ms - m->last_send_ms < (uint64_t)period_ms) {
            continue;
        }
        m->last_send_ms = at->now_ms;
        at_send_observable(at, m, i);
        total++;
    }
    return total;
}

/* ------------------------------------------------------------------ */
/* Inbox                                                               */
/* ------------------------------------------------------------------ */

static void at_request_cb(rm_event_inbox_t *inbox, uint32_t topic,
                          const void *payload, size_t len, void *user)
{
    rm_autotest_t *at = (rm_autotest_t *)user;
    const uint8_t *frame = (const uint8_t *)payload;
    const uint8_t *p;
    uint8_t reply[AT_REPLY_MAX];
    size_t reply_len;
    size_t out;
    uint8_t module;
    uint16_t index;

    RM_UNUSED(inbox);
    if (at == NULL || frame == NULL || len < 0x0fu) {
        return;
    }
    p = frame + 0x0fu;
    at->query_count++;
    switch (topic) {
    case RM_CMD_AUTOTEST_REQ_1: /* observable item info -> 0xE2 */
        module = (uint8_t)at_req_u16(p);
        index = at_req_u16(p + 2u);
        out = at_obse_item(at, module, index, at_req_u16(p + 4u),
                           reply, sizeof(reply));
        at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_1, reply, out);
        break;
    case RM_CMD_AUTOTEST_REQ_2: /* case item info -> 0xE4 */
        module = (uint8_t)at_req_u16(p);
        index = at_req_u16(p + 2u);
        out = at_case_item(at, module, index, at_req_u16(p + 4u),
                           reply, sizeof(reply));
        at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_2, reply, out);
        break;
    case RM_CMD_AUTOTEST_REQ_3: /* group info -> 0xE6 */
        module = (uint8_t)at_req_u16(p);
        index = at_req_u16(p + 3u);
        out = at_group_info(at, module, p[2], index, reply, sizeof(reply));
        at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_3, reply, out);
        break;
    case RM_CMD_AUTOTEST_REQ_4: /* module info -> 0xE8 */
        module = (uint8_t)at_req_u16(p);
        out = at_module_info(at, module, reply, sizeof(reply));
        at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_4, reply, out);
        break;
    case RM_CMD_AUTOTEST_REQ_5: /* modules num -> 0xEA */
        out = at_modules_num(at, reply, sizeof(reply));
        at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_5, reply, out);
        break;
    case RM_CMD_AUTOTEST_REQ_6: /* enter/exit mode -> 0xEC */
        at->receiver_robot_type = frame[8];
        at->receiver_attr = frame[9];
        out = at_enter_exit(at, p[0] != 0u, reply, sizeof(reply));
        if (out == 0u) {
            at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_6, reply, 0x14u);
        }
        break;
    case RM_CMD_AUTOTEST_REQ_7: /* observable frequency -> 0xEE */
        reply[0] = at_set_freq(at, (uint8_t)at_req_u16(p), p[2]);
        at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_7, reply, 1u);
        break;
    case RM_CMD_AUTOTEST_REQ_8: /* case data -> 0xF0 */
        module = (uint8_t)at_req_u16(p);
        index = at_req_u16(p + 2u);
        {
            size_t payload_len =
                ((size_t)(frame[1] & 0x0fu) << 8) | (size_t)frame[2];
            size_t data_len = payload_len > 4u ? payload_len - 4u : 0u;

            if (data_len > len - 0x0fu - 4u) {
                data_len = len - 0x0fu - 4u;
            }
            reply[0] = at_set_case_data(at, module, index, p + 4u,
                                        data_len);
            if (reply[0] == 0u) {
                reply_len = 5u;
                reply[0] = 0u;
                rm_put_be16(reply + 1, (uint16_t)module);
                rm_put_be16(reply + 3, index);
            } else {
                reply_len = 1u;
            }
            at_reply(at, frame, RM_CMD_AUTOTEST_REPLY_8, reply, reply_len);
        }
        break;
    case RM_CMD_COMM_TEST:
        /*
         * Golden rm_autotest_set_forword_cb(): set the forward mode only.
         * No 0x0031 status frame is emitted (cluster_22_misc_2.c:563).
         */
        if (at->cfg.engine != NULL) {
            rm_proto_engine_set_forward_mode(at->cfg.engine, p[0]);
        }
        at->forward_switch_count++;
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

static rm_err_t at_attach(rm_autotest_t *at)
{
    static const uint32_t k_topics[] = {
        RM_CMD_AUTOTEST_REQ_1, RM_CMD_AUTOTEST_REQ_2, RM_CMD_AUTOTEST_REQ_3, RM_CMD_AUTOTEST_REQ_4,
        RM_CMD_AUTOTEST_REQ_5, RM_CMD_AUTOTEST_REQ_6, RM_CMD_AUTOTEST_REQ_7, RM_CMD_AUTOTEST_REQ_8
    };
    unsigned i;

    for (i = 0u; i < RM_ARRAY_SIZE(k_topics); i++) {
        if (rm_event_inbox_attach(at->inbox, k_topics[i], 0x75u,
                                  at_request_cb, at) != RM_OK) {
            return RM_ERR_NOMEM;
        }
    }
    if (rm_event_inbox_attach(at->inbox, RM_CMD_COMM_TEST, 0x12u, at_request_cb,
                              at) != RM_OK) {
        return RM_ERR_NOMEM;
    }
    return RM_OK;
}

rm_autotest_t *rm_autotest_create(const rm_autotest_cfg_t *cfg)
{
    rm_autotest_t *at;

    if (cfg == NULL || cfg->bus == NULL) {
        return NULL;
    }
    at = (rm_autotest_t *)calloc(1u, sizeof(*at));
    if (at == NULL) {
        return NULL;
    }
    at->cfg = *cfg;
    at->tick_ms = cfg->tick_ms != 0u ? cfg->tick_ms : AT_TICK_MS;
    at->countdown = 5u;
    at_build_registry(at);
    at->inbox = rm_event_inbox_create(cfg->bus, 64u, 0x200u);
    if (at->inbox == NULL || at_attach(at) != RM_OK) {
        rm_autotest_destroy(at);
        return NULL;
    }
    return at;
}

void rm_autotest_destroy(rm_autotest_t *at)
{
    if (at == NULL) {
        return;
    }
    rm_autotest_stop(at);
    if (at->inbox != NULL) {
        rm_event_inbox_destroy(at->inbox);
    }
    free(at);
}

static void *at_thread_main(void *arg)
{
    rm_autotest_t *at = (rm_autotest_t *)arg;

    while (at->running) {
        (void)rm_autotest_step(at, rm_now_ms());
        rm_sleep_ms(at->tick_ms);
    }
    return NULL;
}

rm_err_t rm_autotest_start(rm_autotest_t *at)
{
    if (at == NULL) {
        return RM_ERR_PARAM;
    }
    if (at->running) {
        return RM_OK;
    }
    at->running = 1;
    if (rm_thread_start(&at->thread, at_thread_main, at, "rm_autotest") !=
        RM_OK) {
        at->running = 0;
        return RM_ERR;
    }
    return RM_OK;
}

void rm_autotest_stop(rm_autotest_t *at)
{
    if (at == NULL || !at->running) {
        return;
    }
    at->running = 0;
    (void)rm_thread_join(&at->thread, NULL);
}

int rm_autotest_is_running(const rm_autotest_t *at)
{
    return at != NULL && at->running;
}

size_t rm_autotest_step(rm_autotest_t *at, uint64_t now_ms)
{
    size_t drained;

    if (at == NULL) {
        return 0u;
    }
    at->now_ms = now_ms;
    drained = rm_event_inbox_drain(at->inbox, 32u, 0u);
    if (at->countdown == 0u) {
        at->countdown = 5u;
        at_update_values(at);
    } else {
        at->countdown--;
    }
    if (at->send_toggle) {
        (void)rm_autotest_send_observables(at, NULL, 0u);
    }
    at->send_toggle = !at->send_toggle;
    return drained;
}

/* ------------------------------------------------------------------ */
/* Public request entry points (used by the tests)                     */
/* ------------------------------------------------------------------ */

rm_err_t rm_autotest_req_enter_exit_mode(rm_autotest_t *at, int enter)
{
    uint8_t reply[0x14];
    uint8_t status;

    if (at == NULL) {
        return RM_ERR_PARAM;
    }
    status = at_enter_exit(at, enter, reply, sizeof(reply));
    if (status != 0u || reply[0] != 0u) {
        return RM_ERR_STATE;
    }
    return RM_OK;
}

size_t rm_autotest_req_modules_num(rm_autotest_t *at, uint8_t *out,
                                   size_t cap)
{
    return at == NULL ? 0u : at_modules_num(at, out, cap);
}

size_t rm_autotest_req_module_info(rm_autotest_t *at, uint8_t index,
                                   uint8_t *out, size_t cap)
{
    return at == NULL ? 0u : at_module_info(at, index, out, cap);
}

size_t rm_autotest_req_group_info(rm_autotest_t *at, uint8_t module,
                                  uint8_t index, uint8_t *out, size_t cap)
{
    return at == NULL ? 0u
                      : at_group_info(at, module, 1u, index, out, cap);
}

size_t rm_autotest_req_case_item_info(rm_autotest_t *at, uint8_t module,
                                      uint8_t group, uint8_t index,
                                      uint8_t *out, size_t cap)
{
    RM_UNUSED(group);
    return at == NULL ? 0u
                      : at_case_item(at, module, index, 0u, out, cap);
}

size_t rm_autotest_req_obse_item_info(rm_autotest_t *at, uint8_t module,
                                      uint8_t group, uint8_t index,
                                      uint8_t *out, size_t cap)
{
    RM_UNUSED(group);
    return at == NULL ? 0u
                      : at_obse_item(at, module, index, 0u, out, cap);
}

rm_err_t rm_autotest_set_forward_cb(rm_autotest_t *at, int enable)
{
    if (at == NULL) {
        return RM_ERR_PARAM;
    }
    if (at->cfg.engine != NULL) {
        rm_proto_engine_set_forward_mode(at->cfg.engine, (uint8_t)enable);
    }
    at->forward_switch_count++;
    return RM_OK;
}

void rm_autotest_set_obse_frequency(rm_autotest_t *at, uint8_t module,
                                    uint16_t frequency_hz)
{
    uint8_t freq;

    if (at == NULL) {
        return;
    }
    freq = frequency_hz > 0x32u ? 0x32u : (uint8_t)frequency_hz;
    (void)at_set_freq(at, module, freq);
}

uint32_t rm_autotest_obse_frequency(const rm_autotest_t *at,
                                    uint8_t module)
{
    return at != NULL && module < at->module_count
               ? at->modules[module].freq
               : 0u;
}

void rm_autotest_set_case_data(rm_autotest_t *at, uint8_t module,
                               uint8_t group, uint8_t case_id,
                               const uint8_t *data, size_t len)
{
    RM_UNUSED(group);
    (void)at_set_case_data(at, module, case_id, data, len);
}

uint32_t rm_autotest_module_count(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->module_count;
}

uint32_t rm_autotest_group_count(const rm_autotest_t *at, uint8_t module)
{
    return at != NULL && module < at->module_count
               ? at->modules[module].case_count
               : 0u;
}

uint32_t rm_autotest_case_count(const rm_autotest_t *at, uint8_t module,
                                uint8_t group)
{
    RM_UNUSED(group);
    return rm_autotest_group_count(at, module);
}

uint32_t rm_autotest_obse_count(const rm_autotest_t *at, uint8_t module,
                                uint8_t group)
{
    RM_UNUSED(group);
    return at != NULL && module < at->module_count
               ? at->modules[module].obs_count
               : 0u;
}

const rm_at_entry_t *rm_autotest_module_at(const rm_autotest_t *at,
                                           uint32_t index)
{
    return at != NULL && index < at->module_count
               ? &at->module_entries[index]
               : NULL;
}

const rm_at_entry_t *rm_autotest_group_at(const rm_autotest_t *at,
                                          uint8_t module, uint32_t index)
{
    if (at == NULL || module >= at->module_count || index != 0u) {
        return NULL;
    }
    return &at->group_entries[module];
}

int rm_autotest_mode_active(const rm_autotest_t *at)
{
    return at == NULL ? 0 : at->mode;
}

unsigned rm_autotest_query_count(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->query_count;
}

unsigned rm_autotest_forward_switch_count(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->forward_switch_count;
}

uint32_t rm_autotest_case_exec_count(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->case_exec_count;
}

uint8_t rm_autotest_last_case_status(const rm_autotest_t *at)
{
    return at == NULL ? 0xffu : at->last_case_status;
}

uint8_t rm_autotest_last_case_module(const rm_autotest_t *at)
{
    return at == NULL ? 0xffu : at->last_case_module;
}

uint8_t rm_autotest_last_case_index(const rm_autotest_t *at)
{
    return at == NULL ? 0xffu : at->last_case_index;
}

int rm_autotest_link_active(const rm_autotest_t *at)
{
    return at == NULL ? 0 : (int)at->link_results.active;
}

uint32_t rm_autotest_link_sent(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->link_results.sent;
}

uint32_t rm_autotest_link_recv(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->link_results.recv;
}

uint32_t rm_autotest_link_lost(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->link_results.lost;
}

uint32_t rm_autotest_wifi_scan_count(const rm_autotest_t *at)
{
    return at == NULL ? 0u : at->wifi_scan_count;
}

int rm_autotest_wifi_scan_status(const rm_autotest_t *at)
{
    return at == NULL ? 0 : at->wifi_scan_status;
}

int rm_autotest_wifi_rssi(const rm_autotest_t *at)
{
    return at == NULL ? 0 : at->wifi_rssi;
}
