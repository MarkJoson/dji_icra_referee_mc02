/*
 * RM MC02 v2 - crypto known-answer tests.
 *
 * Vectors cross-checked against the golden binary:
 *   - CRC tables extracted from wifiapp.elf (.rodata 0x4740a4 / 0x473ea4)
 *   - atCRC @0x436e0c
 *   - AES S-box/Rcon @0x4743ec / 0x4743e0
 *   - TEA block @0x440480 (16 rounds, little-endian words)
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/config.h"
#include "rm/crypto/aes_ctr.h"
#include "rm/crypto/crc.h"
#include "rm/crypto/sha256.h"
#include "rm/crypto/tea_cfb.h"
#include "test_harness.h"

static int hex_nibble(char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

static size_t parse_hex(const char *text, uint8_t *out, size_t cap)
{
    size_t count = 0;

    while (text[0] != '\0' && text[1] != '\0') {
        int high = hex_nibble(text[0]);
        int low = hex_nibble(text[1]);

        if (high < 0 || low < 0 || count >= cap) {
            break;
        }
        out[count] = (uint8_t)((high << 4) | low);
        count++;
        text += 2;
    }
    return count;
}

static void test_crc(void)
{
    static const char digits[] = "123456789";
    static const char name[] = "RoboMaster MC02";
    static const uint8_t bytes[4] = {0x00u, 0x01u, 0x02u, 0x03u};
    uint8_t buffer[64];
    uint8_t crc_bytes[2];

    TEST_ASSERT_EQ_INT(rm_crc8_dji(digits, 9u), 0xfb);
    TEST_ASSERT_EQ_INT(rm_crc8_dji(NULL, 0u), 0x77);
    TEST_ASSERT_EQ_INT(rm_crc8_dji(bytes, sizeof(bytes)), 0xf6);
    TEST_ASSERT_EQ_INT(rm_crc8_dji(name, sizeof(name) - 1u), 0xd0);

    memset(buffer, 0, sizeof(buffer));
    memcpy(buffer, digits, 9u);
    rm_crc8_append(buffer, 10u);
    TEST_ASSERT_EQ_INT(buffer[9], 0xfb);
    TEST_ASSERT(rm_crc8_verify(buffer, 10u));
    TEST_ASSERT(!rm_crc8_verify(buffer, 2u));
    TEST_ASSERT(!rm_crc8_verify(NULL, 10u));

    TEST_ASSERT_EQ_INT(rm_crc16_dji(digits, 9u), 0xdded);
    TEST_ASSERT_EQ_INT(rm_crc16_dji(NULL, 0u), 0xffff);
    TEST_ASSERT_EQ_INT(rm_crc16(bytes, sizeof(bytes), 0x1862u), 0xb832);
    TEST_ASSERT_EQ_INT(rm_crc16_dji(name, sizeof(name) - 1u), 0xa2a7);

    memset(buffer, 0, sizeof(buffer));
    memcpy(buffer, digits, 9u);
    rm_crc16_append(buffer, 11u);
    TEST_ASSERT_EQ_INT(buffer[9], 0xed);
    TEST_ASSERT_EQ_INT(buffer[10], 0xdd);
    TEST_ASSERT(rm_crc16_verify(buffer, 11u));
    TEST_ASSERT(rm_crc16_verify_init(buffer, 11u, 0x1862u));
    TEST_ASSERT(!rm_crc16_verify(buffer, 2u));

    TEST_ASSERT_EQ_INT(rm_crc16_atca(NULL, 0u), 0x0000);
    TEST_ASSERT_EQ_INT(rm_crc16_atca(digits, 9u), 0xbcdd);
    TEST_ASSERT_EQ_INT(rm_crc16_atca(bytes, sizeof(bytes)), 0x0885);
    TEST_ASSERT_EQ_INT(rm_crc16_atca(name, sizeof(name) - 1u), 0x9495);

    rm_crc16_atca_get(digits, 9u, crc_bytes);
    TEST_ASSERT_EQ_INT(crc_bytes[0], 0xdd);
    TEST_ASSERT_EQ_INT(crc_bytes[1], 0xbc);

    /* ATCA Read response packet: count 0x23 + 32 data + CRC16. */
    memset(buffer, 0, sizeof(buffer));
    buffer[0] = 0x23u;
    {
        static const uint8_t serial[9] = {0x01u, 0x23u, 0x45u, 0x67u,
                                          0x89u, 0xabu, 0xcdu, 0xefu,
                                          0x01u};

        memcpy(buffer + 1u, serial, sizeof(serial));
    }
    rm_crc16_atca_append(buffer, 33u);
    TEST_ASSERT_EQ_INT(buffer[33], 0xe3);
    TEST_ASSERT_EQ_INT(buffer[34], 0x40);
    TEST_ASSERT_EQ_INT(rm_crc16_atca(buffer, 33u), 0x40e3);
}

