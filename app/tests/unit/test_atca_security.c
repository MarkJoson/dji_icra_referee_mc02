/*
 * RM MC02 v2 - ATSHA204A packet, status and software crypto tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/crypto/sha256.h"
#include "rm/security/atca_cmd.h"
#include "rm/security/atca_transport.h"
#include "rm/security/atcab.h"
#include "rm/security/atcah.h"
#include "test_harness.h"

#if defined(RM_TEST_MOCK_HAL)
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/engine.h"
#include "rm/security/atsha_service.h"
#endif

static const uint8_t k_key0[32] = {
    0x39u, 0x9du, 0x56u, 0x5du, 0x04u, 0xa5u, 0x13u, 0x5du,
    0xbcu, 0xe3u, 0x41u, 0x23u, 0xb3u, 0xb4u, 0x20u, 0x2eu,
    0xbeu, 0x2au, 0xccu, 0x1du, 0xfdu, 0xf4u, 0xcfu, 0xd2u,
    0x72u, 0xf9u, 0xb0u, 0x88u, 0xa9u, 0xb9u, 0x7du, 0x50u
};

static uint16_t pkt_crc(const rm_atca_packet_t *pkt)
{
    uint16_t crc = rm_crc16_atca(pkt->buf + 1, (size_t)pkt->count - 2u);

    return crc;
}

static int pkt_crc_ok(const rm_atca_packet_t *pkt)
{
    uint16_t stored =
        (uint16_t)((uint16_t)pkt->buf[pkt->count - 1u] |
                   ((uint16_t)pkt->buf[pkt->count] << 8));

    return pkt_crc(pkt) == stored;
}

static void test_packet_builders(void)
{
    rm_atca_packet_t pkt;

    /* Read: 32-byte form and 4-byte form. */
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x80u);
    rm_atca_pkt_set_param2(&pkt, 0x0015u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_read(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);
    TEST_ASSERT_EQ_U64(pkt.buf[1], 7u);
    TEST_ASSERT_EQ_U64(pkt.buf[2], 0x02u);
    TEST_ASSERT_EQ_U64(pkt.buf[3], 0x80u);
    TEST_ASSERT_EQ_U64(pkt.buf[4], 0x15u);
    TEST_ASSERT_EQ_U64(pkt.buf[5], 0x00u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, RM_CFG_ATSHA_RSP_DATA32);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    TEST_ASSERT_EQ_U64(pkt.buf[0x8a], 0x00u);
    TEST_ASSERT_EQ_U64(pkt.buf[0x8b], RM_CFG_ATSHA_RSP_DATA32);

    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x00u);
    rm_atca_pkt_set_param2(&pkt, 0x0000u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_read(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, 7u);
    TEST_ASSERT(pkt_crc_ok(&pkt));

    /* MAC count depends on mode bit 0. */
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x00u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_mac(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x27u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, RM_CFG_ATSHA_RSP_DATA32);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x01u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_mac(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);

    /* Write: 32-byte / 4-byte / MAC variants. */
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x80u);
    rm_atca_pkt_set_param2(&pkt, 0x1234u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_write(&pkt, 0), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x27u);
    TEST_ASSERT_EQ_U64(pkt.buf[4], 0x34u);
    TEST_ASSERT_EQ_U64(pkt.buf[5], 0x12u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, 4u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    TEST_ASSERT_EQ_INT(rm_atca_cmd_write(&pkt, 1), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x47u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x00u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_write(&pkt, 0), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x0bu);

    /* CheckMac / Info / Lock / Counter / Pause / HMAC / Random. */
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_checkmac(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x54u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, 4u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_info(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, 7u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_lock(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);
    TEST_ASSERT_EQ_U64(pkt.buf[2], 0x17u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_counter(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, RM_CFG_ATSHA_RSP_COUNTER);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_pause(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.buf[2], 0x01u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_hmac(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);
    TEST_ASSERT_EQ_U64(pkt.buf[2], 0x11u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_random(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.buf[2], 0x1bu);
    TEST_ASSERT(pkt_crc_ok(&pkt));

    /* Nonce modes. */
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x00u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_nonce(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x1bu);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, RM_CFG_ATSHA_RSP_DATA32);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x03u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_nonce(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x27u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, 4u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x02u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_nonce(&pkt), RM_ATCA_BAD_PARAM);

    /* Verify mode-dependent counts. */
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x00u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_verify(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x47u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x02u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_verify(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x87u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x03u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_verify(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x5au);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x04u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_verify(&pkt), RM_ATCA_BAD_PARAM);

    /* GenDig / DeriveKey / GenKey / Sign / ECDH / PrivWrite / SHA. */
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x03u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_gendig(&pkt, 0), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x27u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x02u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_gendig(&pkt, 1), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x0bu);
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_derivekey(&pkt, 1), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x27u);
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_derivekey(&pkt, 0), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x10u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_genkey(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x0au);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, 4u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_genkey(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, RM_CFG_ATSHA_RSP_GENKEY);
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_sign(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, RM_CFG_ATSHA_RSP_SIGN);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_ecdh(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x47u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_privwrite(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x4bu);
    TEST_ASSERT(pkt_crc_ok(&pkt));

    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x01u);
    rm_atca_pkt_set_param2(&pkt, 4u);
    rm_atca_pkt_set_data(&pkt, "abcd", 4u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_sha(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 0x0bu);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, RM_CFG_ATSHA_RSP_DATA32);
    TEST_ASSERT_EQ_U64(pkt.buf[4], 0x04u);
    TEST_ASSERT_EQ_U64(pkt.buf[5], 0x00u);
    TEST_ASSERT_MEM_EQ(pkt.buf + 6, "abcd", 4u);
    TEST_ASSERT(pkt_crc_ok(&pkt));
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x00u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_sha(&pkt), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(pkt.count, 7u);
    TEST_ASSERT_EQ_U64(pkt.rsp_size, 4u);
    rm_atca_pkt_reset(&pkt);
    rm_atca_pkt_set_param1(&pkt, 0x06u);
    TEST_ASSERT_EQ_INT(rm_atca_cmd_sha(&pkt), RM_ATCA_BAD_PARAM);
}

static void test_status_mapping(void)
{
    static const uint8_t ok[4] = {0x04u, 0x00u, 0x03u, 0x40u};
    static const uint8_t bad01[4] = {0x04u, 0x01u, 0x00u, 0x00u};
    static const uint8_t bad03[4] = {0x04u, 0x03u, 0x00u, 0x00u};
    static const uint8_t bad0f[4] = {0x04u, 0x0fu, 0x00u, 0x00u};
    static const uint8_t bad11[4] = {0x04u, 0x11u, 0x00u, 0x00u};
    static const uint8_t badff[4] = {0x04u, 0xffu, 0x00u, 0x00u};
    static const uint8_t bad02[4] = {0x04u, 0x02u, 0x00u, 0x00u};
    static const uint8_t data[4] = {0x23u, 0x01u, 0x02u, 0x03u};

    TEST_ASSERT_EQ_INT(rm_atca_is_error(ok), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_INT(rm_atca_is_error(bad01),
                       RM_ATCA_CHECKMAC_VERIFY_FAILED);
    TEST_ASSERT_EQ_INT(rm_atca_is_error(bad03), RM_ATCA_PARSE_ERROR);
    TEST_ASSERT_EQ_INT(rm_atca_is_error(bad0f), RM_ATCA_EXECUTION_ERROR);
    TEST_ASSERT_EQ_INT(rm_atca_is_error(bad11), RM_ATCA_BAD_OPCODE);
    TEST_ASSERT_EQ_INT(rm_atca_is_error(badff), RM_ATCA_STATUS_CRC);
    TEST_ASSERT_EQ_INT(rm_atca_is_error(bad02), RM_ATCA_STATUS_UNKNOWN);
    TEST_ASSERT_EQ_INT(rm_atca_is_error(data), RM_ATCA_SUCCESS);
    TEST_ASSERT_MEM_EQ(rm_atca_ok_header, ok, 4u);
    TEST_ASSERT_MEM_EQ(rm_atca_wake_token, "\x04\x11\x33\x43", 4u);
}

static void test_exec_times_and_addr(void)
{
    uint16_t addr = 0u;
    uint32_t size = 0u;

    TEST_ASSERT_EQ_U64(rm_atca_get_exec_time(0), 3u);
    TEST_ASSERT_EQ_U64(rm_atca_get_exec_time(1), 38u);
    TEST_ASSERT_EQ_U64(rm_atca_get_exec_time(6), 0u);
    TEST_ASSERT_EQ_U64(rm_atca_get_exec_time(15), 5u);
    TEST_ASSERT_EQ_U64(rm_atca_get_exec_time(20), 42u);
    TEST_ASSERT_EQ_U64(rm_atca_get_exec_time(21), 0u);

    TEST_ASSERT_EQ_INT(rm_atcab_get_addr(0u, 0u, 2u, 5u, &addr),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(addr, 0x0015u);
    TEST_ASSERT_EQ_INT(rm_atcab_get_addr(2u, 3u, 1u, 2u, &addr),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(addr, 0x011Au);
    TEST_ASSERT_EQ_INT(rm_atcab_get_addr(3u, 0u, 0u, 0u, &addr),
                       RM_ATCA_BAD_PARAM);

    TEST_ASSERT_EQ_INT(rm_atcab_get_zone_size(0u, 0u, &size),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(size, 0x58u);
    TEST_ASSERT_EQ_INT(rm_atcab_get_zone_size(1u, 0u, &size),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(size, 0x40u);
    TEST_ASSERT_EQ_INT(rm_atcab_get_zone_size(2u, 0u, &size),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(size, 0x20u);
    TEST_ASSERT_EQ_INT(rm_atcab_get_zone_size(3u, 0u, &size),
                       RM_ATCA_BAD_PARAM);
}

static void test_atcah_vectors(void)
{
    static const uint8_t rand_out[32] = {
        0x00u, 0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u,
        0x08u, 0x09u, 0x0au, 0x0bu, 0x0cu, 0x0du, 0x0eu, 0x0fu,
        0x10u, 0x11u, 0x12u, 0x13u, 0x14u, 0x15u, 0x16u, 0x17u,
        0x18u, 0x19u, 0x1au, 0x1bu, 0x1cu, 0x1du, 0x1eu, 0x1fu
    };
    static const uint8_t nonce_in[20] = {
        0x20u, 0x21u, 0x22u, 0x23u, 0x24u, 0x25u, 0x26u, 0x27u,
        0x28u, 0x29u, 0x2au, 0x2bu, 0x2cu, 0x2du, 0x2eu, 0x2fu,
        0x30u, 0x31u, 0x32u, 0x33u
    };
    static const uint8_t expected_nonce[32] = {
        0x37u, 0xf5u, 0xa6u, 0x2eu, 0x00u, 0xffu, 0xc1u, 0x5eu,
        0x5du, 0x0bu, 0x52u, 0x34u, 0x55u, 0xd3u, 0x44u, 0x08u,
        0xebu, 0x1fu, 0x7du, 0xe4u, 0x2cu, 0xe8u, 0x76u, 0x0fu,
        0xe6u, 0xa9u, 0x21u, 0x4cu, 0x01u, 0xbbu, 0xefu, 0x49u
    };
    static const uint8_t challenge[32] = {
        0x00u, 0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u,
        0x08u, 0x09u, 0x0au, 0x0bu, 0x0cu, 0x0du, 0x0eu, 0x0fu,
        0x10u, 0x11u, 0x12u, 0x13u, 0x14u, 0x15u, 0x16u, 0x17u,
        0x18u, 0x19u, 0x1au, 0x1bu, 0x1cu, 0x1du, 0x1eu, 0x1fu
    };
    static const uint8_t expected_mac[32] = {
        0x8du, 0xb4u, 0x22u, 0xc2u, 0x37u, 0xbdu, 0x0eu, 0xc6u,
        0x44u, 0x67u, 0xdcu, 0xeeu, 0x7bu, 0x9du, 0x5au, 0x9eu,
        0x61u, 0xb7u, 0x73u, 0xd1u, 0x5fu, 0x3au, 0xa7u, 0x84u,
        0x75u, 0xfdu, 0xe7u, 0x15u, 0xa0u, 0x9du, 0x3cu, 0x52u
    };
    static const uint8_t serial[13] = {
        0x01u, 0x23u, 0x45u, 0x67u, 0x89u, 0xabu, 0xcdu, 0xefu,
        0x01u, 0x00u, 0x00u, 0x00u, 0x00u
    };
    static const uint8_t expected_checkmac[32] = {
        0xe4u, 0x34u, 0xeeu, 0x4bu, 0xe1u, 0x20u, 0x85u, 0xe4u,
        0xbau, 0xfdu, 0xa8u, 0xf6u, 0x26u, 0x82u, 0x82u, 0x44u,
        0x59u, 0x1au, 0xa5u, 0xabu, 0x2du, 0x37u, 0x59u, 0x8du,
        0xd0u, 0x16u, 0xbbu, 0xc3u, 0x37u, 0xfau, 0x42u, 0x96u
    };
    static const uint8_t expected_gendig[32] = {
        0xdau, 0x63u, 0x5cu, 0x24u, 0x90u, 0x37u, 0xc1u, 0x41u,
        0x97u, 0x1fu, 0x20u, 0x7fu, 0xbfu, 0x02u, 0x6du, 0x62u,
        0x11u, 0x29u, 0x6au, 0xd3u, 0xf6u, 0x32u, 0x4bu, 0x40u,
        0xa6u, 0x8bu, 0x20u, 0xfcu, 0xcfu, 0x11u, 0xeau, 0x85u
    };
    rm_atcah_tempkey_t tempkey;
    rm_atcah_nonce_params_t nonce;
    rm_atcah_mac_params_t mac;
    rm_atcah_check_mac_params_t check;
    rm_atcah_gen_dig_params_t gendig;
    rm_atcah_decrypt_params_t decrypt;
    uint8_t zeros[13];
    uint8_t num_in[13];
    uint8_t mac_out[32];
    uint8_t data[32];
    uint8_t other[4] = {0x15u, 0x02u, 0x00u, 0x00u};
    unsigned i;

    memset(zeros, 0, sizeof(zeros));
    memset(&tempkey, 0, sizeof(tempkey));
    memset(&nonce, 0, sizeof(nonce));
    nonce.mode = 0u;
    nonce.nonce_in = nonce_in;
    nonce.rand_out = rand_out;
    nonce.tempkey = &tempkey;
    TEST_ASSERT_EQ_INT(rm_atcah_nonce(&nonce), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_U64(tempkey.valid, 1u);
    TEST_ASSERT_MEM_EQ(tempkey.value, expected_nonce, 32u);

    /* MAC mode 0 over key || challenge || {08,00,00,00,zeros}. */
    memset(&mac, 0, sizeof(mac));
    mac.mode = 0u;
    mac.key = k_key0;
    mac.challenge = challenge;
    mac.other_data = zeros;
    mac.mac_out = mac_out;
    TEST_ASSERT_EQ_INT(rm_atcah_mac(&mac), RM_ATCA_SUCCESS);
    TEST_ASSERT_MEM_EQ(mac_out, expected_mac, 32u);

    /* CheckMac mode 1 uses the TempKey as challenge and the serial. */
    for (i = 0; i < sizeof(num_in); i++) {
        num_in[i] = (uint8_t)(0xf0u + i);
    }
    memset(&check, 0, sizeof(check));
    check.mode = 1u;
    check.key_id = 0u;
    check.num_in = num_in;
    check.mac_out = mac_out;
    check.other_data = serial;
    check.key = k_key0;
    check.tempkey = &tempkey;
    TEST_ASSERT_EQ_INT(rm_atcah_check_mac(&check), RM_ATCA_SUCCESS);
    TEST_ASSERT_MEM_EQ(mac_out, expected_checkmac, 32u);

    /* GenDig mode 2 continues from the TempKey digest. */
    memset(&gendig, 0, sizeof(gendig));
    gendig.mode = 2u;
    gendig.key_id = 0u;
    gendig.other_data = other;
    gendig.num_in = zeros;
    gendig.tempkey = &tempkey;
    TEST_ASSERT_EQ_INT(rm_atcah_gen_dig(&gendig), RM_ATCA_SUCCESS);
    TEST_ASSERT_MEM_EQ(tempkey.value, expected_gendig, 32u);
    TEST_ASSERT_EQ_U64(tempkey.decrypt_ready, 1u);

    /* Decrypt XORs with the TempKey digest and invalidates it. */
    for (i = 0; i < sizeof(data); i++) {
        data[i] = (uint8_t)i;
    }
    memset(&decrypt, 0, sizeof(decrypt));
    decrypt.data = data;
    decrypt.tempkey = &tempkey;
    TEST_ASSERT_EQ_INT(rm_atcah_decrypt(&decrypt), RM_ATCA_SUCCESS);
    for (i = 0; i < sizeof(data); i++) {
        TEST_ASSERT_EQ_U64(data[i],
                           (uint8_t)(i ^ expected_gendig[i]));
    }
    TEST_ASSERT_EQ_U64(tempkey.valid, 0u);
    TEST_ASSERT_EQ_INT(rm_atcah_decrypt(&decrypt),
                       RM_ATCA_EXECUTION_ERROR);

    /* Invalid parameters. */
    memset(&nonce, 0, sizeof(nonce));
    nonce.mode = 2u;
    nonce.nonce_in = nonce_in;
    nonce.tempkey = &tempkey;
    TEST_ASSERT_EQ_INT(rm_atcah_nonce(&nonce), RM_ATCA_BAD_PARAM);
    memset(&check, 0, sizeof(check));
    TEST_ASSERT_EQ_INT(rm_atcah_check_mac(&check), RM_ATCA_BAD_PARAM);
}

/*
 * Independent CheckMac mode-1 vector built directly from the golden byte
 * layout (cluster_13_atcah_atsha.c:483-493, golden 0x42f214/0x42f234):
 *   SHA256(key[32] || TempKey[32] || message[24]) with
 *   message = { other[0..3], other8[0..7], other[4..6], num_in[8],
 *               other[7..10], num_in[0..1], other[11..12] }
 * where num_in is the chip serial (+4) and other_data is the 13-byte
 * challenge (+0x10).  Serial and challenge deliberately contain
 * different bytes; swapping the roles must change the digest.
 */
static void test_checkmac_role_vector(void)
{
    uint8_t key[32];
    uint8_t challenge[13];
    uint8_t serial[13];
    uint8_t message[24];
    uint8_t block[88];
    uint8_t expected[32];
    uint8_t mac_out[32];
    rm_atcah_tempkey_t tempkey;
    rm_atcah_check_mac_params_t check;
    unsigned i;

    memset(key, 0x39, sizeof(key));
    for (i = 0; i < sizeof(serial); i++) {
        serial[i] = (uint8_t)(0x10u + i);
    }
    for (i = 0; i < sizeof(challenge); i++) {
        challenge[i] = (uint8_t)(0xa0u + i);
    }
    memset(&tempkey, 0, sizeof(tempkey));
    for (i = 0; i < sizeof(tempkey.value); i++) {
        tempkey.value[i] = (uint8_t)(0x80u + i);
    }
    tempkey.valid = 1u;

    memset(message, 0, sizeof(message));
    memcpy(message, challenge, 4u);
    message[12] = challenge[4];
    message[13] = challenge[5];
    message[14] = challenge[6];
    message[15] = serial[8];
    memcpy(message + 16, challenge + 7, 4u);
    message[20] = serial[0];
    message[21] = serial[1];
    message[22] = challenge[11];
    message[23] = challenge[12];
    memcpy(block, key, 32u);
    memcpy(block + 32, tempkey.value, 32u);
    memcpy(block + 64, message, sizeof(message));
    rm_sha256(block, sizeof(block), expected);

    memset(&check, 0, sizeof(check));
    check.mode = 1u;
    check.num_in = serial;
    check.other_data = challenge;
    check.mac_out = mac_out;
    check.key = key;
    check.tempkey = &tempkey;
    TEST_ASSERT_EQ_INT(rm_atcah_check_mac(&check), RM_ATCA_SUCCESS);
    TEST_ASSERT_MEM_EQ(mac_out, expected, sizeof(expected));

    /* Reversed roles (the pre-fix v2 call shape) must NOT match. */
    check.num_in = challenge;
    check.other_data = serial;
    TEST_ASSERT_EQ_INT(rm_atcah_check_mac(&check), RM_ATCA_SUCCESS);
    TEST_ASSERT(memcmp(mac_out, expected, sizeof(expected)) != 0);
}

#if defined(RM_TEST_MOCK_HAL)

static unsigned g_oled_pause_calls;
static unsigned g_oled_resume_calls;

static void oled_pause_cb(void *user, int pause)
{
    (void)user;
    if (pause != 0) {
        g_oled_pause_calls++;
    } else {
        g_oled_resume_calls++;
    }
}

static void test_watchdog_end_to_end(void)
{
    rm_hal_t *hal = rm_hal_create();
    rm_proto_engine_cfg_t cfg;
    rm_proto_engine_t *engine;
    rm_atsha_svc_t *svc;
    rm_atcab_t atcab;
    uint8_t serial[RM_ATCAB_SERIAL_SIZE];
    int locked = 0;

    TEST_ASSERT(hal != NULL);
    rm_hal_mock_reset(hal);
    {
        /* Distinct serial vs. the fixed 0xf0..0xfc challenge bytes. */
        static const uint8_t distinct_serial[13] = {
            0x11u, 0x22u, 0x33u, 0x44u, 0x55u, 0x66u, 0x77u,
            0x88u, 0x99u, 0xaau, 0xbbu, 0xccu, 0xddu
        };

        rm_hal_mock_atsha_set_serial(hal, distinct_serial,
                                     sizeof(distinct_serial));
    }
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = hal;
    engine = rm_proto_engine_create(&cfg);
    TEST_ASSERT(engine != NULL);
    svc = rm_atsha_svc_create(engine, hal);
    TEST_ASSERT(svc != NULL);
    g_oled_pause_calls = 0u;
    g_oled_resume_calls = 0u;
    rm_atsha_svc_set_oled_pause(svc, oled_pause_cb, NULL);
    TEST_ASSERT_EQ_INT(rm_atsha_svc_start(svc), RM_OK);

    TEST_ASSERT_EQ_INT(rm_atcab_open(&atcab, hal), RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_INT(rm_atcab_is_locked(&atcab, 0u, &locked),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_INT(locked, 1);
    TEST_ASSERT_EQ_INT(rm_atcab_is_locked(&atcab, 1u, &locked),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_EQ_INT(locked, 1);
    TEST_ASSERT_EQ_INT(rm_atcab_read_serial_number(&atcab, serial),
                       RM_ATCA_SUCCESS);
    TEST_ASSERT_MEM_EQ(serial, "\x11\x22\x33\x44\x55\x66\x77\x88\x99", 9u);
    rm_atcab_close(&atcab);

    TEST_ASSERT_EQ_INT(rm_atsha_watchdog(svc), 0);
    /* Every chip transaction is bracketed by oled_disable/oled_enable. */
    TEST_ASSERT(g_oled_pause_calls > 0u);
    TEST_ASSERT_EQ_U64(g_oled_pause_calls, g_oled_resume_calls);

    /*
     * The mock device must reject a caller that swaps serial/challenge:
     * it computes the digest with its internal serial in the num_in role
     * and the wire OtherData in the other_data role, exactly like the
     * golden host.  A mirrored mock would silently accept this.
     */
    {
        static const uint8_t good_serial[13] = {
            0x11u, 0x22u, 0x33u, 0x44u, 0x55u, 0x66u, 0x77u,
            0x88u, 0x99u, 0xaau, 0xbbu, 0xccu, 0xddu
        };
        uint8_t seed[32];
        uint8_t mac[32];
        uint8_t mac_bad[32];
        uint8_t nonce_in[20];
        uint8_t rand_out[32];
        uint8_t challenge13[13];
        rm_atcah_tempkey_t tempkey;
        rm_atcah_nonce_params_t nonce;
        rm_atcah_check_mac_params_t check;
        unsigned i;

        memset(seed, 0x55, sizeof(seed));
        memset(nonce_in, 0, sizeof(nonce_in));
        memset(rand_out, 0, sizeof(rand_out));
        memset(&tempkey, 0, sizeof(tempkey));
        for (i = 0; i < sizeof(challenge13); i++) {
            challenge13[i] = (uint8_t)(i - 0x10u);
        }
        TEST_ASSERT_EQ_INT(rm_atcab_open(&atcab, hal), RM_ATCA_SUCCESS);
        TEST_ASSERT_EQ_INT(rm_atcab_mac(&atcab, 0u, 0u, seed, mac),
                           RM_ATCA_SUCCESS);
        TEST_ASSERT_EQ_INT(rm_atcab_nonce_rand(&atcab, nonce_in, rand_out),
                           RM_ATCA_SUCCESS);
        memset(&nonce, 0, sizeof(nonce));
        nonce.mode = 0u;
        nonce.nonce_in = nonce_in;
        nonce.rand_out = rand_out;
        nonce.tempkey = &tempkey;
        TEST_ASSERT_EQ_INT(rm_atcah_nonce(&nonce), RM_ATCA_SUCCESS);

        /* Correct roles: serial at num_in, challenge at other_data. */
        memset(&check, 0, sizeof(check));
        check.mode = 1u;
        check.num_in = good_serial;
        check.other_data = challenge13;
        check.mac_out = mac;
        check.key = rm_atsha_key_zone0;
        check.tempkey = &tempkey;
        TEST_ASSERT_EQ_INT(rm_atcah_check_mac(&check), RM_ATCA_SUCCESS);
        TEST_ASSERT_EQ_INT(rm_atcab_checkmac(&atcab, 1u, 0u, NULL, mac,
                                             challenge13),
                           RM_ATCA_SUCCESS);

        /* Reversed roles must be rejected by the device emulation. */
        check.num_in = challenge13;
        check.other_data = good_serial;
        check.mac_out = mac_bad;
        TEST_ASSERT_EQ_INT(rm_atcah_check_mac(&check), RM_ATCA_SUCCESS);
        TEST_ASSERT(rm_atcab_checkmac(&atcab, 1u, 0u, NULL, mac_bad,
                                      good_serial) != RM_ATCA_SUCCESS);
        rm_atcab_close(&atcab);
    }

    rm_atsha_svc_destroy(svc);
    rm_proto_engine_destroy(engine);
    rm_hal_destroy(hal);
}

static void test_service_command_handlers(void)
{
    rm_hal_t *hal = rm_hal_create();
    rm_proto_engine_cfg_t cfg;
    rm_proto_engine_t *engine;
    rm_atsha_svc_t *svc;
    rm_proto_frame_params_t params;
    uint8_t frame[64];
    uint8_t internal[128];
    uint8_t reply[512];
    size_t frame_len = 0u;
    size_t internal_len;
    size_t taken;
    uint64_t deadline;

    TEST_ASSERT(hal != NULL);
    rm_hal_mock_reset(hal);
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = hal;
    cfg.robot_type = 0xffu;
    cfg.robot_id = 0xffu;
    cfg.module_type = 1u;
    engine = rm_proto_engine_create(&cfg);
    TEST_ASSERT(engine != NULL);
    svc = rm_atsha_svc_create(engine, hal);
    TEST_ASSERT(svc != NULL);
    g_oled_pause_calls = 0u;
    g_oled_resume_calls = 0u;
    rm_atsha_svc_set_oled_pause(svc, oled_pause_cb, NULL);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(engine), RM_OK);
    TEST_ASSERT_EQ_INT(rm_atsha_svc_start(svc), RM_OK);

    /*
     * Production dispatch path: module_mon owns the single command inbox
     * and forwards canonical frames to the service.  Feed the same frame
     * shape that path delivers (normalized internal frame).
     */
    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 9u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 1u;
    params.receiver_module_type = 0u;
    params.sender_module_type = 0x81u;
    params.cmd_id = RM_CMD_ATSHA_GET_CONFIG;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, frame, sizeof(frame),
                                             &frame_len),
                       RM_OK);
    internal_len = rm_proto_frame_normalize(frame, frame_len, internal,
                                            sizeof(internal));
    TEST_ASSERT(internal_len > 0u);
    TEST_ASSERT_EQ_INT(rm_atsha_svc_dispatch(svc, RM_CMD_ATSHA_GET_CONFIG,
                                             internal, internal_len),
                       RM_OK);
    deadline = rm_now_ms() + 3000u;
    taken = 0u;
    while (taken == 0u && rm_now_ms() < deadline) {
        taken = rm_hal_mock_serial_take(hal, RM_SERIAL_USB, reply,
                                        sizeof(reply));
        if (taken == 0u) {
            rm_sleep_ms(1u);
        }
    }
    TEST_ASSERT(taken > 0u);

    /* ATSHA must reject module_mon's 0x140E rootfs request. */
    TEST_ASSERT_EQ_INT(rm_atsha_svc_dispatch(svc, RM_CMD_GET_ROOTFS_VERSION,
                                             internal, internal_len),
                       RM_ERR_PARAM);
    TEST_ASSERT(g_oled_pause_calls > 0u);
    TEST_ASSERT_EQ_U64(g_oled_pause_calls, g_oled_resume_calls);
    {
        rm_proto_frame_t reply_frame;
        size_t consumed = 0u;

        TEST_ASSERT_EQ_INT(rm_proto_frame_decode(reply, taken,
                                                 &reply_frame, &consumed),
                           RM_OK);
        TEST_ASSERT_EQ_U64(reply_frame.version, RM_PROTO_VERSION_V0);
        TEST_ASSERT_EQ_U64(reply_frame.cmd_id, RM_CMD_ATSHA_GET_CONFIG);
        TEST_ASSERT_EQ_U64(reply_frame.payload_len, 32u);
        TEST_ASSERT_MEM_EQ(reply_frame.payload, "\x01\x23", 2u);
        TEST_ASSERT_EQ_U64(reply_frame.sender_module_type, 0x01u);
    }

    rm_atsha_svc_destroy(svc);
    TEST_ASSERT_EQ_INT(rm_proto_engine_stop(engine), RM_OK);
    rm_proto_engine_destroy(engine);
    rm_hal_destroy(hal);
}


static void test_atcab_sha_engine(void)
{
    static const struct {
        size_t len;
        const char *hex;
    } vectors[] = {
        {0u, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"},
        {3u, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"},
        {56u, "e7c0ae791030d5a6930b1b8a3e877b01bcffd44207ce5834cec5ba8a320b35a0"},
        {60u, "8b9fc1e4842de366b0e24a517ed97f459a393365c9bd070315cb6bf1784cd5a2"},
        {64u, "ce7ccfd59b8c3d5ca8bb16d35920e9373a5742e0017ca2e2eceafc44324cc657"},
        {130u, "aaeb90c9d13f9f352157b39dd4cf185f83c634cecda7eff6b958402e50066dbb"},
        {200u, "05b7d519d260b61a4883827442e4ede6b8e70f609ea92a9c9cc30669c652d54a"}
    };
    rm_hal_t *hal = rm_hal_create();
    rm_atcab_t atcab;
    uint8_t data[200];
    uint8_t digest[32];
    uint8_t expected[32];
    size_t i;
    unsigned v;

    TEST_ASSERT(hal != NULL);
    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(rm_atcab_open(&atcab, hal), RM_ATCA_SUCCESS);
    for (i = 0; i < sizeof(data); i++) {
        data[i] = (uint8_t)((i * 3u + 1u) & 0xffu);
    }
    for (v = 0; v < sizeof(vectors) / sizeof(vectors[0]); v++) {
        const uint8_t *src = vectors[v].len == 3u ? (const uint8_t *)"abc"
                                                  : data;
        const char *hex = vectors[v].hex;

        for (i = 0; i < 32u; i++) {
            unsigned value;

            TEST_ASSERT(sscanf(hex + 2u * i, "%2x", &value) == 1);
            expected[i] = (uint8_t)value;
        }
        TEST_ASSERT_EQ_INT(rm_atcab_sha(&atcab, src, vectors[v].len, digest),
                           RM_ATCA_SUCCESS);
        TEST_ASSERT_MEM_EQ(digest, expected, 32u);
    }
    rm_atcab_close(&atcab);
    rm_hal_destroy(hal);
}

#endif /* RM_TEST_MOCK_HAL */

int main(void)
{
    RUN_TEST(test_packet_builders);
    RUN_TEST(test_status_mapping);
    RUN_TEST(test_exec_times_and_addr);
    RUN_TEST(test_atcah_vectors);
    RUN_TEST(test_checkmac_role_vector);
#if defined(RM_TEST_MOCK_HAL)
    RUN_TEST(test_atcab_sha_engine);
    RUN_TEST(test_watchdog_end_to_end);
    RUN_TEST(test_service_command_handlers);
#endif
    return rm_test_summary("test_atca_security");
}
