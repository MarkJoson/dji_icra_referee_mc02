/*
 * RM MC02 v2 - CryptoAuth command builders (all 20 golden opcodes).
 *
 * Every builder mirrors the corresponding atXxx() function in
 * cluster_24_misc_4.c: it sets the count field, opcode, the expected
 * response length, swaps param2 to little-endian and appends the ATCA
 * CRC16 (poly 0x8005, low byte first) over the command.
 *
 * Callers fill param1 (buf[3]) and param2 (buf[4..5], native big-endian)
 * plus command data (buf[6..]) before/around the builder call, exactly as
 * atcab_* does.
 */
#ifndef RM_SECURITY_ATCA_CMD_H
#define RM_SECURITY_ATCA_CMD_H

#include <stddef.h>
#include <stdint.h>

#include "rm/security/atca_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void rm_atca_pkt_reset(rm_atca_packet_t *pkt);
void rm_atca_pkt_set_param1(rm_atca_packet_t *pkt, uint8_t param1);
/* Store param2 in native (big-endian) form; builders swap it on the wire. */
void rm_atca_pkt_set_param2(rm_atca_packet_t *pkt, uint16_t param2);
uint8_t *rm_atca_pkt_data(rm_atca_packet_t *pkt);
void rm_atca_pkt_set_data(rm_atca_packet_t *pkt, const void *data,
                          size_t len);
/* atCalcCrc(): CRC over packet[1 .. count-2], stored at [count-1..count]. */
void rm_atca_cmd_finalize(rm_atca_packet_t *pkt);

int rm_atca_cmd_pause(rm_atca_packet_t *pkt);
int rm_atca_cmd_read(rm_atca_packet_t *pkt);
int rm_atca_cmd_mac(rm_atca_packet_t *pkt);
int rm_atca_cmd_hmac(rm_atca_packet_t *pkt);
int rm_atca_cmd_write(rm_atca_packet_t *pkt, int has_mac);
int rm_atca_cmd_gendig(rm_atca_packet_t *pkt, int has_data);
int rm_atca_cmd_nonce(rm_atca_packet_t *pkt);
int rm_atca_cmd_lock(rm_atca_packet_t *pkt);
int rm_atca_cmd_random(rm_atca_packet_t *pkt);
int rm_atca_cmd_derivekey(rm_atca_packet_t *pkt, int has_mac);
int rm_atca_cmd_updateextra(rm_atca_packet_t *pkt);
int rm_atca_cmd_counter(rm_atca_packet_t *pkt);
int rm_atca_cmd_checkmac(rm_atca_packet_t *pkt);
int rm_atca_cmd_info(rm_atca_packet_t *pkt);
int rm_atca_cmd_genkey(rm_atca_packet_t *pkt);
int rm_atca_cmd_sign(rm_atca_packet_t *pkt);
int rm_atca_cmd_ecdh(rm_atca_packet_t *pkt);
int rm_atca_cmd_verify(rm_atca_packet_t *pkt);
int rm_atca_cmd_privwrite(rm_atca_packet_t *pkt);
int rm_atca_cmd_sha(rm_atca_packet_t *pkt);

#ifdef __cplusplus
}
#endif

#endif /* RM_SECURITY_ATCA_CMD_H */
