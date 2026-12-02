/*
 * RM MC02 v2 - high-level ATSHA204A service.
 *
 * Owns the CryptoAuth client context and the golden config/data zone
 * images.  ATSHA owns exactly the golden protocol commands
 * 0x1408..0x140D and 0x140F (cluster_05_ui_pages.c:3481).  Command 0x140E
 * is a module_mon rootfs-version request and is deliberately not handled
 * here.
 *
 * The production dispatch path is rm_module_mon's single inbox, which
 * forwards these topics through rm_atsha_svc_dispatch().  There is no
 * second service-owned inbox.
 *
 * rm_atsha_watchdog() reproduces atsha204a_watchdog() @0x0042f0e8:
 *   1. MAC(mode 0, key 0, challenge 0x55 x 32)
 *   2. CheckMac(mode 0, key 0, same challenge/response)
 *   3. Read serial number
 *   4. Nonce(seed) + atcah_nonce() TempKey derivation
 *   5. atcah_check_mac(mode 1, key 0, num_in=chip serial,
 *      other_data=challenge)
 *   6. CheckMac(mode 1, key 0)
 *   7. release
 *
 * GPIO 0/1 are shared between the OLED SPI bus and the ATSHA I2C bus on
 * AR9342 (env/analysis/kernel/README.md sections 2.1 and 3.1), so every
 * chip transaction is bracketed by the optional oled pause hook.
 */
#ifndef RM_SECURITY_ATSHA_SERVICE_H
#define RM_SECURITY_ATSHA_SERVICE_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/security/atcab.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_atsha_svc rm_atsha_svc_t;

/*
 * OLED/SPI bus arbitration hook: pause != 0 is called before the ATSHA
 * chip is touched (oled_disable) and pause == 0 afterwards (oled_enable).
 * GPIO 0/1 are shared by the OLED SPI and ATSHA I2C buses.
 */
typedef void (*rm_atsha_oled_pause_cb_t)(void *user, int pause);

rm_atsha_svc_t *rm_atsha_svc_create(rm_proto_engine_t *engine,
                                    rm_hal_t *hal);
void rm_atsha_svc_destroy(rm_atsha_svc_t *svc);

/* Install the optional OLED pause hook (see above). */
void rm_atsha_svc_set_oled_pause(rm_atsha_svc_t *svc,
                                 rm_atsha_oled_pause_cb_t cb, void *user);

/* Open the ATSHA transport.  The command inbox is owned by module_mon. */
rm_err_t rm_atsha_svc_start(rm_atsha_svc_t *svc);
void rm_atsha_svc_stop(rm_atsha_svc_t *svc);

/*
 * Deprecated compatibility entry point.  The ATSHA service no longer owns
 * a private inbox, so this always returns 0; use rm_atsha_svc_dispatch()
 * from the single module_mon inbox instead.
 */
size_t rm_atsha_svc_poll(rm_atsha_svc_t *svc, uint32_t timeout_ms);

/*
 * Feed one protocol frame directly (used by rm_module_mon when it owns the
 * module-monitor inbox).  topic must be one of 0x1408..0x140D or 0x140F;
 * frame is the canonical internal frame (header + payload).  Returns RM_OK
 * when handled, RM_ERR_PARAM for a foreign topic and RM_ERR_STATE when the
 * service is not started.
 */
rm_err_t rm_atsha_svc_dispatch(rm_atsha_svc_t *svc, uint32_t topic,
                               const void *frame, size_t len);

/* Full 7-step self test.  Returns 0 on success, -1 on failure. */
int rm_atsha_watchdog(rm_atsha_svc_t *svc);

/* Zone helpers (golden return conventions). */
int rm_atsha_lock_config_zone(rm_atsha_svc_t *svc); /* 0 ok, 1 locked, 2 err */
int rm_atsha_lock_data_zone(rm_atsha_svc_t *svc);   /* 0 ok, 1 cfg unlocked,
                                                       2 locked, 3 err */
int rm_atsha_data_zone_is_locked(rm_atsha_svc_t *svc);

const uint8_t *rm_atsha_svc_config_image(rm_atsha_svc_t *svc,
                                         size_t *len_out);
const uint8_t *rm_atsha_svc_data_zone(rm_atsha_svc_t *svc, int zone_index);

/* Golden ATSHA key blobs (.data 0x00489d50..0x00489dcf). */
extern const uint8_t rm_atsha_key_zone0[32];
extern const uint8_t rm_atsha_key_zone1[32];
extern const uint8_t rm_atsha_key_zone2[32];
extern const uint8_t rm_atsha_key_zone3[32];

#ifdef __cplusplus
}
#endif

#endif /* RM_SECURITY_ATSHA_SERVICE_H */
