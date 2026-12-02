/*
 * RM MC02 v2 - 0x5A protocol frame codec (v0 historical and v1) plus the
 * tiny-protocol stream unpacker.
 *
 * Wire formats, verified byte by byte from the golden wifiapp
 * (protocol_send @0x0043b958, protocol_extract @0x0043fe10,
 *  protocol_hist_tsfm_to_new_v @0x0043b268, protocol_get_pack_desc
 *  @0x0043b50c, append_crc8/append_crc16):
 *
 * v1 (15-byte header, 17 bytes overhead incl. CRC16), version nibble = 1:
 *   [0]  0x5A
 *   [1]  payload length low byte
 *   [2]  version << 4 | payload length bits 8..11
 *   [3]  CRC8 over bytes [0..2]
 *   [4]  sender robot type
 *   [5]  sender robot id
 *   [6]  receiver robot type
 *   [7]  receiver module type << 5 | receiver module attr (5 bits)
 *   [8]  sender module type
 *   [9]  sender module attr
 *   [10] sequence low byte
 *   [11] sequence high byte
 *   [12] attribute flags: bits 0..2 crypto mode, bits 5..6 band,
 *        bit 7 = this frame is an ACK response
 *   [13] command id low byte
 *   [14] command id high byte
 *   [15..] payload
 *   [end-2] CRC16 low byte, [end-1] CRC16 high byte (over header+payload)
 *
 * v0 / historical (14-byte header, 16 bytes overhead incl. CRC16):
 *   [0]  0x5A
 *   [1]  payload length low byte
 *   [2]  payload length high nibble (bits 8..11)
 *   [3]  sequence low byte
 *   [4]  sequence high byte
 *   [5]  sender robot type
 *   [6]  sender robot id
 *   [7]  receiver robot type
 *   [8]  receiver module type << 5 | receiver module attr
 *   [9]  sender module type
 *   [10] sender module attr
 *   [11] command id low byte
 *   [12] command id high byte
 *   [13] CRC8 over bytes [0..12]
 *   [14..] payload
 *   [end-2] CRC16 low byte, [end-1] CRC16 high byte
 *
 * CRC8: reflected poly 0x8C, init 0x77 (rm_crc8_dji).
 * CRC16: reflected poly 0x8408, init 0x1862, low byte first
 *        (rm_crc16_dji / rm_crc16_append).
 */
#ifndef RM_PROTO_FRAME_H
#define RM_PROTO_FRAME_H

#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_PROTO_SOF             0x5Au
#define RM_PROTO_VERSION_V0      0u
#define RM_PROTO_VERSION_V1      1u
#define RM_PROTO_V0_HEADER_LEN   14u
#define RM_PROTO_V1_HEADER_LEN   15u
#define RM_PROTO_V0_OVERHEAD     16u /* header + CRC16 */
#define RM_PROTO_V1_OVERHEAD     17u
#define RM_PROTO_MAX_PAYLOAD     0x200u
#define RM_PROTO_MAX_FRAME       (RM_PROTO_MAX_PAYLOAD + RM_PROTO_V1_OVERHEAD)

#define RM_PROTO_FLAG_CRYPTO_MASK 0x07u
#define RM_PROTO_FLAG_BAND_MASK   0x60u
#define RM_PROTO_FLAG_ACK_REQ     0x20u /* band 1: peer must acknowledge */
#define RM_PROTO_FLAG_ACK_RESP    0x80u /* this frame acknowledges a peer */

#define RM_PROTO_CRYPTO_NONE 0u
#define RM_PROTO_CRYPTO_AES  1u
#define RM_PROTO_CRYPTO_TEA  2u

typedef struct rm_proto_frame {
    uint8_t version; /* 0 or 1 */
    uint16_t seq;
    uint8_t sender_robot_type;
    uint8_t sender_robot_id;
    uint8_t receiver_robot_type;
    uint8_t receiver_module_type; /* 3 bits */
    uint8_t receiver_module_attr; /* 5 bits */
    uint8_t sender_module_type;
    uint8_t sender_module_attr;
    uint8_t flags;
    uint16_t cmd_id;
    const uint8_t *payload;
    size_t payload_len;
    const uint8_t *wire; /* frame start (0x5A) */
    size_t wire_len;     /* header + payload + CRC16 */
} rm_proto_frame_t;

