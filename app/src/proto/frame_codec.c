/*
 * RM MC02 v2 - 0x5A frame codec and stream reassembly.
 */
#include "rm/proto/frame.h"

#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/crypto/crc.h"

static size_t frame_payload_len(const uint8_t *wire, uint8_t *version)
{
    uint8_t ver = (uint8_t)(wire[2] >> 4);

    *version = ver;
    if (ver == RM_PROTO_VERSION_V1) {
        return (size_t)(((uint16_t)(wire[2] & 0x0fu) << 8) | wire[1]);
    }
    if (ver == RM_PROTO_VERSION_V0) {
        return (size_t)(((uint16_t)wire[2] << 8) | wire[1]);
    }
    return 0u;
}

static int verify_frame_crc(const uint8_t *wire, uint8_t version,
                            size_t total)
{
    /* append_crc8(pack, 4) for v1 / append_crc8(pack, 14) for v0. */
    size_t crc8_span = version == RM_PROTO_VERSION_V1 ? 4u : 14u;

    if (!rm_crc8_verify(wire, crc8_span)) {
        return 0;
    }
    return rm_crc16_verify(wire, total) ? 1 : 0;
}

rm_err_t rm_proto_frame_encode(const rm_proto_frame_params_t *params,
                               uint8_t *out, size_t cap, size_t *out_len)
{
    size_t len;
    size_t hdr;
    size_t total;

    if (params == NULL || out == NULL || out_len == NULL ||
        (params->payload_len > 0u && params->payload == NULL)) {
        return RM_ERR_PARAM;
    }
    len = params->payload_len;
    if (len > RM_PROTO_MAX_PAYLOAD) {
        return RM_ERR_PARAM;
    }
    hdr = params->version == RM_PROTO_VERSION_V1 ? RM_PROTO_V1_HEADER_LEN
                                                 : RM_PROTO_V0_HEADER_LEN;
    if (params->version != RM_PROTO_VERSION_V0 &&
        params->version != RM_PROTO_VERSION_V1) {
        return RM_ERR_PARAM;
    }
    total = hdr + len + 2u;
    if (cap < total) {
        return RM_ERR_NOSPC;
    }

    memset(out, 0, hdr);
    out[0] = RM_PROTO_SOF;
    out[1] = (uint8_t)(len & 0xffu);
    if (params->version == RM_PROTO_VERSION_V1) {
        out[2] = (uint8_t)((RM_PROTO_VERSION_V1 << 4) |
                           ((len >> 8) & 0x0fu));
        out[4] = params->sender_robot_type;
        out[5] = params->sender_robot_id;
        out[6] = params->receiver_robot_type;
        out[7] = (uint8_t)(((params->receiver_module_type & 0x07u) << 5) |
                           (params->receiver_module_attr & 0x1fu));
        out[8] = params->sender_module_type;
        out[9] = params->sender_module_attr;
        out[10] = (uint8_t)(params->seq & 0xffu);
        out[11] = (uint8_t)(params->seq >> 8);
        out[12] = params->flags;
        out[13] = (uint8_t)(params->cmd_id & 0xffu);
        out[14] = (uint8_t)(params->cmd_id >> 8);
    } else {
        out[2] = (uint8_t)((len >> 8) & 0x0fu);
        out[3] = (uint8_t)(params->seq & 0xffu);
        out[4] = (uint8_t)(params->seq >> 8);
        out[5] = params->sender_robot_type;
        out[6] = params->sender_robot_id;
        out[7] = params->receiver_robot_type;
        out[8] = (uint8_t)(((params->receiver_module_type & 0x07u) << 5) |
                           (params->receiver_module_attr & 0x1fu));
        out[9] = params->sender_module_type;
        out[10] = params->sender_module_attr;
        out[11] = (uint8_t)(params->cmd_id & 0xffu);
        out[12] = (uint8_t)(params->cmd_id >> 8);
    }
    if (len > 0u) {
        memcpy(out + hdr, params->payload, len);
    }
    /* append_crc8(pack, 4) / append_crc8(pack, 14). */
    rm_crc8_append(out, params->version == RM_PROTO_VERSION_V1 ? 4u : 14u);
    rm_crc16_append(out, total);
    *out_len = total;
    return RM_OK;
}

