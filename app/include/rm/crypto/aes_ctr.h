/*
 * RM MC02 v2 - AES-128 in CTR mode, matching the golden
 * AES_init_ctx_iv() / AES_CTR_xcrypt_buffer() byte ordering.
 *
 * The per-block counter is the 16-byte IV treated as a big-endian
 * 128-bit integer (last byte incremented first, carry towards byte 0).
 * Encryption is standard FIPS-197 AES-128 with the round keys stored as
 * 16 consecutive bytes per round.
 */
#ifndef RM_CRYPTO_AES_CTR_H
#define RM_CRYPTO_AES_CTR_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_AES128_KEY_SIZE   16u
#define RM_AES128_BLOCK_SIZE 16u
#define RM_AES128_ROUND_KEYS 176u

typedef struct rm_aes128_ctx {
    uint8_t round_keys[RM_AES128_ROUND_KEYS];
    uint8_t counter[RM_AES128_BLOCK_SIZE];
} rm_aes128_ctx_t;

void rm_aes128_init(rm_aes128_ctx_t *ctx, const uint8_t key[RM_AES128_KEY_SIZE],
                    const uint8_t iv[RM_AES128_BLOCK_SIZE]);
void rm_aes128_set_iv(rm_aes128_ctx_t *ctx,
                      const uint8_t iv[RM_AES128_BLOCK_SIZE]);

/* Raw single-block encryption (kept public for known-answer tests). */
void rm_aes128_encrypt_block(const rm_aes128_ctx_t *ctx,
                             const uint8_t in[RM_AES128_BLOCK_SIZE],
                             uint8_t out[RM_AES128_BLOCK_SIZE]);

/* XOR the AES-CTR keystream into in; out may alias in. */
void rm_aes128_ctr_xcrypt(rm_aes128_ctx_t *ctx, uint8_t *out,
                          const uint8_t *in, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* RM_CRYPTO_AES_CTR_H */