/* Fields needed to build a frame (no CRC / encryption applied). */
typedef struct rm_proto_frame_params {
    uint8_t version;
    uint16_t seq;
    uint8_t sender_robot_type;
    uint8_t sender_robot_id;
    uint8_t receiver_robot_type;
    uint8_t receiver_module_type;
    uint8_t receiver_module_attr;
    uint8_t sender_module_type;
    uint8_t sender_module_attr;
    uint8_t flags;
    uint16_t cmd_id;
    const void *payload;
    size_t payload_len;
} rm_proto_frame_params_t;

/*
 * Encode a complete wire frame (CRC8/CRC16 included).  Encryption is not
 * applied; the caller may encrypt bytes [13 .. 14+payload_len) in place for
 * v1 exactly as protocol_send() does.
 */
rm_err_t rm_proto_frame_encode(const rm_proto_frame_params_t *params,
                               uint8_t *out, size_t cap, size_t *out_len);

/*
 * Decode and validate a wire frame.  Returns RM_ERR_AGAIN when more bytes
 * are needed, RM_ERR_CRC on checksum failure, RM_ERR_PROTOCOL on malformed
 * headers and RM_ERR_PARAM on bad arguments.  consumed is set to the whole
 * frame length on success.
 */
rm_err_t rm_proto_frame_decode(const uint8_t *wire, size_t avail,
                               rm_proto_frame_t *out, size_t *consumed);

/*
 * Historical version transform: protocol_hist_tsfm_to_new_v().
 * Converts a v0 frame (14-byte header) into the pre-version-swap internal
 * layout used by the golden parser.  out must hold hist_len + 1 bytes
 * (a 15-byte header plus the v0 payload and CRC16).  Returns the converted
 * length, or 0 when hist does not start with 0x5A.
 */
size_t rm_proto_hist_tsfm_to_new_v(const uint8_t *hist, size_t hist_len,
                                   uint8_t *out, size_t out_cap);

/*
 * Produce the canonical "internal" frame (protocol_extract's post-processing
 * view): the header bytes that are transmitted little-endian for v1
 * (length, sequence, command id) are stored most-significant byte first.
 * For v0 the historical fields are remapped exactly like the golden parser.
 * dst must hold wire_len bytes; returns wire_len or 0.
 */
size_t rm_proto_frame_normalize(const uint8_t *wire, size_t wire_len,
                                uint8_t *dst, size_t dst_cap);

/* ------------------------------------------------------------------ */
/* Stream (fragmented input) reassembly                                */
/* ------------------------------------------------------------------ */

typedef void (*rm_proto_frame_cb_t)(void *user, const uint8_t *wire,
                                    size_t len);

typedef struct rm_proto_stream {
    uint8_t *buf;
    size_t cap;
    size_t len;
    rm_proto_frame_cb_t callback;
    void *user;
    uint64_t good;
    uint64_t bad;
    uint64_t skipped;
} rm_proto_stream_t;

rm_err_t rm_proto_stream_init(rm_proto_stream_t *stream, size_t cap,
                              rm_proto_frame_cb_t callback, void *user);
void rm_proto_stream_deinit(rm_proto_stream_t *stream);
/* Append bytes and deliver every complete valid frame.  Returns bytes fed. */
size_t rm_proto_stream_feed(rm_proto_stream_t *stream, const void *data,
                            size_t len);

/* ------------------------------------------------------------------ */
/* Tiny protocol (forward-mode 2 payload pass-through)                 */
/* ------------------------------------------------------------------ */

/*
 * The tiny unpacker accepts the same 0x5A v1/v0 frames but forwards each
 * complete frame to its callback instead of dispatching it.  For a v0
 * frame the golden parser emits one leading 0x00 byte (its parser stores
 * the frame at buffer + 1); that byte is reproduced here so the forwarding
 * stream is byte-identical.
 */
typedef struct rm_tiny_proto {
    rm_proto_stream_t stream;
    uint8_t *emit;
    size_t emit_cap;
    rm_proto_frame_cb_t callback;
    void *user;
} rm_tiny_proto_t;

rm_err_t rm_tiny_proto_init(rm_tiny_proto_t *tiny, size_t cap,
                            rm_proto_frame_cb_t callback, void *user);
void rm_tiny_proto_deinit(rm_tiny_proto_t *tiny);
size_t rm_tiny_proto_feed(rm_tiny_proto_t *tiny, const void *data,
                          size_t len);

#ifdef __cplusplus
}
#endif

#endif /* RM_PROTO_FRAME_H */