static void sha_check(const void *data, size_t len, const char *expected_hex)
{
    uint8_t digest[RM_SHA256_DIGEST_SIZE];
    uint8_t expected[RM_SHA256_DIGEST_SIZE];

    TEST_ASSERT_EQ_U64(parse_hex(expected_hex, expected, sizeof(expected)),
                       RM_SHA256_DIGEST_SIZE);
    rm_sha256(data, len, digest);
    TEST_ASSERT_MEM_EQ(digest, expected, RM_SHA256_DIGEST_SIZE);
}

static void test_sha256(void)
{
    static const char abc[] = "abc";
    static const char two_block[] =
        "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    uint8_t incremental[RM_SHA256_DIGEST_SIZE];
    rm_sha256_ctx_t ctx;
    uint8_t *million;
    size_t i;

    sha_check(NULL, 0u,
              "e3b0c44298fc1c149afbf4c8996fb924"
              "27ae41e4649b934ca495991b7852b855");
    sha_check(abc, 3u,
              "ba7816bf8f01cfea414140de5dae2223"
              "b00361a396177a9cb410ff61f20015ad");
    sha_check(two_block, strlen(two_block),
              "248d6a61d20638b8e5c026930c3e6039"
              "a33ce45964ff2167f6ecedd419db06c1");

    /* Incremental API must produce the same digest. */
    rm_sha256_init(&ctx);
    rm_sha256_update(&ctx, "a", 1u);
    rm_sha256_update(&ctx, "bc", 2u);
    rm_sha256_final(&ctx, incremental);
    {
        uint8_t expected[RM_SHA256_DIGEST_SIZE];

        TEST_ASSERT_EQ_U64(parse_hex(
                               "ba7816bf8f01cfea414140de5dae2223"
                               "b00361a396177a9cb410ff61f20015ad",
                               expected, sizeof(expected)),
                           RM_SHA256_DIGEST_SIZE);
        TEST_ASSERT_MEM_EQ(incremental, expected, sizeof(expected));
    }

    million = (uint8_t *)malloc(1000000u);
    TEST_ASSERT(million != NULL);
    if (million != NULL) {
        for (i = 0; i < 1000000u; i++) {
            million[i] = 'a';
        }
        sha_check(million, 1000000u,
                  "cdc76e5c9914fb9281a1c7e284d73e67"
                  "f1809a48a497200e046d39ccc7112cd0");
        free(million);
    }
}

