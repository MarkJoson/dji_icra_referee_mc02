/*
 * RM MC02 v2 - protocol routing table.
 *
 * The 16-entry static table is copied byte for byte from the golden
 * .rodata table at 0x0047422c (protocol_router_init @0x0043fd10 indexes it
 * by the first byte of the route key):
 *
 *   entry  route key  descriptor (7 bytes at entry+10)
 *    0     0x05       00 ff ff ff ff ff ff  -> UART1
 *    1     0x03       00 ff ff ff ff ff ff  -> UART1
 *    2     0x04       00 ff ff ff ff ff ff  -> UART1
 *    3     0x06       00 ff ff ff ff ff ff  -> UART1
 *    4     0x02       00 ff ff ff ff ff ff  -> UART1
 *    5     0x0e       00 ff ff ff ff ff ff  -> UART1
 *    6     0x0f       00 ff ff ff ff ff ff  -> UART1
 *    7     0x10       00 ff ff ff ff ff ff  -> UART1
 *    8     0x08       07 ff ff ff ff ff ff  -> PERIPH_NONE
 *    9     0x80       02 ff ff ff ff ff ff  -> server UDP
 *   10     0x81       01 ff ff ff ff ff ff  -> USB gadget serial
 *   11     0x82       05 ff ff ff ff ff ff  -> log UDP (text)
 *   12     0x83       06 ff ff ff ff ff ff  -> log UDP (binary)
 *   13     0x01       04 ff ff ff ff ff ff  -> UNIX IPC
 *   14     0x93       00 ff ff ff ff ff ff  -> UART1
 *   15     0x00       00 ff ff ff ff ff ff  -> default UART1
 *
 * Port ids / send-object indices are the golden PERIPH_* descriptors at
 * 0x0048a330 (0x44 bytes each):
 *   0 PERIPH_UART1, 1 PERIPH_USB, 2 PERIPH_SVRSOCK, 3 PERIPH_SVRSOCK_RM_TOOL,
 *   4 PERIPH_IPC, 5 PERIPH_SVRSOCK_LOG, 6 PERIPH_SVRSOCK_LOG_BINARY,
 *   7 PERIPH_NONE.
 *
 * Dynamic entries map a source module (route key byte 0 + attribute bits)
 * to the port it last transmitted from.  They expire after 2000 ms, exactly
 * like protocol_port_get_send_object_from_dynamic().
 */
#ifndef RM_PROTO_ROUTER_H
#define RM_PROTO_ROUTER_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum rm_proto_port {
    RM_PROTO_PORT_UART1 = 0,
    RM_PROTO_PORT_USB = 1,
    RM_PROTO_PORT_SERVER = 2,
    RM_PROTO_PORT_RMTOOL = 3,
    RM_PROTO_PORT_IPC = 4,
    RM_PROTO_PORT_LOG = 5,
    RM_PROTO_PORT_LOG_BINARY = 6,
    RM_PROTO_PORT_NONE = 7
} rm_proto_port_t;

#define RM_PROTO_PORT_COUNT 8u
#define RM_PROTO_ROUTE_INFO_LEN 7u
#define RM_PROTO_DYNAMIC_TTL_MS 2000u

typedef struct rm_proto_route {
    uint8_t port; /* send object index, RM_PROTO_PORT_* */
    uint8_t info[RM_PROTO_ROUTE_INFO_LEN];
} rm_proto_route_t;

typedef struct rm_proto_router rm_proto_router_t;

/* Route hook context. */
typedef struct rm_proto_route_ctx {
    uint16_t cmd_id;
    uint32_t route_key;     /* in/out: may be rewritten by the pre hook */
    uint32_t route_key_hi;
    uint8_t allow_dynamic;  /* in/out */
} rm_proto_route_ctx_t;

typedef void (*rm_proto_pre_route_cb_t)(void *user,
                                        rm_proto_route_ctx_t *ctx);
typedef void (*rm_proto_post_route_cb_t)(void *user, uint16_t cmd_id,
                                         uint32_t route_key,
                                         const uint8_t info[RM_PROTO_ROUTE_INFO_LEN]);
/*
 * Called before a dynamic entry is inserted.  Return 0 to veto the insert
 * (the golden update callback clears its flags byte to do the same).
 */
typedef int (*rm_proto_update_route_cb_t)(void *user, uint32_t route_key,
                                          uint32_t target_key,
                                          uint32_t route_info,
                                          uint16_t cmd_id);

const rm_proto_route_t *rm_proto_router_static_table(size_t *count_out);
const char *rm_proto_port_name(rm_proto_port_t port);

rm_proto_router_t *rm_proto_router_create(void);
void rm_proto_router_destroy(rm_proto_router_t *router);

void rm_proto_router_set_hooks(rm_proto_router_t *router,
                               rm_proto_pre_route_cb_t pre,
                               rm_proto_post_route_cb_t post,
                               rm_proto_update_route_cb_t update, void *user);

/*
 * Resolve a route key.  Dynamic entries are consulted first when
 * allow_dynamic is non-zero, then the static table, then the default
 * entry.  The lookup never fails (golden behaviour); RM_ERR_PARAM is only
 * returned for a NULL router/output.
 */
rm_err_t rm_proto_router_lookup(rm_proto_router_t *router,
                                uint32_t route_key, uint8_t allow_dynamic,
                                rm_proto_route_t *route_out);

/* Lookup with the pre/post route hooks from protocol_port_get_send_object_with_callback. */
rm_err_t rm_proto_router_lookup_ctx(rm_proto_router_t *router,
                                    rm_proto_route_ctx_t *ctx,
                                    rm_proto_route_t *route_out);

/*
 * Update (or create) the dynamic map route_key -> target_key.
 * route_info supplies the last three descriptor bytes (golden callers pass
 * 0xffffff00).  Returns RM_OK, RM_ERR_NOMEM or RM_ERR_PARAM.
 */
rm_err_t rm_proto_router_update_dynamic(rm_proto_router_t *router,
                                        uint32_t route_key,
                                        uint32_t target_key,
                                        uint32_t route_info,
                                        uint16_t cmd_id);

/* Drop expired dynamic entries (also done lazily by lookups). */
void rm_proto_router_expire(rm_proto_router_t *router);
size_t rm_proto_router_dynamic_count(rm_proto_router_t *router);

#ifdef __cplusplus
}
#endif

#endif /* RM_PROTO_ROUTER_H */
