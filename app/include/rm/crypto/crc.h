/*
 * RM MC02 v2 - CRC algorithms reproduced bit-exactly from the golden app.
 *
 *   rm_crc8_*        : reflected polynomial 0x8C, init 0x77, byte table.
 *                      (get_crc8/verify_crc8/append_crc8, table @0x4740a4)
 *   rm_crc16_*       : reflected polynomial 0x8408, init 0x1862, byte table.
 *                      (get_crc16/verify_crc16/append_crc16, table @0x473ea4)
 *   rm_crc16_atca_*  : ATCA CRC-16, polynomial 0x8005, init 0, LSB-first
 *                      data bit order, result stored low byte first.
 *                      (atCRC @0x436e0c)
 *
 * verify_* functions expect the CRC in the last 1/2 bytes of the buffer
 * and require len > 2, matching the golden implementations.
 */
#ifndef RM_CRYPTO_CRC_H
#define RM_CRYPTO_CRC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- CRC-8 (poly 0x8C reflected, init 0x77) ---- */
uint8_t rm_crc8(const void *data, size_t len, uint8_t init);
uint8_t rm_crc8_dji(const void *data, size_t len);
bool rm_crc8_verify(const void *data, size_t len);
void rm_crc8_append(void *data, size_t len);

/* ---- CRC-16 (poly 0x8408 reflected, init 0x1862) ---- */
uint16_t rm_crc16(const void *data, size_t len, uint16_t init);
uint16_t rm_crc16_dji(const void *data, size_t len);
bool rm_crc16_verify(const void *data, size_t len);
bool rm_crc16_verify_init(const void *data, size_t len, uint16_t init);
void rm_crc16_append(void *data, size_t len);
void rm_crc16_append_init(void *data, size_t len, uint16_t init);

/* ---- ATSHA204A CRC-16 (poly 0x8005, init 0) ---- */
uint16_t rm_crc16_atca(const void *data, size_t len);
/* out[0] = low byte, out[1] = high byte (atCRC byte order). */
void rm_crc16_atca_get(const void *data, size_t len, uint8_t out[2]);
/* Append the two CRC bytes at data[data_len] / data[data_len + 1]. */
void rm_crc16_atca_append(uint8_t *data, size_t data_len);

#ifdef __cplusplus
}
#endif

#endif /* RM_CRYPTO_CRC_H */
