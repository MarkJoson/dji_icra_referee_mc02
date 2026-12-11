#include "rm/api/api_server.h"
#include "rm/api/api_handlers.h"
#include "rm/core/log.h"
#include "rm/config.h"
#include "rm/domain/sysparam.h"
#include "rm/domain/game_state.h"

#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "cJSON.h"
#include "mongoose.h"

#define API_MAX_WS 10
#define API_MAX_CONNECTIONS 24
#define API_MAX_BODY 8192u
#define API_MAX_SEND 16384u
#define API_HISTORY 100u
#define API_EVENTS 64u

typedef struct api_event {
    uint64_t timestamp;
    const char *type;
    cJSON *data;
} api_event_t;

struct rm_api_server {
    rm_api_server_cfg_t cfg;
    struct mg_mgr mgr; /* accessed only by the supervisor loop */
    int running;
    int connections;
    int clients;
    uint8_t work_mode;
    char error[32];
    uint64_t seq;
    uint64_t next_telemetry;
    char session[32];
    struct {
        char key[65];
        double value;
        int source;
        char type[8];
        int32_t before;
        int32_t after;
    } deductions[64];
    unsigned next_deduction;

    pthread_mutex_t lock;
    rm_api_status_t status;
    api_event_t events[API_EVENTS];
    unsigned event_read;
    unsigned event_count;
    int overflow;
    cJSON *hits[API_HISTORY];
    uint64_t hits_total;
};

typedef void (*api_handler)(struct mg_connection *, struct mg_http_message *,
                            rm_api_server_t *);

static const struct {
    const char *path;
    api_handler get;
    api_handler put;
    api_handler post;
} routes[] = {
    {"/status/summary", rm_api_handle_get_status_summary, NULL, NULL},
    {"/game/state", rm_api_handle_get_game_state, NULL, NULL},
    {"/armor/hits/recent", rm_api_handle_get_armor_hits, NULL, NULL},
    {"/modules/status", rm_api_handle_get_modules_status, NULL, NULL},
    {"/game/work-mode", NULL, rm_api_handle_put_work_mode, NULL},
    {"/game/hp", NULL, rm_api_handle_put_hp, NULL},
    {"/game/damage", NULL, NULL, rm_api_handle_post_damage},
    {"/shooter/limits", NULL, rm_api_handle_put_shooter_limits, NULL},
    {"/config/robot", rm_api_handle_get_config, rm_api_handle_put_config, NULL},
    {"/lights/status", rm_api_handle_get_lights_status, NULL, NULL},
    {"/lights/effect", NULL, rm_api_handle_put_lights_effect, NULL},
    {"/lights/channel", NULL, NULL, rm_api_handle_post_lights_channel},
    {"/docs", rm_api_handle_get_docs, NULL, NULL},
};

uint64_t rm_api_timestamp_ms(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_REALTIME, &ts) != 0) {
        return 0;
    }
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

static void api_error(struct mg_connection *c, int status, const char *error)
{
    mg_http_reply(c, status, "Content-Type: application/json\r\n"
                  "X-API-Version: 1.0.0\r\nConnection: close\r\n",
                  "{\"error\":\"%s\"}\n", error);
    c->is_draining = 1;
}

static void api_route(struct mg_connection *c, struct mg_http_message *hm,
                      rm_api_server_t *srv)
{
    size_t i;

    for (i = 0; i < RM_ARRAY_SIZE(routes); i++) {
        if (hm->uri.len == 7u + strlen(routes[i].path) &&
            memcmp(hm->uri.buf, "/api/v1", 7u) == 0 &&
            memcmp(hm->uri.buf + 7u, routes[i].path, hm->uri.len - 7u) == 0) {
            api_handler handler = NULL;

            if (mg_strcmp(hm->method, mg_str("GET")) == 0) {
                handler = routes[i].get;
            } else if (mg_strcmp(hm->method, mg_str("PUT")) == 0) {
                handler = routes[i].put;
            } else if (mg_strcmp(hm->method, mg_str("POST")) == 0) {
                handler = routes[i].post;
            }
            if (handler != NULL) {
                handler(c, hm, srv);
                c->is_draining = 1;
            } else {
                const char *allow = routes[i].get && routes[i].put ? "GET, PUT" :
                                    routes[i].get ? "GET" :
                                    routes[i].put ? "PUT" : "POST";
                char headers[128];

                (void)snprintf(headers, sizeof(headers),
                               "Content-Type: application/json\r\n"
                               "X-API-Version: 1.0.0\r\nConnection: close\r\nAllow: %s\r\n", allow);
                mg_http_reply(c, 405, headers, "{\"error\":\"method_not_allowed\"}\n");
                c->is_draining = 1;
            }
            return;
        }
    }
    api_error(c, 404, "not_found");
}

