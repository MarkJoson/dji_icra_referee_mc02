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
    {0x0002u, 0x015u}, {0x0021u, 0x015u}, {0x0023u, 0x15Au},
    {0x0024u, 0x055u}, {0x0028u, 0x093u}, {0x002Au, 0x093u},
    {0x002Fu, 0x111u}, {0x0030u, 0x012u}, {0x0031u, 0x026u},
    {0x0032u, 0x012u}, {0x0037u, 0x015u}, {0x0038u, 0x013u},
    {0x0080u, 0x029u}, {0x0085u, 0x011u}, {0x0091u, 0x200u},
    {0x0092u, 0x200u}, {0x0099u, 0x200u}, {0x00E1u, 0x075u},
    {0x00E3u, 0x075u}, {0x00E5u, 0x075u}, {0x00E7u, 0x075u},
    {0x00E9u, 0x075u}, {0x00EBu, 0x075u}, {0x00EDu, 0x075u},
    {0x00EFu, 0x075u}, {0x0100u, 0x200u}, {0x0101u, 0x01Fu},
    {0x0102u, 0x015u}, {0x1000u, 0x01Au}, {0x1010u, 0x01Du},
    {0x1018u, 0x01Du}, {0x1019u, 0x012u}, {0x1200u, 0x026u},
    {0x1203u, 0x012u}, {0x1204u, 0x01Du}, {0x1301u, 0x014u},
    {0x1303u, 0x012u}, {0x1305u, 0x012u}, {0x1401u, 0x017u},
    {0x1404u, 0x017u}, {0x1406u, 0x015u}, {0x1407u, 0x015u},
    {0x1408u, 0x012u}, {0x1409u, 0x031u}, {0x140Au, 0x012u},
    {0x140Bu, 0x112u}, {0x140Cu, 0x012u}, {0x140Du, 0x012u},
    {0x140Eu, 0x021u}, {0x140Fu, 0x012u}, {0x1410u, 0x012u},
    {0x1412u, 0x027u}, {0x1413u, 0x015u}, {0x1414u, 0x03Du},
    {0x1416u, 0x092u}, {0x1418u, 0x0A1u}, {0x1419u, 0x050u},
    {0x1500u, 0x012u}, {0x1502u, 0x012u}, {0x1600u, 0x019u},
    {0x1700u, 0x025u}, {0x1800u, 0x093u}, {0x1801u, 0x093u},
    {0x1803u, 0x014u}, {0x1805u, 0x041u}, {0x1807u, 0x022u},
    {0x1A07u, 0x02Du}, {0x1A08u, 0x031u}, {0x39A0u, 0x023u},
    {0xFFFFu, 0x012u}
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
