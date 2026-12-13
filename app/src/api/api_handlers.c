#include "rm/api/api_handlers.h"
#include "rm/api/api_server.h"
#include "rm/config.h"
#include "rm/core/endian.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/game_state.h"
#include "rm/domain/light_mgr.h"
#include "rm/domain/module_mon.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "mongoose.h"
#include "cJSON.h"

#define API_HEADERS "Content-Type: application/json\r\nX-API-Version: 1.0.0\r\nConnection: close\r\n"

static void reply(struct mg_connection *c, int status, cJSON *body)
{
    char *json = cJSON_PrintUnformatted(body);

    cJSON_Delete(body);
    if (json == NULL) {
        mg_http_reply(c, 500, API_HEADERS, "{\"error\":\"internal_error\"}");
        return;
    }
    mg_http_reply(c, status, API_HEADERS, "%s", json);
    cJSON_free(json);
}

static void error_reply(struct mg_connection *c, int status, const char *error)
{
    mg_http_reply(c, status, API_HEADERS, "{\"error\":\"%s\"}", error);
}

static cJSON *parse_request(struct mg_connection *c, struct mg_http_message *hm)
{
    const char *end = NULL;
    const char *tail = hm->body.buf + hm->body.len;
    const struct mg_str *content_type = mg_http_get_header(hm, "Content-Type");
    cJSON *body;
    size_t media_type_end = 16u;

    if (content_type == NULL || content_type->len < media_type_end ||
        strncasecmp(content_type->buf, "application/json", 16u) != 0) {
        error_reply(c, 415, "expected_json");
        return NULL;
    }
    while (media_type_end < content_type->len &&
           (content_type->buf[media_type_end] == ' ' || content_type->buf[media_type_end] == '\t')) {
        media_type_end++;
    }
    if (media_type_end < content_type->len && content_type->buf[media_type_end] != ';') {
        error_reply(c, 415, "expected_json");
        return NULL;
    }
    body = cJSON_ParseWithLengthOpts(hm->body.buf, hm->body.len, &end, 0);

    if (end != NULL) {
        while (end < tail && (*end == ' ' || *end == '\t' ||
                             *end == '\r' || *end == '\n')) {
            end++;
        }
    }
    if (!cJSON_IsObject(body) || end != tail) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_json");
        return NULL;
    }
    return body;
}

static int in_range(const cJSON *item, double min, double max, int integer)
{
    return cJSON_IsNumber(item) && isfinite(item->valuedouble) &&
           item->valuedouble >= min && item->valuedouble <= max &&
           (!integer || item->valuedouble == (double)(int64_t)item->valuedouble);
}

static cJSON *ok(void)
{
    cJSON *body = cJSON_CreateObject();

    cJSON_AddStringToObject(body, "status", "success");
    return body;
}

static cJSON *add_hp(cJSON *body, rm_game_state_t *gs, int alive)
{
    cJSON *hp = cJSON_AddObjectToObject(body, "hp");
    int32_t current;
    int32_t max;

    rm_game_state_get_hp(gs, &current, &max);
    cJSON_AddNumberToObject(hp, "current", current);
    cJSON_AddNumberToObject(hp, "max", max);
    if (alive) {
        cJSON_AddBoolToObject(hp, "alive", current > 0);
    }
    return hp;
}

cJSON *rm_api_game_snapshot(rm_api_server_t *srv)
{
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    rm_game_state_t *gs = cfg->game_state;
    cJSON *body = cJSON_CreateObject();
    cJSON *shooter;
    cJSON *power;
    cJSON *api;
    rm_api_status_t status = rm_api_server_status(srv);
    uint8_t switches[3] = {0};
    unsigned i;

    cJSON_AddNumberToObject(body, "work_mode", rm_game_state_get_work_mode(gs));
    cJSON_AddNumberToObject(body, "area", rm_game_state_get_area(gs));
    (void)add_hp(body, gs, 0);
    shooter = cJSON_AddArrayToObject(body, "shooter");
    for (i = 0; i < 3u; i++) {
        cJSON *channel = cJSON_CreateObject();
        float limit = rm_game_state_get_shoot_heat_threshold(gs, i);

        cJSON_AddNumberToObject(channel, "channel", i);
        cJSON_AddNumberToObject(channel, "heat", rm_game_state_get_shoot_heat(gs, i));
        cJSON_AddNumberToObject(channel, "heat_limit", limit);
        cJSON_AddNumberToObject(channel, "heat_threshold", limit);
        cJSON_AddNumberToObject(channel, "heat_cd", rm_game_state_get_shoot_heat_cd(gs, i));
        cJSON_AddItemToArray(shooter, channel);
    }
    power = cJSON_AddObjectToObject(body, "power");
    rm_power_mgr_get_switch_state_current(cfg->power_shooter, switches);
    cJSON_AddBoolToObject(power, "chassis_on", switches[0] == 2u);
    cJSON_AddBoolToObject(power, "gimbal_on", switches[1] == 2u);
    cJSON_AddBoolToObject(power, "shooter_on", switches[2] == 2u);
    cJSON_AddNumberToObject(power, "buffer", rm_power_mgr_get_powerbuffer(cfg->power_shooter, 0));
    cJSON_AddNumberToObject(body, "modules_online", rm_game_state_get_module_online_count(gs));
    cJSON_AddNumberToObject(body, "modules_fault",
                           __builtin_popcountll(rm_errno_db_fault_mask(cfg->errno_db)));
    api = cJSON_AddObjectToObject(body, "api_mode");
    cJSON_AddBoolToObject(api, "enabled", status.enabled != 0);
    cJSON_AddNumberToObject(api, "http_port", cfg->port);
    cJSON_AddNumberToObject(api, "ws_port", cfg->ws_port);
    cJSON_AddNumberToObject(api, "ws_clients", status.clients);
    cJSON_AddNumberToObject(api, "usb", status.usb);
    cJSON_AddNumberToObject(api, "service", status.service);
    cJSON_AddStringToObject(api, "address", status.usb != RM_API_USB_UP ? "" :
                           (cfg->address != NULL ? cfg->address : RM_CFG_API_USB_ADDR));
    cJSON_AddStringToObject(api, "error", status.error);
    return body;
}

