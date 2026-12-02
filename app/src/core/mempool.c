/*
 * RM MC02 v2 - fixed-block pool with low-water free-byte accounting.
 */
#include "rm/core/mempool.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "rm/osal/osal.h"

#define RM_MEMPOOL_ALIGN 8u

struct rm_mempool {
    uint8_t *memory;
    void **free_stack;
    uint8_t *alloc_map;
    size_t block_size;
    size_t block_count;
    size_t free_count;
    size_t used_blocks;
    size_t free_bytes;
    size_t ever_free_bytes;
    rm_mutex_t mutex;
};

static size_t align_block_size(size_t size)
{
    size_t mask = (size_t)RM_MEMPOOL_ALIGN - 1u;

    if (size == 0u) {
        return 0u;
    }
    if (size > SIZE_MAX - mask) {
        return 0u;
    }
    return (size + mask) & ~mask;
}

rm_mempool_t *rm_mempool_create(size_t block_size, size_t block_count)
{
    rm_mempool_t *pool;
    size_t aligned;
    size_t i;

    aligned = align_block_size(block_size);
    if (aligned == 0u || block_count == 0u) {
        return NULL;
    }
    if (aligned > SIZE_MAX / block_count) {
        return NULL;
    }
    pool = (rm_mempool_t *)calloc(1u, sizeof(*pool));
    if (pool == NULL) {
        return NULL;
    }
    pool->memory = (uint8_t *)malloc(aligned * block_count);
    pool->free_stack = (void **)malloc(sizeof(void *) * block_count);
    pool->alloc_map = (uint8_t *)calloc(block_count, 1u);
    if (pool->memory == NULL || pool->free_stack == NULL ||
        pool->alloc_map == NULL) {
        free(pool->memory);
        free(pool->free_stack);
        free(pool->alloc_map);
        free(pool);
        return NULL;
    }
    pool->block_size = aligned;
    pool->block_count = block_count;
    pool->free_count = block_count;
    pool->used_blocks = 0u;
    pool->free_bytes = aligned * block_count;
    pool->ever_free_bytes = pool->free_bytes;
    for (i = 0; i < block_count; i++) {
        pool->free_stack[i] = pool->memory + i * aligned;
    }
    if (rm_mutex_init(&pool->mutex) != RM_OK) {
        free(pool->memory);
        free(pool->free_stack);
        free(pool->alloc_map);
        free(pool);
        return NULL;
    }
    return pool;
}

void rm_mempool_destroy(rm_mempool_t *pool)
{
    if (pool == NULL) {
        return;
    }
    (void)rm_mutex_destroy(&pool->mutex);
    free(pool->memory);
    free(pool->free_stack);
    free(pool->alloc_map);
    free(pool);
}

void *rm_mempool_alloc(rm_mempool_t *pool)
{
    void *block;

    if (pool == NULL) {
        return NULL;
    }
    (void)rm_mutex_lock(&pool->mutex);
    if (pool->free_count == 0u) {
        (void)rm_mutex_unlock(&pool->mutex);
        return NULL;
    }
    pool->free_count--;
    block = pool->free_stack[pool->free_count];
    pool->used_blocks++;
    pool->free_bytes -= pool->block_size;
    if (pool->free_bytes < pool->ever_free_bytes) {
        pool->ever_free_bytes = pool->free_bytes;
    }
    pool->alloc_map[((uint8_t *)block - pool->memory) / pool->block_size] = 1u;
    (void)rm_mutex_unlock(&pool->mutex);
    return block;
}

static int mempool_owns(const rm_mempool_t *pool, const void *block,
                        size_t *index)
{
    uintptr_t base;
    uintptr_t addr;
    uintptr_t offset;

    if (block == NULL) {
        return 0;
    }
    base = (uintptr_t)pool->memory;
    addr = (uintptr_t)block;
    if (addr < base) {
        return 0;
    }
    offset = addr - base;
    if (offset >= pool->block_size * pool->block_count) {
        return 0;
    }
    if ((offset % pool->block_size) != 0u) {
        return 0;
    }
    if (index != NULL) {
        *index = (size_t)(offset / pool->block_size);
    }
    return 1;
}

rm_err_t rm_mempool_free(rm_mempool_t *pool, void *block)
{
    size_t index = 0;

    if (pool == NULL) {
        return RM_ERR_PARAM;
    }
    if (!mempool_owns(pool, block, &index)) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&pool->mutex);
    if (pool->alloc_map[index] == 0u) {
        (void)rm_mutex_unlock(&pool->mutex);
        return RM_ERR_PARAM; /* double free or never allocated */
    }
    pool->alloc_map[index] = 0u;
    pool->free_stack[pool->free_count] = block;
    pool->free_count++;
    pool->used_blocks--;
    pool->free_bytes += pool->block_size;
    (void)rm_mutex_unlock(&pool->mutex);
    return RM_OK;
}

size_t rm_mempool_block_size(const rm_mempool_t *pool)
{
    return pool == NULL ? 0u : pool->block_size;
}

size_t rm_mempool_capacity(const rm_mempool_t *pool)
{
    if (pool == NULL) {
        return 0u;
    }
    return pool->block_size * pool->block_count;
}

size_t rm_mempool_free_bytes(rm_mempool_t *pool)
{
    size_t value;

    if (pool == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&pool->mutex);
    value = pool->free_bytes;
    (void)rm_mutex_unlock(&pool->mutex);
    return value;
}

size_t rm_mempool_ever_free_bytes(rm_mempool_t *pool)
{
    size_t value;

    if (pool == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&pool->mutex);
    value = pool->ever_free_bytes;
    (void)rm_mutex_unlock(&pool->mutex);
    return value;
}

void rm_mempool_get_stats(rm_mempool_t *pool, rm_mempool_stats_t *stats)
{
    if (stats == NULL) {
        return;
    }
    memset(stats, 0, sizeof(*stats));
    if (pool == NULL) {
        return;
    }
    (void)rm_mutex_lock(&pool->mutex);
    stats->block_size = pool->block_size;
    stats->block_count = pool->block_count;
    stats->used_blocks = pool->used_blocks;
    stats->free_blocks = pool->free_count;
    stats->free_bytes = pool->free_bytes;
    stats->ever_free_bytes = pool->ever_free_bytes;
    stats->capacity_bytes = pool->block_size * pool->block_count;
    (void)rm_mutex_unlock(&pool->mutex);
}
