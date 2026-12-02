/*
 * RM MC02 v2 - CryptoAuth command builders.
 */
#include "rm/security/atca_cmd.h"

#include <string.h>

#include "rm/core/endian.h"
#include "rm/crypto/crc.h"

void rm_atca_pkt_reset(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return;
    }
    memset(pkt, 0, sizeof(*pkt));
}

void rm_atca_pkt_set_param1(rm_atca_packet_t *pkt, uint8_t param1)
{
    if (pkt != NULL) {
        pkt->buf[RM_ATCA_PARAM1_OFF] = param1;
    }
}

void rm_atca_pkt_set_param2(rm_atca_packet_t *pkt, uint16_t param2)
{
    if (pkt != NULL) {
        rm_put_be16(pkt->buf + RM_ATCA_PARAM2_OFF, param2);
    }
}

uint8_t *rm_atca_pkt_data(rm_atca_packet_t *pkt)
{
    return pkt == NULL ? NULL : pkt->buf + RM_ATCA_DATA_OFF;
}

void rm_atca_pkt_set_data(rm_atca_packet_t *pkt, const void *data,
                          size_t len)
{
    if (pkt == NULL || (len > 0u && data == NULL)) {
        return;
    }
    if (len > RM_ATCA_PKT_CAP - RM_ATCA_DATA_OFF) {
        len = RM_ATCA_PKT_CAP - RM_ATCA_DATA_OFF;
    }
    if (len > 0u) {
        memcpy(pkt->buf + RM_ATCA_DATA_OFF, data, len);
    }
}

void rm_atca_cmd_finalize(rm_atca_packet_t *pkt)
{
    size_t crc_len;

    if (pkt == NULL || pkt->count < 3u) {
        return;
    }
    /* atCalcCrc(): crc_len = count - 2 over packet[1..]. */
    crc_len = (size_t)pkt->count - 2u;
    rm_crc16_atca_append(pkt->buf + 1u, crc_len);
}

/* Common header setup followed by the param2 byte swap and CRC. */
static void cmd_begin(rm_atca_packet_t *pkt, uint8_t opcode, uint8_t count,
                      uint16_t rsp_size)
{
    pkt->count = count;
    pkt->rsp_size = rsp_size;
    pkt->buf[RM_ATCA_COUNT_OFF] = count;
    pkt->buf[RM_ATCA_OPCODE_OFF] = opcode;
    rm_put_be16(pkt->buf + RM_ATCA_RSP_SIZE_OFF, rsp_size);
}

static void cmd_finish(rm_atca_packet_t *pkt)
{
    uint16_t param2 = rm_get_be16(pkt->buf + RM_ATCA_PARAM2_OFF);

    rm_put_le16(pkt->buf + RM_ATCA_PARAM2_OFF, param2);
    rm_atca_cmd_finalize(pkt);
}

