/*
 * RM MC02 v2 - host-side CryptoAuth software crypto (atcah_*).
 *
 * The message layouts follow the golden implementations:
 *   MAC       SHA256(key_block[32] || challenge[32] || num_in[24])
 *             num_in = {0x08, mode, key_id lo, hi, include_data[20]}
 *   CheckMac  SHA256(key_block[32] || challenge[32] || message[24])
 *             message = {other[0..3], other8[0..7], other[4..6],
 *                        num_in[8], other[7..10], num_in[0..1],
 *                        other[11..12]}
 *   TempKey   SHA256(rand_out[32] || nonce_in[20] || {0x16, mode, 0})
 */
#include "rm/security/atcah.h"

#include <string.h>

#include "rm/core/endian.h"

static void atcah_include_data(uint8_t out[20], uint8_t mode,
                               const uint8_t *response, const uint8_t *other)
{
    uint8_t *p = out;

    if ((mode & 0x10u) != 0u) {
        memcpy(p, response, 11u);
        p += 11;
    } else {
        if ((mode & 0x20u) != 0u) {
            memcpy(p, response, 8u);
        } else {
            memset(p, 0, 8u);
        }
        p += 8;
        p[0] = 0u;
        p[1] = 0u;
        p[2] = 0u;
        p += 3;
    }
    *p++ = other[8];
    if ((mode & 0x40u) != 0u) {
        memcpy(p, other + 4, 4u);
    } else {
        memset(p, 0, 4u);
    }
    p += 4;
    *p++ = other[0];
    *p++ = other[1];
    if ((mode & 0x40u) != 0u) {
        *p++ = other[2];
        *p++ = other[3];
    } else {
        *p++ = 0u;
        *p++ = 0u;
    }
}

void rm_atcah_build_mac_message(uint8_t mode, uint16_t key_id,
                                const uint8_t *response,
                                const uint8_t *other13, uint8_t out[24])
{
    uint8_t zeros13[RM_ATCA_OTHER_SIZE];
    const uint8_t *other = other13;

    if (other == NULL) {
        memset(zeros13, 0, sizeof(zeros13));
        other = zeros13;
    }
    out[0] = 0x08u;
    out[1] = mode;
    out[2] = (uint8_t)(key_id & 0xffu);
    out[3] = (uint8_t)(key_id >> 8);
    atcah_include_data(out + 4, mode, response, other);
}

void rm_atcah_build_checkmac_message(
    const uint8_t *num_in13, const uint8_t *other13,
    const uint8_t *other8, int use_other8, uint8_t out[24])
{
    uint8_t zeros[RM_ATCA_OTHER_SIZE];

    memset(zeros, 0, sizeof(zeros));
    if (num_in13 == NULL) {
        num_in13 = zeros;
    }
    if (other13 == NULL) {
        other13 = zeros;
    }
    memset(out, 0, 24u);
    out[0] = other13[0];
    out[1] = other13[1];
    out[2] = other13[2];
    out[3] = other13[3];
    if (use_other8 && other8 != NULL) {
        memcpy(out + 4, other8, 8u);
    }
    out[12] = other13[4];
    out[13] = other13[5];
    out[14] = other13[6];
    out[15] = num_in13[8];
    out[16] = other13[7];
    out[17] = other13[8];
    out[18] = other13[9];
    out[19] = other13[10];
    out[20] = num_in13[0];
    out[21] = num_in13[1];
    out[22] = other13[11];
    out[23] = other13[12];
}

