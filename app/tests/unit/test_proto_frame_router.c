/*
 * RM MC02 v2 - frame codec, cipher, router and command table tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/core/event_bus.h"
#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/proto/cipher.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/frame.h"
#include "rm/proto/router.h"
#include "rm/hal/hal.h"
#include "rm/osal/osal.h"
#include "test_harness.h"

#if defined(RM_TEST_MOCK_HAL)
#include "rm/hal/hal_mock.h"
#include "rm/proto/engine.h"
#endif

static const uint8_t k_v0_query[16] = {
    0x5au, 0x00u, 0x00u, 0x00u, 0x00u, 0xffu, 0xffu, 0xffu,
    0xffu, 0x81u, 0x00u, 0x80u, 0x00u, 0x7cu, 0x32u, 0xe2u
};

static const uint8_t k_v0_data[19] = {
    0x5au, 0x03u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x01u,
    0x00u, 0x81u, 0x00u, 0x82u, 0x00u, 0x26u, 0x01u, 0x02u,
    0x03u, 0x86u, 0x06u
};

static const uint8_t k_v1_frame[19] = {
    0x5au, 0x02u, 0x10u, 0x88u, 0x09u, 0x01u, 0x80u, 0x45u,
    0x01u, 0x00u, 0x34u, 0x12u, 0x20u, 0x80u, 0x00u, 0xaau,
    0xbbu, 0x3bu, 0xefu
};

static void test_frame_v0_vectors(void)
{
    rm_proto_frame_params_t params;
    uint8_t out[64];
    size_t out_len = 0u;
    rm_proto_frame_t frame;
    size_t consumed = 0u;

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V0;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 0xffu;
    params.receiver_module_type = 7u;
    params.receiver_module_attr = 0x1fu;
    params.sender_module_type = 0x81u;
    params.cmd_id = 0x0080u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, out, sizeof(out),
                                             &out_len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(out_len, sizeof(k_v0_query));
    TEST_ASSERT_MEM_EQ(out, k_v0_query, sizeof(k_v0_query));

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V0;
    params.sender_robot_type = 0x00u;
    params.sender_robot_id = 0x00u;
    params.receiver_robot_type = 0x01u;
    params.sender_module_type = 0x81u;
    params.cmd_id = 0x0082u;
    params.payload = "\x01\x02\x03";
    params.payload_len = 3u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, out, sizeof(out),
                                             &out_len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(out_len, sizeof(k_v0_data));
    TEST_ASSERT_MEM_EQ(out, k_v0_data, sizeof(k_v0_data));

    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(k_v0_data, sizeof(k_v0_data),
                                             &frame, &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(consumed, sizeof(k_v0_data));
    TEST_ASSERT_EQ_U64(frame.version, RM_PROTO_VERSION_V0);
    TEST_ASSERT_EQ_U64(frame.seq, 0u);
    TEST_ASSERT_EQ_U64(frame.sender_robot_type, 0x00u);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x01u);
    TEST_ASSERT_EQ_U64(frame.sender_module_type, 0x81u);
    TEST_ASSERT_EQ_U64(frame.cmd_id, 0x0082u);
    TEST_ASSERT_EQ_U64(frame.payload_len, 3u);
    TEST_ASSERT_MEM_EQ(frame.payload, "\x01\x02\x03", 3u);

    /* Corrupted CRC and truncation. */
    memcpy(out, k_v0_data, sizeof(k_v0_data));
    out[15] ^= 0x40u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(out, sizeof(k_v0_data), &frame,
                                             &consumed),
                       RM_ERR_CRC);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(k_v0_data,
                                             sizeof(k_v0_data) - 1u, &frame,
                                             &consumed),
                       RM_ERR_AGAIN);
    out[0] = 0x00u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(out, sizeof(k_v0_data), &frame,
                                             &consumed),
                       RM_ERR_PROTOCOL);
}