void rm_api_handle_get_status_summary(struct mg_connection *c,
                                      struct mg_http_message *hm, rm_api_server_t *srv)
{
    static const char *const names[] = {
        "none", "offline", "game", "dead", "match_4", "match_5",
        "match_6", "offline_area", "kick_out"
    };
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    rm_game_state_t *gs = cfg->game_state;
    uint8_t mode = rm_game_state_get_work_mode(gs);
    cJSON *body = rm_api_game_snapshot(srv);
    cJSON *modules = cJSON_AddObjectToObject(body, "modules");

    RM_UNUSED(hm);
    {
        cJSON *shooter = cJSON_CreateObject();
        cJSON *power = cJSON_GetObjectItemCaseSensitive(body, "power");
        const cJSON *buffer = cJSON_GetObjectItemCaseSensitive(power, "buffer");
        unsigned i;

        for (i = 0; i < 3u; i++) {
            char key[20];

            (void)snprintf(key, sizeof(key), "ch%u_heat", i);
            cJSON_AddNumberToObject(shooter, key, rm_game_state_get_shoot_heat(gs, i));
            (void)snprintf(key, sizeof(key), "ch%u_heat_limit", i);
            cJSON_AddNumberToObject(shooter, key, rm_game_state_get_shoot_heat_threshold(gs, i));
        }
        cJSON_ReplaceItemInObjectCaseSensitive(body, "shooter", shooter);
        cJSON_AddNumberToObject(power, "power_buffer", cJSON_GetNumberValue(buffer));
        cJSON_DeleteItemFromObjectCaseSensitive(power, "buffer");
    }
    cJSON_AddNumberToObject(body, "timestamp", (double)rm_api_timestamp_ms());
    cJSON_AddStringToObject(body, "work_mode_name",
                           mode < RM_ARRAY_SIZE(names) ? names[mode] : "unknown");
    cJSON_AddBoolToObject(cJSON_GetObjectItemCaseSensitive(body, "hp"), "alive",
                         rm_game_state_get_cur_hp(gs) > 0);
    cJSON_AddNumberToObject(modules, "total", 33);
    cJSON_AddNumberToObject(modules, "online", cJSON_GetNumberValue(
        cJSON_GetObjectItemCaseSensitive(body, "modules_online")));
    cJSON_AddNumberToObject(modules, "in_use", rm_game_state_get_module_in_use_count(gs));
    cJSON_AddNumberToObject(modules, "fault_count",
                           __builtin_popcountll(rm_errno_db_fault_mask(cfg->errno_db)));
    reply(c, 200, body);
}

void rm_api_handle_get_game_state(struct mg_connection *c,
                                  struct mg_http_message *hm, rm_api_server_t *srv)
{
    rm_game_state_t *gs = rm_api_server_get_cfg(srv)->game_state;
    cJSON *body = rm_api_game_snapshot(srv);

    RM_UNUSED(hm);
    cJSON_AddNumberToObject(body, "progress", rm_game_state_get_progress(gs));
    cJSON_AddNumberToObject(body, "remain_time", rm_game_state_get_remain_time(gs));
    cJSON_AddNumberToObject(body, "utc_time", rm_game_state_get_utc_time(gs));
    cJSON_AddNumberToObject(body, "level", rm_game_state_get_level(gs));
    cJSON_AddNumberToObject(body, "alive_state", rm_game_state_get_alive_state(gs));
    cJSON_AddNumberToObject(body, "light_effect", rm_game_state_get_light_effect(gs));
    cJSON_AddNumberToObject(body, "server_light_effect", rm_game_state_get_server_light_effect(gs));
    cJSON_AddNumberToObject(body, "lurk_state", rm_game_state_get_lurk_state(gs));
    cJSON_AddNumberToObject(body, "last_login_status", rm_game_state_get_last_login_status(gs));
    reply(c, 200, body);
}

