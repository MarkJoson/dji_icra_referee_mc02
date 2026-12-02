/*
 * RM MC02 v2 - TEA in CFB mode, matching tea_init_ctx_iv() /
 * tea_cfb_encrypt() / tea_cfb_decrypt() from the golden app.
 *
 * Golden semantics (verified from cluster_14_crypto_algo.c and the MIPS
 * disassembly at 0x440480):
 *   - key and IV byte strings are interpreted as little-endian uint32
 *     words (tea_init_ctx_iv() reverses each 4-byte group before the
 *     big-endian MIPS loads).
 *   - plaintext/ciphertext is likewise processed as little-endian words.
 *   - the block function is classic TEA with delta 0x9e3779b9 and
 *     exactly 16 rounds (sum stops at 16 * delta == 0xe3779b90).
 *   - CFB feedback is the ciphertext word; partial trailing blocks are
 *     zero padded when encrypting and truncated on output.
 *   - encrypt/decrypt always restart from ctx->iv (the context IV is not
 *     advanced by the golden implementation).
 */
#ifndef RM_CRYPTO_TEA_CFB_H
#define RM_CRYPTO_TEA_CFB_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_TEA_KEY_SIZE   16u
#define RM_TEA_BLOCK_SIZE 8u
#define RM_TEA_ROUNDS     16u

typedef struct rm_tea_cfb_ctx {
    uint32_t key[4];
    uint8_t iv[RM_TEA_BLOCK_SIZE];
} rm_tea_cfb_ctx_t;

void rm_tea_cfb_init(rm_tea_cfb_ctx_t *ctx, const uint8_t key[RM_TEA_KEY_SIZE],
                     const uint8_t iv[RM_TEA_BLOCK_SIZE]);

/* Raw TEA block encryption used by the CFB layer. */
void rm_tea_encrypt_block(uint32_t block[2], const uint32_t key[4]);

void rm_tea_cfb_encrypt(rm_tea_cfb_ctx_t *ctx, uint8_t *out,
                        const uint8_t *in, size_t len);
void rm_tea_cfb_decrypt(rm_tea_cfb_ctx_t *ctx, uint8_t *out,
                        const uint8_t *in, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* RM_CRYPTO_TEA_CFB_H */
