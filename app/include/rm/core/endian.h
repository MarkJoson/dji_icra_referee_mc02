/*
 * RM MC02 v2 - endian-safe scalar accessors.
 *
 * All accesses go through memcpy or per-byte assembly, so they are valid
 * on unaligned addresses and never trigger unaligned loads on MIPS.
 * Byte order is explicit and independent of the host ABI.
 */
#ifndef RM_CORE_ENDIAN_H
#define RM_CORE_ENDIAN_H

#include <stdint.h>
#include <string.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Big-endian                                                          */
/* ------------------------------------------------------------------ */

static inline uint16_t rm_get_be16(const void *src)
{
    const uint8_t *p = (const uint8_t *)src;
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static inline uint32_t rm_get_be32(const void *src)
{
    const uint8_t *p = (const uint8_t *)src;
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static inline uint64_t rm_get_be64(const void *src)
{
    const uint8_t *p = (const uint8_t *)src;
    return ((uint64_t)p[0] << 56) | ((uint64_t)p[1] << 48) |
           ((uint64_t)p[2] << 40) | ((uint64_t)p[3] << 32) |
           ((uint64_t)p[4] << 24) | ((uint64_t)p[5] << 16) |
           ((uint64_t)p[6] << 8) | (uint64_t)p[7];
}

static inline void rm_put_be16(void *dst, uint16_t value)
{
    uint8_t *p = (uint8_t *)dst;
    p[0] = (uint8_t)(value >> 8);
    p[1] = (uint8_t)value;
}

static inline void rm_put_be32(void *dst, uint32_t value)
{
    uint8_t *p = (uint8_t *)dst;
    p[0] = (uint8_t)(value >> 24);
    p[1] = (uint8_t)(value >> 16);
    p[2] = (uint8_t)(value >> 8);
    p[3] = (uint8_t)value;
}

static inline void rm_put_be64(void *dst, uint64_t value)
{
    uint8_t *p = (uint8_t *)dst;
    p[0] = (uint8_t)(value >> 56);
    p[1] = (uint8_t)(value >> 48);
    p[2] = (uint8_t)(value >> 40);
    p[3] = (uint8_t)(value >> 32);
    p[4] = (uint8_t)(value >> 24);
    p[5] = (uint8_t)(value >> 16);
    p[6] = (uint8_t)(value >> 8);
    p[7] = (uint8_t)value;
}

/* ------------------------------------------------------------------ */
/* Little-endian                                                       */
/* ------------------------------------------------------------------ */

static inline uint16_t rm_get_le16(const void *src)
{
    const uint8_t *p = (const uint8_t *)src;
    return (uint16_t)(((uint16_t)p[1] << 8) | (uint16_t)p[0]);
}

static inline uint32_t rm_get_le32(const void *src)
{
    const uint8_t *p = (const uint8_t *)src;
    return ((uint32_t)p[3] << 24) | ((uint32_t)p[2] << 16) |
           ((uint32_t)p[1] << 8) | (uint32_t)p[0];
}

static inline uint64_t rm_get_le64(const void *src)
{
    const uint8_t *p = (const uint8_t *)src;
    return ((uint64_t)p[7] << 56) | ((uint64_t)p[6] << 48) |
           ((uint64_t)p[5] << 40) | ((uint64_t)p[4] << 32) |
           ((uint64_t)p[3] << 24) | ((uint64_t)p[2] << 16) |
           ((uint64_t)p[1] << 8) | (uint64_t)p[0];
}

static inline void rm_put_le16(void *dst, uint16_t value)
{
    uint8_t *p = (uint8_t *)dst;
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static inline void rm_put_le32(void *dst, uint32_t value)
{
    uint8_t *p = (uint8_t *)dst;
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

static inline void rm_put_le64(void *dst, uint64_t value)
{
    uint8_t *p = (uint8_t *)dst;
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
    p[4] = (uint8_t)(value >> 32);
    p[5] = (uint8_t)(value >> 40);
    p[6] = (uint8_t)(value >> 48);
    p[7] = (uint8_t)(value >> 56);
}

/* ------------------------------------------------------------------ */
/* Byte swap                                                           */
/* ------------------------------------------------------------------ */

static inline uint32_t rm_bswap32(uint32_t value)
{
    return ((value & 0xff000000u) >> 24) | ((value & 0x00ff0000u) >> 8) |
           ((value & 0x0000ff00u) << 8) | ((value & 0x000000ffu) << 24);
}

static inline uint16_t rm_bswap16(uint16_t value)
{
    return (uint16_t)((value >> 8) | (value << 8));
}

/* ------------------------------------------------------------------ */
/* IEEE-754 binary32, transported as a 32-bit bit pattern              */
/* ------------------------------------------------------------------ */

static inline float rm_get_be_f32(const void *src)
{
    uint32_t bits = rm_get_be32(src);
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

static inline float rm_get_le_f32(const void *src)
{
    uint32_t bits = rm_get_le32(src);
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

static inline void rm_put_be_f32(void *dst, float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    rm_put_be32(dst, bits);
}

static inline void rm_put_le_f32(void *dst, float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    rm_put_le32(dst, bits);
}

#ifdef __cplusplus
}
#endif

#endif /* RM_CORE_ENDIAN_H */
