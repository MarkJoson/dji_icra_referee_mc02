/*
 * RM MC02 v2 - protocol payload encryption (AES-128 CTR / TEA CFB).
 */
#include "rm/proto/cipher.h"

#include <string.h>

#include "rm/crypto/aes_ctr.h"
#include "rm/crypto/tea_cfb.h"

/* Golden constants, verified in .rodata at 0x004743ac / 0x004743bc. */
static const uint8_t k_protocol_test_iv[RM_PROTO_IV_SIZE] = {
    0xf0u, 0xf1u, 0xf2u, 0xf3u, 0xf4u, 0xf5u, 0xf6u, 0xf7u,
    0xf8u, 0xf9u, 0xfau, 0xfbu, 0xfcu, 0xfdu, 0xfeu, 0xffu
};
static const uint8_t k_aes_test_key[RM_PROTO_KEY_SIZE] = {
    0x2bu, 0x7eu, 0x15u, 0x16u, 0x28u, 0xaeu, 0xd2u, 0xa6u,
    0xabu, 0xf7u, 0x15u, 0x88u, 0x09u, 0xcfu, 0x4fu, 0x3cu
};

void rm_proto_crypto_init(rm_proto_crypto_t *crypto)
{
    if (crypto == NULL) {
        return;
    }
    memset(crypto, 0, sizeof(*crypto));
    memcpy(crypto->iv, k_protocol_test_iv, sizeof(crypto->iv));
}

int rm_proto_crypto_get_kecek(rm_proto_crypto_t *crypto, uint8_t out[16])
{
    if (crypto == NULL || out == NULL) {
        return RM_PROTO_ENC_BAD_LEN;
    }
    memcpy(out, crypto->kecek, RM_PROTO_KEY_SIZE);
    return (int)RM_PROTO_KEY_SIZE;
}

int rm_proto_crypto_set_kecek(rm_proto_crypto_t *crypto, const uint8_t *kecek,
                              size_t kecek_len)
{
    rm_tea_cfb_ctx_t tea;

    if (crypto == NULL) {
        return RM_PROTO_ENC_BAD_LEN;
    }
    if (crypto->enabled != 0) {
        return RM_PROTO_ENC_ENABLED;
    }
    if (kecek == NULL || kecek_len != RM_PROTO_KEY_SIZE) {
        return RM_PROTO_ENC_BAD_LEN;
    }
    memcpy(crypto->kecek, kecek, RM_PROTO_KEY_SIZE);
    rm_tea_cfb_init(&tea, k_aes_test_key, k_protocol_test_iv);
    rm_tea_cfb_decrypt(&tea, crypto->key, crypto->kecek, RM_PROTO_KEY_SIZE);
    crypto->enabled = 1;
    return RM_PROTO_ENC_OK;
}

int rm_proto_crypto_enable(rm_proto_crypto_t *crypto)
{
    if (crypto == NULL) {
        return RM_PROTO_ENC_BAD_LEN;
    }
    crypto->enabled = 1;
    memcpy(crypto->key, k_aes_test_key, RM_PROTO_KEY_SIZE);
    return RM_PROTO_ENC_OK;
}

static int crypto_apply(rm_proto_crypto_t *crypto, void *dst, const void *src,
                        size_t len, unsigned crypt_mode, int encrypt)
{
    unsigned mode;

    if (crypto == NULL || (len > 0u && (dst == NULL || src == NULL))) {
        return RM_PROTO_ENC_BAD_MODE;
    }
    if (crypto->enabled == 0) {
        if (len > 0u) {
            memmove(dst, src, len);
        }
        return RM_PROTO_ENC_DISABLED;
    }
    mode = crypt_mode & 7u;
    if (mode == 2u) {
        rm_tea_cfb_ctx_t tea;

        rm_tea_cfb_init(&tea, crypto->key, crypto->iv);
        if (encrypt) {
            rm_tea_cfb_encrypt(&tea, (uint8_t *)dst, (const uint8_t *)src,
                               len);
        } else {
            rm_tea_cfb_decrypt(&tea, (uint8_t *)dst, (const uint8_t *)src,
                               len);
        }
        return RM_PROTO_ENC_OK;
    }
    if (mode == 1u) {
        rm_aes128_ctx_t aes;

        rm_aes128_init(&aes, crypto->key, crypto->iv);
        rm_aes128_ctr_xcrypt(&aes, (uint8_t *)dst, (const uint8_t *)src, len);
        return RM_PROTO_ENC_OK;
    }
    return RM_PROTO_ENC_BAD_MODE;
}

int rm_proto_encrypt(rm_proto_crypto_t *crypto, void *dst, const void *src,
                     size_t len, unsigned crypt_mode)
{
    return crypto_apply(crypto, dst, src, len, crypt_mode, 1);
}

int rm_proto_decrypt(rm_proto_crypto_t *crypto, void *dst, const void *src,
                     size_t len, unsigned crypt_mode)
{
    return crypto_apply(crypto, dst, src, len, crypt_mode, 0);
}
