/*
 * RM MC02 v2 - ATSHA204A transport on top of rm_hal_t->atsha.
 *
 * Reproduces atwake/atsend/atreceive/atidle/atsleep/atGetExecTime and the
 * execution-time table from the golden .data at 0x0048a2e0:
 *
 *   idx  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20
 *   ms   3 38  0 62  0 43  0 69  2 24 35 60  2  0 50  5 22  0 12  0 42
 */
#ifndef RM_SECURITY_ATCA_TRANSPORT_H
#define RM_SECURITY_ATCA_TRANSPORT_H

#include <stddef.h>
#include <stdint.h>

#include "rm/hal/hal.h"
#include "rm/osal/osal.h"
#include "rm/security/atca_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_atca_transport {
    rm_hal_t *hal;
    rm_hal_atsha_t *dev;
    rm_mutex_t lock;
} rm_atca_transport_t;

rm_err_t rm_atca_transport_open(rm_atca_transport_t *transport,
                                rm_hal_t *hal);
void rm_atca_transport_close(rm_atca_transport_t *transport);

/* Golden status codes (0 or 0xD0.., see atca_types.h). */
int rm_atca_wake(rm_atca_transport_t *transport);
int rm_atca_idle(rm_atca_transport_t *transport);
int rm_atca_sleep(rm_atca_transport_t *transport);

/* atsend(): sets word address 0x03 and writes count+1 bytes. */
int rm_atca_send(rm_atca_transport_t *transport,
                 const rm_atca_packet_t *packet);
/* atreceive(): reads exactly `length` bytes (zero padded by the HAL). */
int rm_atca_receive(rm_atca_transport_t *transport, void *buf, size_t length);

uint16_t rm_atca_get_exec_time(uint8_t cmd_index);

#ifdef __cplusplus
}
#endif

#endif /* RM_SECURITY_ATCA_TRANSPORT_H */
