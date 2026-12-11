/*
 * RM MC02 v2 - table-driven protocol command dispatch.
 *
 * The golden app registers 70 pro_cmd_publish_0xXXXX wrappers that all call
 * event_publish(&publisher, frame, max_len).  Here the same information is
 * a sorted (cmd_id, max_len) table, binary searched, with a small dynamic
 * override list behind it (rm_proto_reg_cmd / rm_proto_unreg_cmd /
 * rm_proto_reg_handler).
 *
 * Dynamic entries live until the engine is destroyed so that a spec pointer
 * returned under the engine lock stays valid for the caller.
 */
#include <stdlib.h>
#include <string.h>

#include "proto_internal.h"

static const rm_cmd_spec_t k_cmd_table[] = {
    {RM_CMD_GAME_CONTROL, 0x015u}, {RM_CMD_ROBOT_LOGIN, 0x015u}, {RM_CMD_CFG_TAB, 0x15Au},
    {RM_CMD_GAME_STATE_SYNC, 0x055u}, {RM_CMD_TIME_SYNC, 0x093u}, {RM_CMD_TIME_SYNC_ALT, 0x093u},
    {RM_CMD_MODULE_LIFE, 0x111u}, {RM_CMD_COMM_TEST, 0x012u}, {RM_CMD_SET_MARK_TIMESTAMP, 0x026u},
    {RM_CMD_GET_MARK_TIMESTAMP, 0x012u}, {RM_CMD_NTP_SERVER_IP, 0x015u}, {RM_CMD_LURK_MODE_SET, 0x013u},
    {RM_CMD_QUERY_INFO, 0x029u}, {RM_CMD_APP_UPDATE_MODE, 0x011u}, {RM_CMD_TEST_DELAY_DOWN_DATA, 0x200u},
    {RM_CMD_TEST_DELAY_DOWN_COMPLETE, 0x200u}, {RM_CMD_TEST_DELAY_ENV_DATA, 0x200u}, {RM_CMD_AUTOTEST_REQ_1, 0x075u},
    {RM_CMD_AUTOTEST_REQ_2, 0x075u}, {RM_CMD_AUTOTEST_REQ_3, 0x075u}, {RM_CMD_AUTOTEST_REQ_4, 0x075u},
    {RM_CMD_AUTOTEST_REQ_5, 0x075u}, {RM_CMD_AUTOTEST_REQ_6, 0x075u}, {RM_CMD_AUTOTEST_REQ_7, 0x075u},
    {RM_CMD_AUTOTEST_REQ_8, 0x075u}, {RM_CMD_SERVERTEST_REPORT, 0x200u}, {RM_CMD_SERVERTEST_CFG, 0x01Fu},
    {RM_CMD_SERVERTEST_CFG_ACK, 0x015u}, {RM_CMD_ARMOR_HIT, 0x01Au}, {RM_CMD_ARMOR_CPUID_REQ, 0x01Du},
    {RM_CMD_ARMOR_CFG_RESET, 0x01Du}, {RM_CMD_ARMOR_STATUS, 0x012u}, {RM_CMD_SHOOTER_DETECT, 0x026u},
    {RM_CMD_IMU_CALIB, 0x012u}, {RM_CMD_ROBOT_POSE, 0x01Du}, {RM_CMD_VTM_GET_CHANNEL_2018, 0x014u},
    {RM_CMD_VTM_DETECT, 0x012u}, {RM_CMD_VTM_GET_CHANNEL_2019, 0x012u}, {RM_CMD_SET_WIFI_MAC, 0x017u},
    {RM_CMD_GET_WIFI_MAC, 0x017u}, {RM_CMD_SET_COUNTRY_CODE, 0x015u}, {RM_CMD_GET_COUNTRY_CODE, 0x015u},
    {RM_CMD_ATSHA_GET_CONFIG, 0x012u}, {RM_CMD_ATSHA_SET_CONFIG, 0x031u}, {RM_CMD_ATSHA_GET_DATA, 0x012u},
    {RM_CMD_ATSHA_SET_DATA, 0x112u}, {RM_CMD_ATSHA_LOCK_CONFIG, 0x012u}, {RM_CMD_ATSHA_LOCK_DATA, 0x012u},
    {RM_CMD_GET_ROOTFS_VERSION, 0x021u}, {RM_CMD_ATSHA_CHECK, 0x012u}, {RM_CMD_UI_PAGE_QUERY, 0x012u},
    {RM_CMD_UI_PAGE_ENTER, 0x027u}, {RM_CMD_UI_PAGE_ENTER_REPLY, 0x015u}, {RM_CMD_SERVER_TEST, 0x03Du},
    {RM_CMD_BUFF_INFO, 0x092u}, {RM_CMD_UI_LANG_BLOCK, 0x0A1u}, {RM_CMD_VTM_TAB_UPDATE, 0x050u},
    {RM_CMD_ENV_HEARTBEAT, 0x012u}, {RM_CMD_LIGHT_FORWARD, 0x012u}, {RM_CMD_GAME_STATUS, 0x019u},
    {RM_CMD_GAME_START, 0x025u}, {RM_CMD_STUDENT_CMD, 0x093u}, {RM_CMD_STUDENT_UI, 0x093u},
    {RM_CMD_SWITCH_CURRENT, 0x014u}, {RM_CMD_POWER_DATA, 0x041u}, {RM_CMD_MODULE_STATE, 0x022u},
    {RM_CMD_CAP_INFO, 0x02Du}, {RM_CMD_CAP_RT_INFO, 0x031u}, {RM_CMD_UI_MENU_DATA, 0x023u},
    {RM_CMD_WILDCARD, 0x012u}
};