rm_err_t rm_proto_frame_decode(const uint8_t *wire, size_t avail,
                               rm_proto_frame_t *out, size_t *consumed)
{
    uint8_t version;
    size_t len;
    size_t hdr;
    size_t total;

    if (wire == NULL || out == NULL) {
        return RM_ERR_PARAM;
    }
    if (avail < 4u) {
        return RM_ERR_AGAIN;
    }
    if (wire[0] != RM_PROTO_SOF) {
        return RM_ERR_PROTOCOL;
    }
    version = (uint8_t)(wire[2] >> 4);
    if (version != RM_PROTO_VERSION_V0 && version != RM_PROTO_VERSION_V1) {
        return RM_ERR_PROTOCOL;
    }
    len = frame_payload_len(wire, &version);
    if (len > RM_PROTO_MAX_PAYLOAD) {
        return RM_ERR_PROTOCOL;
    }
    hdr = version == RM_PROTO_VERSION_V1 ? RM_PROTO_V1_HEADER_LEN
                                         : RM_PROTO_V0_HEADER_LEN;
    total = hdr + len + 2u;
    if (avail < total) {
        return RM_ERR_AGAIN;
    }
    if (!verify_frame_crc(wire, version, total)) {
        return RM_ERR_CRC;
    }

    memset(out, 0, sizeof(*out));
    out->version = version;
    out->wire = wire;
    out->wire_len = total;
    out->payload_len = len;
    if (version == RM_PROTO_VERSION_V1) {
        out->sender_robot_type = wire[4];
        out->sender_robot_id = wire[5];
        out->receiver_robot_type = wire[6];
        out->receiver_module_type = (uint8_t)(wire[7] >> 5);
        out->receiver_module_attr = (uint8_t)(wire[7] & 0x1fu);
        out->sender_module_type = wire[8];
        out->sender_module_attr = wire[9];
        out->seq = (uint16_t)((uint16_t)wire[10] | ((uint16_t)wire[11] << 8));
        out->flags = wire[12];
        out->cmd_id = (uint16_t)((uint16_t)wire[13] |
                                 ((uint16_t)wire[14] << 8));
        out->payload = wire + RM_PROTO_V1_HEADER_LEN;
    } else {
        out->sender_robot_type = wire[5];
        out->sender_robot_id = wire[6];
        out->receiver_robot_type = wire[7];
        out->receiver_module_type = (uint8_t)(wire[8] >> 5);
        out->receiver_module_attr = (uint8_t)(wire[8] & 0x1fu);
        out->sender_module_type = wire[9];
        out->sender_module_attr = wire[10];
        out->seq = (uint16_t)((uint16_t)wire[3] | ((uint16_t)wire[4] << 8));
        out->flags = 0u; /* the historic transform clears the flags byte */
        out->cmd_id = (uint16_t)((uint16_t)wire[11] |
                                 ((uint16_t)wire[12] << 8));
        out->payload = wire + RM_PROTO_V0_HEADER_LEN;
    }
    if (consumed != NULL) {
        *consumed = total;
    }
    return RM_OK;
}

size_t rm_proto_hist_tsfm_to_new_v(const uint8_t *hist, size_t hist_len,
                                   uint8_t *out, size_t out_cap)
{
    size_t len;
    size_t total;
    size_t new_total;

    if (hist == NULL || out == NULL || hist_len < RM_PROTO_V0_HEADER_LEN) {
        return 0u;
    }
    if (hist[0] != RM_PROTO_SOF || (hist[2] >> 4) != RM_PROTO_VERSION_V0) {
        return 0u;
    }
    len = ((size_t)hist[2] << 8) | hist[1];
    if (len > RM_PROTO_MAX_PAYLOAD) {
        return 0u;
    }
    total = RM_PROTO_V0_HEADER_LEN + len + 2u;
    new_total = total + 1u;
    if (hist_len < total || out_cap < new_total) {
        return 0u;
    }

    /*
     * Field moves reproduced from protocol_hist_tsfm_to_new_v: the new
     * 15-byte header occupies [0..14], the payload stays at [15..] because
     * the old payload already starts at 14 in the source (shifted by one).
     */
    out[0] = RM_PROTO_SOF;
    out[1] = hist[1];  /* length low byte                       */
    out[2] = hist[2];  /* length high nibble                    */
    out[3] = hist[2];  /* residual byte the golden transform leaves */
    out[4] = hist[5];  /* sender robot type                     */
    out[5] = hist[6];  /* sender robot id                       */
    out[6] = hist[7];  /* receiver robot type                   */
    out[7] = hist[8];  /* receiver module info                  */
    out[8] = hist[9];  /* sender module type                    */
    out[9] = hist[10]; /* sender module attr                    */
    out[10] = hist[3]; /* sequence low byte (pre-swap position) */
    out[11] = hist[4]; /* sequence high byte                    */
    out[12] = 0u;      /* historic frames carry no flags        */
    out[13] = hist[11]; /* command low byte                     */
    out[14] = hist[12]; /* command high byte                    */
    memcpy(out + RM_PROTO_V1_HEADER_LEN, hist + RM_PROTO_V0_HEADER_LEN,
           len + 2u);
    return new_total;
}