void rm_api_handle_get_armor_hits(struct mg_connection *c,
                                  struct mg_http_message *hm, rm_api_server_t *srv)
{
    char text[16];
    char *end;
    int n = mg_http_get_var(&hm->query, "limit", text, sizeof(text));
    long limit = (n == -4 || hm->query.len == 0u) ? 10 : strtol(text, &end, 10);

    if (hm->query.len != 0u && n != -4 && (n <= 0 || end != text + n || limit <= 0 || limit > 100)) {
        error_reply(c, 400, "invalid_limit");
        return;
    }
    reply(c, 200, rm_api_server_hits(srv, (unsigned)limit));
}

void rm_api_handle_get_modules_status(struct mg_connection *c,
                                      struct mg_http_message *hm, rm_api_server_t *srv)
{
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    rm_game_state_t *gs = cfg->game_state;
    cJSON *body = cJSON_CreateObject();
    cJSON *list = cJSON_AddArrayToObject(body, "modules");
    cJSON *summary = cJSON_AddObjectToObject(body, "summary");
    uint64_t fault = rm_errno_db_fault_mask(cfg->errno_db);
    uint64_t online = rm_game_state_get_module_online_mask(gs);
    uint64_t in_use = rm_game_state_get_module_in_use_mask(gs);
    uint8_t i;

    RM_UNUSED(hm);
    for (i = 0; i < RM_MODULE_COUNT; i++) {
        cJSON *item = cJSON_CreateObject();

        cJSON_AddNumberToObject(item, "id", i);
        cJSON_AddStringToObject(item, "name", rm_module_name_str(i));
        cJSON_AddBoolToObject(item, "online", (online & ((uint64_t)1u << i)) != 0u);
        cJSON_AddBoolToObject(item, "in_use", (in_use & ((uint64_t)1u << i)) != 0u);
        cJSON_AddNumberToObject(item, "state", rm_game_state_module_state_get(gs, i));
        cJSON_AddNumberToObject(item, "errno", rm_game_state_module_errno_get(gs, i));
        cJSON_AddStringToObject(item, "errno_msg", rm_module_status_code_str_get(cfg->errno_db, i));
        cJSON_AddNumberToObject(item, "offline_cnt", rm_game_state_module_offline_cnt_get(gs, i));
        cJSON_AddItemToArray(list, item);
    }
    cJSON_AddNumberToObject(summary, "total", RM_MODULE_COUNT);
    cJSON_AddNumberToObject(summary, "online", __builtin_popcountll(online));
    cJSON_AddNumberToObject(summary, "in_use", rm_game_state_get_module_in_use_count(gs));
    cJSON_AddNumberToObject(summary, "fault_mask_hi", (uint32_t)(fault >> 32));
    cJSON_AddNumberToObject(summary, "fault_mask_lo", (uint32_t)fault);
    reply(c, 200, body);
}

void rm_api_handle_put_work_mode(struct mg_connection *c,
                                 struct mg_http_message *hm, rm_api_server_t *srv)
{
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    cJSON *body = parse_request(c, hm);
    const cJSON *mode = cJSON_GetObjectItemCaseSensitive(body, "mode");
    const cJSON *area = cJSON_GetObjectItemCaseSensitive(body, "area");
    cJSON *out;
    uint8_t area_value;

    if (body == NULL) {
        return;
    }
    if (!in_range(mode, 0, 8, 1) || (area != NULL && !in_range(area, 0, 7, 1))) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_mode_or_area");
        return;
    }
    area_value = area != NULL ? (uint8_t)area->valueint : 0u;
    rm_game_state_set_work_mode_direct(cfg->game_state, (uint8_t)mode->valueint,
                                        area != NULL ? &area_value : NULL);
    rm_api_server_work_mode_changed(srv, "api");
    cJSON_Delete(body);
    out = ok();
    cJSON_AddNumberToObject(out, "work_mode", rm_game_state_get_work_mode(cfg->game_state));
    cJSON_AddNumberToObject(out, "area", rm_game_state_get_area(cfg->game_state));
    reply(c, 200, out);
}

static rm_err_t commit_config(const rm_api_server_cfg_t *cfg,
                              const uint8_t *maybe_base, uint8_t *after)
{
    if (cfg->config_volatile) {
        return RM_ERR_IO;
    }
    return rm_robot_cfg_commit_raw(cfg->robot_cfg, maybe_base, after, -1, -1);
}

void rm_api_handle_put_hp(struct mg_connection *c,
                          struct mg_http_message *hm, rm_api_server_t *srv)
{
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    cJSON *body = parse_request(c, hm);
    const cJSON *current = cJSON_GetObjectItemCaseSensitive(body, "current");
    const cJSON *maximum = cJSON_GetObjectItemCaseSensitive(body, "max");
    int32_t cur;
    int32_t max;
    cJSON *out;

    if (body == NULL) {
        return;
    }
    if ((current == NULL && maximum == NULL) ||
        (current != NULL && !in_range(current, 0, UINT16_MAX, 1)) ||
        (maximum != NULL && !in_range(maximum, 1, UINT16_MAX, 1))) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_hp");
        return;
    }
    cur = current != NULL ? current->valueint : 0;
    max = maximum != NULL ? maximum->valueint : 0;
    if (!rm_game_state_update_hp(cfg->game_state, current != NULL ? &cur : NULL,
                                 maximum != NULL ? &max : NULL)) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_hp");
        return;
    }
    cJSON_Delete(body);
    out = ok();
    (void)add_hp(out, cfg->game_state, 0);
    reply(c, 200, out);
}

