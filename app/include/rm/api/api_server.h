/*
 * RM MC02 v2 - HTTP API Server
 *
 * Provides RESTful API and WebSocket interfaces for distributed control.
 * Operates independently of WiFi mode when API mode is enabled.
 */
#ifndef RM_API_API_SERVER_H
#define RM_API_API_SERVER_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"
#include "rm/api/api_mode.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_api_server rm_api_server_t;

/* Forward declarations for dependencies */
typedef struct rm_game_state rm_game_state_t;
typedef struct rm_light_mgr rm_light_mgr_t;
typedef struct rm_robot_cfg rm_robot_cfg_t;
typedef struct rm_power_shooter rm_power_shooter_t;
typedef struct rm_game_ctx rm_game_ctx_t;

typedef struct rm_api_server_cfg {
    uint16_t port;
    uint16_t ws_port;
    const char *address;
    const char *interface;
    int config_volatile;
    struct rm_sysparam *sysparam;
    struct rm_errno_db *errno_db;

    /* Borrowed for the lifetime of the server. */
    rm_game_state_t *game_state;
    rm_light_mgr_t *light_mgr;
    rm_robot_cfg_t *robot_cfg;
    rm_power_shooter_t *power_shooter;
    rm_game_ctx_t *game_ctx;
} rm_api_server_cfg_t;

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_api_server_t *rm_api_server_create(const rm_api_server_cfg_t *cfg);
void rm_api_server_destroy(rm_api_server_t *srv);

rm_err_t rm_api_server_start(rm_api_server_t *srv);
void rm_api_server_stop(rm_api_server_t *srv);
int rm_api_server_is_running(const rm_api_server_t *srv);

const char *rm_api_server_error_msg(const rm_api_server_t *srv);
void rm_api_server_work_mode_changed(rm_api_server_t *srv, const char *source);
void rm_api_server_poll(rm_api_server_t *srv);
int rm_api_server_ws_client_count(const rm_api_server_t *srv);
void rm_api_server_set_status(rm_api_server_t *srv, const rm_api_status_t *status);
rm_api_status_t rm_api_server_status(rm_api_server_t *srv);
int rm_api_server_deduct(rm_api_server_t *srv, const char *key,
                         double value, const char *type, int source,
                         int32_t *before, int32_t *after);
uint64_t rm_api_timestamp_ms(void);

struct cJSON;
struct cJSON *rm_api_game_snapshot(rm_api_server_t *srv);
void rm_api_server_event(rm_api_server_t *srv, const char *type,
                         struct cJSON *data, uint64_t timestamp);
struct cJSON *rm_api_server_hits(rm_api_server_t *srv, unsigned limit);

/* Internal accessors for handlers                                     */
/* ------------------------------------------------------------------ */

/* Get configuration pointer (for handler functions) */
const rm_api_server_cfg_t *rm_api_server_get_cfg(const rm_api_server_t *srv);

#ifdef __cplusplus
}
#endif

#endif /* RM_API_API_SERVER_H */