size_t rm_proto_frame_normalize(const uint8_t *wire, size_t wire_len,
                                uint8_t *dst, size_t dst_cap)
{
    uint8_t version;
    size_t len;
    size_t total;
    uint8_t tmp;

    if (wire == NULL || dst == NULL || wire_len < 4u) {
        return 0u;
    }
    if (wire[0] != RM_PROTO_SOF) {
        return 0u;
    }
    version = (uint8_t)(wire[2] >> 4);
    if (version != RM_PROTO_VERSION_V0 && version != RM_PROTO_VERSION_V1) {
        return 0u;
    }
    len = frame_payload_len(wire, &version);
    if (len > RM_PROTO_MAX_PAYLOAD) {
        return 0u;
    }
    total = (version == RM_PROTO_VERSION_V1 ? RM_PROTO_V1_HEADER_LEN
                                            : RM_PROTO_V0_HEADER_LEN) +
            len + 2u;
    /*
     * A v0 frame is stored at offset 1 by the golden parser, so its
     * canonical buffer is one byte longer (17 bytes of overhead total).
     */
    if (wire_len < total ||
        dst_cap < (version == RM_PROTO_VERSION_V1 ? total : total + 1u)) {
        return 0u;
    }

    if (version == RM_PROTO_VERSION_V1) {
        memcpy(dst, wire, total);
        tmp = dst[1];
        dst[1] = dst[2];
        dst[2] = tmp;
        tmp = dst[10];
        dst[10] = dst[11];
        dst[11] = tmp;
        tmp = dst[13];
        dst[13] = dst[14];
        dst[14] = tmp;
        return total;
    }

    /* v0: remap the historic field positions, then swap the LE fields. */
    dst[0] = RM_PROTO_SOF;
    dst[1] = wire[2];  /* swapped: high length byte first */
    dst[2] = wire[1];
    dst[3] = wire[2];
    dst[4] = wire[5];
    dst[5] = wire[6];
    dst[6] = wire[7];
    dst[7] = wire[8];
    dst[8] = wire[9];
    dst[9] = wire[10];
    dst[10] = wire[4]; /* sequence high byte */
    dst[11] = wire[3];
    dst[12] = 0u;
    dst[13] = wire[12]; /* command high byte */
    dst[14] = wire[11];
    memcpy(dst + RM_PROTO_V1_HEADER_LEN, wire + RM_PROTO_V0_HEADER_LEN,
           len + 2u);
    return total + 1u;
}

/* ------------------------------------------------------------------ */
/* Stream reassembly                                                   */
/* ------------------------------------------------------------------ */

rm_err_t rm_proto_stream_init(rm_proto_stream_t *stream, size_t cap,
                              rm_proto_frame_cb_t callback, void *user)
{
    if (stream == NULL || cap < RM_PROTO_MAX_FRAME) {
        return RM_ERR_PARAM;
    }
    memset(stream, 0, sizeof(*stream));
    stream->buf = (uint8_t *)malloc(cap);
    if (stream->buf == NULL) {
        return RM_ERR_NOMEM;
    }
    stream->cap = cap;
    stream->callback = callback;
    stream->user = user;
    return RM_OK;
}

void rm_proto_stream_deinit(rm_proto_stream_t *stream)
{
    if (stream == NULL) {
        return;
    }
    free(stream->buf);
    stream->buf = NULL;
    stream->cap = 0u;
    stream->len = 0u;
}

