/*
 * RM MC02 v2 - common types and small utility macros.
 *
 * Clean-room C99/POSIX redesign.  No code here is derived from the
 * original wifiapp implementation; only externally observable behaviour
 * and on-wire/on-disk formats are reproduced.
 */
#ifndef RM_TYPES_H
#define RM_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Common status codes.  Functions in this tree return either one of these
 * (negative values) or a non-negative domain value such as a byte count.
 */
typedef enum rm_err {
    RM_OK = 0,
    RM_ERR = -1,
    RM_ERR_PARAM = -2,
    RM_ERR_NOMEM = -3,
    RM_ERR_TIMEOUT = -4,
    RM_ERR_IO = -5,
    RM_ERR_AGAIN = -6,
    RM_ERR_EXIST = -7,
    RM_ERR_NOENT = -8,
    RM_ERR_NOSPC = -9,
    RM_ERR_RANGE = -10,
    RM_ERR_NOTSUP = -11,
    RM_ERR_BUSY = -12,
    RM_ERR_CRC = -13,
    RM_ERR_PROTOCOL = -14,
    RM_ERR_STATE = -15
} rm_err_t;

/* Number of elements in a C array. */
#define RM_ARRAY_SIZE(array) (sizeof(array) / sizeof((array)[0]))

/* Silence -Wunused-parameter / -Wunused-variable deliberately. */
#define RM_UNUSED(value) ((void)(value))

/* Two-level token pasting helper. */
#define RM_CONCAT_IMPL(a, b) a##b
#define RM_CONCAT(a, b) RM_CONCAT_IMPL(a, b)

/*
 * C99 compile-time assertion.  Evaluated at translation unit scope; the
 * tag must be a valid, unique identifier in its scope.
 */
#define RM_STATIC_ASSERT(condition, tag) \
    enum { RM_CONCAT(rm_static_assert_, tag) = 1 / ((condition) ? 1 : 0) }

/* 4-byte big-endian IPv4 address in host numeric order (192.0.2.1 style). */
typedef uint32_t rm_ip4_t;

/* Convert four dotted octets into the host-order form above. */
#define RM_IP4(a, b, c, d) \
    ((((uint32_t)(a) & 0xffu) << 24) | (((uint32_t)(b) & 0xffu) << 16) | \
     (((uint32_t)(c) & 0xffu) << 8) | ((uint32_t)(d) & 0xffu))

#ifdef __cplusplus
}
#endif

#endif /* RM_TYPES_H */