void rm_api_handle_post_damage(struct mg_connection *c,
                               struct mg_http_message *hm, rm_api_server_t *srv)
{
    const struct mg_str *key = mg_http_get_header(hm, "Idempotency-Key");
    cJSON *body = parse_request(c, hm);
    const cJSON *value = cJSON_GetObjectItemCaseSensitive(body, "value");
    const cJSON *type = cJSON_GetObjectItemCaseSensitive(body, "type");
    const cJSON *source = cJSON_GetObjectItemCaseSensitive(body, "source_id");
    size_t key_len = key != NULL ? key->len : 0u;
    char id[65];
    int32_t before;
    int32_t after;

    if (body == NULL) {
        return;
    }
    if (key_len >= sizeof(id) ||
        !in_range(value, 0, UINT16_MAX, 0) ||
        (source != NULL && !in_range(source, 0, 255, 1)) ||
        !cJSON_IsString(type) ||
        (strcmp(type->valuestring, "armor") != 0 &&
         strcmp(type->valuestring, "power") != 0 &&
         strcmp(type->valuestring, "shooter") != 0)) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_damage");
        return;
    }
    if (key_len != 0u) {
        memcpy(id, key->buf, key_len);
    }
    id[key_len] = '\0';
    if (!rm_api_server_deduct(srv, id, value->valuedouble, type->valuestring,
                              source != NULL ? source->valueint : -1, &before, &after)) {
        cJSON_Delete(body);
        error_reply(c, 409, "idempotency_conflict");
        return;
    }
    cJSON_Delete(body);
    body = ok();
    cJSON_AddNumberToObject(body, "damage_applied", before - after);
    cJSON_AddNumberToObject(body, "hp_remaining", after < 0 ? 0 : after);
    reply(c, 200, body);
}

static cJSON *rgb(uint32_t color)
{
    cJSON *out = cJSON_CreateObject();

    cJSON_AddNumberToObject(out, "r", (color >> 24) & 255u);
    cJSON_AddNumberToObject(out, "g", (color >> 16) & 255u);
    cJSON_AddNumberToObject(out, "b", (color >> 8) & 255u);
    return out;
}

void rm_api_handle_get_lights_status(struct mg_connection *c,
                                     struct mg_http_message *hm, rm_api_server_t *srv)
{
    rm_light_mgr_t *light = rm_api_server_get_cfg(srv)->light_mgr;
    rm_light_channel_status_t states[RM_LIGHT_CHANNELS];
    cJSON *out = cJSON_CreateObject();
    cJSON *channels = cJSON_AddArrayToObject(out, "channels");
    uint32_t mask;
    unsigned i;

    RM_UNUSED(hm);
    rm_light_api_status(light, states, &mask);
    for (i = 0; i < RM_LIGHT_CHANNELS; i++) {
        cJSON *item = cJSON_CreateObject();

        cJSON_AddItemToArray(channels, item);
        cJSON_AddNumberToObject(item, "channel", i);
        cJSON_AddBoolToObject(item, "enabled", states[i].enabled);
        cJSON_AddNumberToObject(item, "effect", states[i].effect);
        cJSON_AddNumberToObject(item, "priority", states[i].priority);
        cJSON_AddStringToObject(item, "source", states[i].manual_set ? "manual" :
                               (states[i].enabled ? "referee" : "disabled"));
        cJSON_AddItemToObject(item, "manual_color", states[i].manual_set ?
                              rgb(states[i].manual_color) : cJSON_CreateNull());
        cJSON_AddBoolToObject(item, "manual_dispatched", states[i].manual_dispatched != 0);
    }
    cJSON_AddNumberToObject(out, "effect_mask", mask);
    cJSON_AddStringToObject(out, "mode", rm_light_manager_is_off(light) ? "off" : "on");
    cJSON_AddBoolToObject(out, "bullet_test", !rm_light_manager_bullet_test_is_off(light));
    reply(c, 200, out);
}

void rm_api_handle_put_lights_effect(struct mg_connection *c,
                                     struct mg_http_message *hm, rm_api_server_t *srv)
{
    cJSON *body = parse_request(c, hm);
    const cJSON *mask = cJSON_GetObjectItemCaseSensitive(body, "effect_bits");
    const cJSON *action = cJSON_GetObjectItemCaseSensitive(body, "action");
    uint32_t applied;

    if (body == NULL) {
        return;
    }
    if (!in_range(mask, 0, RM_LIGHT_API_MASK, 1) || !cJSON_IsString(action) ||
        (strcmp(action->valuestring, "set") != 0 && strcmp(action->valuestring, "clear") != 0)) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_light_effect");
        return;
    }
    applied = rm_light_api_effect(rm_api_server_get_cfg(srv)->light_mgr,
                                  (uint32_t)mask->valueint,
                                  strcmp(action->valuestring, "set") == 0);
    cJSON_Delete(body);
    body = ok();
    cJSON_AddNumberToObject(body, "effect_mask", applied);
    reply(c, 200, body);
}