static void test_frame_v1_roundtrip(void)
{
    rm_proto_frame_params_t params;
    uint8_t out[64];
    uint8_t internal[64];
    size_t out_len = 0u;
    size_t internal_len;
    rm_proto_frame_t frame;
    size_t consumed = 0u;

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 0x1234u;
    params.sender_robot_type = 0x09u;
    params.sender_robot_id = 0x01u;
    params.receiver_robot_type = 0x80u;
    params.receiver_module_type = 2u;
    params.receiver_module_attr = 5u;
    params.sender_module_type = 0x01u;
    params.sender_module_attr = 0x00u;
    params.flags = 0x20u;
    params.cmd_id = 0x0080u;
    params.payload = "\xaa\xbb";
    params.payload_len = 2u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, out, sizeof(out),
                                             &out_len),
                       RM_OK);
    TEST_ASSERT_EQ_U64(out_len, sizeof(k_v1_frame));
    TEST_ASSERT_MEM_EQ(out, k_v1_frame, sizeof(k_v1_frame));

    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(k_v1_frame, sizeof(k_v1_frame),
                                             &frame, &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(consumed, sizeof(k_v1_frame));
    TEST_ASSERT_EQ_U64(frame.version, RM_PROTO_VERSION_V1);
    TEST_ASSERT_EQ_U64(frame.seq, 0x1234u);
    TEST_ASSERT_EQ_U64(frame.sender_robot_type, 0x09u);
    TEST_ASSERT_EQ_U64(frame.sender_robot_id, 0x01u);
    TEST_ASSERT_EQ_U64(frame.receiver_robot_type, 0x80u);
    TEST_ASSERT_EQ_U64(frame.receiver_module_type, 2u);
    TEST_ASSERT_EQ_U64(frame.receiver_module_attr, 5u);
    TEST_ASSERT_EQ_U64(frame.sender_module_type, 0x01u);
    TEST_ASSERT_EQ_U64(frame.flags, 0x20u);
    TEST_ASSERT_EQ_U64(frame.cmd_id, 0x0080u);
    TEST_ASSERT_MEM_EQ(frame.payload, "\xaa\xbb", 2u);

    internal_len = rm_proto_frame_normalize(k_v1_frame, sizeof(k_v1_frame),
                                            internal, sizeof(internal));
    TEST_ASSERT_EQ_U64(internal_len, sizeof(k_v1_frame));
    TEST_ASSERT_EQ_U64(internal[0], 0x5au);
    TEST_ASSERT_EQ_U64(internal[1], k_v1_frame[2]);
    TEST_ASSERT_EQ_U64(internal[2], k_v1_frame[1]);
    TEST_ASSERT_EQ_U64(internal[10], k_v1_frame[11]);
    TEST_ASSERT_EQ_U64(internal[11], k_v1_frame[10]);
    TEST_ASSERT_EQ_U64(internal[13], k_v1_frame[14]);
    TEST_ASSERT_EQ_U64(internal[14], k_v1_frame[13]);
    TEST_ASSERT_MEM_EQ(internal + 15, "\xaa\xbb", 2u);

    /* Bad version nibble and oversized length are rejected. */
    memcpy(out, k_v1_frame, sizeof(k_v1_frame));
    out[2] = 0x20u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(out, sizeof(k_v1_frame), &frame,
                                             &consumed),
                       RM_ERR_PROTOCOL);
    out[2] = 0x13u;
    out[1] = 0x00u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(out, sizeof(k_v1_frame), &frame,
                                             &consumed),
                       RM_ERR_PROTOCOL);
}

