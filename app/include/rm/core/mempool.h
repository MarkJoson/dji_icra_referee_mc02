/*
 * RM MC02 v2 - fixed-block memory pool with free-byte accounting.
 *
 * Behaves like the golden heap for statistics purposes:
 *   free_bytes     - currently unallocated bytes
 *   ever_free_bytes- low-water mark (minimum free_bytes ever observed),
 *                    i.e. heap_get_ever_free() semantics used by
 *                    protocol_port_get_mem_ever_free().
 */
#ifndef RM_CORE_MEMPOOL_H
#define RM_CORE_MEMPOOL_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_mempool rm_mempool_t;

typedef struct rm_mempool_stats {
    size_t block_size;      /* effective (aligned) block stride */
    size_t block_count;
    size_t used_blocks;
    size_t free_blocks;
    size_t free_bytes;      /* current free bytes */
    size_t ever_free_bytes; /* minimum free bytes ever seen */
    size_t capacity_bytes;  /* block_size * block_count */
} rm_mempool_stats_t;

/* block_size is rounded up to pointer alignment; block_count must be > 0. */
rm_mempool_t *rm_mempool_create(size_t block_size, size_t block_count);
void rm_mempool_destroy(rm_mempool_t *pool);

/* Returns NULL when the pool is exhausted. */
void *rm_mempool_alloc(rm_mempool_t *pool);

/* Returns RM_ERR_PARAM for pointers not owned by the pool. */
rm_err_t rm_mempool_free(rm_mempool_t *pool, void *block);

size_t rm_mempool_block_size(const rm_mempool_t *pool);
size_t rm_mempool_capacity(const rm_mempool_t *pool);
size_t rm_mempool_free_bytes(rm_mempool_t *pool);
size_t rm_mempool_ever_free_bytes(rm_mempool_t *pool);

void rm_mempool_get_stats(rm_mempool_t *pool, rm_mempool_stats_t *stats);

#ifdef __cplusplus
}
#endif

#endif /* RM_CORE_MEMPOOL_H */