static void test_aes(void)
{
    uint8_t key[16];
    uint8_t iv[16];
    uint8_t plaintext[64];
    uint8_t expected[64];
    uint8_t ciphertext[64];
    uint8_t block_in[16];
    uint8_t block_expected[16];
    uint8_t block_out[16];
    rm_aes128_ctx_t ctx;

    /* FIPS-197 C.1 single block vector. */
    TEST_ASSERT_EQ_U64(parse_hex("000102030405060708090a0b0c0d0e0f",
                                 key, sizeof(key)),
                       16u);
    TEST_ASSERT_EQ_U64(parse_hex("00112233445566778899aabbccddeeff",
                                 block_in, sizeof(block_in)),
                       16u);
    TEST_ASSERT_EQ_U64(parse_hex("69c4e0d86a7b0430d8cdb78070b4c55a",
                                 block_expected, sizeof(block_expected)),
                       16u);
    rm_aes128_init(&ctx, key, key);
    rm_aes128_encrypt_block(&ctx, block_in, block_out);
    TEST_ASSERT_MEM_EQ(block_out, block_expected, 16u);

    /* NIST SP 800-38A F.5.1 CTR-AES128 vector. */
    TEST_ASSERT_EQ_U64(parse_hex("2b7e151628aed2a6abf7158809cf4f3c",
                                 key, sizeof(key)),
                       16u);
    TEST_ASSERT_EQ_U64(parse_hex("f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff",
                                 iv, sizeof(iv)),
                       16u);
    TEST_ASSERT_EQ_U64(parse_hex(
                           "6bc1bee22e409f96e93d7e117393172a"
                           "ae2d8a571e03ac9c9eb76fac45af8e51"
                           "30c81c46a35ce411e5fbc1191a0a52ef"
                           "f69f2445df4f9b17ad2b417be66c3710",
                           plaintext, sizeof(plaintext)),
                       64u);
    TEST_ASSERT_EQ_U64(parse_hex(
                           "874d6191b620e3261bef6864990db6ce"
                           "9806f66b7970fdff8617187bb9fffdff"
                           "5ae4df3edbd5d35e5b4f09020db03eab"
                           "1e031dda2fbe03d1792170a0f3009cee",
                           expected, sizeof(expected)),
                       64u);

    rm_aes128_init(&ctx, key, iv);
    rm_aes128_ctr_xcrypt(&ctx, ciphertext, plaintext, sizeof(plaintext));
    TEST_ASSERT_MEM_EQ(ciphertext, expected, sizeof(expected));

    /* CTR is its own inverse; re-initialising the IV restores the plain. */
    rm_aes128_set_iv(&ctx, iv);
    rm_aes128_ctr_xcrypt(&ctx, ciphertext, ciphertext, sizeof(ciphertext));
    TEST_ASSERT_MEM_EQ(ciphertext, plaintext, sizeof(plaintext));

    /* Counter carry wrap-around across 0xff bytes. */
    {
        uint8_t wrap_iv[16];
        uint8_t zero[32];
        uint8_t stream[32];
        unsigned i;

        memset(wrap_iv, 0xff, sizeof(wrap_iv));
        memset(zero, 0, sizeof(zero));
        rm_aes128_init(&ctx, key, wrap_iv);
        rm_aes128_ctr_xcrypt(&ctx, stream, zero, sizeof(stream));
        for (i = 0; i < 15u; i++) {
            TEST_ASSERT_EQ_INT(ctx.counter[i], 0u);
        }
        TEST_ASSERT_EQ_INT(ctx.counter[15], 1u);
    }
}