static void ws_frame(rm_api_server_t *srv, struct mg_connection *target,
                     const char *type, cJSON *data, uint64_t timestamp)
{
    struct mg_connection *c;
    cJSON *root = cJSON_CreateObject();
    char *json;

    if (root == NULL || data == NULL) {
        cJSON_Delete(root);
        cJSON_Delete(data);
        return;
    }
    cJSON_AddItemToObject(root, "data", data);
    cJSON_AddStringToObject(root, "type", type);
    cJSON_AddStringToObject(root, "session", srv->session);
    cJSON_AddNumberToObject(root, "seq", (double)++srv->seq);
    cJSON_AddNumberToObject(root, "timestamp", (double)timestamp);
    json = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    if (json == NULL) {
        return;
    }
    for (c = srv->mgr.conns; c != NULL; c = c->next) {
        if (c->is_websocket && !c->is_closing && !c->is_draining &&
            (target == NULL || c == target)) {
            size_t len = strlen(json);

            if (strcmp(type, "telemetry") == 0 && c->send.len != 0u) {
                continue;
            }
            if (c->send.len + len + 10u > API_MAX_SEND ||
                mg_ws_send(c, json, len, WEBSOCKET_OP_TEXT) == 0u) {
                c->is_closing = 1;
            }
        }
    }
    cJSON_free(json);
}

typedef struct api_connection {
    rm_api_server_t *srv;
    uint64_t deadline;
    int websocket;
} api_connection_t;

static int ws_upgrade_requested(struct mg_http_message *hm)
{
    const struct mg_str *key = mg_http_get_header(hm, "Sec-WebSocket-Key");
    const struct mg_str *version = mg_http_get_header(hm, "Sec-WebSocket-Version");
    const struct mg_str *upgrade = mg_http_get_header(hm, "Upgrade");

    return mg_strcmp(hm->method, mg_str("GET")) == 0 &&
           key != NULL && key->len == 24u &&
           version != NULL && mg_strcmp(*version, mg_str("13")) == 0 &&
           upgrade != NULL && mg_strcasecmp(*upgrade, mg_str("websocket")) == 0;
}