static void test_frame_hist_backward(void)
{
    uint8_t converted[64];
    uint8_t internal[64];
    size_t converted_len;
    size_t internal_len;

    converted_len = rm_proto_hist_tsfm_to_new_v(k_v0_data,
                                                sizeof(k_v0_data),
                                                converted,
                                                sizeof(converted));
    TEST_ASSERT_EQ_U64(converted_len, sizeof(k_v0_data) + 1u);
    TEST_ASSERT_EQ_U64(converted[0], 0x5au);
    TEST_ASSERT_EQ_U64(converted[1], k_v0_data[1]);
    TEST_ASSERT_EQ_U64(converted[2], k_v0_data[2]);
    TEST_ASSERT_EQ_U64(converted[4], k_v0_data[5]);
    TEST_ASSERT_EQ_U64(converted[5], k_v0_data[6]);
    TEST_ASSERT_EQ_U64(converted[6], k_v0_data[7]);
    TEST_ASSERT_EQ_U64(converted[7], k_v0_data[8]);
    TEST_ASSERT_EQ_U64(converted[8], k_v0_data[9]);
    TEST_ASSERT_EQ_U64(converted[9], k_v0_data[10]);
    TEST_ASSERT_EQ_U64(converted[10], k_v0_data[3]);
    TEST_ASSERT_EQ_U64(converted[11], k_v0_data[4]);
    TEST_ASSERT_EQ_U64(converted[12], 0u);
    TEST_ASSERT_EQ_U64(converted[13], k_v0_data[11]);
    TEST_ASSERT_EQ_U64(converted[14], k_v0_data[12]);
    TEST_ASSERT_MEM_EQ(converted + 15, k_v0_data + 14, 5u);

    internal_len = rm_proto_frame_normalize(k_v0_data, sizeof(k_v0_data),
                                            internal, sizeof(internal));
    TEST_ASSERT_EQ_U64(internal_len, sizeof(k_v0_data) + 1u);
    TEST_ASSERT_EQ_U64(internal[1], k_v0_data[2]);
    TEST_ASSERT_EQ_U64(internal[2], k_v0_data[1]);
    TEST_ASSERT_EQ_U64(internal[4], k_v0_data[5]);
    TEST_ASSERT_EQ_U64(internal[6], k_v0_data[7]);
    TEST_ASSERT_EQ_U64(internal[8], k_v0_data[9]);
    TEST_ASSERT_EQ_U64(internal[10], k_v0_data[4]);
    TEST_ASSERT_EQ_U64(internal[11], k_v0_data[3]);
    TEST_ASSERT_EQ_U64(internal[12], 0u);
    TEST_ASSERT_EQ_U64(internal[13], k_v0_data[12]);
    TEST_ASSERT_EQ_U64(internal[14], k_v0_data[11]);
    TEST_ASSERT_MEM_EQ(internal + 15, k_v0_data + 14, 5u);
}

typedef struct stream_probe {
    unsigned count;
    uint8_t last[64];
    size_t last_len;
} stream_probe_t;

static void stream_cb(void *user, const uint8_t *frame, size_t len)
{
    stream_probe_t *probe = (stream_probe_t *)user;

    probe->count++;
    if (len <= sizeof(probe->last)) {
        memcpy(probe->last, frame, len);
        probe->last_len = len;
    }
}

static void test_frame_stream_reassembly(void)
{
    rm_proto_stream_t stream;
    stream_probe_t probe;
    uint8_t junk[sizeof(k_v1_frame) * 2u + 5u];
    size_t i;

    memset(&probe, 0, sizeof(probe));
    TEST_ASSERT_EQ_INT(rm_proto_stream_init(&stream, 4096u, stream_cb,
                                            &probe),
                       RM_OK);
    /* Feed one byte at a time. */
    for (i = 0; i < sizeof(k_v1_frame); i++) {
        (void)rm_proto_stream_feed(&stream, &k_v1_frame[i], 1u);
    }
    TEST_ASSERT_EQ_U64(probe.count, 1u);
    TEST_ASSERT_EQ_U64(probe.last_len, sizeof(k_v1_frame));
    TEST_ASSERT_MEM_EQ(probe.last, k_v1_frame, sizeof(k_v1_frame));

    /* Garbage prefix is skipped, two frames in one buffer are split. */
    memset(&probe, 0, sizeof(probe));
    junk[0] = 0x00u;
    junk[1] = 0x11u;
    junk[2] = 0x22u;
    memcpy(junk + 3, k_v0_data, sizeof(k_v0_data));
    memcpy(junk + 3 + sizeof(k_v0_data), k_v1_frame, sizeof(k_v1_frame));
    (void)rm_proto_stream_feed(&stream, junk,
                               3u + sizeof(k_v0_data) + sizeof(k_v1_frame));
    TEST_ASSERT_EQ_U64(probe.count, 2u);
    TEST_ASSERT_EQ_U64(stream.skipped, 3u);
    TEST_ASSERT_EQ_U64(stream.good, 3u);

    /* A corrupted frame is rejected and the parser resynchronises. */
    memset(&probe, 0, sizeof(probe));
    memcpy(junk, k_v1_frame, sizeof(k_v1_frame));
    junk[15] ^= 0xffu;
    memcpy(junk + sizeof(k_v1_frame), k_v1_frame, sizeof(k_v1_frame));
    (void)rm_proto_stream_feed(&stream, junk, sizeof(k_v1_frame) * 2u);
    TEST_ASSERT_EQ_U64(probe.count, 1u);
    TEST_ASSERT_EQ_U64(probe.last_len, sizeof(k_v1_frame));
    TEST_ASSERT_MEM_EQ(probe.last, k_v1_frame, sizeof(k_v1_frame));
    TEST_ASSERT(stream.bad >= 1u);

    rm_proto_stream_deinit(&stream);
}

