/*
 * RM MC02 v2 - API Request Handlers
 *
 * REST API endpoint implementations.
 */
#ifndef RM_API_API_HANDLERS_H
#define RM_API_API_HANDLERS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Forward declarations */
struct mg_connection;
struct mg_http_message;
typedef struct rm_api_server rm_api_server_t;

/* ------------------------------------------------------------------ */
/* Status & Monitoring APIs (GET only)                                */
/* ------------------------------------------------------------------ */

void rm_api_handle_get_status_summary(struct mg_connection *c,
                                      struct mg_http_message *hm,
                                      rm_api_server_t *srv);

void rm_api_handle_get_game_state(struct mg_connection *c,
                                  struct mg_http_message *hm,
                                  rm_api_server_t *srv);

void rm_api_handle_get_armor_hits(struct mg_connection *c,
                                  struct mg_http_message *hm,
                                  rm_api_server_t *srv);

void rm_api_handle_get_modules_status(struct mg_connection *c,
                                      struct mg_http_message *hm,
                                      rm_api_server_t *srv);

/* ------------------------------------------------------------------ */
/* Game Control APIs (PUT/POST)                                        */
/* ------------------------------------------------------------------ */

void rm_api_handle_put_work_mode(struct mg_connection *c,
                                 struct mg_http_message *hm,
                                 rm_api_server_t *srv);

void rm_api_handle_put_hp(struct mg_connection *c,
                          struct mg_http_message *hm,
                          rm_api_server_t *srv);

void rm_api_handle_post_damage(struct mg_connection *c,
                               struct mg_http_message *hm,
                               rm_api_server_t *srv);

void rm_api_handle_put_shooter_limits(struct mg_connection *c,
                                      struct mg_http_message *hm,
                                      rm_api_server_t *srv);

/* ------------------------------------------------------------------ */
/* Configuration APIs (GET/PUT)                                        */
/* ------------------------------------------------------------------ */

void rm_api_handle_get_config(struct mg_connection *c,
                              struct mg_http_message *hm,
                              rm_api_server_t *srv);

void rm_api_handle_put_config(struct mg_connection *c,
                              struct mg_http_message *hm,
                              rm_api_server_t *srv);

/* ------------------------------------------------------------------ */
/* Light Control APIs (PUT/POST)                                       */
/* ------------------------------------------------------------------ */

void rm_api_handle_get_lights_status(struct mg_connection *, struct mg_http_message *,
                                     rm_api_server_t *);

void rm_api_handle_put_lights_effect(struct mg_connection *c,
                                     struct mg_http_message *hm,
                                     rm_api_server_t *srv);

void rm_api_handle_post_lights_channel(struct mg_connection *c,
                                       struct mg_http_message *hm,
                                       rm_api_server_t *srv);

/* ------------------------------------------------------------------ */
/* Documentation Endpoint                                              */
/* ------------------------------------------------------------------ */

void rm_api_handle_get_docs(struct mg_connection *c,
                            struct mg_http_message *hm,
                            rm_api_server_t *srv);

#ifdef __cplusplus
}
#endif

#endif /* RM_API_API_HANDLERS_H */