void rm_api_handle_post_lights_channel(struct mg_connection *c,
                                       struct mg_http_message *hm, rm_api_server_t *srv)
{
    cJSON *body = parse_request(c, hm);
    const cJSON *channel = cJSON_GetObjectItemCaseSensitive(body, "channel");
    const cJSON *action = cJSON_GetObjectItemCaseSensitive(body, "action");
    const cJSON *r = cJSON_GetObjectItemCaseSensitive(body, "r");
    const cJSON *g = cJSON_GetObjectItemCaseSensitive(body, "g");
    const cJSON *b = cJSON_GetObjectItemCaseSensitive(body, "b");
    int release = cJSON_IsString(action) && strcmp(action->valuestring, "release") == 0;
    unsigned index;
    uint32_t color;

    if (body == NULL) {
        return;
    }
    if (!in_range(channel, 0, RM_LIGHT_CHANNELS - 1u, 1) ||
        (release && (r != NULL || g != NULL || b != NULL)) ||
        (!release && (action != NULL || !in_range(r, 0, 255, 1) ||
                      !in_range(g, 0, 255, 1) || !in_range(b, 0, 255, 1)))) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_light_channel");
        return;
    }
    index = (unsigned)channel->valueint;
    color = release ? 0u : ((uint32_t)r->valueint << 24) |
                           ((uint32_t)g->valueint << 16) | ((uint32_t)b->valueint << 8);
    rm_light_api_color(rm_api_server_get_cfg(srv)->light_mgr, index, color, !release);
    cJSON_Delete(body);
    body = ok();
    cJSON_AddNumberToObject(body, "channel", index);
    cJSON_AddItemToObject(body, "color", release ? cJSON_CreateNull() : rgb(color));
    reply(c, 200, body);
}

/* Work-image layout documented by robot_cfg.h. Width 4 is a float. */
typedef struct config_field {
    const char *name;
    unsigned offset;
    unsigned width;
    unsigned count;
    double min;
    double max;
} config_field_t;

static const config_field_t system_fields[] = {
    {"version", 0x00, 1, 1, 2, 2},
    {"robot_color", 0x01, 1, 1, 0, 2},
    {"module_num", 0x02, 1, 6, 0, 255},
};
static const config_field_t health_fields[] = {
    {"initial_hp", 0x08, 2, 1, 0, 65535},
    {"max_hp", 0x0a, 2, 1, 1, 65535},
    {"armor_damage", 0x0c, 2, 3, 0, 65535},
};
static const config_field_t power_fields[] = {
    {"threshold", 0x12, 2, 1, 0, 65535},
    {"limit", 0x14, 2, 1, 0, 65535},
    {"field16", 0x16, 2, 1, 0, 65535},
    {"field18", 0x18, 2, 1, 0, 65535},
    {"level", 0x1a, 1, 6, 0, 255},
};
static const config_field_t speed_fields[] = {
    {"threshold", 0x00, 4, 1, 0, 65535},
    {"profile", 0x06, 1, 6, 0, 255},
};
static const config_field_t freq_fields[] = {
    {"threshold", 0x00, 4, 1, 0, INT16_MAX},
    {"profile", 0x06, 1, 6, 0, 255},
};
static const config_field_t heat_fields[] = {
    {"threshold", 0x00, 2, 1, 0, INT16_MAX},
    {"ratio", 0x10, 1, 1, 0, 255},
    {"cd", 0x11, 2, 1, 0, INT16_MAX},
};
static const config_field_t angle_fields[] = {
    {"angles", 0x00, 5, 3, -360, 360},
};

static double field_number(const config_field_t *field, const uint8_t *bytes)
{
    switch (field->width) {
    case 1u: return *bytes;
    case 2u: return rm_get_be16(bytes);
    case 4u: return rm_get_be_f32(bytes);
    default: return rm_get_le_f32(bytes);
    }
}

static int config_fields(cJSON *json, uint8_t *image,
                          const config_field_t *fields, size_t count, int read)
{
    size_t i;

    if (!cJSON_IsObject(json)) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        const config_field_t *f = &fields[i];
        unsigned j;
        cJSON *value = cJSON_GetObjectItemCaseSensitive(json, f->name);

        if (!read && value == NULL) {
            continue;
        }
        if (f->count != 1u) {
            if (read) {
                value = cJSON_AddArrayToObject(json, f->name);
            } else if (!cJSON_IsArray(value) || cJSON_GetArraySize(value) != (int)f->count) {
                return 0;
            }
        }
        for (j = 0; j < f->count; j++) {
            uint8_t *p = image + f->offset + j * (f->width == 5u ? 4u : f->width);

            if (read) {
                double number = field_number(f, p);

                if (f->count == 1u) {
                    cJSON_AddNumberToObject(json, f->name, number);
                } else {
                    cJSON_AddItemToArray(value, cJSON_CreateNumber(number));
                }
            } else {
                cJSON *entry = f->count == 1u ? value : cJSON_GetArrayItem(value, (int)j);

                if (!in_range(entry, f->min, f->max, f->width < 4u)) {
                    /* Allow GET followed by PUT to preserve legacy sentinel values. */
                    if (!cJSON_IsNumber(entry) || entry->valuedouble != field_number(f, p)) {
                        return 0;
                    }
                }
                switch (f->width) {
                case 1u:
                    *p = (uint8_t)entry->valueint;
                    break;
                case 2u:
                    rm_put_be16(p, (uint16_t)entry->valueint);
                    break;
                case 4u:
                    rm_put_be_f32(p, (float)entry->valuedouble);
                    break;
                default: {
                    float angle = (float)entry->valuedouble;
                    uint32_t bits;

                    memcpy(&bits, &angle, sizeof(bits));
                    rm_put_le32(p, bits);
                    break;
                }
                }
            }
        }
    }
    return 1;
}