static void test_tiny_protocol(void)
{
    rm_tiny_proto_t tiny;
    stream_probe_t probe;

    memset(&probe, 0, sizeof(probe));
    TEST_ASSERT_EQ_INT(rm_tiny_proto_init(&tiny, 4096u, stream_cb, &probe),
                       RM_OK);
    (void)rm_tiny_proto_feed(&tiny, k_v1_frame, 5u);
    (void)rm_tiny_proto_feed(&tiny, k_v1_frame + 5u,
                             sizeof(k_v1_frame) - 5u);
    TEST_ASSERT_EQ_U64(probe.count, 1u);
    TEST_ASSERT_EQ_U64(probe.last_len, sizeof(k_v1_frame));
    TEST_ASSERT_MEM_EQ(probe.last, k_v1_frame, sizeof(k_v1_frame));

    /* Historic frames are forwarded with the golden leading 0x00 byte. */
    memset(&probe, 0, sizeof(probe));
    (void)rm_tiny_proto_feed(&tiny, k_v0_data, sizeof(k_v0_data));
    TEST_ASSERT_EQ_U64(probe.count, 1u);
    TEST_ASSERT_EQ_U64(probe.last_len, sizeof(k_v0_data) + 1u);
    TEST_ASSERT_EQ_U64(probe.last[0], 0x00u);
    TEST_ASSERT_MEM_EQ(probe.last + 1, k_v0_data, sizeof(k_v0_data));
    rm_tiny_proto_deinit(&tiny);
}