size_t rm_proto_stream_feed(rm_proto_stream_t *stream, const void *data,
                            size_t len)
{
    const uint8_t *in = (const uint8_t *)data;
    size_t fed = 0u;

    if (stream == NULL || stream->buf == NULL ||
        (len > 0u && data == NULL)) {
        return 0u;
    }
    while (fed < len) {
        size_t space = stream->cap - stream->len;
        size_t chunk = len - fed;

        if (chunk > space) {
            chunk = space;
        }
        if (chunk == 0u) {
            break;
        }
        memcpy(stream->buf + stream->len, in + fed, chunk);
        stream->len += chunk;
        fed += chunk;

        for (;;) {
            size_t pos = 0u;
            size_t remaining;
            size_t plen;
            size_t hdr;
            size_t total;
            uint8_t version;

            while (pos < stream->len &&
                   stream->buf[pos] != RM_PROTO_SOF) {
                pos++;
            }
            if (pos > 0u) {
                stream->skipped += (uint64_t)pos;
                memmove(stream->buf, stream->buf + pos, stream->len - pos);
                stream->len -= pos;
            }
            remaining = stream->len;
            if (remaining < 4u) {
                break;
            }
            version = (uint8_t)(stream->buf[2] >> 4);
            if (version != RM_PROTO_VERSION_V0 &&
                version != RM_PROTO_VERSION_V1) {
                stream->bad++;
                memmove(stream->buf, stream->buf + 1, remaining - 1u);
                stream->len--;
                continue;
            }
            plen = frame_payload_len(stream->buf, &version);
            if (plen > RM_PROTO_MAX_PAYLOAD) {
                stream->bad++;
                memmove(stream->buf, stream->buf + 1, remaining - 1u);
                stream->len--;
                continue;
            }
            hdr = version == RM_PROTO_VERSION_V1 ? RM_PROTO_V1_HEADER_LEN
                                                 : RM_PROTO_V0_HEADER_LEN;
            total = hdr + plen + 2u;
            if (remaining < total) {
                break;
            }
            if (!verify_frame_crc(stream->buf, version, total)) {
                stream->bad++;
                memmove(stream->buf, stream->buf + 1, remaining - 1u);
                stream->len--;
                continue;
            }
            stream->good++;
            if (stream->callback != NULL) {
                stream->callback(stream->user, stream->buf, total);
            }
            memmove(stream->buf, stream->buf + total, remaining - total);
            stream->len -= total;
        }
    }
    return fed;
}

/* ------------------------------------------------------------------ */
/* Tiny protocol pass-through                                          */
/* ------------------------------------------------------------------ */

static void tiny_emit(void *user, const uint8_t *wire, size_t len)
{
    rm_tiny_proto_t *tiny = (rm_tiny_proto_t *)user;
    uint8_t version;

    if (tiny == NULL) {
        return;
    }
    version = (uint8_t)(wire[2] >> 4);
    if (version == RM_PROTO_VERSION_V0 && tiny->emit_cap > len) {
        tiny->emit[0] = 0u;
        memcpy(tiny->emit + 1, wire, len);
        if (tiny->callback != NULL) {
            tiny->callback(tiny->user, tiny->emit, len + 1u);
        }
    } else if (tiny->callback != NULL) {
        tiny->callback(tiny->user, wire, len);
    }
}

rm_err_t rm_tiny_proto_init(rm_tiny_proto_t *tiny, size_t cap,
                            rm_proto_frame_cb_t callback, void *user)
{
    rm_err_t rc;

    if (tiny == NULL) {
        return RM_ERR_PARAM;
    }
    memset(tiny, 0, sizeof(*tiny));
    rc = rm_proto_stream_init(&tiny->stream, cap, tiny_emit, tiny);
    if (rc != RM_OK) {
        return rc;
    }
    tiny->callback = callback;
    tiny->user = user;
    tiny->emit_cap = RM_PROTO_MAX_FRAME + 1u;
    tiny->emit = (uint8_t *)malloc(tiny->emit_cap);
    if (tiny->emit == NULL) {
        rm_proto_stream_deinit(&tiny->stream);
        return RM_ERR_NOMEM;
    }
    return RM_OK;
}

void rm_tiny_proto_deinit(rm_tiny_proto_t *tiny)
{
    if (tiny == NULL) {
        return;
    }
    rm_proto_stream_deinit(&tiny->stream);
    free(tiny->emit);
    tiny->emit = NULL;
    tiny->emit_cap = 0u;
}

size_t rm_tiny_proto_feed(rm_tiny_proto_t *tiny, const void *data, size_t len)
{
    if (tiny == NULL) {
        return 0u;
    }
    return rm_proto_stream_feed(&tiny->stream, data, len);
}