static void test_tea(void)
{
    uint8_t key[16];
    uint8_t iv[8];
    uint8_t plaintext[36];
    uint8_t expected[36];
    uint8_t ciphertext[36];
    uint8_t recovered[36];
    uint8_t text[40];
    uint8_t working[40];
    rm_tea_cfb_ctx_t ctx;
    uint32_t block[2] = {0u, 0u};
    uint32_t zero_key[4] = {0u, 0u, 0u, 0u};
    size_t length;

    rm_tea_encrypt_block(block, zero_key);
    TEST_ASSERT_EQ_U64(block[0], 0xa889f798u);
    TEST_ASSERT_EQ_U64(block[1], 0x182d8083u);

    TEST_ASSERT_EQ_U64(parse_hex("000102030405060708090a0b0c0d0e0f",
                                 key, sizeof(key)),
                       16u);
    TEST_ASSERT_EQ_U64(parse_hex("0f0e0d0c0b0a0908", iv, sizeof(iv)), 8u);
    length = parse_hex(
        "526f626f4d6173746572204d433032205445412d"
        "434642207465737420766563746f7221",
        plaintext, sizeof(plaintext));
    TEST_ASSERT_EQ_U64(length, 36u);
    TEST_ASSERT_EQ_U64(parse_hex(
                           "dbe851d7bf4afa3b18448c61259eb255"
                           "d131de6553a6748123a180af1a10dba7"
                           "a672d490",
                           expected, sizeof(expected)),
                       36u);

    rm_tea_cfb_init(&ctx, key, iv);
    rm_tea_cfb_encrypt(&ctx, ciphertext, plaintext, sizeof(plaintext));
    TEST_ASSERT_MEM_EQ(ciphertext, expected, sizeof(expected));

    rm_tea_cfb_init(&ctx, key, iv);
    rm_tea_cfb_decrypt(&ctx, recovered, ciphertext, sizeof(ciphertext));
    TEST_ASSERT_MEM_EQ(recovered, plaintext, sizeof(plaintext));

    /* Round-trip every tail length from 1..40 bytes. */
    for (length = 1u; length <= sizeof(text); length++) {
        size_t i;

        for (i = 0; i < length; i++) {
            text[i] = (uint8_t)(i * 29u + 7u);
        }
        rm_tea_cfb_init(&ctx, key, iv);
        rm_tea_cfb_encrypt(&ctx, working, text, length);
        rm_tea_cfb_init(&ctx, key, iv);
        rm_tea_cfb_decrypt(&ctx, working, working, length);
        TEST_ASSERT_MEM_EQ(working, text, length);
    }

    /* Context IV is not advanced by CFB operations. */
    rm_tea_cfb_init(&ctx, key, iv);
    rm_tea_cfb_encrypt(&ctx, ciphertext, plaintext, sizeof(plaintext));
    TEST_ASSERT_MEM_EQ(ctx.iv, iv, 8u);
}

static void test_atca_constants(void)
{
    static const uint8_t wake[4] = {
        RM_CFG_ATSHA_WAKE_B0, RM_CFG_ATSHA_WAKE_B1,
        RM_CFG_ATSHA_WAKE_B2, RM_CFG_ATSHA_WAKE_B3
    };
    static const uint8_t ok[4] = {
        RM_CFG_ATSHA_OK_B0, RM_CFG_ATSHA_OK_B1,
        RM_CFG_ATSHA_OK_B2, RM_CFG_ATSHA_OK_B3
    };
    static const uint8_t expected_wake[4] = {0x04u, 0x11u, 0x33u, 0x43u};
    static const uint8_t expected_ok[4] = {0x04u, 0x00u, 0x03u, 0x40u};

    TEST_ASSERT_MEM_EQ(wake, expected_wake, 4u);
    TEST_ASSERT_MEM_EQ(ok, expected_ok, 4u);
    TEST_ASSERT_EQ_U64(RM_CFG_ATSHA_IOCTL_WAKE, 0x80046b01u);
    TEST_ASSERT_EQ_U64(RM_OLED_IOCTL_INIT, 0x20006b00u);
    TEST_ASSERT_EQ_U64(RM_OLED_IOCTL_LOGO, 0x20006b01u);
    TEST_ASSERT_EQ_U64(RM_CFG_IR_IOCTL_START, 0x20005300u);
    TEST_ASSERT_EQ_U64(RM_CFG_IR_IOCTL_STOP, 0x20005301u);
}

int main(void)
{
    RUN_TEST(test_crc);
    RUN_TEST(test_sha256);
    RUN_TEST(test_aes);
    RUN_TEST(test_tea);
    RUN_TEST(test_atca_constants);
    return rm_test_summary("test_crypto");
}