#define CONFIG_FIELDS(json, image, fields, read) \
    config_fields(json, image, fields, RM_ARRAY_SIZE(fields), read)

static cJSON *config_object(cJSON *parent, const char *name, int read)
{
    return read ? cJSON_AddObjectToObject(parent, name) :
                  cJSON_GetObjectItemCaseSensitive(parent, name);
}

static int config_group(cJSON *parent, const char *key, uint8_t *image,
                         const config_field_t *fields, size_t count, int read)
{
    cJSON *group = config_object(parent, key, read);

    return group == NULL ? !read : config_fields(group, image, fields, count, read);
}

#define CONFIG_GROUP(json, key, image, fields, read) \
    config_group(json, key, image, fields, RM_ARRAY_SIZE(fields), read)

static int config_entries(cJSON *parent, uint8_t *image, int read, int armor)
{
    const char *key = armor ? "armor" : "shooter";
    const char *index_key = armor ? "index" : "channel";
    unsigned count = armor ? RM_ROBOT_CFG_ARMOR_COUNT : RM_ROBOT_CFG_SHOOTER_COUNT;
    cJSON *list = read ? cJSON_AddArrayToObject(parent, key) :
                         cJSON_GetObjectItemCaseSensitive(parent, key);
    unsigned seen = 0;
    unsigned i;

    if (!read && list == NULL) {
        return 1;
    }
    if (!cJSON_IsArray(list) || (!read && cJSON_GetArraySize(list) > (int)count)) {
        return 0;
    }
    for (i = 0; i < (read ? count : (unsigned)cJSON_GetArraySize(list)); i++) {
        unsigned index = i;
        cJSON *item;

        if (read) {
            item = cJSON_CreateObject();
            cJSON_AddItemToArray(list, item);
            cJSON_AddNumberToObject(item, index_key, index);
        } else {
            const cJSON *value;

            item = cJSON_GetArrayItem(list, (int)i);
            value = cJSON_GetObjectItemCaseSensitive(item, index_key);
            if (!in_range(value, 0, count - 1u, 1) || (seen & (1u << value->valueint))) {
                return 0;
            }
            index = (unsigned)value->valueint;
            seen |= 1u << index;
        }
        if (armor) {
            if (!CONFIG_FIELDS(item, image + 0xcbu + index * 12u, angle_fields, read)) {
                return 0;
            }
        } else if (!CONFIG_GROUP(item, "speed_limit", image + 0x26u + index * 18u,
                                 speed_fields, read) ||
                   !CONFIG_GROUP(item, "heat_limit", image + 0x5cu + index * 19u,
                                 heat_fields, read) ||
                   !CONFIG_GROUP(item, "freq_limit", image + 0x95u + index * 18u,
                                 freq_fields, read)) {
            return 0;
        }
    }
    return 1;
}

static int config_image(cJSON *json, uint8_t *image, int read)
{
    return CONFIG_FIELDS(json, image, system_fields, read) &&
           CONFIG_GROUP(json, "health", image, health_fields, read) &&
           CONFIG_GROUP(json, "power", image, power_fields, read) &&
           config_entries(json, image, read, 0) &&
           config_entries(json, image, read, 1);
}