static void api_connection_io(struct mg_connection *c, int ev, void *arg)
{
    api_connection_t *peer;
    rm_api_server_t *srv;

    if (c->is_listening) {
        return;
    }
    if (ev == MG_EV_ACCEPT) {
        srv = c->fn_data;
        c->fn_data = NULL;
        if (srv->connections >= API_MAX_CONNECTIONS) {
            api_error(c, 503, "connection_limit");
            return;
        }
        peer = calloc(1u, sizeof(*peer));
        if (peer == NULL) {
            c->is_closing = 1;
            return;
        }
        c->fn_data = peer;
        peer->srv = srv;
        peer->deadline = mg_millis() + 10000u;
        srv->connections++;
        return;
    }
    if (ev == MG_EV_OPEN) {
        return;
    }
    peer = c->fn_data;
    if (peer == NULL) {
        return;
    }
    srv = peer->srv;
    if (ev == MG_EV_CLOSE) {
        srv->connections--;
        srv->clients -= peer->websocket;
        free(peer);
    } else if (ev == MG_EV_POLL) {
        if (mg_millis() >= peer->deadline ||
            (peer->websocket && c->send.len > API_MAX_SEND)) {
            c->is_closing = 1;
        }
    } else if (ev == MG_EV_HTTP_HDRS) {
        struct mg_http_message *hm = arg;

        if (!c->is_draining && (mg_http_get_header(hm, "Transfer-Encoding") != NULL ||
            (hm->body.len != SIZE_MAX && hm->body.len > API_MAX_BODY))) {
            api_error(c, 413, "payload_too_large");
        }
    } else if (ev == MG_EV_HTTP_MSG && !c->is_draining) {
        struct mg_http_message *hm = arg;

        peer->deadline = mg_millis() + 10000u;
        if (mg_ntohs(c->loc.port) == srv->cfg.ws_port) {
            if (!mg_match(hm->uri, mg_str("/api/v1/ws"), NULL)) {
                api_error(c, 404, "not_found");
            } else if (!ws_upgrade_requested(hm)) {
                api_error(c, 400, "websocket_upgrade_required");
            } else if (srv->clients >= API_MAX_WS) {
                api_error(c, 503, "websocket_limit");
            } else {
                mg_ws_upgrade(c, hm, "X-API-Version: 1.0.0\r\n");
            }
        } else {
            api_route(c, hm, srv);
        }
    } else if (ev == MG_EV_WS_OPEN) {
        cJSON *data = cJSON_CreateObject();
        cJSON *capabilities = cJSON_AddArrayToObject(data, "capabilities");
        static const char *const types[] = {
            "telemetry", "armor_hit", "shooter_violation", "power_violation",
            "work_mode_changed", "module_offline", "log"
        };
        size_t i;

        peer->websocket = 1;
        srv->clients++;
        cJSON_AddStringToObject(data, "version", "1.0.0");
        cJSON_AddBoolToObject(data, "api_mode", true);
        cJSON_AddNumberToObject(data, "robot_id",
                               rm_sysparam_get_robot_id(srv->cfg.sysparam));
        cJSON_AddNumberToObject(data, "robot_type",
                               rm_sysparam_get_robot_type(srv->cfg.sysparam));
        for (i = 0; i < RM_ARRAY_SIZE(types); i++) {
            cJSON_AddItemToArray(capabilities, cJSON_CreateString(types[i]));
        }
        ws_frame(srv, c, "hello", data, rm_api_timestamp_ms());
    } else if (ev == MG_EV_WS_CTL) {
        struct mg_ws_message *msg = arg;

        if ((msg->flags & 15u) == WEBSOCKET_OP_PING) {
            peer->deadline = mg_millis() + 10000u;
        }
    }
}

rm_api_server_t *rm_api_server_create(const rm_api_server_cfg_t *cfg)
{
    rm_api_server_t *srv = calloc(1u, sizeof(*srv));

    if (srv == NULL || cfg == NULL || pthread_mutex_init(&srv->lock, NULL) != 0) {
        free(srv);
        return NULL;
    }
    srv->cfg = *cfg;
    {
        uint32_t random[2];
        FILE *entropy = fopen(RM_CFG_PATH_URANDOM, "rb");
        size_t count = 0u;

        if (entropy != NULL) {
            count = fread(random, sizeof(random), 1u, entropy);
            (void)fclose(entropy);
        }
        if (count != 1u) {
            random[0] = (uint32_t)rm_api_timestamp_ms();
            random[1] = (uint32_t)mg_millis() ^ (uint32_t)getpid();
        }
        (void)snprintf(srv->session, sizeof(srv->session), "%08lx%08lx",
                       (unsigned long)random[0], (unsigned long)random[1]);
    }
    return srv;
}

static int api_listen(rm_api_server_t *srv, uint16_t port)
{
    struct mg_connection *listener;
    char url[64];

    (void)snprintf(url, sizeof(url), "http://%s:%u", srv->cfg.address, port);
    listener = mg_http_listen(&srv->mgr, url, api_connection_io, srv);
    if (listener == NULL ||
        (srv->cfg.interface != NULL &&
         setsockopt((int)(intptr_t)listener->fd, SOL_SOCKET, SO_BINDTODEVICE,
                    srv->cfg.interface, strlen(srv->cfg.interface) + 1u) != 0)) {
        (void)snprintf(srv->error, sizeof(srv->error), "Listen %u failed", port);
        return 0;
    }
    return 1;
}