int rm_atca_cmd_pause(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x01u, 7u, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_read(rm_atca_packet_t *pkt)
{
    uint16_t rsp;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    rsp = (pkt->buf[RM_ATCA_PARAM1_OFF] & 0x80u) != 0u
              ? RM_CFG_ATSHA_RSP_DATA32
              : 7u;
    cmd_begin(pkt, 0x02u, 7u, rsp);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_mac(rm_atca_packet_t *pkt)
{
    uint8_t count;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    count = (pkt->buf[RM_ATCA_PARAM1_OFF] & 1u) != 0u ? 7u : 0x27u;
    cmd_begin(pkt, 0x08u, count, RM_CFG_ATSHA_RSP_DATA32);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_hmac(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x11u, 7u, RM_CFG_ATSHA_RSP_DATA32);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_write(rm_atca_packet_t *pkt, int has_mac)
{
    uint8_t count;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    count = (pkt->buf[RM_ATCA_PARAM1_OFF] & 0x80u) != 0u ? 0x27u : 0x0bu;
    if (has_mac) {
        count = (uint8_t)(count + 0x20u);
    }
    cmd_begin(pkt, 0x12u, count, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_gendig(rm_atca_packet_t *pkt, int has_data)
{
    uint8_t count;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (pkt->buf[RM_ATCA_PARAM1_OFF] == 0x03u) {
        count = 0x27u;
    } else {
        count = has_data ? 0x0bu : 7u;
    }
    cmd_begin(pkt, 0x15u, count, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_nonce(rm_atca_packet_t *pkt)
{
    uint8_t mode;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    mode = (uint8_t)(pkt->buf[RM_ATCA_PARAM1_OFF] & 0x03u);
    if (mode < 2u) {
        cmd_begin(pkt, 0x16u, 0x1bu, RM_CFG_ATSHA_RSP_DATA32);
    } else if (mode == 3u) {
        cmd_begin(pkt, 0x16u, 0x27u, 4u);
    } else {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_lock(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x17u, 7u, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_random(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x1bu, 7u, RM_CFG_ATSHA_RSP_DATA32);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_derivekey(rm_atca_packet_t *pkt, int has_mac)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x1cu, has_mac ? 0x27u : 7u, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_updateextra(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x20u, 7u, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_counter(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x24u, 7u, RM_CFG_ATSHA_RSP_COUNTER);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_checkmac(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x28u, 0x54u, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_info(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x30u, 7u, RM_CFG_ATSHA_RSP_INFO);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_genkey(rm_atca_packet_t *pkt)
{
    uint8_t count;
    uint16_t rsp;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if ((pkt->buf[RM_ATCA_PARAM1_OFF] & 0x10u) == 0u) {
        count = 7u;
        rsp = RM_CFG_ATSHA_RSP_GENKEY;
    } else {
        count = 0x0au;
        rsp = 4u;
    }
    cmd_begin(pkt, 0x40u, count, rsp);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_sign(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x41u, 7u, RM_CFG_ATSHA_RSP_SIGN);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_ecdh(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x43u, 0x47u, RM_CFG_ATSHA_RSP_DATA32);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_verify(rm_atca_packet_t *pkt)
{
    uint8_t count;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    switch (pkt->buf[RM_ATCA_PARAM1_OFF]) {
    case 0u:
        count = 0x47u;
        break;
    case 1u:
    case 2u:
        count = 0x87u;
        break;
    case 3u:
    case 7u:
        count = 0x5au;
        break;
    default:
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x45u, count, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_privwrite(rm_atca_packet_t *pkt)
{
    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x46u, 0x4bu, 4u);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}

int rm_atca_cmd_sha(rm_atca_packet_t *pkt)
{
    uint16_t data_len;
    uint8_t mode;
    uint32_t mode_bit;
    uint8_t count;
    uint16_t rsp;

    if (pkt == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    data_len = rm_get_be16(pkt->buf + RM_ATCA_PARAM2_OFF);
    if (data_len > 0x40u) {
        return RM_ATCA_BAD_PARAM;
    }
    mode = pkt->buf[RM_ATCA_PARAM1_OFF];
    if (mode > 5u) {
        return RM_ATCA_BAD_PARAM;
    }
    mode_bit = 1u << (mode & 0x1fu);
    if ((mode_bit & 0x24u) != 0u) {
        rsp = RM_CFG_ATSHA_RSP_DATA32;
        count = (uint8_t)(data_len + 7u);
    } else if ((mode_bit & 0x19u) != 0u) {
        rsp = 4u;
        count = 7u;
    } else if ((mode_bit & 0x02u) != 0u) {
        rsp = RM_CFG_ATSHA_RSP_DATA32;
        count = (uint8_t)(data_len + 7u);
    } else {
        return RM_ATCA_BAD_PARAM;
    }
    cmd_begin(pkt, 0x47u, count, rsp);
    cmd_finish(pkt);
    return RM_ATCA_SUCCESS;
}
