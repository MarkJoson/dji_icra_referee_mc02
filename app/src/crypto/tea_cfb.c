/*
 * RM MC02 v2 - TEA-CFB (golden byte/word ordering).
 */
#include "rm/crypto/tea_cfb.h"

#include <string.h>

#include "rm/core/endian.h"

#define RM_TEA_DELTA 0x9e3779b9u

void rm_tea_encrypt_block(uint32_t block[2], const uint32_t key[4])
{
    uint32_t v0 = block[0];
    uint32_t v1 = block[1];
    uint32_t sum = 0u;
    unsigned round;

    for (round = 0; round < RM_TEA_ROUNDS; round++) {
        sum += RM_TEA_DELTA;
        v0 += ((v1 << 4) + key[0]) ^ ((v1 >> 5) + key[1]) ^ (v1 + sum);
        v1 += ((v0 << 4) + key[2]) ^ ((v0 >> 5) + key[3]) ^ (v0 + sum);
    }
    block[0] = v0;
    block[1] = v1;
}

void rm_tea_cfb_init(rm_tea_cfb_ctx_t *ctx, const uint8_t key[RM_TEA_KEY_SIZE],
                     const uint8_t iv[RM_TEA_BLOCK_SIZE])
{
    unsigned i;

    for (i = 0; i < 4u; i++) {
        ctx->key[i] = rm_get_le32(key + i * 4u);
    }
    memcpy(ctx->iv, iv, RM_TEA_BLOCK_SIZE);
}

static void tea_cfb_block(uint8_t feedback[RM_TEA_BLOCK_SIZE],
                          const uint32_t key[4], const uint8_t in[8],
                          uint8_t out[8])
{
    uint32_t words[2];
    uint32_t plain[2];
    unsigned j;

    words[0] = rm_get_le32(feedback);
    words[1] = rm_get_le32(feedback + 4u);
    rm_tea_encrypt_block(words, key);

    plain[0] = rm_get_le32(in);
    plain[1] = rm_get_le32(in + 4u);
    for (j = 0; j < 2u; j++) {
        uint32_t cipher = plain[j] ^ words[j];

        rm_put_le32(out + j * 4u, cipher);
        rm_put_le32(feedback + j * 4u, cipher);
    }
}

void rm_tea_cfb_encrypt(rm_tea_cfb_ctx_t *ctx, uint8_t *out,
                        const uint8_t *in, size_t len)
{
    uint8_t feedback[RM_TEA_BLOCK_SIZE];
    size_t blocks;
    size_t tail;
    size_t i;

    if (len == 0u) {
        return;
    }
    memcpy(feedback, ctx->iv, sizeof(feedback));
    blocks = len / RM_TEA_BLOCK_SIZE;
    tail = len % RM_TEA_BLOCK_SIZE;

    for (i = 0; i < blocks; i++) {
        tea_cfb_block(feedback, ctx->key, in + i * RM_TEA_BLOCK_SIZE,
                      out + i * RM_TEA_BLOCK_SIZE);
    }

    if (tail > 0u) {
        uint8_t padded[RM_TEA_BLOCK_SIZE];
        uint8_t encrypted[RM_TEA_BLOCK_SIZE];

        memset(padded, 0, sizeof(padded));
        memcpy(padded, in + blocks * RM_TEA_BLOCK_SIZE, tail);
        tea_cfb_block(feedback, ctx->key, padded, encrypted);
        memcpy(out + blocks * RM_TEA_BLOCK_SIZE, encrypted, tail);
    }
}

void rm_tea_cfb_decrypt(rm_tea_cfb_ctx_t *ctx, uint8_t *out,
                        const uint8_t *in, size_t len)
{
    uint8_t feedback[RM_TEA_BLOCK_SIZE];
    size_t blocks;
    size_t tail;
    size_t i;

    if (len == 0u) {
        return;
    }
    memcpy(feedback, ctx->iv, sizeof(feedback));
    blocks = len / RM_TEA_BLOCK_SIZE;
    tail = len % RM_TEA_BLOCK_SIZE;

    for (i = 0; i < blocks; i++) {
        const uint8_t *src = in + i * RM_TEA_BLOCK_SIZE;
        uint8_t *dst = out + i * RM_TEA_BLOCK_SIZE;
        uint32_t stream[2];
        uint32_t cipher[2];
        unsigned j;

        stream[0] = rm_get_le32(feedback);
        stream[1] = rm_get_le32(feedback + 4u);
        rm_tea_encrypt_block(stream, ctx->key);

        cipher[0] = rm_get_le32(src);
        cipher[1] = rm_get_le32(src + 4u);
        for (j = 0; j < 2u; j++) {
            rm_put_le32(dst + j * 4u, cipher[j] ^ stream[j]);
            rm_put_le32(feedback + j * 4u, cipher[j]);
        }
    }

    if (tail > 0u) {
        uint8_t padded[RM_TEA_BLOCK_SIZE];
        uint8_t plain[RM_TEA_BLOCK_SIZE];
        uint32_t stream[2];
        uint32_t cipher[2];
        unsigned j;

        memset(padded, 0, sizeof(padded));
        memcpy(padded, in + blocks * RM_TEA_BLOCK_SIZE, tail);

        stream[0] = rm_get_le32(feedback);
        stream[1] = rm_get_le32(feedback + 4u);
        rm_tea_encrypt_block(stream, ctx->key);

        cipher[0] = rm_get_le32(padded);
        cipher[1] = rm_get_le32(padded + 4u);
        for (j = 0; j < 2u; j++) {
            rm_put_le32(plain + j * 4u, cipher[j] ^ stream[j]);
        }
        memcpy(out + blocks * RM_TEA_BLOCK_SIZE, plain, tail);
    }
}