rm_err_t rm_api_server_start(rm_api_server_t *srv)
{
    if (srv->running) {
        return RM_OK;
    }
    srv->error[0] = '\0';
    mg_log_set(MG_LL_ERROR);
    mg_mgr_init(&srv->mgr);
    if (!api_listen(srv, srv->cfg.port) || !api_listen(srv, srv->cfg.ws_port)) {
        mg_mgr_free(&srv->mgr);
        return RM_ERR_IO;
    }
    srv->work_mode = rm_game_state_get_work_mode(srv->cfg.game_state);
    srv->running = 1;
    return RM_OK;
}

void rm_api_server_stop(rm_api_server_t *srv)
{
    if (srv == NULL || !srv->running) {
        return;
    }
    if (srv->clients > 0) {
        struct mg_connection *c;

        ws_frame(srv, NULL, "goodbye", cJSON_CreateObject(), rm_api_timestamp_ms());
        for (c = srv->mgr.conns; c != NULL; c = c->next) {
            if (c->is_websocket && !c->is_closing) {
                mg_ws_send(c, NULL, 0, WEBSOCKET_OP_CLOSE);
                c->is_draining = 1;
            }
        }
        mg_mgr_poll(&srv->mgr, 0);
    }
    mg_mgr_free(&srv->mgr);
    srv->running = 0;
}

void rm_api_server_poll(rm_api_server_t *srv)
{
    unsigned i;
    uint64_t now;

    if (!srv->running) {
        return;
    }
    rm_api_server_work_mode_changed(srv, "local");
    for (i = 0; i < API_EVENTS; i++) {
        api_event_t event;
        int overflow;

        pthread_mutex_lock(&srv->lock);
        overflow = srv->overflow;
        srv->overflow = 0;
        if (srv->event_count == 0u) {
            pthread_mutex_unlock(&srv->lock);
            break;
        }
        event = srv->events[srv->event_read];
        srv->event_read = (srv->event_read + 1u) % API_EVENTS;
        srv->event_count--;
        pthread_mutex_unlock(&srv->lock);
        if (overflow) {
            struct mg_connection *c;

            for (c = srv->mgr.conns; c != NULL; c = c->next) {
                if (c->is_websocket) {
                    c->is_closing = 1;
                }
            }
        }
        if (srv->clients > 0) {
            ws_frame(srv, NULL, event.type, event.data, event.timestamp);
        } else {
            cJSON_Delete(event.data);
        }
    }
    now = mg_millis();
    if (now >= srv->next_telemetry) {
        uint64_t late = now - srv->next_telemetry;

        srv->next_telemetry = late >= 100u ? now + 100u : srv->next_telemetry + 100u;
        if (srv->clients > 0) {
            ws_frame(srv, NULL, "telemetry", rm_api_game_snapshot(srv),
                     rm_api_timestamp_ms());
        }
    }
    mg_mgr_poll(&srv->mgr, 0);
}

void rm_api_server_event(rm_api_server_t *srv, const char *type,
                         cJSON *data, uint64_t timestamp)
{
    if (srv == NULL || data == NULL) {
        cJSON_Delete(data);
        return;
    }
    pthread_mutex_lock(&srv->lock);
    if (strcmp(type, "armor_hit") == 0) {
        unsigned index = (unsigned)(srv->hits_total++ % API_HISTORY);

        cJSON_Delete(srv->hits[index]);
        srv->hits[index] = cJSON_Duplicate(data, true);
        cJSON_AddNumberToObject(srv->hits[index], "timestamp", (double)timestamp);
    }
    if (srv->status.clients == 0u) {
        cJSON_Delete(data);
    } else if (srv->event_count == API_EVENTS) {
        srv->overflow = 1;
        cJSON_Delete(data);
    } else {
        unsigned index = (srv->event_read + srv->event_count++) % API_EVENTS;

        srv->events[index] = (api_event_t){timestamp, type, data};
    }
    pthread_mutex_unlock(&srv->lock);
}