int rm_atcah_nonce(rm_atcah_nonce_params_t *params)
{
    uint8_t digest[55];

    if (params == NULL || params->nonce_in == NULL ||
        params->tempkey == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (params->mode > 3u || params->mode == 2u) {
        return RM_ATCA_BAD_PARAM;
    }
    if (params->mode < 2u) {
        if (params->rand_out == NULL) {
            return RM_ATCA_BAD_PARAM;
        }
        memcpy(digest, params->rand_out, 32u);
        memcpy(digest + 32, params->nonce_in, RM_ATCA_NUMIN_SIZE);
        digest[52] = 0x16u;
        digest[53] = params->mode;
        digest[54] = 0u;
        rm_sha256(digest, 55u, params->tempkey->value);
        params->tempkey->valid = 1u;
        params->tempkey->is_key_id = 0u;
        params->tempkey->gen_dig_data = 0u;
        params->tempkey->decrypt_ready = 0u;
    } else {
        memcpy(params->tempkey->value, params->nonce_in, 32u);
        params->tempkey->valid = 1u;
        params->tempkey->is_key_id = 1u;
        params->tempkey->gen_dig_data = 0u;
        params->tempkey->decrypt_ready = 0u;
    }
    params->tempkey->key_id = 0u;
    return RM_ATCA_SUCCESS;
}

int rm_atcah_mac(rm_atcah_mac_params_t *params)
{
    uint8_t block[32u + 32u + 24u];
    const uint8_t *key_block;
    const uint8_t *challenge_block;
    uint8_t zeros13[RM_ATCA_OTHER_SIZE];

    if (params == NULL || params->mac_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x88u) != 0u) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x02u) == 0u && params->key == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x01u) == 0u && params->challenge == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x30u) != 0u && params->response == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x40u) != 0u && params->other_data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x03u) != 0u) {
        if (params->tempkey == NULL || !params->tempkey->valid) {
            return RM_ATCA_BAD_PARAM;
        }
        if (params->tempkey->is_key_id !=
            (uint8_t)((params->mode >> 2) & 1u)) {
            params->tempkey->valid = 0u;
            return RM_ATCA_EXECUTION_ERROR;
        }
    }
    memset(zeros13, 0, sizeof(zeros13));
    key_block = (params->mode & 0x02u) != 0u ? params->tempkey->value
                                             : params->key;
    challenge_block = (params->mode & 0x01u) != 0u
                          ? params->tempkey->value
                          : params->challenge;
    memcpy(block, key_block, 32u);
    memcpy(block + 32, challenge_block, 32u);
    rm_atcah_build_mac_message(params->mode, params->key_id,
                               params->response,
                               params->other_data != NULL
                                   ? params->other_data
                                   : zeros13,
                               block + 64);
    rm_sha256(block, sizeof(block), params->mac_out);
    if (params->tempkey != NULL) {
        params->tempkey->valid = 0u;
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcah_check_mac(rm_atcah_check_mac_params_t *params)
{
    uint8_t block[32u + 32u + 24u];
    const uint8_t *key_block;
    const uint8_t *challenge_block;

    if (params == NULL || params->num_in == NULL ||
        params->other_data == NULL || params->mac_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x03u) == 0u && params->copy_src == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x02u) == 0u && params->key == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x01u) == 0u && params->challenge == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x20u) != 0u && params->other_data8 == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x03u) != 0u) {
        if (params->tempkey == NULL || !params->tempkey->valid) {
            return RM_ATCA_BAD_PARAM;
        }
        if (params->tempkey->is_key_id !=
            (uint8_t)((params->mode >> 2) & 1u)) {
            params->tempkey->valid = 0u;
            return RM_ATCA_EXECUTION_ERROR;
        }
    }
    key_block = (params->mode & 0x02u) != 0u ? params->tempkey->value
                                             : params->key;
    challenge_block = (params->mode & 0x01u) != 0u
                          ? params->tempkey->value
                          : params->challenge;
    memcpy(block, key_block, 32u);
    memcpy(block + 32, challenge_block, 32u);
    rm_atcah_build_checkmac_message(
        params->num_in, params->other_data, params->other_data8,
        (params->mode & 0x20u) != 0u, block + 64);
    rm_sha256(block, sizeof(block), params->mac_out);
    if ((params->mode & 0xfbu) == 0x01u && params->copy_src != NULL &&
        params->tempkey != NULL) {
        memcpy(params->tempkey->value, params->copy_src, 32u);
        params->tempkey->valid = 1u;
        params->tempkey->gen_dig_data = 1u;
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcah_hmac(rm_atcah_hmac_params_t *params)
{
    uint8_t key_block[32u + 32u + 32u];
    uint8_t inner_input[32u + 32u + 32u + 32u + 24u];
    uint8_t inner[RM_SHA256_DIGEST_SIZE];
    uint8_t zeros13[RM_ATCA_OTHER_SIZE];
    const uint8_t *other;
    size_t i;

    if (params == NULL || params->key == NULL || params->digest_out == NULL ||
        params->tempkey == NULL || params->num_in == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x8bu) != 0u) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x30u) != 0u && params->other_data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (!params->tempkey->valid) {
        return RM_ATCA_EXECUTION_ERROR;
    }
    memset(zeros13, 0, sizeof(zeros13));
    other = params->other_data != NULL ? params->other_data : zeros13;

    for (i = 0; i < 32u; i++) {
        inner_input[i] = (uint8_t)(params->key[i] ^ 0x36u);
    }
    memset(inner_input + 32, 0x36, 32u);
    memset(inner_input + 64, 0, 32u);
    memcpy(inner_input + 96, params->tempkey->value, 32u);
    inner_input[128] = 0x11u;
    inner_input[129] = params->mode;
    inner_input[130] = (uint8_t)(params->key_id & 0xffu);
    inner_input[131] = (uint8_t)(params->key_id >> 8);
    atcah_include_data(inner_input + 132, params->mode, params->num_in,
                       other);
    rm_sha256(inner_input, sizeof(inner_input), inner);

    for (i = 0; i < 32u; i++) {
        key_block[i] = (uint8_t)(params->key[i] ^ 0x5cu);
    }
    memset(key_block + 32, 0x5c, 32u);
    memcpy(key_block + 64, inner, 32u);
    rm_sha256(key_block, sizeof(key_block), params->digest_out);
    params->tempkey->valid = 0u;
    return RM_ATCA_SUCCESS;
}