static void apply_config(const rm_api_server_cfg_t *cfg,
                          const uint8_t *before, const uint8_t *next)
{
    rm_game_state_t *gs = cfg->game_state;
    unsigned i;

    if (memcmp(before + 2u, next + 2u, 6u) != 0) {
        rm_game_state_module_in_use_update(gs, next + 2u);
    }
    if (rm_get_be16(before + 0x0au) != rm_get_be16(next + 0x0au)) {
        int32_t cap = rm_get_be16(next + 0x0au);

        (void)rm_game_state_update_hp(gs, NULL, &cap);
    }
    if (memcmp(before + 0x12u, next + 0x12u, 14u) != 0) {
        rm_robot_power_cfg_t power;

        rm_robot_cfg_get_power_limit(cfg->robot_cfg, &power);
        rm_power_mgr_calc_init(cfg->power_shooter, &power);
    }
    for (i = 0; i < RM_ROBOT_CFG_SHOOTER_COUNT; i++) {
        unsigned speed = 0x26u + 18u * i;
        unsigned heat = 0x5cu + 19u * i;
        unsigned freq = 0x95u + 18u * i;

        if (memcmp(before + speed, next + speed, 18u) != 0 ||
            memcmp(before + heat, next + heat, 19u) != 0 ||
            memcmp(before + freq, next + freq, 18u) != 0) {
            rm_robot_speed_cfg_t speed_cfg;
            rm_robot_heat_cfg_t heat_cfg;
            rm_robot_speed_cfg_t freq_cfg;

            rm_robot_cfg_get_speed_limit(cfg->robot_cfg, i, &speed_cfg);
            rm_robot_cfg_get_heat_limit(cfg->robot_cfg, i, &heat_cfg);
            rm_robot_cfg_get_freq_limit(cfg->robot_cfg, i, &freq_cfg);
            rm_shooter_calc_init(cfg->power_shooter, i, &heat_cfg, &speed_cfg, &freq_cfg);
            rm_game_state_set_shoot_heat(gs, i, 0.0f);
            rm_game_state_set_shoot_heat_threshold(gs, i, (int16_t)heat_cfg.threshold);
        }
        rm_game_state_set_shoot_heat_cd(gs, i, (float)rm_get_be16(next + heat + 0x11u));
    }
    for (i = 0; i < RM_ROBOT_CFG_ARMOR_COUNT; i++) {
        unsigned offset = 0xcbu + i * RM_ROBOT_CFG_ARMOR_SIZE;

        if (memcmp(before + offset, next + offset, RM_ROBOT_CFG_ARMOR_SIZE) != 0) {
            rm_armor_send_cfg(cfg->armor_ir, (2u << 24) | (7u << 21) | (i << 16));
        }
    }
}

void rm_api_handle_get_config(struct mg_connection *c, struct mg_http_message *hm,
                              rm_api_server_t *srv)
{
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    uint8_t image[RM_ROBOT_CFG_WORK_SIZE];
    cJSON *body = cJSON_CreateObject();
    cJSON *pending;
    int id;
    int type;

    RM_UNUSED(hm);
    rm_robot_cfg_get_raw(cfg->robot_cfg, image);
    (void)config_image(body, image, 1);
    cJSON_AddNumberToObject(body, "robot_type", rm_sysparam_get_robot_type(cfg->sysparam));
    cJSON_AddNumberToObject(body, "robot_id", rm_sysparam_get_robot_id(cfg->sysparam));
    rm_sysparam_pending_identity(cfg->sysparam, &id, &type);
    pending = cJSON_AddObjectToObject(body, "pending_identity");
    if (id >= 0) {
        cJSON_AddNumberToObject(pending, "robot_id", id);
    }
    if (type >= 0) {
        cJSON_AddNumberToObject(pending, "robot_type", type);
    }
    reply(c, 200, body);
}

void rm_api_handle_put_config(struct mg_connection *c, struct mg_http_message *hm,
                              rm_api_server_t *srv)
{
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    uint8_t before[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t next[RM_ROBOT_CFG_WORK_SIZE];
    cJSON *body = parse_request(c, hm);
    const cJSON *id = cJSON_GetObjectItemCaseSensitive(body, "robot_id");
    const cJSON *type = cJSON_GetObjectItemCaseSensitive(body, "robot_type");
    int has_color = cJSON_GetObjectItemCaseSensitive(body, "robot_color") != NULL;
    cJSON *pending;
    cJSON *applied;
    int robot_id;
    int robot_type;
    int changed;
    int color_applied = 0;
    rm_err_t result = RM_OK;

    if (body == NULL) {
        return;
    }
    rm_robot_cfg_get_raw(cfg->robot_cfg, before);
    memcpy(next, before, sizeof(next));
    if (!config_image(body, next, 0) ||
        rm_get_be16(next + 8u) > rm_get_be16(next + 10u) ||
        (id != NULL && !in_range(id, 0, UINT8_MAX, 1)) ||
        (type != NULL && (!in_range(type, 0, UINT8_MAX, 1) ||
                          rm_robot_cfg_type_to_param_id((uint8_t)type->valueint) == 0u))) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_config");
        return;
    }
    robot_id = id == NULL ? -1 : id->valueint;
    robot_type = type == NULL ? -1 : type->valueint;
    changed = memcmp(before, next, RM_ROBOT_CFG_WIRE_BODY_SIZE) != 0;
    if (changed || id != NULL || type != NULL) {
        if (cfg->config_volatile) {
            if (has_color && id == NULL && type == NULL &&
                memcmp(before + 2u, next + 2u, RM_ROBOT_CFG_WIRE_BODY_SIZE - 2u) == 0) {
                rm_robot_cfg_set_color(cfg->robot_cfg, next[1]);
            } else {
                result = RM_ERR_IO;
            }
        } else if (changed) {
            result = rm_robot_cfg_commit_raw(cfg->robot_cfg, before, next, robot_id, robot_type);
        } else {
            result = rm_sysparam_stage_config(cfg->sysparam, 0u, NULL, 0u, robot_id, robot_type);
        }
    }
    cJSON_Delete(body);
    if (result == RM_OK) {
        if (changed) {
            apply_config(cfg, before, next);
        }
        if (has_color) {
            color_applied = before[1] != next[1] ||
                            rm_sysparam_get_robot_color(cfg->sysparam) != next[1];
            rm_sysparam_set_robot_color(cfg->sysparam, next[1]);
            if (!cfg->config_volatile) {
                result = rm_sysparam_save(cfg->sysparam);
            }
        }
    }
    if (result != RM_OK) {
        error_reply(c, result == RM_ERR_BUSY ? 409 : 500, "config_save_failed");
        return;
    }
    body = cJSON_CreateObject();
    pending = cJSON_AddArrayToObject(body, "pending_restart");
    applied = cJSON_AddArrayToObject(body, "applied");
    if (color_applied) {
        cJSON_AddItemToArray(applied, cJSON_CreateString("robot_color"));
    }
    if (changed) {
        static const struct {
            const char *name;
            unsigned first;
            unsigned last;
        } groups[] = {
            {"module_num", 2u, 8u}, {"health", 8u, 0x12u},
            {"power", 0x12u, 0x20u}, {"shooter", 0x26u, 0xcbu},
            {"armor", 0xcbu, RM_ROBOT_CFG_WIRE_BODY_SIZE}
        };
        unsigned i;

        for (i = 0; i < RM_ARRAY_SIZE(groups); i++) {
            unsigned offset = groups[i].first;

            if (memcmp(before + offset, next + offset, groups[i].last - offset) != 0) {
                cJSON_AddItemToArray(applied, cJSON_CreateString(groups[i].name));
            }
        }
    }
    rm_sysparam_pending_identity(cfg->sysparam, &robot_id, &robot_type);
    if (robot_id >= 0) {
        cJSON_AddItemToArray(pending, cJSON_CreateString("robot_id"));
    }
    if (robot_type >= 0) {
        cJSON_AddItemToArray(pending, cJSON_CreateString("robot_type"));
    }
    cJSON_AddBoolToObject(body, "restart_required", robot_id >= 0 || robot_type >= 0);
    cJSON_AddStringToObject(body, "status",
                           robot_id >= 0 || robot_type >= 0 ? "partial_success" : "success");
    reply(c, 200, body);
}

