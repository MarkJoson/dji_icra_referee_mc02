/*
 * RM MC02 v2 - SHA-256 (FIPS 180-4), equivalent to the golden
 * sw_sha256_init/update/final implementation.
 */
#ifndef RM_CRYPTO_SHA256_H
#define RM_CRYPTO_SHA256_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_SHA256_DIGEST_SIZE 32u
#define RM_SHA256_BLOCK_SIZE  64u

typedef struct rm_sha256_ctx {
    uint32_t state[8];
    uint64_t total_bytes;
    uint8_t buffer[RM_SHA256_BLOCK_SIZE];
    size_t buffer_len;
} rm_sha256_ctx_t;

void rm_sha256_init(rm_sha256_ctx_t *ctx);
void rm_sha256_update(rm_sha256_ctx_t *ctx, const void *data, size_t len);
void rm_sha256_final(rm_sha256_ctx_t *ctx, uint8_t digest[RM_SHA256_DIGEST_SIZE]);
void rm_sha256(const void *data, size_t len,
               uint8_t digest[RM_SHA256_DIGEST_SIZE]);
/*
 * Compress an already-padded byte stream (len must be a multiple of 64)
 * without appending SHA-256 padding again.  Used by the ATSHA device model,
 * whose SHA mode 2 receives host-padded final blocks.
 */
void rm_sha256_raw(const void *data, size_t len,
                   uint8_t digest[RM_SHA256_DIGEST_SIZE]);

#ifdef __cplusplus
}
#endif

#endif /* RM_CRYPTO_SHA256_H */