int rm_atcah_gen_dig(rm_atcah_gen_dig_params_t *params)
{
    uint8_t block[96];

    if (params == NULL || params->tempkey == NULL ||
        params->num_in == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (params->mode > 5u) {
        return RM_ATCA_BAD_PARAM;
    }
    if (params->mode == 2u && params->other_data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(block, 0, sizeof(block));
    if (params->tempkey->valid) {
        memcpy(block, params->tempkey->value, 32u);
    }
    block[32] = 0x15u;
    block[33] = params->mode;
    block[34] = (uint8_t)(params->key_id & 0xffu);
    block[35] = (uint8_t)(params->key_id >> 8);
    block[36] = params->num_in[8];
    block[37] = params->num_in[0];
    block[38] = params->num_in[1];
    if (params->mode == 2u) {
        memcpy(block + 39, params->other_data, 4u);
    }
    rm_sha256(block, sizeof(block), params->tempkey->value);
    params->tempkey->valid = 1u;
    params->tempkey->gen_dig_data = 1u;
    params->tempkey->key_id = (uint8_t)(params->key_id & 0x0fu);
    params->tempkey->decrypt_ready =
        (params->mode == 2u && (params->key_id & 0xffffu) < 0x10u) ? 1u : 0u;
    return RM_ATCA_SUCCESS;
}

int rm_atcah_gen_mac(rm_atcah_gen_mac_params_t *params)
{
    uint8_t block[96];

    if (params == NULL || params->tempkey == NULL || params->data == NULL ||
        params->num_in == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (!params->tempkey->valid) {
        params->tempkey->valid = 0u;
        return RM_ATCA_EXECUTION_ERROR;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, params->tempkey->value, 32u);
    block[32] = 0x12u;
    block[33] = params->mode;
    block[34] = (uint8_t)(params->key_id & 0xffu);
    block[35] = (uint8_t)(params->key_id >> 8);
    block[36] = params->num_in[8];
    block[37] = params->num_in[0];
    block[38] = params->num_in[1];
    memcpy(block + 64, params->data, 32u);
    rm_sha256(block, sizeof(block), params->tempkey->value);
    params->tempkey->valid = 1u;
    params->tempkey->gen_dig_data = 1u;
    params->tempkey->key_id = (uint8_t)(params->key_id & 0x0fu);
    params->tempkey->decrypt_ready =
        (params->mode == 2u && (params->key_id & 0xffffu) < 0x10u) ? 1u : 0u;
    return RM_ATCA_SUCCESS;
}

int rm_atcah_write_auth_mac(rm_atcah_write_auth_params_t *params)
{
    uint8_t block[96];
    size_t i;

    if (params == NULL || params->tempkey == NULL ||
        params->enc_data == NULL || params->data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (!params->tempkey->valid) {
        params->tempkey->valid = 0u;
        return RM_ATCA_EXECUTION_ERROR;
    }
    for (i = 0; i < 32u; i++) {
        params->enc_data[i] =
            (uint8_t)(params->data[i] ^ params->tempkey->value[i]);
    }
    if (params->mac_out == NULL) {
        return RM_ATCA_SUCCESS;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, params->tempkey->value, 32u);
    block[32] = 0x12u;
    block[33] = params->mode;
    block[34] = (uint8_t)(params->key_id & 0xffu);
    block[35] = (uint8_t)(params->key_id >> 8);
    if (params->num_in != NULL) {
        block[36] = params->num_in[8];
        block[37] = params->num_in[0];
        block[38] = params->num_in[1];
    }
    memcpy(block + 64, params->data, 32u);
    rm_sha256(block, sizeof(block), params->mac_out);
    return RM_ATCA_SUCCESS;
}

int rm_atcah_privwrite_auth_mac(rm_atcah_privwrite_params_t *params)
{
    uint8_t digest[36];
    uint8_t block[96];
    size_t i;

    if (params == NULL || params->tempkey == NULL ||
        params->enc_data == NULL || params->data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (!params->tempkey->valid) {
        params->tempkey->valid = 0u;
        return RM_ATCA_EXECUTION_ERROR;
    }
    for (i = 0; i < 32u; i++) {
        params->enc_data[i] =
            (uint8_t)(params->data[i] ^ params->tempkey->value[i]);
    }
    memset(digest, 0, sizeof(digest));
    rm_sha256(params->tempkey->value, 32u, digest);
    for (i = 0; i < 4u; i++) {
        params->enc_data[32u + i] =
            (uint8_t)(params->data[32u + i] ^ digest[32u + i]);
    }
    if (params->mac_out == NULL) {
        return RM_ATCA_SUCCESS;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, params->tempkey->value, 32u);
    block[32] = 0x46u;
    block[33] = params->mode;
    block[34] = (uint8_t)(params->key_id & 0xffu);
    block[35] = (uint8_t)(params->key_id >> 8);
    if (params->num_in != NULL) {
        block[36] = params->num_in[8];
        block[37] = params->num_in[0];
        block[38] = params->num_in[1];
    }
    memcpy(block + 64, params->data, 32u);
    rm_sha256(block, sizeof(block), params->mac_out);
    return RM_ATCA_SUCCESS;
}

int rm_atcah_derive_key(rm_atcah_derive_key_params_t *params)
{
    uint8_t block[96];

    if (params == NULL || params->tempkey == NULL || params->data == NULL ||
        params->digest_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0xfbu) != 0u || params->key_id >= 0x10u) {
        return RM_ATCA_BAD_PARAM;
    }
    if (!params->tempkey->valid ||
        params->tempkey->is_key_id !=
            (uint8_t)((params->mode >> 2) & 1u)) {
        params->tempkey->valid = 0u;
        return RM_ATCA_EXECUTION_ERROR;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, params->data, 32u);
    block[32] = 0x1cu;
    block[33] = params->mode;
    block[34] = (uint8_t)(params->key_id & 0xffu);
    if (params->num_in != NULL) {
        block[36] = params->num_in[8];
        block[37] = params->num_in[0];
        block[38] = params->num_in[1];
    }
    memcpy(block + 64, params->tempkey->value, 32u);
    rm_sha256(block, sizeof(block), params->digest_out);
    params->tempkey->valid = 0u;
    return RM_ATCA_SUCCESS;
}

int rm_atcah_derive_key_mac(rm_atcah_derive_key_mac_params_t *params)
{
    uint8_t block[39];

    if (params == NULL || params->data == NULL ||
        params->digest_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0xfbu) != 0u || params->key_id >= 0x10u) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, params->data, 32u);
    block[32] = 0x1cu;
    block[33] = params->mode;
    block[34] = (uint8_t)(params->key_id & 0xffu);
    if (params->num_in != NULL) {
        block[35] = params->num_in[8];
        block[36] = params->num_in[0];
        block[37] = params->num_in[1];
    }
    rm_sha256(block, sizeof(block), params->digest_out);
    return RM_ATCA_SUCCESS;
}

int rm_atcah_decrypt(rm_atcah_decrypt_params_t *params)
{
    size_t i;

    if (params == NULL || params->data == NULL || params->tempkey == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (!params->tempkey->valid || !params->tempkey->gen_dig_data ||
        !params->tempkey->decrypt_ready) {
        params->tempkey->valid = 0u;
        return RM_ATCA_EXECUTION_ERROR;
    }
    for (i = 0; i < 32u; i++) {
        params->data[i] =
            (uint8_t)(params->data[i] ^ params->tempkey->value[i]);
    }
    params->tempkey->valid = 0u;
    params->tempkey->decrypt_ready = 0u;
    return RM_ATCA_SUCCESS;
}

int rm_atcah_sha256(const void *data, size_t len,
                    uint8_t digest[RM_SHA256_DIGEST_SIZE])
{
    if (digest == NULL || (len > 0u && data == NULL)) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_sha256(data, len, digest);
    return RM_ATCA_SUCCESS;
}

int rm_atcah_gen_key_msg(rm_atcah_gen_key_params_t *params)
{
    uint8_t block[128];
    uint8_t zeros13[RM_ATCA_OTHER_SIZE];

    if (params == NULL || params->tempkey == NULL ||
        params->num_in == NULL || params->private_key == NULL ||
        params->private_len == 0u || params->private_len > 0x57u) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((params->mode & 0x10u) == 0u) {
        return RM_ATCA_SUCCESS;
    }
    if (params->other_data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, params->tempkey->value, 32u);
    memcpy(block + 32, params->private_key, params->private_len);
    memset(zeros13, 0, sizeof(zeros13));
    block[63] = 0x40u;
    block[64] = (uint8_t)(params->key_id & 0xffu);
    block[65] = (uint8_t)(params->key_id >> 8);
    atcah_include_data(block + 96, params->mode, params->num_in, zeros13);
    rm_sha256(block, sizeof(block), params->tempkey->value);
    params->tempkey->valid = 1u;
    params->tempkey->gen_dig_data = 1u;
    params->tempkey->key_id = (uint8_t)(params->key_id & 0x0fu);
    return RM_ATCA_SUCCESS;
}

int rm_atcah_config_to_sign_internal(uint8_t *sign_params,
                                     const uint8_t *config_data)
{
    uint16_t value;

    if (sign_params == NULL || config_data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    value = (uint16_t)(((uint16_t)config_data[10] << 8) | config_data[11]);
    sign_params[4] = (uint8_t)value;
    sign_params[5] = (uint8_t)(value >> 8);
    value = (uint16_t)(((uint16_t)config_data[0x30] << 8) |
                       config_data[0x31]);
    sign_params[6] = (uint8_t)value;
    sign_params[7] = (uint8_t)(value >> 8);
    sign_params[8] = 0u;
    sign_params[9] = 0u;
    sign_params[10] =
        (uint8_t)(((config_data[0x58] | ((uint16_t)config_data[0x59] << 8)) &
                   1u) ^ 1u);
    return RM_ATCA_SUCCESS;
}

int rm_atcah_sign_internal_msg(rm_atcah_sign_internal_params_t *params)
{
    uint8_t hash_block[55];
    uint8_t cmd[10];

    if (params == NULL || params->tempkey == NULL ||
        params->num_in == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(hash_block, 0, sizeof(hash_block));
    memcpy(hash_block, params->tempkey->value, 32u);
    cmd[0] = 0x41u;
    cmd[1] = params->mode;
    cmd[2] = (uint8_t)(params->key_id & 0xffu);
    cmd[3] = (uint8_t)(params->key_id >> 8);
    cmd[4] = (uint8_t)(params->slot & 0xffu);
    cmd[5] = (uint8_t)(params->slot >> 8);
    cmd[6] = (uint8_t)(params->misc & 0xffu);
    cmd[7] = (uint8_t)(params->misc >> 8);
    cmd[8] = params->tempkey->is_key_id;
    cmd[9] = 0u;
    memcpy(hash_block + 32, cmd, sizeof(cmd));
    hash_block[42] = params->num_in[0];
    hash_block[43] = params->num_in[1];
    hash_block[44] = params->num_in[2];
    hash_block[45] = params->num_in[3];
    hash_block[46] = params->num_in[4];
    hash_block[47] = params->num_in[5];
    hash_block[48] = params->num_in[6];
    hash_block[49] = params->num_in[7];
    hash_block[50] = params->num_in[8];
    hash_block[51] = params->num_in[9];
    hash_block[52] = params->num_in[10];
    hash_block[53] = params->num_in[11];
    hash_block[54] = params->num_in[12];
    if (params->hash_out != NULL) {
        memcpy(params->hash_out, hash_block, sizeof(hash_block));
    }
    if (params->cmd_out != NULL) {
        memcpy(params->cmd_out, cmd, sizeof(cmd));
        memcpy(params->cmd_out + 10, params->num_in + 2, 9u);
    }
    return RM_ATCA_SUCCESS;
}