const rm_cmd_spec_t *rm_cmd_spec_table(size_t *count_out)
{
    if (count_out != NULL) {
        *count_out = RM_ARRAY_SIZE(k_cmd_table);
    }
    return k_cmd_table;
}

const rm_cmd_spec_t *rm_cmd_spec_find(uint16_t cmd_id)
{
    size_t lo = 0u;
    size_t hi = RM_ARRAY_SIZE(k_cmd_table);

    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2u;

        if (k_cmd_table[mid].cmd_id == cmd_id) {
            return &k_cmd_table[mid];
        }
        if (k_cmd_table[mid].cmd_id < cmd_id) {
            lo = mid + 1u;
        } else {
            hi = mid;
        }
    }
    return NULL;
}

/* Caller holds engine->mutex. */
static rm_cmd_dyn_t *dyn_find(rm_proto_engine_t *engine, uint16_t cmd_id)
{
    rm_cmd_dyn_t *entry;

    for (entry = engine->dyn_cmds; entry != NULL; entry = entry->next) {
        if (entry->spec.cmd_id == cmd_id) {
            return entry;
        }
    }
    return NULL;
}

/* Caller holds engine->mutex. */
static rm_cmd_dyn_t *dyn_alloc(rm_proto_engine_t *engine, uint16_t cmd_id,
                               uint16_t max_len)
{
    rm_cmd_dyn_t *entry = (rm_cmd_dyn_t *)calloc(1u, sizeof(*entry));

    if (entry == NULL) {
        return NULL;
    }
    entry->spec.cmd_id = cmd_id;
    entry->spec.max_len = max_len;
    entry->next = engine->dyn_cmds;
    engine->dyn_cmds = entry;
    return entry;
}

void rm_proto_cmd_dyn_free(rm_proto_engine_t *engine)
{
    rm_cmd_dyn_t *entry = engine->dyn_cmds;

    while (entry != NULL) {
        rm_cmd_dyn_t *next = entry->next;

        free(entry);
        entry = next;
    }
    engine->dyn_cmds = NULL;
}

rm_err_t rm_proto_reg_cmd(rm_proto_engine_t *engine, uint16_t cmd_id,
                          uint16_t max_len)
{
    rm_cmd_dyn_t *entry;

    if (engine == NULL || max_len == 0u) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&engine->mutex);
    entry = dyn_find(engine, cmd_id);
    if (entry == NULL) {
        entry = dyn_alloc(engine, cmd_id, max_len);
        if (entry == NULL) {
            (void)rm_mutex_unlock(&engine->mutex);
            return RM_ERR_NOMEM;
        }
    }
    entry->spec.max_len = max_len;
    entry->disabled = 0;
    (void)rm_mutex_unlock(&engine->mutex);
    return RM_OK;
}

rm_err_t rm_proto_unreg_cmd(rm_proto_engine_t *engine, uint16_t cmd_id)
{
    rm_cmd_dyn_t *entry;
    int builtin;

    if (engine == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&engine->mutex);
    entry = dyn_find(engine, cmd_id);
    builtin = rm_cmd_spec_find(cmd_id) != NULL;
    if (entry == NULL) {
        if (!builtin) {
            (void)rm_mutex_unlock(&engine->mutex);
            return RM_ERR_NOENT;
        }
        entry = dyn_alloc(engine, cmd_id, 0u);
        if (entry == NULL) {
            (void)rm_mutex_unlock(&engine->mutex);
            return RM_ERR_NOMEM;
        }
    }
    entry->disabled = 1;
    entry->handler = NULL;
    entry->user = NULL;
    (void)rm_mutex_unlock(&engine->mutex);
    return RM_OK;
}

