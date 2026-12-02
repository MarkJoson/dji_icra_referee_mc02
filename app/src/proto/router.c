/*
 * RM MC02 v2 - static + dynamic protocol routing.
 */
#include "rm/proto/router.h"

#include <stdlib.h>
#include <string.h>

#include "rm/osal/osal.h"

#define RM_ROUTE_DESC_FF 0xffu

typedef struct rm_proto_dynamic_entry {
    uint16_t key16; /* route key bytes 2..3 (module type, attribute byte) */
    uint8_t target; /* destination send object index */
    uint8_t info[RM_PROTO_ROUTE_INFO_LEN];
    uint64_t last_ms;
    struct rm_proto_dynamic_entry *next;
} rm_proto_dynamic_entry_t;

struct rm_proto_router {
    rm_mutex_t mutex;
    rm_proto_dynamic_entry_t *dynamic_head;
    uint8_t index_map[256];
    rm_proto_pre_route_cb_t pre_cb;
    rm_proto_post_route_cb_t post_cb;
    rm_proto_update_route_cb_t update_cb;
    void *hook_user;
};

static const rm_proto_route_t k_static_routes[16] = {
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x07u, {0x07u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x02u, {0x02u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x01u, {0x01u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x05u, {0x05u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x06u, {0x06u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x04u, {0x04u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}},
    {0x00u, {0x00u, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu}}
};

/* Route key for each static entry, in table order (bytes at entry+8). */
static const uint8_t k_static_keys[16] = {
    0x05u, 0x03u, 0x04u, 0x06u, 0x02u, 0x0eu, 0x0fu, 0x10u,
    0x08u, 0x80u, 0x81u, 0x82u, 0x83u, 0x01u, 0x93u, 0x00u
};

const rm_proto_route_t *rm_proto_router_static_table(size_t *count_out)
{
    if (count_out != NULL) {
        *count_out = RM_ARRAY_SIZE(k_static_routes);
    }
    return k_static_routes;
}

const char *rm_proto_port_name(rm_proto_port_t port)
{
    static const char *const names[RM_PROTO_PORT_COUNT] = {
        "PERIPH_UART1", "PERIPH_USB", "PERIPH_SVRSOCK",
        "PERIPH_SVRSOCK_RM_TOOL", "PERIPH_IPC", "PERIPH_SVRSOCK_LOG",
        "PERIPH_SVRSOCK_LOG_BINARY", "PERIPH_NONE"
    };

    if ((unsigned)port >= RM_PROTO_PORT_COUNT) {
        return "PERIPH_NONE";
    }
    return names[port];
}

rm_proto_router_t *rm_proto_router_create(void)
{
    rm_proto_router_t *router;
    size_t i;

    router = (rm_proto_router_t *)calloc(1u, sizeof(*router));
    if (router == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&router->mutex) != RM_OK) {
        free(router);
        return NULL;
    }
    /* protocol_router_init(): memset(index_map, 0xff, 0xff). */
    memset(router->index_map, 0xff, sizeof(router->index_map));
    for (i = 0; i < RM_ARRAY_SIZE(k_static_routes); i++) {
        router->index_map[k_static_keys[i]] = (uint8_t)i;
    }
    return router;
}

void rm_proto_router_destroy(rm_proto_router_t *router)
{
    rm_proto_dynamic_entry_t *entry;

    if (router == NULL) {
        return;
    }
    entry = router->dynamic_head;
    while (entry != NULL) {
        rm_proto_dynamic_entry_t *next = entry->next;

        free(entry);
        entry = next;
    }
    (void)rm_mutex_destroy(&router->mutex);
    free(router);
}

void rm_proto_router_set_hooks(rm_proto_router_t *router,
                               rm_proto_pre_route_cb_t pre,
                               rm_proto_post_route_cb_t post,
                               rm_proto_update_route_cb_t update, void *user)
{
    if (router == NULL) {
        return;
    }
    (void)rm_mutex_lock(&router->mutex);
    router->pre_cb = pre;
    router->post_cb = post;
    router->update_cb = update;
    router->hook_user = user;
    (void)rm_mutex_unlock(&router->mutex);
}

/* Caller holds router->mutex. */
static const rm_proto_route_t *lookup_static_locked(
    const rm_proto_router_t *router, uint32_t route_key)
{
    uint8_t idx = router->index_map[(route_key >> 24) & 0xffu];

    if (idx != 0xffu && idx < RM_ARRAY_SIZE(k_static_routes)) {
        return &k_static_routes[idx];
    }
    return &k_static_routes[RM_ARRAY_SIZE(k_static_routes) - 1u];
}

static void expire_locked(rm_proto_router_t *router, uint64_t now)
{
    rm_proto_dynamic_entry_t **link = &router->dynamic_head;

    while (*link != NULL) {
        rm_proto_dynamic_entry_t *entry = *link;

        if (now - entry->last_ms >= (uint64_t)RM_PROTO_DYNAMIC_TTL_MS + 1u) {
            *link = entry->next;
            free(entry);
        } else {
            link = &entry->next;
        }
    }
}

rm_err_t rm_proto_router_lookup(rm_proto_router_t *router,
                                uint32_t route_key, uint8_t allow_dynamic,
                                rm_proto_route_t *route_out)
{
    rm_proto_dynamic_entry_t *entry;
    const rm_proto_route_t *stat;
    uint64_t now;

    if (router == NULL || route_out == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&router->mutex);
    now = rm_now_ms();
    if (allow_dynamic != 0u) {
        entry = router->dynamic_head;
        while (entry != NULL) {
            rm_proto_dynamic_entry_t *next = entry->next;

            if (now - entry->last_ms >=
                (uint64_t)RM_PROTO_DYNAMIC_TTL_MS + 1u) {
                entry = next;
                continue;
            }
            if ((uint8_t)(entry->key16 >> 8) ==
                    (uint8_t)(route_key >> 24) &&
                (entry->key16 & 0x1fu) ==
                    (uint16_t)((route_key >> 16) & 0x1fu)) {
                route_out->port = entry->target;
                memcpy(route_out->info, entry->info,
                       RM_PROTO_ROUTE_INFO_LEN);
                (void)rm_mutex_unlock(&router->mutex);
                return RM_OK;
            }
            entry = next;
        }
    }
    stat = lookup_static_locked(router, route_key);
    *route_out = *stat;
    (void)rm_mutex_unlock(&router->mutex);
    return RM_OK;
}

rm_err_t rm_proto_router_lookup_ctx(rm_proto_router_t *router,
                                    rm_proto_route_ctx_t *ctx,
                                    rm_proto_route_t *route_out)
{
    rm_proto_pre_route_cb_t pre = NULL;
    rm_proto_post_route_cb_t post = NULL;
    void *hook_user = NULL;
    rm_err_t rc;

    if (router == NULL || ctx == NULL || route_out == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&router->mutex);
    pre = router->pre_cb;
    post = router->post_cb;
    hook_user = router->hook_user;
    (void)rm_mutex_unlock(&router->mutex);

    if (pre != NULL) {
        pre(hook_user, ctx);
    }
    rc = rm_proto_router_lookup(router, ctx->route_key, ctx->allow_dynamic,
                                route_out);
    if (post != NULL) {
        post(hook_user, ctx->cmd_id, ctx->route_key, route_out->info);
    }
    return rc;
}

rm_err_t rm_proto_router_update_dynamic(rm_proto_router_t *router,
                                        uint32_t route_key,
                                        uint32_t target_key,
                                        uint32_t route_info,
                                        uint16_t cmd_id)
{
    rm_proto_dynamic_entry_t *entry;
    const rm_proto_route_t *stat;
    rm_proto_update_route_cb_t update_cb;
    void *hook_user;
    uint64_t now;
    uint8_t src_key = (uint8_t)(route_key >> 24);
    uint16_t src_attr5 = (uint16_t)((route_key >> 16) & 0x1fu);
    uint8_t target = (uint8_t)(target_key >> 24);

    if (router == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&router->mutex);
    update_cb = router->update_cb;
    hook_user = router->hook_user;
    (void)rm_mutex_unlock(&router->mutex);

    if (update_cb != NULL &&
        update_cb(hook_user, route_key, target_key, route_info, cmd_id) == 0) {
        return RM_OK;
    }

    (void)rm_mutex_lock(&router->mutex);
    now = rm_now_ms();
    expire_locked(router, now);
    for (entry = router->dynamic_head; entry != NULL; entry = entry->next) {
        if (entry->target == target &&
            (uint8_t)(entry->key16 >> 8) == src_key &&
            (entry->key16 & 0x1fu) == src_attr5) {
            entry->last_ms = now;
            (void)rm_mutex_unlock(&router->mutex);
            return RM_OK;
        }
    }

    stat = lookup_static_locked(router, route_key);
    if (stat->port != target) {
        entry = (rm_proto_dynamic_entry_t *)calloc(1u, sizeof(*entry));
        if (entry == NULL) {
            (void)rm_mutex_unlock(&router->mutex);
            return RM_ERR_NOMEM;
        }
        entry->key16 = (uint16_t)((route_key >> 16) & 0xffffu);
        entry->target = target;
        entry->info[0] = (uint8_t)(target_key >> 24);
        entry->info[1] = (uint8_t)(target_key >> 16);
        entry->info[2] = (uint8_t)(target_key >> 8);
        entry->info[3] = (uint8_t)target_key;
        entry->info[4] = (uint8_t)(route_info >> 24);
        entry->info[5] = (uint8_t)(route_info >> 16);
        entry->info[6] = (uint8_t)(route_info >> 8);
        entry->last_ms = now;
        entry->next = router->dynamic_head;
        router->dynamic_head = entry;
    }
    (void)rm_mutex_unlock(&router->mutex);
    return RM_OK;
}

void rm_proto_router_expire(rm_proto_router_t *router)
{
    if (router == NULL) {
        return;
    }
    (void)rm_mutex_lock(&router->mutex);
    expire_locked(router, rm_now_ms());
    (void)rm_mutex_unlock(&router->mutex);
}

size_t rm_proto_router_dynamic_count(rm_proto_router_t *router)
{
    rm_proto_dynamic_entry_t *entry;
    size_t count = 0u;

    if (router == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&router->mutex);
    expire_locked(router, rm_now_ms());
    for (entry = router->dynamic_head; entry != NULL; entry = entry->next) {
        count++;
    }
    (void)rm_mutex_unlock(&router->mutex);
    return count;
}
