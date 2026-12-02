/*
 * RM MC02 v2 - host-side CryptoAuth software crypto.
 *
 * Pure software equivalents of the golden atcah_* helpers (cluster_13,
 * addresses 0x00437770 .. 0x00438cec).  They operate on a caller-owned
 * TempKey image so the full MAC / CheckMac / GenDig / decrypt handshake
 * can be validated without touching the device.
 */
#ifndef RM_SECURITY_ATCAH_H
#define RM_SECURITY_ATCAH_H

#include <stddef.h>
#include <stdint.h>

#include "rm/crypto/sha256.h"
#include "rm/security/atca_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_ATCA_KEY_SIZE       32u
#define RM_ATCA_NUMIN_SIZE     20u
#define RM_ATCA_OTHER_SIZE     13u
#define RM_ATCA_TEMPKEY_BYTES  32u

/*
 * TempKey image.  Field semantics are the golden flag bits at tempkey+0x20:
 *   valid          bit 7   (TempKey value is usable)
 *   is_key_id      bit 27  (source was a key id / mode bit 2)
 *   gen_dig_data   bit 10  (GenDig output present)
 *   decrypt_ready  bit 22  (value may be used by atcah_decrypt)
 */
typedef struct rm_atcah_tempkey {
    uint8_t value[RM_ATCA_TEMPKEY_BYTES];
    uint8_t valid;
    uint8_t is_key_id;
    uint8_t gen_dig_data;
    uint8_t decrypt_ready;
    uint8_t key_id;
} rm_atcah_tempkey_t;

typedef struct rm_atcah_nonce_params {
    uint8_t mode;
    const uint8_t *nonce_in; /* 20 bytes for modes 0/1, 32 for mode 3 */
    const uint8_t *rand_out; /* 32 bytes, modes 0/1 */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_nonce_params_t;

typedef struct rm_atcah_mac_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *challenge;  /* 32 bytes, used when !(mode & 1) */
    const uint8_t *key;        /* 32 bytes, used when !(mode & 2) */
    const uint8_t *response;   /* 32-byte include buffer (mode bits 0x10/0x20) */
    const uint8_t *other_data; /* 13 bytes */
    uint8_t *mac_out;          /* 32-byte digest output */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_mac_params_t;

typedef struct rm_atcah_check_mac_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *num_in;       /* 13-byte command tail */
    const uint8_t *challenge;    /* 32 bytes, used when !(mode & 1) */
    uint8_t *mac_out;            /* 32-byte digest output */
    const uint8_t *other_data;   /* 13 bytes (typically the chip serial) */
    const uint8_t *other_data8;  /* 8 bytes, used when mode & 0x20 */
    const uint8_t *key;          /* 32 bytes, used when !(mode & 2) */
    const uint8_t *copy_src;     /* copied into TempKey when (mode & 0xfb) == 1 */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_check_mac_params_t;

typedef struct rm_atcah_hmac_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *key;        /* 32 bytes */
    const uint8_t *num_in;     /* 13 bytes */
    const uint8_t *other_data; /* 13 bytes */
    uint8_t *digest_out;       /* 32 bytes */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_hmac_params_t;

typedef struct rm_atcah_gen_dig_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *other_data; /* 4 bytes for mode 2 */
    const uint8_t *num_in;     /* 13-byte command tail */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_gen_dig_params_t;

typedef struct rm_atcah_gen_mac_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *data;     /* 32 bytes */
    const uint8_t *num_in;   /* 13 bytes */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_gen_mac_params_t;

typedef struct rm_atcah_write_auth_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *num_in;     /* 13 bytes */
    uint8_t *enc_data;         /* in/out: 32 bytes */
    const uint8_t *data;       /* 32 bytes plaintext */
    uint8_t *mac_out;          /* 32 bytes or NULL */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_write_auth_params_t;

typedef struct rm_atcah_privwrite_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *num_in;   /* 13 bytes */
    uint8_t *enc_data;       /* in/out: 36 bytes */
    const uint8_t *data;     /* 36 bytes plaintext */
    uint8_t *mac_out;        /* 32 bytes or NULL */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_privwrite_params_t;

typedef struct rm_atcah_derive_key_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *num_in;   /* 13 bytes */
    const uint8_t *data;     /* 32 bytes */
    uint8_t *digest_out;     /* 32 bytes */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_derive_key_params_t;

typedef struct rm_atcah_derive_key_mac_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *num_in;   /* 13 bytes */
    const uint8_t *data;     /* 32 bytes */
    uint8_t *digest_out;     /* 32 bytes */
} rm_atcah_derive_key_mac_params_t;

typedef struct rm_atcah_decrypt_params {
    uint8_t *data;                  /* 32 bytes in/out */
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_decrypt_params_t;

typedef struct rm_atcah_gen_key_params {
    uint8_t mode;
    uint16_t key_id;
    const uint8_t *num_in;     /* 13 bytes */
    const uint8_t *other_data; /* 3 bytes */
    const uint8_t *private_key;/* up to 0x57 bytes */
    size_t private_len;
    rm_atcah_tempkey_t *tempkey;
} rm_atcah_gen_key_params_t;

typedef struct rm_atcah_sign_internal_params {
    uint8_t mode;
    uint16_t key_id;
    uint16_t slot;
    uint16_t misc;
    const uint8_t *num_in;   /* 13 bytes */
    rm_atcah_tempkey_t *tempkey;
    uint8_t *hash_out;       /* 55 bytes or NULL */
    uint8_t *cmd_out;        /* 19 bytes or NULL */
} rm_atcah_sign_internal_params_t;

int rm_atcah_nonce(rm_atcah_nonce_params_t *params);
int rm_atcah_mac(rm_atcah_mac_params_t *params);
int rm_atcah_check_mac(rm_atcah_check_mac_params_t *params);
int rm_atcah_hmac(rm_atcah_hmac_params_t *params);
int rm_atcah_gen_dig(rm_atcah_gen_dig_params_t *params);
int rm_atcah_gen_mac(rm_atcah_gen_mac_params_t *params);
int rm_atcah_write_auth_mac(rm_atcah_write_auth_params_t *params);
int rm_atcah_privwrite_auth_mac(rm_atcah_privwrite_params_t *params);
int rm_atcah_derive_key(rm_atcah_derive_key_params_t *params);
int rm_atcah_derive_key_mac(rm_atcah_derive_key_mac_params_t *params);
int rm_atcah_decrypt(rm_atcah_decrypt_params_t *params);
int rm_atcah_sha256(const void *data, size_t len,
                    uint8_t digest[RM_SHA256_DIGEST_SIZE]);
int rm_atcah_gen_key_msg(rm_atcah_gen_key_params_t *params);
int rm_atcah_config_to_sign_internal(uint8_t *sign_params,
                                     const uint8_t *config_data);
int rm_atcah_sign_internal_msg(rm_atcah_sign_internal_params_t *params);

/*
 * atcah_check_mac()'s CheckMac message expansion, exposed for the mock
 * device responder so both sides hash identical bytes.
 */
void rm_atcah_build_checkmac_message(
    const uint8_t *num_in13, const uint8_t *other13,
    const uint8_t *other8, int use_other8, uint8_t out[24]);

/* MAC message helper used by the device responder (mode 0 one-shot MAC). */
void rm_atcah_build_mac_message(uint8_t mode, uint16_t key_id,
                                const uint8_t *response,
                                const uint8_t *other13, uint8_t out[24]);

#ifdef __cplusplus
}
#endif

#endif /* RM_SECURITY_ATCAH_H */
