/*
 * RM MC02 v2 - CryptoAuth client API (cluster_12_atcab.c equivalents).
 *
 * All functions return RM_ATCA_SUCCESS (0) or a positive RM_ATCA status.
 */
#ifndef RM_SECURITY_ATCAB_H
#define RM_SECURITY_ATCAB_H

#include <stddef.h>
#include <stdint.h>

#include "rm/security/atca_transport.h"
#include "rm/security/atca_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_ATCAB_SERIAL_SIZE 9u
#define RM_ATCAB_CONFIG_SIZE 0x58u

typedef struct rm_atcab {
    rm_atca_transport_t transport;
    int opened;
} rm_atcab_t;

int rm_atcab_open(rm_atcab_t *ctx, rm_hal_t *hal);
void rm_atcab_close(rm_atcab_t *ctx);
int rm_atcab_version(char *version_str, size_t cap);
int rm_atcab_release(rm_atcab_t *ctx);

/* ---- discovery / random ---- */
int rm_atcab_info(rm_atcab_t *ctx, uint8_t info[4]);
int rm_atcab_random(rm_atcab_t *ctx, uint8_t rand_out[32]);
int rm_atcab_genkey_base(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                         const uint8_t *other_data, uint8_t *pubkey_out);
int rm_atcab_genkey(rm_atcab_t *ctx, uint16_t key_id, uint8_t *pubkey_out);
int rm_atcab_get_pubkey(rm_atcab_t *ctx, uint16_t key_id,
                        uint8_t *pubkey_out);
int rm_atcab_read_pubkey(rm_atcab_t *ctx, uint16_t slot,
                         uint8_t *pubkey);
int rm_atcab_write_pubkey(rm_atcab_t *ctx, uint16_t slot,
                          const uint8_t *pubkey);
int rm_atcab_read_sig(rm_atcab_t *ctx, uint16_t key_id, uint8_t *signature);

/* ---- nonce / challenge ---- */
int rm_atcab_challenge(rm_atcab_t *ctx, const uint8_t challenge[32]);
int rm_atcab_challenge_seed_update(rm_atcab_t *ctx, const uint8_t *seed,
                                   uint8_t *seed_digest);
int rm_atcab_nonce_base(rm_atcab_t *ctx, uint8_t nonce_mode,
                        const void *nonce_in, void *nonce_out);
int rm_atcab_nonce_rand(rm_atcab_t *ctx, const uint8_t seed[20],
                        uint8_t rand_out[32]);

/* ---- MAC / CheckMac / HMAC / DeriveKey ---- */
int rm_atcab_mac(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                 const void *challenge, uint8_t mac_out[32]);
int rm_atcab_checkmac(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                      const void *challenge, const uint8_t response[32],
                      const void *other_data);
int rm_atcab_hmac(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                  uint8_t digest_out[32]);
int rm_atcab_gendig(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                    const void *other_data, uint8_t other_data_size);
int rm_atcab_derivekey(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                       const void *mac_in);

/* ---- zone access ---- */
int rm_atcab_get_addr(uint8_t zone, uint16_t slot, uint8_t block,
                      uint8_t offset, uint16_t *addr_out);
int rm_atcab_read_data(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                       uint8_t block, uint8_t offset, void *read_buf,
                       uint8_t read_size);
int rm_atcab_read_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                       uint8_t block, uint8_t offset, void *data,
                       uint8_t data_size);
int rm_atcab_write(rm_atcab_t *ctx, uint8_t zone, uint16_t address,
                   const void *data, const void *mac);
int rm_atcab_write_data(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                        uint8_t block, uint8_t offset, const void *data,
                        uint8_t data_size);
int rm_atcab_write_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                        uint8_t block, uint8_t offset, const void *data,
                        uint8_t data_size);
int rm_atcab_read_bytes_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                             uint32_t offset, void *data, uint32_t length);
int rm_atcab_write_bytes_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                              uint32_t offset, const void *data,
                              uint32_t length);
int rm_atcab_read_serial_number(rm_atcab_t *ctx,
                                uint8_t serial[RM_ATCAB_SERIAL_SIZE]);
int rm_atcab_get_zone_size(uint8_t zone, uint16_t slot,
                           uint32_t *zone_size_out);
int rm_atcab_is_slot_locked(rm_atcab_t *ctx, uint16_t slot, int *locked_out);
int rm_atcab_is_locked(rm_atcab_t *ctx, uint8_t zone, int *locked_out);
int rm_atcab_read_config_zone(rm_atcab_t *ctx, uint8_t config[0x58]);
int rm_atcab_write_config_zone(rm_atcab_t *ctx, const uint8_t *config_data);
int rm_atcab_cmp_config_zone(rm_atcab_t *ctx, const uint8_t *config_data,
                             int *is_equal_out);