static void test_cipher_roundtrip(void)
{
    rm_proto_crypto_t crypto;
    uint8_t plain[37];
    uint8_t cipher[37];
    uint8_t back[37];
    uint8_t kecek[16];
    uint8_t roundtrip_kecek[16];
    unsigned i;

    for (i = 0; i < sizeof(plain); i++) {
        plain[i] = (uint8_t)(i * 7u + 3u);
    }
    rm_proto_crypto_init(&crypto);
    /* Disabled: plain copy and golden status 0x19. */
    TEST_ASSERT_EQ_INT(rm_proto_encrypt(&crypto, cipher, plain, sizeof(plain),
                                        RM_PROTO_CRYPTO_TEA),
                       RM_PROTO_ENC_DISABLED);
    TEST_ASSERT_MEM_EQ(cipher, plain, sizeof(plain));

    TEST_ASSERT_EQ_INT(rm_proto_crypto_enable(&crypto), RM_PROTO_ENC_OK);
    TEST_ASSERT_EQ_INT(rm_proto_encrypt(&crypto, cipher, plain, sizeof(plain),
                                        RM_PROTO_CRYPTO_AES),
                       RM_PROTO_ENC_OK);
    TEST_ASSERT(memcmp(cipher, plain, sizeof(plain)) != 0);
    TEST_ASSERT_EQ_INT(rm_proto_decrypt(&crypto, back, cipher, sizeof(cipher),
                                        RM_PROTO_CRYPTO_AES),
                       RM_PROTO_ENC_OK);
    TEST_ASSERT_MEM_EQ(back, plain, sizeof(plain));

    TEST_ASSERT_EQ_INT(rm_proto_encrypt(&crypto, cipher, plain, sizeof(plain),
                                        RM_PROTO_CRYPTO_TEA),
                       RM_PROTO_ENC_OK);
    TEST_ASSERT(memcmp(cipher, plain, sizeof(plain)) != 0);
    TEST_ASSERT_EQ_INT(rm_proto_decrypt(&crypto, back, cipher, sizeof(cipher),
                                        RM_PROTO_CRYPTO_TEA),
                       RM_PROTO_ENC_OK);
    TEST_ASSERT_MEM_EQ(back, plain, sizeof(plain));

    TEST_ASSERT_EQ_INT(rm_proto_encrypt(&crypto, cipher, plain, sizeof(plain),
                                        3u),
                       RM_PROTO_ENC_BAD_MODE);
    TEST_ASSERT_EQ_INT(rm_proto_crypto_set_kecek(&crypto, kecek,
                                                 sizeof(kecek)),
                       RM_PROTO_ENC_ENABLED);

    /* A freshly initialised context accepts a kecek exactly once. */
    rm_proto_crypto_init(&crypto);
    for (i = 0; i < sizeof(kecek); i++) {
        kecek[i] = (uint8_t)(0x80u + i);
    }
    TEST_ASSERT_EQ_INT(rm_proto_crypto_set_kecek(&crypto, kecek,
                                                 sizeof(kecek)),
                       RM_PROTO_ENC_OK);
    TEST_ASSERT_EQ_INT(rm_proto_crypto_get_kecek(&crypto, roundtrip_kecek),
                       (int)sizeof(kecek));
    TEST_ASSERT_MEM_EQ(roundtrip_kecek, kecek, sizeof(kecek));
    TEST_ASSERT_EQ_INT(rm_proto_crypto_set_kecek(&crypto, kecek, 8u),
                       RM_PROTO_ENC_ENABLED);
    TEST_ASSERT_EQ_INT(rm_proto_crypto_enable(&crypto), RM_PROTO_ENC_OK);
}

static void test_router_static_and_dynamic(void)
{
    rm_proto_router_t *router = rm_proto_router_create();
    rm_proto_route_t route;
    size_t count = 0u;

    TEST_ASSERT(router != NULL);
    (void)rm_proto_router_static_table(&count);
    TEST_ASSERT_EQ_U64(count, 16u);

    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x80000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_SERVER);
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x81000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_USB);
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x82000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_LOG);
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x83000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_LOG_BINARY);
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x01000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_IPC);
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x08000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_NONE);
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x05000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_UART1);
    TEST_ASSERT_MEM_EQ(route.info, "\x00\xff\xff\xff\xff\xff\xff", 7u);
    /* Unknown keys fall back to the default UART1 entry. */
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x77000000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_UART1);

    /* Dynamic learning: module 0x12, attribute 3 -> port RMTOOL. */
    TEST_ASSERT_EQ_INT(rm_proto_router_update_dynamic(router,
                                                      0x12030000u,
                                                      0x03000000u |
                                                          0x00ffffffu,
                                                      0xffffff00u, 0x1234u),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_proto_router_dynamic_count(router), 1u);
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x12030000u, 1u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_RMTOOL);
    TEST_ASSERT_MEM_EQ(route.info, "\x03\xff\xff\xff\xff\xff\xff", 7u);
    /* With dynamic routing disabled the static/default entry wins. */
    TEST_ASSERT_EQ_INT(rm_proto_router_lookup(router, 0x12030000u, 0u,
                                              &route),
                       RM_OK);
    TEST_ASSERT_EQ_U64(route.port, RM_PROTO_PORT_UART1);
    rm_proto_router_destroy(router);
}

