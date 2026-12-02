/*
 * RM MC02 v2 - Microchip CryptoAuth status codes and device constants.
 *
 * Status mapping reproduced from isATCAError() @0x004376b8:
 *   04 00 03 40                 -> success
 *   response[0] != 0x04         -> success (data response, CRC checked by chip)
 *   response[1] == 0x01         -> 0xD1 CHECKMAC_VERIFY_FAILED
 *   response[1] == 0x03         -> 0xD2 PARSE_ERROR
 *   response[1] == 0x0F         -> 0xF4 EXECUTION_ERROR
 *   response[1] == 0x11         -> 0xF3 BAD_OPCODE
 *   response[1] == 0xFF         -> 0xD4 CRC_ERROR
 *   anything else               -> 0xE1 STATUS_UNKNOWN
 *
 * Wake token (0x00473720): 04 11 33 43
 * Success header (0x004736d0): 04 00 03 40
 */
#ifndef RM_SECURITY_ATCA_TYPES_H
#define RM_SECURITY_ATCA_TYPES_H

#include <stddef.h>
#include <stdint.h>

#include "rm/config.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum rm_atca_status {
    RM_ATCA_SUCCESS = 0x00,
    RM_ATCA_CONFIG_ZONE_LOCKED = 0x01,
    RM_ATCA_DATA_ZONE_LOCKED = 0x02,
    RM_ATCA_WAKE_FAILED = 0xD0,
    RM_ATCA_CHECKMAC_VERIFY_FAILED = 0xD1,
    RM_ATCA_PARSE_ERROR = 0xD2,
    RM_ATCA_STATUS_CRC = 0xD4,
    RM_ATCA_STATUS_UNKNOWN = 0xE1,
    RM_ATCA_BAD_PARAM = 0xE2,
    RM_ATCA_INVALID_ID = 0xE3,
    RM_ATCA_INVALID_SIZE = 0xE4,
    RM_ATCA_RX_CRC_ERROR = 0xE5,
    RM_ATCA_RX_FAIL = 0xE6,
    RM_ATCA_RX_NO_RESPONSE = 0xE7,
    RM_ATCA_COMM_FAIL = 0xF0,
    RM_ATCA_TIMEOUT = 0xF1,
    RM_ATCA_BAD_OPCODE = 0xF3,
    RM_ATCA_EXECUTION_ERROR = 0xF4
} rm_atca_status_t;

#define RM_ATCA_WAKE_TOKEN_B0 RM_CFG_ATSHA_WAKE_B0
#define RM_ATCA_WAKE_TOKEN_B1 RM_CFG_ATSHA_WAKE_B1
#define RM_ATCA_WAKE_TOKEN_B2 RM_CFG_ATSHA_WAKE_B2
#define RM_ATCA_WAKE_TOKEN_B3 RM_CFG_ATSHA_WAKE_B3

extern const uint8_t rm_atca_wake_token[4];
extern const uint8_t rm_atca_ok_header[4];

/* isATCAError(): returns RM_ATCA_SUCCESS for non-error responses. */
int rm_atca_is_error(const uint8_t *rsp);
const char *rm_atca_status_str(int status);

/* ------------------------------------------------------------------ */
/* Command packet                                                      */
/* ------------------------------------------------------------------ */

/*
 * The packet buffer mirrors the golden __pkt layout:
 *   [0]        I2C word address (0x03), written by rm_atca_send()
 *   [1]        count (number of bytes from [1] through the CRC)
 *   [2]        opcode
 *   [3]        param1
 *   [4..5]     param2, transmitted little-endian by the command builders
 *   [6..]      command data
 *   [count-1]  CRC16 low byte
 *   [count]    CRC16 high byte
 *   [0x8a..]   expected device response length (golden packet+0x8a)
 */
#define RM_ATCA_PKT_CAP        256u
#define RM_ATCA_COUNT_OFF      1u
#define RM_ATCA_OPCODE_OFF     2u
#define RM_ATCA_PARAM1_OFF     3u
#define RM_ATCA_PARAM2_OFF     4u
#define RM_ATCA_DATA_OFF       6u
#define RM_ATCA_RSP_SIZE_OFF   0x8au

typedef struct rm_atca_packet {
    uint8_t buf[RM_ATCA_PKT_CAP];
    uint16_t count;
    uint16_t rsp_size;
} rm_atca_packet_t;

#ifdef __cplusplus
}
#endif

#endif /* RM_SECURITY_ATCA_TYPES_H */