void rm_api_handle_put_shooter_limits(struct mg_connection *c,
                                      struct mg_http_message *hm, rm_api_server_t *srv)
{
    const rm_api_server_cfg_t *cfg = rm_api_server_get_cfg(srv);
    cJSON *body = parse_request(c, hm);
    const cJSON *channel = cJSON_GetObjectItemCaseSensitive(body, "channel");
    const cJSON *heat = cJSON_GetObjectItemCaseSensitive(body, "heat_limit");
    const cJSON *speed = cJSON_GetObjectItemCaseSensitive(body, "speed_limit");
    const cJSON *freq = cJSON_GetObjectItemCaseSensitive(body, "freq_limit");
    uint8_t before[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t next[RM_ROBOT_CFG_WORK_SIZE];
    unsigned i;
    cJSON *limits;

    if (body == NULL) {
        return;
    }
    if (!in_range(channel, 0, 2, 1) || (heat == NULL && speed == NULL && freq == NULL) ||
        (heat != NULL && !in_range(heat, 0, INT16_MAX, 1)) ||
        (speed != NULL && !in_range(speed, 0, 65535, 0)) ||
        (freq != NULL && !in_range(freq, 0, INT16_MAX, 1))) {
        cJSON_Delete(body);
        error_reply(c, 400, "invalid_shooter_limits");
        return;
    }
    i = (unsigned)channel->valueint;
    rm_robot_cfg_get_raw(cfg->robot_cfg, before);
    memcpy(next, before, sizeof(next));
    if (heat != NULL) {
        rm_put_be16(next + 0x5cu + 19u * i, (uint16_t)heat->valueint);
    }
    if (speed != NULL) {
        rm_put_be_f32(next + 0x26u + 18u * i, (float)speed->valuedouble);
    }
    if (freq != NULL) {
        rm_put_be_f32(next + 0x95u + 18u * i, (float)freq->valuedouble);
    }
    cJSON_Delete(body);
    if (commit_config(cfg, before, next) != RM_OK) {
        error_reply(c, 500, "config_save_failed");
        return;
    }
    apply_config(cfg, before, next);
    body = ok();
    limits = cJSON_AddObjectToObject(body, "limits");
    cJSON_AddNumberToObject(body, "channel", i);
    cJSON_AddNumberToObject(limits, "heat_threshold", rm_shooter_get_heat_threshold(cfg->power_shooter, i));
    cJSON_AddNumberToObject(limits, "speed_threshold", rm_shooter_get_speed_threshold(cfg->power_shooter, i));
    cJSON_AddNumberToObject(limits, "freq_threshold", rm_shooter_get_freq_threshold(cfg->power_shooter, i));
    reply(c, 200, body);
}

void rm_api_handle_get_docs(struct mg_connection *c, struct mg_http_message *hm,
                            rm_api_server_t *srv)
{
    static const char document[] =
#include "api_openapi.inc"
    ;

    RM_UNUSED(hm);
    RM_UNUSED(srv);
    mg_http_reply(c, 200, API_HEADERS, "%s", document);
}