static void test_command_table(void)
{
    size_t count = 0u;
    const rm_cmd_spec_t *table = rm_cmd_spec_table(&count);
    size_t i;

    TEST_ASSERT_EQ_U64(count, 70u);
    for (i = 0; i < count; i++) {
        TEST_ASSERT(rm_cmd_spec_find(table[i].cmd_id) == &table[i]);
        if (i > 0u) {
            TEST_ASSERT(table[i - 1u].cmd_id < table[i].cmd_id);
        }
    }
    TEST_ASSERT_EQ_U64(rm_cmd_spec_find(0x0080u)->max_len, 0x29u);
    TEST_ASSERT_EQ_U64(rm_cmd_spec_find(0x1408u)->max_len, 0x12u);
    TEST_ASSERT_EQ_U64(rm_cmd_spec_find(0x1409u)->max_len, 0x31u);
    TEST_ASSERT_EQ_U64(rm_cmd_spec_find(0x140Bu)->max_len, 0x112u);
    TEST_ASSERT_EQ_U64(rm_cmd_spec_find(0x1418u)->max_len, 0xA1u);
    TEST_ASSERT_EQ_U64(rm_cmd_spec_find(0x0002u)->max_len, 0x15u);
    TEST_ASSERT_EQ_U64(rm_cmd_spec_find(0xFFFFu)->max_len, 0x12u);
    TEST_ASSERT(rm_cmd_spec_find(0x0003u) == NULL);
    TEST_ASSERT(rm_cmd_spec_find(0x1234u) == NULL);
}

#if defined(RM_TEST_MOCK_HAL)

typedef struct dispatch_probe {
    unsigned hits;
    uint32_t topic;
    size_t len;
    uint8_t bytes[0x29];
} dispatch_probe_t;

static void dispatch_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                              const void *payload, size_t len, void *user)
{
    dispatch_probe_t *probe = (dispatch_probe_t *)user;

    (void)inbox;
    probe->hits++;
    probe->topic = topic;
    probe->len = len;
    if (len <= sizeof(probe->bytes)) {
        memcpy(probe->bytes, payload, len);
    }
}

static void test_engine_cmd_registration(void)
{
    rm_hal_t *hal = rm_hal_create();
    rm_proto_engine_cfg_t cfg;
    rm_proto_engine_t *engine;
    const rm_cmd_spec_t *spec;

    TEST_ASSERT(hal != NULL);
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = hal;
    engine = rm_proto_engine_create(&cfg);
    TEST_ASSERT(engine != NULL);

    TEST_ASSERT_EQ_INT(rm_proto_reg_cmd(engine, 0x1234u, 0x40u), RM_OK);
    spec = rm_proto_engine_cmd_spec(engine, 0x1234u);
    TEST_ASSERT(spec != NULL);
    TEST_ASSERT_EQ_U64(spec->max_len, 0x40u);
    TEST_ASSERT_EQ_INT(rm_proto_unreg_cmd(engine, 0x1234u), RM_OK);
    TEST_ASSERT(rm_proto_engine_cmd_spec(engine, 0x1234u) == NULL);

    /* Override a built-in command, then remove the override. */
    TEST_ASSERT_EQ_INT(rm_proto_reg_cmd(engine, 0x0080u, 0x30u), RM_OK);
    TEST_ASSERT_EQ_U64(rm_proto_engine_cmd_spec(engine, 0x0080u)->max_len,
                       0x30u);
    TEST_ASSERT_EQ_INT(rm_proto_unreg_cmd(engine, 0x0080u), RM_OK);
    TEST_ASSERT(rm_proto_engine_cmd_spec(engine, 0x0080u) == NULL);
    TEST_ASSERT_EQ_INT(rm_proto_reg_cmd(engine, 0x0080u, 0x29u), RM_OK);
    TEST_ASSERT_EQ_U64(rm_proto_engine_cmd_spec(engine, 0x0080u)->max_len,
                       0x29u);

    rm_proto_engine_destroy(engine);
    rm_hal_destroy(hal);
}

