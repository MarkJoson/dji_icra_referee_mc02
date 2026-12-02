/*
 * RM MC02 v2 - student/robot serial interface (L4).
 *
 * Reproduces the golden user_interface_thread() (cluster_22_misc_2.c
 * 0x0042be5c) and its handlers from cluster_05_ui_pages.c:
 *
 *   subscriptions (exact golden list, event payload is the canonical
 *   internal frame, data starts at +15):
 *     0x1200 0x26 q2  ui_shoot_data_report_cb
 *     0x1000 0x1a q6  ui_event_notify_cb
 *     0x0028 0x93 q16 ui_time_sync_cb
 *     0x002a 0x93 q16 ui_time_sync_cb
 *     0x1800 0x93 q16 ui_cmd_0x1800_cb
 *     0x1204 0x1d q2  ui_shoot_data_store_cb
 *   a mode-1 "last value" secondary inbox caches 0x1700/0x1204.
 *
 *   periodic output (10 ms loop, alternating polls):
 *     0x0202 (16 bytes) every other 10 ms poll,
 *     0x0203 (16 bytes) on the opposite polls,
 *     0x0201 (27 bytes) every tenth poll,
 *     0x0206 (1 byte)  every hundredth poll for vital-module offline and
 *                       for power-buffer warnings.
 *
 * All packets use the golden little-endian float/word convention; the
 * helpers here build them with rm/core/endian.h.
 */
#ifndef RM_APP_STUDENT_IF_H
#define RM_APP_STUDENT_IF_H

#include <stddef.h>
#include <stdint.h>

#include "rm/core/event_bus.h"
#include "rm/domain/game_state.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_STUDENT_PKT_0201 0x0201u
#define RM_STUDENT_PKT_0202 0x0202u
#define RM_STUDENT_PKT_0203 0x0203u
#define RM_STUDENT_PKT_0206 0x0206u
#define RM_STUDENT_MSG_1801 0x1801u

#define RM_STUDENT_PKT_0201_LEN 0x1bu
#define RM_STUDENT_PKT_0202_LEN 0x10u
#define RM_STUDENT_PKT_0203_LEN 0x10u
#define RM_STUDENT_UI_EVENT_MAX 8u

typedef struct rm_student_if rm_student_if_t;

typedef struct rm_student_if_cfg {
    rm_event_bus_t *bus;       /* required */
    rm_proto_engine_t *engine; /* optional wire sink */
    rm_game_state_t *game_state;
    rm_power_shooter_t *power;
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    uint32_t tick_ms; /* deterministic step cadence, 0 => 10 ms */
} rm_student_if_cfg_t;

rm_student_if_t *rm_student_if_create(const rm_student_if_cfg_t *cfg);
void rm_student_if_destroy(rm_student_if_t *stu);

rm_err_t rm_student_if_start(rm_student_if_t *stu);
void rm_student_if_stop(rm_student_if_t *stu);
int rm_student_if_is_running(const rm_student_if_t *stu);

/*
 * One deterministic 10 ms loop body.  `now_ms` drives the golden poll
 * toggle and the 10/100 counters; returns the number of inbox events
 * drained.
 */
size_t rm_student_if_step(rm_student_if_t *stu, uint64_t now_ms);

/* Build one packet into out (payload only, no frame header).  Exposed so
 * the wire layout can be tested byte by byte. */
size_t rm_student_build_0201(rm_student_if_t *stu, uint8_t out[0x1b]);
size_t rm_student_build_0202(rm_student_if_t *stu, uint8_t out[0x10]);
size_t rm_student_build_0203(rm_student_if_t *stu, uint8_t out[0x10]);

/* ui_send_msg_0x1801(): send `cmd` with `len` bytes of payload through
 * the golden student message send configuration. */
rm_err_t rm_student_send_msg(rm_student_if_t *stu, uint16_t cmd,
                             const void *payload, size_t len);

/* Diagnostics. */
unsigned rm_student_0201_count(const rm_student_if_t *stu);
unsigned rm_student_0202_count(const rm_student_if_t *stu);
unsigned rm_student_0203_count(const rm_student_if_t *stu);
unsigned rm_student_0206_count(const rm_student_if_t *stu);
unsigned rm_student_1800_count(const rm_student_if_t *stu);
unsigned rm_student_timesync_count(const rm_student_if_t *stu);
unsigned rm_student_event_count(const rm_student_if_t *stu);
uint32_t rm_student_last_shoot_seq(const rm_student_if_t *stu);

#ifdef __cplusplus
}
#endif

#endif /* RM_APP_STUDENT_IF_H */