cJSON *rm_api_server_hits(rm_api_server_t *srv, unsigned limit)
{
    cJSON *root = cJSON_CreateObject();
    cJSON *hits = cJSON_AddArrayToObject(root, "hits");
    unsigned i;

    pthread_mutex_lock(&srv->lock);
    cJSON_AddNumberToObject(root, "total", (double)srv->hits_total);
    for (i = 0; i < limit && i < srv->hits_total && i < API_HISTORY; i++) {
        cJSON_AddItemToArray(hits, cJSON_Duplicate(
            srv->hits[(srv->hits_total - 1u - i) % API_HISTORY], true));
    }
    pthread_mutex_unlock(&srv->lock);
    return root;
}

void rm_api_server_destroy(rm_api_server_t *srv)
{
    unsigned i;

    if (srv == NULL) {
        return;
    }
    rm_api_server_stop(srv);
    for (i = 0; i < srv->event_count; i++) {
        cJSON_Delete(srv->events[(srv->event_read + i) % API_EVENTS].data);
    }
    for (i = 0; i < API_HISTORY; i++) {
        cJSON_Delete(srv->hits[i]);
    }
    pthread_mutex_destroy(&srv->lock);
    free(srv);
}

int rm_api_server_is_running(const rm_api_server_t *srv)
{
    return srv->running;
}

const char *rm_api_server_error_msg(const rm_api_server_t *srv)
{
    return srv->error;
}

int rm_api_server_ws_client_count(const rm_api_server_t *srv)
{
    return srv->clients;
}

void rm_api_server_set_status(rm_api_server_t *srv, const rm_api_status_t *status)
{
    pthread_mutex_lock(&srv->lock);
    srv->status = *status;
    pthread_mutex_unlock(&srv->lock);
}

rm_api_status_t rm_api_server_status(rm_api_server_t *srv)
{
    rm_api_status_t status;

    pthread_mutex_lock(&srv->lock);
    status = srv->status;
    pthread_mutex_unlock(&srv->lock);
    return status;
}

void rm_api_server_work_mode_changed(rm_api_server_t *srv, const char *source)
{
    uint8_t mode = rm_game_state_get_work_mode(srv->cfg.game_state);
    cJSON *event;

    if (mode == srv->work_mode) {
        return;
    }
    event = cJSON_CreateObject();
    cJSON_AddNumberToObject(event, "old_mode", srv->work_mode);
    cJSON_AddNumberToObject(event, "new_mode", mode);
    cJSON_AddNumberToObject(event, "area", rm_game_state_get_area(srv->cfg.game_state));
    cJSON_AddStringToObject(event, "source", source);
    srv->work_mode = mode;
    rm_api_server_event(srv, "work_mode_changed", event, rm_api_timestamp_ms());
}

int rm_api_server_deduct(rm_api_server_t *srv, const char *key,
                         double value, const char *type, int source,
                         int32_t *before, int32_t *after)
{
    unsigned i;

    for (i = 0; i < RM_ARRAY_SIZE(srv->deductions); i++) {
        if (strcmp(key, srv->deductions[i].key) == 0) {
            *before = srv->deductions[i].before;
            *after = srv->deductions[i].after;
            return srv->deductions[i].value == value &&
                   srv->deductions[i].source == source &&
                   strcmp(srv->deductions[i].type, type) == 0;
        }
    }
    i = srv->next_deduction++ % RM_ARRAY_SIZE(srv->deductions);
    (void)snprintf(srv->deductions[i].key, sizeof(srv->deductions[i].key),
                   "%s", key);
    srv->deductions[i].value = value;
    srv->deductions[i].source = source;
    (void)snprintf(srv->deductions[i].type, sizeof(srv->deductions[i].type),
                   "%s", type);
    *after = rm_game_state_deduct_hp(srv->cfg.game_state, (int32_t)(value + 0.5),
                                     before);
    srv->deductions[i].before = *before;
    srv->deductions[i].after = *after;
    return 1;
}

const rm_api_server_cfg_t *rm_api_server_get_cfg(const rm_api_server_t *srv)
{
    return &srv->cfg;
}