static void test_engine_event_delivery(void)
{
    rm_hal_t *hal = rm_hal_create();
    rm_proto_engine_cfg_t cfg;
    rm_proto_engine_t *engine;
    rm_event_inbox_t *inbox;
    dispatch_probe_t probe;
    rm_proto_frame_params_t params;
    uint8_t frame[64];
    size_t frame_len = 0u;
    uint64_t deadline;
    rm_err_t rc;

    TEST_ASSERT(hal != NULL);
    rm_hal_mock_reset(hal);
    memset(&cfg, 0, sizeof(cfg));
    cfg.hal = hal;
    cfg.robot_type = 0xffu;
    cfg.robot_id = 0xffu;
    cfg.module_type = 1u;
    cfg.module_attr = 0u;
    engine = rm_proto_engine_create(&cfg);
    TEST_ASSERT(engine != NULL);
    TEST_ASSERT_EQ_INT(rm_proto_engine_start(engine), RM_OK);

    inbox = rm_event_inbox_create(rm_proto_engine_bus(engine), 4u, 0x29u);
    TEST_ASSERT(inbox != NULL);
    memset(&probe, 0, sizeof(probe));
    TEST_ASSERT_EQ_INT(rm_event_inbox_attach(inbox, 0x0080u, 0x29u,
                                             dispatch_event_cb, &probe),
                       RM_OK);

    memset(&params, 0, sizeof(params));
    params.version = RM_PROTO_VERSION_V1;
    params.seq = 7u;
    params.sender_robot_type = 0xffu;
    params.sender_robot_id = 0xffu;
    params.receiver_robot_type = 1u;
    params.receiver_module_type = 0u;
    params.receiver_module_attr = 0u;
    params.sender_module_type = 0x80u;
    params.cmd_id = 0x0080u;
    params.payload = "\xde\xad\xbe\xef";
    params.payload_len = 4u;
    TEST_ASSERT_EQ_INT(rm_proto_frame_encode(&params, frame, sizeof(frame),
                                             &frame_len),
                       RM_OK);
    rc = rm_hal_mock_udp_inject(hal, RM_UDP_ROLE_SERVER, frame, frame_len);
    TEST_ASSERT_EQ_INT(rc, RM_OK);

    deadline = rm_now_ms() + 3000u;
    while (probe.hits == 0u && rm_now_ms() < deadline) {
        (void)rm_event_inbox_drain(inbox, 4u, 20u);
    }
    TEST_ASSERT_EQ_INT(probe.hits, 1);
    TEST_ASSERT_EQ_U64(probe.topic, 0x0080u);
    TEST_ASSERT_EQ_U64(probe.len, 0x29u);
    /* Canonical internal frame: command id high byte first at [13..14]. */
    TEST_ASSERT_EQ_U64(probe.bytes[13], 0x00u);
    TEST_ASSERT_EQ_U64(probe.bytes[14], 0x80u);
    TEST_ASSERT_MEM_EQ(probe.bytes + 15, "\xde\xad\xbe\xef", 4u);

    rm_event_inbox_destroy(inbox);
    TEST_ASSERT_EQ_INT(rm_proto_engine_stop(engine), RM_OK);
    rm_proto_engine_destroy(engine);
    rm_hal_destroy(hal);
}

#endif /* RM_TEST_MOCK_HAL */

int main(void)
{
    RUN_TEST(test_frame_v0_vectors);
    RUN_TEST(test_frame_v1_roundtrip);
    RUN_TEST(test_frame_hist_backward);
    RUN_TEST(test_frame_stream_reassembly);
    RUN_TEST(test_tiny_protocol);
    RUN_TEST(test_cipher_roundtrip);
    RUN_TEST(test_router_static_and_dynamic);
    RUN_TEST(test_command_table);
#if defined(RM_TEST_MOCK_HAL)
    RUN_TEST(test_engine_cmd_registration);
    RUN_TEST(test_engine_event_delivery);
#endif
    return rm_test_summary("test_proto_frame_router");
}
