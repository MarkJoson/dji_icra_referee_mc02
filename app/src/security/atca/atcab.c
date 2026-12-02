/*
 * RM MC02 v2 - CryptoAuth client API.
 */
#include "rm/security/atcab.h"

#include <stdio.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/crypto/sha256.h"
#include "rm/security/atca_cmd.h"
#include "rm/security/atcah.h"

#define RM_ATCA_GENDIG_TEMPKEY_ID 0x1502u
#define RM_ATCA_ZONE_DATA_FLAG    0x82u
#define RM_ATCA_LOCK_CONFIG       0x80u
#define RM_ATCA_LOCK_DATA         0x81u
#define RM_ATCA_SIGN_MODE_EXTERNAL 0x80u
#define RM_ATCA_SIGN_MODE_SNAPSHOT 0x40u
#define RM_ATCA_VERIFY_MODE_EXTERNAL 2u
#define RM_ATCA_VERIFY_MODE_VALIDATE 3u
#define RM_ATCA_VERIFY_MODE_INVALIDATE 7u

static int atca_exec(rm_atcab_t *ctx, rm_atca_packet_t *pkt,
                     uint8_t exec_index, uint8_t *rsp)
{
    int status;

    status = rm_atca_wake(&ctx->transport);
    if (status != RM_ATCA_SUCCESS) {
        (void)rm_atca_idle(&ctx->transport);
        return status;
    }
    status = rm_atca_send(&ctx->transport, pkt);
    if (status != RM_ATCA_SUCCESS) {
        (void)rm_atca_idle(&ctx->transport);
        return status;
    }
    rm_sleep_ms(rm_atca_get_exec_time(exec_index));
    status = rm_atca_receive(&ctx->transport, rsp, pkt->rsp_size);
    if (status != RM_ATCA_SUCCESS) {
        (void)rm_atca_idle(&ctx->transport);
        return status;
    }
    if (pkt->rsp_size < 4u) {
        (void)rm_atca_idle(&ctx->transport);
        return pkt->rsp_size == 0u ? RM_ATCA_RX_NO_RESPONSE
                                   : RM_ATCA_RX_FAIL;
    }
    status = rm_atca_is_error(rsp);
    (void)rm_atca_idle(&ctx->transport);
    return status;
}

int rm_atcab_open(rm_atcab_t *ctx, rm_hal_t *hal)
{
    rm_err_t rc;

    if (ctx == NULL || hal == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(ctx, 0, sizeof(*ctx));
    rc = rm_atca_transport_open(&ctx->transport, hal);
    if (rc != RM_OK) {
        return RM_ATCA_COMM_FAIL;
    }
    ctx->opened = 1;
    return RM_ATCA_SUCCESS;
}

void rm_atcab_close(rm_atcab_t *ctx)
{
    if (ctx == NULL) {
        return;
    }
    if (ctx->opened) {
        rm_atca_transport_close(&ctx->transport);
        ctx->opened = 0;
    }
}

int rm_atcab_version(char *version_str, size_t cap)
{
    static const char version[] = "CryptoAuthLib-20160108";

    if (version_str == NULL || cap == 0u) {
        return RM_ATCA_BAD_PARAM;
    }
    snprintf(version_str, cap, "%s", version);
    return RM_ATCA_SUCCESS;
}

int rm_atcab_release(rm_atcab_t *ctx)
{
    (void)ctx;
    return RM_ATCA_SUCCESS;
}

/* ------------------------------------------------------------------ */
/* Basic commands                                                      */
/* ------------------------------------------------------------------ */

int rm_atcab_info(rm_atcab_t *ctx, uint8_t info[4])
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL || info == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0u);
    rm_atca_pkt_set_param2(&pkt, 0u);
    status = rm_atca_cmd_info(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 8u, rsp);
    if (status == RM_ATCA_SUCCESS) {
        memcpy(info, rsp + 1, 4u);
    }
    return status;
}

int rm_atcab_random(rm_atcab_t *ctx, uint8_t rand_out[32])
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    status = rm_atca_cmd_random(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 0x0eu, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (rsp[0] == RM_CFG_ATSHA_RSP_DATA32) {
        if (rand_out != NULL) {
            memcpy(rand_out, rsp + 1, 32u);
        }
        return RM_ATCA_SUCCESS;
    }
    return RM_ATCA_RX_FAIL;
}