rm_err_t rm_proto_reg_handler(rm_proto_engine_t *engine, uint16_t cmd_id,
                              rm_proto_cmd_handler_t handler, void *user)
{
    rm_cmd_dyn_t *entry;
    const rm_cmd_spec_t *spec;

    if (engine == NULL || handler == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&engine->mutex);
    entry = dyn_find(engine, cmd_id);
    if (entry != NULL && entry->spec.max_len == 0u) {
        spec = rm_cmd_spec_find(cmd_id);
        if (spec != NULL) {
            entry->spec.max_len = spec->max_len;
        }
    }
    spec = entry != NULL && entry->spec.max_len != 0u ? &entry->spec
                                                     : rm_cmd_spec_find(cmd_id);
    if (spec == NULL || spec->max_len == 0u) {
        (void)rm_mutex_unlock(&engine->mutex);
        return RM_ERR_NOENT;
    }
    if (entry == NULL) {
        entry = dyn_alloc(engine, cmd_id, spec->max_len);
        if (entry == NULL) {
            (void)rm_mutex_unlock(&engine->mutex);
            return RM_ERR_NOMEM;
        }
    }
    entry->disabled = 0;
    entry->handler = handler;
    entry->user = user;
    (void)rm_mutex_unlock(&engine->mutex);
    return RM_OK;
}

const rm_cmd_spec_t *rm_proto_engine_cmd_spec(rm_proto_engine_t *engine,
                                              uint16_t cmd_id)
{
    rm_cmd_dyn_t *entry;
    const rm_cmd_spec_t *found = NULL;

    if (engine == NULL) {
        return rm_cmd_spec_find(cmd_id);
    }
    (void)rm_mutex_lock(&engine->mutex);
    entry = dyn_find(engine, cmd_id);
    if (entry != NULL) {
        if (!entry->disabled) {
            found = &entry->spec;
        }
    } else {
        found = rm_cmd_spec_find(cmd_id);
    }
    (void)rm_mutex_unlock(&engine->mutex);
    return found;
}

/*
 * Deliver one received command.  The event payload is the golden
 * "pro_cmd_publish" payload: the canonical frame buffer, max_len bytes
 * (zero padded when the frame is shorter).  The event bus copies it, so
 * the scratch buffer is valid only for the duration of the call.
 */
void rm_proto_dispatch_frame(rm_proto_engine_t *engine,
                             const rm_proto_frame_t *frame,
                             const uint8_t *internal_frame, size_t frame_cap)
{
    uint8_t scratch[RM_PROTO_MAX_FRAME];
    rm_proto_cmd_req_t req;
    rm_cmd_dyn_t *entry;
    rm_proto_cmd_handler_t handler = NULL;
    void *user = NULL;
    uint16_t max_len = 0u;
    int have_spec = 0;

    if (engine == NULL || frame == NULL || internal_frame == NULL) {
        return;
    }
    (void)rm_mutex_lock(&engine->mutex);
    entry = dyn_find(engine, frame->cmd_id);
    if (entry != NULL) {
        if (entry->disabled) {
            (void)rm_mutex_unlock(&engine->mutex);
            return;
        }
        handler = entry->handler;
        user = entry->user;
        max_len = entry->spec.max_len;
        have_spec = 1;
    }
    (void)rm_mutex_unlock(&engine->mutex);

    if (!have_spec) {
        const rm_cmd_spec_t *builtin = rm_cmd_spec_find(frame->cmd_id);

        if (builtin == NULL) {
            return;
        }
        max_len = builtin->max_len;
    }
    if (max_len == 0u || max_len > sizeof(scratch)) {
        return;
    }
    memset(scratch, 0, sizeof(scratch));
    if (frame_cap > max_len) {
        frame_cap = max_len;
    }
    memcpy(scratch, internal_frame, frame_cap);

    memset(&req, 0, sizeof(req));
    req.cmd_id = frame->cmd_id;
    req.version = frame->version;
    req.seq = frame->seq;
    req.sender_robot_type = frame->sender_robot_type;
    req.sender_robot_id = frame->sender_robot_id;
    req.receiver_robot_type = frame->receiver_robot_type;
    req.receiver_module_type = frame->receiver_module_type;
    req.receiver_module_attr = frame->receiver_module_attr;
    req.sender_module_type = frame->sender_module_type;
    req.sender_module_attr = frame->sender_module_attr;
    req.flags = frame->flags;
    req.source_port = 0u;
    req.frame = scratch;
    req.frame_len = max_len;
    req.payload = scratch + RM_PROTO_V1_HEADER_LEN;
    req.payload_len = max_len > RM_PROTO_V1_HEADER_LEN
                          ? (size_t)max_len - RM_PROTO_V1_HEADER_LEN
                          : 0u;

    /*
     * Protocol link-test commands are consumed by the L2 manager before
     * any application subscriber runs, exactly like
     * protocol_link_test_pack_handle() in the golden protocol_extract().
     */
    if (frame->cmd_id >= 0x0103u && frame->cmd_id <= 0x0106u) {
        size_t wire_payload = ((size_t)(scratch[1] & 0x0fu) << 8) |
                              (size_t)scratch[2];
        size_t link_len = RM_PROTO_V1_HEADER_LEN + wire_payload;

        if (link_len > max_len) {
            link_len = max_len;
        }
        protocol_link_test_pack_handle(engine->link_test, frame, scratch,
                                       link_len);
    }

    if (handler != NULL) {
        handler(user, &req);
        return;
    }
    (void)rm_event_bus_publish(engine->bus, frame->cmd_id, scratch, max_len);
}
