/*
 * RM MC02 v2 - protocol layer payload encryption.
 *
 * Reproduces protocol_encrypt/protocol_decrypt/protocol_get_kecek/
 * protocol_set_kecek/protocol_encrypt_init from cluster_03_protocol_core.c
 * (golden addresses 0x0043f4e0 .. 0x0043f768):
 *
 *   - crypto mode 1: AES-128 CTR
 *   - crypto mode 2: TEA CFB
 *   - both use the same 16-byte session key and the 16-byte test IV
 *     f0 f1 .. ff (TEA consumes the first 8 IV bytes)
 *   - when encryption is disabled the operation is a plain copy and the
 *     golden status 0x19 is returned
 *   - an unsupported crypto mode returns 0x0d and leaves the output alone
 *   - set_kecek() is only accepted while encryption is disabled and with
 *     exactly 16 bytes; the supplied key is TEA-CFB decrypted with the
 *     built-in AES test key into the active session key
 */
#ifndef RM_PROTO_CIPHER_H
#define RM_PROTO_CIPHER_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_PROTO_KEY_SIZE 16u
#define RM_PROTO_IV_SIZE  16u

/* Golden return codes (not rm_err_t values). */
#define RM_PROTO_ENC_OK       0
#define RM_PROTO_ENC_BAD_MODE 0x0d
#define RM_PROTO_ENC_DISABLED 0x19
#define RM_PROTO_ENC_BAD_LEN  0x18
#define RM_PROTO_ENC_ENABLED  0x1a

typedef struct rm_proto_crypto {
    int enabled;
    uint8_t kecek[RM_PROTO_KEY_SIZE];
    uint8_t key[RM_PROTO_KEY_SIZE];
    uint8_t iv[RM_PROTO_IV_SIZE];
} rm_proto_crypto_t;

void rm_proto_crypto_init(rm_proto_crypto_t *crypto);
int rm_proto_crypto_get_kecek(rm_proto_crypto_t *crypto, uint8_t out[16]);
int rm_proto_crypto_set_kecek(rm_proto_crypto_t *crypto, const uint8_t *kecek,
                              size_t kecek_len);
/* protocol_encrypt_init(): enable encryption with the built-in key. */
int rm_proto_crypto_enable(rm_proto_crypto_t *crypto);

int rm_proto_encrypt(rm_proto_crypto_t *crypto, void *dst, const void *src,
                     size_t len, unsigned crypt_mode);
int rm_proto_decrypt(rm_proto_crypto_t *crypto, void *dst, const void *src,
                     size_t len, unsigned crypt_mode);

#ifdef __cplusplus
}
#endif

#endif /* RM_PROTO_CIPHER_H */