int rm_atcab_genkey_base(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                         const uint8_t *other_data, uint8_t *pubkey_out)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    if (other_data != NULL) {
        memcpy(rm_atca_pkt_data(&pkt), other_data, 3u);
    }
    status = rm_atca_cmd_genkey(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 6u, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (pubkey_out != NULL && rsp[0] > 4u) {
        memcpy(pubkey_out, rsp + 1, (size_t)rsp[0] - 3u);
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcab_genkey(rm_atcab_t *ctx, uint16_t key_id, uint8_t *pubkey_out)
{
    return rm_atcab_genkey_base(ctx, 4u, key_id, NULL, pubkey_out);
}

int rm_atcab_get_pubkey(rm_atcab_t *ctx, uint16_t key_id,
                        uint8_t *pubkey_out)
{
    return rm_atcab_genkey_base(ctx, 0u, key_id, NULL, pubkey_out);
}

int rm_atcab_read_sig(rm_atcab_t *ctx, uint16_t key_id, uint8_t *signature)
{
    int status;
    uint8_t block[32];

    key_id = (uint16_t)(key_id & 0xffu);
    if (ctx == NULL || signature == NULL ||
        !(key_id >= 8u && key_id < 16u)) {
        return RM_ATCA_STATUS_UNKNOWN;
    }
    status = rm_atcab_read_data(ctx, 2u, key_id, 0u, 0u, block, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memcpy(signature, block, 32u);
    status = rm_atcab_read_data(ctx, 2u, key_id, 1u, 0u, block, 0x20u);
    if (status == RM_ATCA_SUCCESS) {
        memcpy(signature + 32, block, 32u);
    }
    return status;
}

/* ------------------------------------------------------------------ */
/* Nonce / challenge                                                   */
/* ------------------------------------------------------------------ */

int rm_atcab_nonce_base(rm_atcab_t *ctx, uint8_t nonce_mode,
                        const void *nonce_in, void *nonce_out)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    size_t copy_len;
    int status;

    if (ctx == NULL || nonce_in == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    copy_len = nonce_mode == 3u ? 32u : RM_ATCA_NUMIN_SIZE;
    rm_atca_pkt_set_param1(&pkt, nonce_mode);
    rm_atca_pkt_set_data(&pkt, nonce_in, copy_len);
    status = rm_atca_cmd_nonce(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 0x0bu, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (nonce_out != NULL && pkt.rsp_size > 0x22u) {
        memcpy(nonce_out, rsp + 1, 32u);
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcab_challenge(rm_atcab_t *ctx, const uint8_t challenge[32])
{
    if (ctx == NULL || challenge == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    return rm_atcab_nonce_base(ctx, 3u, challenge, NULL);
}

int rm_atcab_challenge_seed_update(rm_atcab_t *ctx, const uint8_t *seed,
                                   uint8_t *seed_digest)
{
    if (ctx == NULL || seed == NULL || seed_digest == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    return rm_atcab_nonce_base(ctx, 0u, seed, seed_digest);
}

int rm_atcab_nonce_rand(rm_atcab_t *ctx, const uint8_t seed[20],
                        uint8_t rand_out[32])
{
    return rm_atcab_challenge_seed_update(ctx, seed, rand_out);
}

/* ------------------------------------------------------------------ */
/* MAC family                                                          */
/* ------------------------------------------------------------------ */

int rm_atcab_mac(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                 const void *challenge, uint8_t mac_out[32])
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL || mac_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((mode & 1u) == 0u && challenge == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    if ((mode & 1u) == 0u) {
        rm_atca_pkt_set_data(&pkt, challenge, 32u);
    }
    status = rm_atca_cmd_mac(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 10u, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (rsp[0] != RM_CFG_ATSHA_RSP_DATA32) {
        return RM_ATCA_RX_FAIL;
    }
    memcpy(mac_out, rsp + 1, 32u);
    return RM_ATCA_SUCCESS;
}

int rm_atcab_checkmac(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                      const void *challenge, const uint8_t response[32],
                      const void *other_data)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    uint8_t *data;
    int status;

    if (ctx == NULL || response == NULL || other_data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((mode & 1u) == 0u && challenge == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    data = rm_atca_pkt_data(&pkt);
    if (challenge != NULL) {
        memcpy(data, challenge, 32u);
    } else {
        memset(data, 0, 32u);
    }
    memcpy(data + 32, response, 32u);
    memcpy(data + 64, other_data, RM_ATCA_OTHER_SIZE);
    status = rm_atca_cmd_checkmac(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 1u, rsp);
}

int rm_atcab_hmac(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                  uint8_t digest_out[32])
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL || digest_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    status = rm_atca_cmd_hmac(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 3u, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (rsp[0] != RM_CFG_ATSHA_RSP_DATA32) {
        return RM_ATCA_RX_FAIL;
    }
    memcpy(digest_out, rsp + 1, 32u);
    return RM_ATCA_SUCCESS;
}

int rm_atcab_gendig(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                    const void *other_data, uint8_t other_data_size)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int has_data = 0;
    int status;

    if (ctx == NULL || (other_data_size > 0u && other_data == NULL)) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    if (mode == 3u && other_data_size > 0x1fu) {
        rm_atca_pkt_set_data(&pkt, other_data, 32u);
    } else if (mode == 2u && other_data_size > 3u) {
        has_data = 1;
        rm_atca_pkt_set_data(&pkt, other_data, 4u);
    }
    status = rm_atca_cmd_gendig(&pkt, has_data);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 5u, rsp);
}

int rm_atcab_derivekey(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                       const void *mac_in)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    if (mac_in != NULL) {
        rm_atca_pkt_set_data(&pkt, mac_in, 32u);
    }
    status = rm_atca_cmd_derivekey(&pkt, mac_in != NULL);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 3u, rsp);
}

/* ------------------------------------------------------------------ */
/* Zone access                                                         */
/* ------------------------------------------------------------------ */

int rm_atcab_get_addr(uint8_t zone, uint16_t slot, uint8_t block,
                      uint8_t offset, uint16_t *addr_out)
{
    if (addr_out == NULL || (zone & 3u) == 3u) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((zone & 3u) == 2u) {
        *addr_out = (uint16_t)((offset & 7u) | (uint16_t)(slot << 3) |
                               (uint16_t)((uint16_t)block << 8));
    } else {
        *addr_out = (uint16_t)((offset & 7u) | (uint16_t)(block << 3));
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcab_read_data(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                       uint8_t block, uint8_t offset, void *read_buf,
                       uint8_t read_size)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    uint16_t addr;
    int status;

    if (ctx == NULL || read_buf == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_get_addr(zone, slot, block, offset, &addr);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, read_size == 0x20u ? (uint8_t)(zone | 0x80u)
                                                    : zone);
    rm_atca_pkt_set_param2(&pkt, addr);
    status = rm_atca_cmd_read(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 0x0fu, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memcpy(read_buf, rsp + 1, read_size);
    return RM_ATCA_SUCCESS;
}

int rm_atcab_read_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                       uint8_t block, uint8_t offset, void *data,
                       uint8_t data_size)
{
    if (data == NULL || (data_size != 4u && data_size != 0x20u)) {
        return RM_ATCA_BAD_PARAM;
    }
    return rm_atcab_read_data(ctx, zone, slot, block, offset, data,
                              data_size);
}

int rm_atcab_write(rm_atcab_t *ctx, uint8_t zone, uint16_t address,
                   const void *data, const void *mac)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    uint8_t *p;
    int has_mac = 0;
    int status;

    if (ctx == NULL || data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, zone);
    rm_atca_pkt_set_param2(&pkt, address);
    p = rm_atca_pkt_data(&pkt);
    if ((zone & 0x80u) != 0u) {
        memcpy(p, data, 32u);
        if (mac != NULL) {
            memcpy(p + 32, mac, 32u);
            has_mac = 1;
        }
    } else {
        memcpy(p, data, 4u);
    }
    status = rm_atca_cmd_write(&pkt, has_mac);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 0x14u, rsp);
}

int rm_atcab_write_data(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                        uint8_t block, uint8_t offset, const void *data,
                        uint8_t data_size)
{
    uint16_t addr;
    int status;

    status = rm_atcab_get_addr(zone, slot, block, offset, &addr);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (data_size == 0x20u) {
        zone = (uint8_t)(zone | 0x80u);
    }
    return rm_atcab_write(ctx, zone, addr, data, NULL);
}

int rm_atcab_write_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                        uint8_t block, uint8_t offset, const void *data,
                        uint8_t data_size)
{
    if (data == NULL || (data_size != 4u && data_size != 0x20u)) {
        return RM_ATCA_BAD_PARAM;
    }
    return rm_atcab_write_data(ctx, zone, slot, block, offset, data,
                               data_size);
}

int rm_atcab_get_zone_size(uint8_t zone, uint16_t slot, uint32_t *size_out)
{
    uint32_t size;

    (void)slot;
    if (size_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    switch (zone) {
    case 0u:
        size = RM_ATCAB_CONFIG_SIZE;
        break;
    case 1u:
        size = 0x40u;
        break;
    case 2u:
        size = 0x20u;
        break;
    default:
        return RM_ATCA_BAD_PARAM;
    }
    *size_out = size;
    return RM_ATCA_SUCCESS;
}

int rm_atcab_read_bytes_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                             uint32_t offset, void *data, uint32_t length)
{
    uint8_t block_buf[32];
    uint32_t zone_size;
    uint32_t block;
    uint32_t data_idx = 0u;
    uint8_t read_size;
    uint8_t block_offset = 0u;
    int status;

    if (ctx == NULL || data == NULL || zone > 2u) {
        return RM_ATCA_BAD_PARAM;
    }
    if (zone == 2u && slot >= 16u) {
        return RM_ATCA_BAD_PARAM;
    }
    if (length == 0u) {
        return RM_ATCA_SUCCESS;
    }
    status = rm_atcab_get_zone_size(zone, slot, &zone_size);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (length + offset > zone_size) {
        return RM_ATCA_BAD_PARAM;
    }
    block = offset >> 5;
    read_size = 0x20u;
    while (data_idx < length) {
        uint32_t base;
        uint32_t skip;
        uint32_t copy;

        if (read_size == 0x20u && zone_size - block * 32u < 0x20u) {
            block_offset = (uint8_t)(((data_idx + offset) >> 2) & 7u);
            read_size = 4u;
        }
        status = rm_atcab_read_zone(ctx, zone, slot, (uint8_t)block,
                                    block_offset, block_buf, read_size);
        if (status != RM_ATCA_SUCCESS) {
            return status;
        }
        base = (uint32_t)block_offset + block * 8u;
        skip = (base * 4u < offset) ? (offset - base * 4u) : 0u;
        copy = (uint32_t)read_size - skip;
        if (length - data_idx < copy) {
            copy = length - data_idx;
        }
        memcpy((uint8_t *)data + data_idx, block_buf + skip, copy);
        data_idx += copy;
        if (read_size == 0x20u) {
            block++;
            block_offset = 0u;
        } else {
            block_offset++;
        }
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcab_write_bytes_zone(rm_atcab_t *ctx, uint8_t zone, uint16_t slot,
                              uint32_t offset, const void *data,
                              uint32_t length)
{
    uint32_t zone_size;
    uint32_t block;
    uint32_t block_offset;
    uint32_t data_idx = 0u;
    int status;

    if (ctx == NULL || data == NULL || zone > 2u ||
        (zone == 2u && slot >= 16u)) {
        return RM_ATCA_BAD_PARAM;
    }
    if (length == 0u) {
        return RM_ATCA_SUCCESS;
    }
    if (((length | offset) & 3u) != 0u) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_get_zone_size(zone, slot, &zone_size);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (length + offset > zone_size) {
        return RM_ATCA_BAD_PARAM;
    }
    block = offset >> 5;
    block_offset = (offset & 0x1fu) >> 2;
    while (data_idx < length) {
        if (block_offset == 0u && length - data_idx > 0x1fu) {
            if (zone != 0u || block != 2u) {
                status = rm_atcab_write_zone(
                    ctx, zone, slot, (uint8_t)block, 0u,
                    (const uint8_t *)data + data_idx, 0x20u);
                if (status != RM_ATCA_SUCCESS) {
                    return status;
                }
                data_idx += 0x20u;
                block++;
                continue;
            }
        }
        if (!(zone == 0u && block == 2u && block_offset == 5u)) {
            status = rm_atcab_write_zone(
                ctx, zone, slot, (uint8_t)block,
                (uint8_t)block_offset,
                (const uint8_t *)data + data_idx, 4u);
            if (status != RM_ATCA_SUCCESS) {
                return status;
            }
        }
        block_offset++;
        data_idx += 4u;
        if (block_offset == 8u) {
            block++;
            block_offset = 0u;
        }
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcab_read_serial_number(rm_atcab_t *ctx,
                                uint8_t serial[RM_ATCAB_SERIAL_SIZE])
{
    uint8_t data[32];
    int status;

    if (ctx == NULL || serial == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_read_data(ctx, 0u, 0u, 0u, 0u, data, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memcpy(serial, data, 4u);
    memcpy(serial + 4, data + 8, 5u);
    return RM_ATCA_SUCCESS;
}

int rm_atcab_is_slot_locked(rm_atcab_t *ctx, uint16_t slot, int *locked_out)
{
    uint8_t lock[4];
    uint16_t value;
    int status;

    if (ctx == NULL || locked_out == NULL || (slot & 0xffu) >= 16u) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_read_data(ctx, 0u, 0u, 2u, 6u, lock, 4u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    value = (uint16_t)(((uint16_t)lock[1] << 8) | lock[0]);
    *locked_out = (int)(((value >> (slot & 0x1fu)) & 1u) ^ 1u);
    return RM_ATCA_SUCCESS;
}

int rm_atcab_is_locked(rm_atcab_t *ctx, uint8_t zone, int *locked_out)
{
    uint8_t lock[4];
    uint8_t value;
    int status;

    if (ctx == NULL || locked_out == NULL || zone > 1u) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_read_data(ctx, 0u, 0u, 2u, 5u, lock, 4u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    value = zone == 0u ? lock[1] : lock[0];
    *locked_out = value != RM_CFG_ATSHA_UNLOCKED_BYTE;
    return RM_ATCA_SUCCESS;
}

int rm_atcab_read_config_zone(rm_atcab_t *ctx, uint8_t config[0x58])
{
    if (ctx == NULL || config == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    return rm_atcab_read_bytes_zone(ctx, 0u, 0u, 0u, config,
                                    RM_ATCAB_CONFIG_SIZE);
}

int rm_atcab_write_config_zone(rm_atcab_t *ctx, const uint8_t *config_data)
{
    int status;

    if (ctx == NULL || config_data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_write_bytes_zone(ctx, 0u, 0u, 0x10u,
                                       config_data + 0x10, 0x48u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = rm_atcab_updateextra(ctx, 0u, config_data[0x54]);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return rm_atcab_updateextra(ctx, 1u, config_data[0x55]);
}

int rm_atcab_cmp_config_zone(rm_atcab_t *ctx, const uint8_t *config_data,
                             int *is_equal_out)
{
    uint8_t config[RM_ATCAB_CONFIG_SIZE];
    int status;

    if (ctx == NULL || config_data == NULL || is_equal_out == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    *is_equal_out = 0;
    status = rm_atcab_read_config_zone(ctx, config);
    if (status == RM_ATCA_SUCCESS) {
        *is_equal_out =
            memcmp(config + 0x10, config_data + 0x10, 0x24) == 0 ? 1 : 0;
    }
    return status;
}

/* ------------------------------------------------------------------ */
/* Locking                                                             */
/* ------------------------------------------------------------------ */

int rm_atcab_lock(rm_atcab_t *ctx, uint8_t zone, uint16_t crc)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, zone);
    rm_atca_pkt_set_param2(&pkt, crc);
    status = rm_atca_cmd_lock(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 9u, rsp);
}

int rm_atcab_lock_config_zone(rm_atcab_t *ctx)
{
    return rm_atcab_lock(ctx, RM_ATCA_LOCK_CONFIG, 0u);
}

int rm_atcab_lock_config_zone_crc(rm_atcab_t *ctx, uint16_t crc)
{
    return rm_atcab_lock(ctx, 0u, crc);
}

int rm_atcab_lock_data_zone(rm_atcab_t *ctx)
{
    return rm_atcab_lock(ctx, RM_ATCA_LOCK_DATA, 0u);
}

int rm_atcab_lock_data_zone_crc(rm_atcab_t *ctx, uint16_t crc)
{
    return rm_atcab_lock(ctx, 1u, crc);
}

int rm_atcab_lock_data_slot(rm_atcab_t *ctx, uint16_t slot)
{
    return rm_atcab_lock(ctx, (uint8_t)(((slot & 0x3fu) << 2) | 2u), 0u);
}

/* ------------------------------------------------------------------ */
/* Sign / verify                                                       */
/* ------------------------------------------------------------------ */

int rm_atcab_sign_base(rm_atcab_t *ctx, uint8_t mode, uint16_t key_id,
                       uint8_t *signature)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL || signature == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    status = rm_atca_cmd_sign(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 0x11u, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (rsp[0] > 4u) {
        memcpy(signature, rsp + 1, (size_t)rsp[0] - 3u);
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcab_sign(rm_atcab_t *ctx, uint16_t key_id, const uint8_t *message,
                  uint8_t *signature)
{
    int status;

    if (message == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_random(ctx, NULL);
    if (status == RM_ATCA_SUCCESS) {
        status = rm_atcab_challenge(ctx, message);
    }
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return rm_atcab_sign_base(ctx, RM_ATCA_SIGN_MODE_EXTERNAL, key_id,
                              signature);
}

int rm_atcab_sign_internal(rm_atcab_t *ctx, uint16_t key_id, uint8_t mode,
                           int is_snapshot, uint8_t *signature)
{
    if (is_snapshot) {
        mode = (uint8_t)(mode | RM_ATCA_SIGN_MODE_SNAPSHOT);
    }
    return rm_atcab_sign_base(ctx, mode, key_id, signature);
}

int rm_atcab_verify(rm_atcab_t *ctx, uint8_t verify_mode, uint16_t key_id,
                    const void *message, const uint8_t *signature,
                    const uint8_t *other_data)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    uint8_t *p;
    int status;

    if (ctx == NULL || message == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((verify_mode == RM_ATCA_VERIFY_MODE_EXTERNAL &&
         signature == NULL) ||
        (verify_mode == RM_ATCA_VERIFY_MODE_VALIDATE &&
         other_data == NULL) ||
        (verify_mode == RM_ATCA_VERIFY_MODE_INVALIDATE &&
         other_data == NULL)) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, verify_mode);
    rm_atca_pkt_set_param2(&pkt, key_id);
    p = rm_atca_pkt_data(&pkt);
    memcpy(p, message, 0x40u);
    if (verify_mode == RM_ATCA_VERIFY_MODE_EXTERNAL) {
        memcpy(p + 0x40, signature, 0x40u);
    } else if (other_data != NULL) {
        memcpy(p + 0x40, other_data, 0x13u);
    }
    status = rm_atca_cmd_verify(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 0x13u, rsp);
}

int rm_atcab_verify_extern(rm_atcab_t *ctx, const uint8_t public_key[64],
                           const uint8_t *message,
                           const uint8_t signature[64], int *is_verified)
{
    int status;
    int verify_result;

    if (ctx == NULL || public_key == NULL || message == NULL ||
        signature == NULL || is_verified == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_challenge(ctx, public_key);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    verify_result = rm_atcab_verify(ctx, RM_ATCA_VERIFY_MODE_EXTERNAL, 4u,
                                    message, signature, NULL);
    *is_verified = verify_result == RM_ATCA_SUCCESS;
    if (verify_result != RM_ATCA_CHECKMAC_VERIFY_FAILED) {
        status = verify_result;
    }
    return status;
}

int rm_atcab_verify_stored(rm_atcab_t *ctx, const uint8_t signature[64],
                           const uint8_t *message, uint16_t key_id,
                           int *is_verified)
{
    int status;
    int verify_result;

    if (ctx == NULL || signature == NULL || message == NULL ||
        is_verified == NULL || key_id >= 16u) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_challenge(ctx, signature);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    verify_result = rm_atcab_verify(ctx, 0u, key_id, message, NULL, NULL);
    *is_verified = verify_result == RM_ATCA_SUCCESS;
    if (verify_result != RM_ATCA_CHECKMAC_VERIFY_FAILED) {
        status = verify_result;
    }
    return status;
}

static int verify_validate_common(rm_atcab_t *ctx, uint8_t mode,
                                  uint16_t key_id, const uint8_t *message,
                                  const uint8_t *other_data,
                                  int *is_verified)
{
    int status;

    if (ctx == NULL || message == NULL || other_data == NULL ||
        is_verified == NULL || key_id >= 16u) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_verify(ctx, mode, key_id, message, NULL, other_data);
    *is_verified = status == RM_ATCA_SUCCESS;
    if (status == RM_ATCA_CHECKMAC_VERIFY_FAILED) {
        status = RM_ATCA_SUCCESS;
    }
    return status;
}

int rm_atcab_verify_validate(rm_atcab_t *ctx, uint16_t key_id,
                             const uint8_t *message, const uint8_t *other_data,
                             int *is_verified)
{
    return verify_validate_common(ctx, RM_ATCA_VERIFY_MODE_VALIDATE, key_id,
                                  message, other_data, is_verified);
}

int rm_atcab_verify_invalidate(rm_atcab_t *ctx, uint16_t key_id,
                               const uint8_t *message,
                               const uint8_t *other_data,
                               int *is_verified)
{
    return verify_validate_common(ctx, RM_ATCA_VERIFY_MODE_INVALIDATE,
                                  key_id, message, other_data, is_verified);
}

/* ------------------------------------------------------------------ */
/* ECDH                                                                */
/* ------------------------------------------------------------------ */

int rm_atcab_ecdh(rm_atcab_t *ctx, uint16_t key_id, const uint8_t *pub_key,
                  uint8_t *shared_secret)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL || pub_key == NULL || shared_secret == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(shared_secret, 0, 32u);
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0u);
    rm_atca_pkt_set_param2(&pkt, key_id);
    rm_atca_pkt_set_data(&pkt, pub_key, 0x40u);
    status = rm_atca_cmd_ecdh(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 4u, rsp);
    if (status == RM_ATCA_SUCCESS) {
        memcpy(shared_secret, rsp + 1, 32u);
    }
    return status;
}

int rm_atcab_ecdh_enc(rm_atcab_t *ctx, uint16_t key_id,
                      const uint8_t *pub_key, uint8_t *enc_pms,
                      uint8_t *pms)
{
    static const uint8_t marker[4] = {0xffu, 0xffu, 0xffu, 0xffu};
    int status;

    if (ctx == NULL || pub_key == NULL || enc_pms == NULL || pms == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_ecdh(ctx, key_id, pub_key, pms);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (memcmp(marker, enc_pms + 0x12, 4u) == 0 && enc_pms[0] == 0u) {
        return rm_atcab_read_enc(ctx, (uint16_t)(key_id + 1u), 0u, enc_pms,
                                 pms, key_id);
    }
    return status;
}

/* ------------------------------------------------------------------ */
/* Encrypted data                                                      */
/* ------------------------------------------------------------------ */

static int enc_setup_tempkey(rm_atcab_t *ctx, uint16_t enc_key_id,
                             rm_atcah_tempkey_t *tempkey,
                             uint8_t num_in[RM_ATCA_NUMIN_SIZE])
{
    uint8_t tempkey_data[32];
    uint8_t rand_out[32];
    uint8_t other[4];
    rm_atcah_nonce_params_t nonce;
    rm_atcah_gen_dig_params_t gendig;
    int status;

    memset(num_in, 0, RM_ATCA_NUMIN_SIZE);
    status = rm_atcab_read_data(ctx, 0u, 0u, 0u, 0u, tempkey_data, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = rm_atcab_nonce_rand(ctx, num_in, rand_out);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memset(&nonce, 0, sizeof(nonce));
    nonce.mode = 0u;
    nonce.nonce_in = num_in;
    nonce.rand_out = rand_out;
    nonce.tempkey = tempkey;
    status = rm_atcah_nonce(&nonce);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    other[0] = 0x15u;
    other[1] = 0x02u;
    other[2] = (uint8_t)(enc_key_id & 0xffu);
    other[3] = (uint8_t)(enc_key_id >> 8);
    status = rm_atcab_gendig(ctx, 2u, enc_key_id, other, 4u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memset(&gendig, 0, sizeof(gendig));
    gendig.mode = 2u;
    gendig.key_id = enc_key_id;
    gendig.other_data = other;
    gendig.num_in = num_in;
    gendig.tempkey = tempkey;
    return rm_atcah_gen_dig(&gendig);
}

int rm_atcab_read_enc(rm_atcab_t *ctx, uint16_t key_id, uint8_t block,
                      uint8_t *data, const uint8_t *enc_key,
                      uint16_t enc_key_id)
{
    rm_atcah_tempkey_t tempkey;
    uint8_t num_in[RM_ATCA_NUMIN_SIZE];
    size_t i;
    int status;

    (void)enc_key;
    if (ctx == NULL || data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = enc_setup_tempkey(ctx, enc_key_id, &tempkey, num_in);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = rm_atcab_read_zone(ctx, RM_ATCA_ZONE_DATA_FLAG, key_id, block,
                                0u, data, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    for (i = 0; i < 32u; i++) {
        data[i] = (uint8_t)(data[i] ^ tempkey.value[i]);
    }
    return RM_ATCA_SUCCESS;
}

int rm_atcab_write_enc(rm_atcab_t *ctx, uint16_t key_id, uint8_t block,
                       const uint8_t *data, const uint8_t *enc_key,
                       uint16_t enc_key_id)
{
    rm_atcah_tempkey_t tempkey;
    rm_atcah_write_auth_params_t auth;
    uint8_t num_in[RM_ATCA_NUMIN_SIZE];
    uint8_t write_data[32];
    uint8_t write_mac[32];
    uint16_t addr;
    int status;

    (void)enc_key;
    if (ctx == NULL || data == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    status = enc_setup_tempkey(ctx, enc_key_id, &tempkey, num_in);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = rm_atcab_get_addr(2u, key_id, block, 0u, &addr);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memset(&auth, 0, sizeof(auth));
    auth.mode = RM_ATCA_ZONE_DATA_FLAG;
    auth.key_id = addr;
    auth.num_in = num_in;
    auth.enc_data = write_data;
    auth.data = data;
    auth.mac_out = write_mac;
    auth.tempkey = &tempkey;
    status = rm_atcah_write_auth_mac(&auth);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return rm_atcab_write(ctx, RM_ATCA_ZONE_DATA_FLAG, addr, write_data,
                          write_mac);
}

int rm_atcab_read_encrypted(rm_atcab_t *ctx, uint16_t key_id,
                            uint8_t *data_out, uint8_t enc_key_id,
                            const uint8_t *enc_key)
{
    rm_atcah_tempkey_t tempkey;
    rm_atcah_decrypt_params_t decrypt;
    uint8_t num_in[RM_ATCA_NUMIN_SIZE];
    uint8_t read_data[32];
    int status;

    if (ctx == NULL || data_out == NULL || key_id >= 16u) {
        return RM_ATCA_BAD_PARAM;
    }
    if (enc_key == NULL) {
        status = rm_atcab_read_bytes_zone(ctx, 2u, key_id, 0u, data_out,
                                          0x20u);
        return status;
    }
    status = enc_setup_tempkey(ctx, enc_key_id, &tempkey, num_in);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = rm_atcab_read_bytes_zone(ctx, 2u, key_id, 0u, read_data,
                                      0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memset(&decrypt, 0, sizeof(decrypt));
    decrypt.data = read_data;
    decrypt.tempkey = &tempkey;
    status = rm_atcah_decrypt(&decrypt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memcpy(data_out, read_data, 32u);
    return RM_ATCA_SUCCESS;
}

int rm_atcab_priv_write(rm_atcab_t *ctx, uint16_t key_id,
                        const uint8_t *priv_key, uint8_t write_key_id,
                        const uint8_t *write_key)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    rm_atcah_tempkey_t tempkey;
    rm_atcah_privwrite_params_t auth;
    uint8_t num_in[RM_ATCA_NUMIN_SIZE];
    uint8_t enc_priv[36];
    uint8_t mac[32];
    uint8_t *p;
    int status;

    if (ctx == NULL || priv_key == NULL || key_id >= 16u) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(enc_priv, 0, sizeof(enc_priv));
    memset(mac, 0, sizeof(mac));
    rm_atca_pkt_reset(&pkt);
    if (write_key == NULL) {
        rm_atca_pkt_set_param1(&pkt, 0u);
        rm_atca_pkt_set_param2(&pkt, key_id);
        p = rm_atca_pkt_data(&pkt);
        memcpy(p, priv_key, 36u);
        memcpy(p + 36, mac, 32u);
    } else {
        status = enc_setup_tempkey(ctx, write_key_id, &tempkey, num_in);
        if (status != RM_ATCA_SUCCESS) {
            return status;
        }
        memset(&auth, 0, sizeof(auth));
        auth.mode = 0x40u;
        auth.key_id = key_id;
        auth.num_in = num_in;
        auth.enc_data = enc_priv;
        auth.data = priv_key;
        auth.mac_out = mac;
        auth.tempkey = &tempkey;
        status = rm_atcah_privwrite_auth_mac(&auth);
        if (status != RM_ATCA_SUCCESS) {
            return status;
        }
        rm_atca_pkt_set_param1(&pkt, 0x40u);
        rm_atca_pkt_set_param2(&pkt, key_id);
        p = rm_atca_pkt_data(&pkt);
        memcpy(p, enc_priv, 36u);
        memcpy(p + 36, mac, 32u);
    }
    status = rm_atca_cmd_privwrite(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 0x0du, rsp);
}

int rm_atcab_read_pubkey(rm_atcab_t *ctx, uint16_t slot, uint8_t *pubkey)
{
    uint8_t block[32];
    int status;

    slot = (uint16_t)(slot & 0xffffu);
    if (ctx == NULL || pubkey == NULL || !(slot >= 8u && slot < 16u)) {
        return RM_ATCA_BAD_PARAM;
    }
    status = rm_atcab_read_data(ctx, 2u, slot, 0u, 0u, block, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memcpy(pubkey, block + 4, 0x1cu);
    status = rm_atcab_read_data(ctx, 2u, slot, 1u, 0u, block, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memcpy(pubkey + 0x1c, block, 4u);
    memcpy(pubkey + 0x20, block + 4, 0x18u);
    status = rm_atcab_read_data(ctx, 2u, slot, 2u, 0u, block, 0x20u);
    if (status == RM_ATCA_SUCCESS) {
        memcpy(pubkey + 0x38, block, 8u);
    }
    return status;
}

int rm_atcab_write_pubkey(rm_atcab_t *ctx, uint16_t slot,
                          const uint8_t *pubkey)
{
    uint8_t block[32];
    int status;

    slot = (uint16_t)(slot & 0xffffu);
    if (ctx == NULL || pubkey == NULL || !(slot >= 8u && slot < 16u)) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(block, 0, sizeof(block));
    memcpy(block + 4, pubkey, 0x1cu);
    status = rm_atcab_write_data(ctx, 2u, slot, 0u, 0u, block, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, pubkey + 0x1c, 4u);
    memcpy(block + 4, pubkey + 0x20, 0x18u);
    status = rm_atcab_write_data(ctx, 2u, slot, 1u, 0u, block, 0x20u);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    memset(block, 0, sizeof(block));
    memcpy(block, pubkey + 0x38, 8u);
    return rm_atcab_write_data(ctx, 2u, slot, 2u, 0u, block, 0x20u);
}

/* ------------------------------------------------------------------ */
/* SHA                                                                 */
/* ------------------------------------------------------------------ */

int rm_atcab_sha_send_cmd(rm_atcab_t *ctx, uint8_t sha_mode,
                          size_t data_len, const void *data,
                          uint8_t *digest)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL || data_len > 0x40u ||
        (data_len > 0u && data == NULL)) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, sha_mode);
    rm_atca_pkt_set_param2(&pkt, (uint16_t)data_len);
    if (data_len > 0u) {
        rm_atca_pkt_set_data(&pkt, data, data_len);
    }
    status = rm_atca_cmd_sha(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    status = atca_exec(ctx, &pkt, 0x10u, rsp);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    if (pkt.rsp_size == 4u) {
        return RM_ATCA_SUCCESS;
    }
    if (pkt.rsp_size == RM_CFG_ATSHA_RSP_DATA32) {
        if (digest != NULL) {
            memcpy(digest, rsp + 1, 32u);
        }
        return RM_ATCA_SUCCESS;
    }
    return RM_ATCA_RX_FAIL;
}

int rm_atcab_sha_base(rm_atcab_t *ctx, uint8_t opcode, uint16_t length,
                      const void *data, uint8_t *digest)
{
    if (length == 0u || (data != NULL && length < 0x41u)) {
        return rm_atcab_sha_send_cmd(ctx, opcode, length, data, digest);
    }
    return RM_ATCA_BAD_PARAM;
}

int rm_atcab_sha_start(rm_atcab_t *ctx)
{
    return rm_atcab_sha_send_cmd(ctx, 0u, 0u, NULL, NULL);
}

int rm_atcab_sha_update(rm_atcab_t *ctx, const void *data)
{
    return rm_atcab_sha_base(ctx, 1u, 0x40u, data, NULL);
}

int rm_atcab_sha_end(rm_atcab_t *ctx, uint16_t length, const void *data,
                     uint8_t *digest)
{
    return rm_atcab_sha_base(ctx, 2u, length, data, digest);
}

typedef struct rm_atcab_sha_ctx {
    uint8_t block[64];
    size_t block_len;
} rm_atcab_sha_ctx_t;

int rm_atcab_hw_sha2_256(rm_atcab_t *ctx, const void *data, size_t length,
                         uint8_t *digest)
{
    rm_atcab_sha_ctx_t sha;
    const uint8_t *in = (const uint8_t *)data;
    size_t off = 0u;
    int status;

    if (ctx == NULL || digest == NULL ||
        (length > 0u && data == NULL)) {
        return RM_ATCA_BAD_PARAM;
    }
    memset(&sha, 0, sizeof(sha));
    status = rm_atcab_sha_start(ctx);
    while (status == RM_ATCA_SUCCESS && off < length) {
        size_t copy = 64u - sha.block_len;

        if (copy > length - off) {
            copy = length - off;
        }
        memcpy(sha.block + sha.block_len, in + off, copy);
        sha.block_len += copy;
        off += copy;
        if (sha.block_len == 64u) {
            status = rm_atcab_sha_update(ctx, sha.block);
            sha.block_len = 0u;
        }
    }
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    {
        uint8_t final_block[128];
        uint64_t bits = (uint64_t)length * 8u;
        size_t pad_len = sha.block_len < 56u
                             ? 56u - sha.block_len
                             : 120u - sha.block_len;
        size_t final_len;

        memset(final_block, 0, sizeof(final_block));
        memcpy(final_block, sha.block, sha.block_len);
        final_block[sha.block_len] = 0x80u;
        final_len = sha.block_len + pad_len;
        final_block[final_len + 0] = (uint8_t)(bits >> 56);
        final_block[final_len + 1] = (uint8_t)(bits >> 48);
        final_block[final_len + 2] = (uint8_t)(bits >> 40);
        final_block[final_len + 3] = (uint8_t)(bits >> 32);
        final_block[final_len + 4] = (uint8_t)(bits >> 24);
        final_block[final_len + 5] = (uint8_t)(bits >> 16);
        final_block[final_len + 6] = (uint8_t)(bits >> 8);
        final_block[final_len + 7] = (uint8_t)bits;
        final_len += 8u;
        if (final_len > 64u) {
            status = rm_atcab_sha_update(ctx, final_block);
            if (status == RM_ATCA_SUCCESS) {
                status = rm_atcab_sha_end(ctx, (uint16_t)(final_len - 64u),
                                          final_block + 64, digest);
            }
        } else {
            status = rm_atcab_sha_end(ctx, (uint16_t)final_len, final_block,
                                      digest);
        }
    }
    return status;
}

int rm_atcab_sha(rm_atcab_t *ctx, const void *data, size_t length,
                 uint8_t *digest)
{
    return rm_atcab_hw_sha2_256(ctx, data, length, digest);
}

int rm_atcab_updateextra(rm_atcab_t *ctx, uint8_t mode, uint16_t value)
{
    rm_atca_packet_t pkt;
    uint8_t rsp[RM_ATCA_PKT_CAP];
    int status;

    if (ctx == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, mode);
    rm_atca_pkt_set_param2(&pkt, value);
    status = rm_atca_cmd_updateextra(&pkt);
    if (status != RM_ATCA_SUCCESS) {
        return status;
    }
    return atca_exec(ctx, &pkt, 0x12u, rsp);
}