/* ---- locking ---- */
int rm_atcab_lock(rm_atcab_t *ctx, uint8_t zone, uint16_t crc);
int rm_atcab_lock_config_zone(rm_atcab_t *ctx);
int rm_atcab_lock_config_zone_crc(rm_atcab_t *ctx, uint16_t crc);
int rm_atcab_lock_data_zone(rm_atcab_t *ctx);
int rm_atcab_lock_data_zone_crc(rm_atcab_t *ctx, uint16_t crc);
int rm_atcab_lock_data_slot(rm_atcab_t *ctx, uint16_t slot);

/* ---- sign / verify ---- */
int rm_atcab_sign_base(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                       uint8_t *signature);
int rm_atcab_sign(rm_atcab_t *ctx, uint16_t key_id, const uint8_t *message,
                  uint8_t *signature);
int rm_atcab_sign_internal(rm_atcab_t *ctx, uint16_t key_id, uint8_t mode,
                           int is_snapshot, uint8_t *signature);
int rm_atcab_verify(rm_atcab_t *ctx, uint8_t verify_mode, uint16_t key_id,
                    const void *message, const uint8_t *signature,
                    const uint8_t *other_data);
int rm_atcab_verify_extern(rm_atcab_t *ctx, const uint8_t public_key[64],
                           const uint8_t *message,
                           const uint8_t signature[64], int *is_verified);
int rm_atcab_verify_stored(rm_atcab_t *ctx, const uint8_t signature[64],
                           const uint8_t *message, uint16_t key_id,
                           int *is_verified);
int rm_atcab_verify_validate(rm_atcab_t *ctx, uint16_t key_id,
                             const uint8_t *message, const uint8_t *other_data,
                             int *is_verified);
int rm_atcab_verify_invalidate(rm_atcab_t *ctx, uint16_t key_id,
                               const uint8_t *message,
                               const uint8_t *other_data,
                               int *is_verified);

/* ---- ECDH ---- */
int rm_atcab_ecdh(rm_atcab_t *ctx, uint16_t key_id, const uint8_t *pub_key,
                  uint8_t *shared_secret);
int rm_atcab_ecdh_enc(rm_atcab_t *ctx, uint16_t key_id,
                      const uint8_t *pub_key, uint8_t *enc_pms,
                      uint8_t *pms);

/* ---- encrypted data ---- */
int rm_atcab_read_enc(rm_atcab_t *ctx, uint16_t key_id, uint8_t block,
                      uint8_t *data, const uint8_t *enc_key,
                      uint16_t enc_key_id);
int rm_atcab_write_enc(rm_atcab_t *ctx, uint16_t key_id, uint8_t block,
                       const uint8_t *data, const uint8_t *enc_key,
                       uint16_t enc_key_id);
int rm_atcab_read_encrypted(rm_atcab_t *ctx, uint16_t key_id,
                            uint8_t *data_out, uint8_t enc_key_id,
                            const uint8_t *enc_key);
int rm_atcab_priv_write(rm_atcab_t *ctx, uint16_t key_id,
                        const uint8_t *priv_key, uint8_t write_key_id,
                        const uint8_t *write_key);

/* ---- SHA ---- */
int rm_atcab_sha_send_cmd(rm_atcab_t *ctx, uint8_t sha_mode,
                          size_t data_len, const void *data,
                          uint8_t *digest);
int rm_atcab_sha_base(rm_atcab_t *ctx, uint8_t opcode, uint16_t length,
                      const void *data, uint8_t *digest);
int rm_atcab_sha_start(rm_atcab_t *ctx);
int rm_atcab_sha_update(rm_atcab_t *ctx, const void *data);
int rm_atcab_sha_end(rm_atcab_t *ctx, uint16_t length, const void *data,
                     uint8_t *digest);
int rm_atcab_hw_sha2_256(rm_atcab_t *ctx, const void *data, size_t length,
                         uint8_t *digest);
int rm_atcab_sha(rm_atcab_t *ctx, const void *data, size_t length,
                 uint8_t *digest);

/* ---- misc ---- */
int rm_atcab_updateextra(rm_atcab_t *ctx, uint8_t mode, uint16_t value);

#ifdef __cplusplus
}
#endif

#endif /* RM_SECURITY_ATCAB_H */
