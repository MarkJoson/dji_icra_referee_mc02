/*
 * RM MC02 v2 - VTM camera channel manager.
 *
 * Golden references:
 *   cluster_07_comm.c   camera_get_vtm_channel / camera_send_vtm_channel /
 *                       camera_update_cur_channel / camera_get_version /
 *                       camera_get_cur_channel / camera_update_channel /
 *                       camera_get_setted_channel / camera_online_process /
 *                       camera_offline_process / camera_loop_handle
 *   cluster_08_sysparam.c mon_camera_country_handler (0x1303),
 *                       mon_camera_get_channel_2018_handler (0x1301),
 *                       mon_camera_get_channel_2019_handler (0x1305),
 *                       mon_camera_force_set_channel
 *
 * Two protocol generations are supported, selected by the camera country
 * announcement (0x1303 sets version 1):
 *   version 0 (2018): auto channel = robot id remapped by the current
 *                     robot area; set request 0x1300 v0, query 0x1301 v0.
 *                     The 0x1301 reply carries the active channel at
 *                     payload byte 1.
 *   version 1 (2019): auto channel from the persisted VTM table using an
 *                     area class (country code 1/2 and area); set request
 *                     0x1304 with attr (2,500,1,2), query 0x1305 with attr
 *                     (2,500,1,0).  The 0x1305 reply carries the active
 *                     channel at payload byte 0.
 * A forced channel (mon_camera_force_set_channel) overrides the automatic
 * selection while it is not 0xff.
 */
#ifndef RM_DOMAIN_CAMERA_VTM_H
#define RM_DOMAIN_CAMERA_VTM_H

#include <stdint.h>

#include "rm/domain/game_state.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/proto/engine.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RM_CAMERA_VERSION_INIT 0xffffffffu
#define RM_CAMERA_COUNTRY_INVALID 0xffu
#define RM_CAMERA_FORCE_NONE 0xffu
#define RM_CAMERA_LOOP_TIMEOUT_MS 2000u
#define RM_CAMERA_QUERY_PERIOD_MS 1000u

typedef struct rm_camera_vtm rm_camera_vtm_t;

typedef struct rm_camera_vtm_cfg {
    rm_proto_engine_t *engine; /* wire sink; NULL suppresses sends */
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_game_state_t *game_state;
} rm_camera_vtm_cfg_t;

rm_camera_vtm_t *rm_camera_vtm_create(const rm_camera_vtm_cfg_t *cfg);
void rm_camera_vtm_destroy(rm_camera_vtm_t *cam);

/* Camera service state machine states (g_camera_state). */
#define RM_CAMERA_STATE_OFF 0u
#define RM_CAMERA_STATE_ANNOUNCE 1u
#define RM_CAMERA_STATE_DETECT 2u
#define RM_CAMERA_STATE_SET_CHANNEL 3u
#define RM_CAMERA_STATE_QUERY 4u
#define RM_CAMERA_STATE_IDLE 5u

/* camera_online_process / camera_offline_process */
void rm_camera_online_process(rm_camera_vtm_t *cam);
void rm_camera_offline_process(rm_camera_vtm_t *cam);

/* camera_get_vtm_channel(): automatic channel with force override. */
uint32_t rm_camera_get_vtm_channel(rm_camera_vtm_t *cam);
/* camera_send_vtm_channel(): 0 (v0), 1 (v1) or -1 (version invalid). */
int rm_camera_send_vtm_channel(rm_camera_vtm_t *cam);
/* camera_update_cur_channel(): 1 when changed, 0 when unchanged. */
int rm_camera_update_cur_channel(rm_camera_vtm_t *cam, uint8_t channel);
int32_t rm_camera_get_version(rm_camera_vtm_t *cam);
uint8_t rm_camera_get_cur_channel(rm_camera_vtm_t *cam);
void rm_camera_update_channel(rm_camera_vtm_t *cam);
uint8_t rm_camera_get_setted_channel(rm_camera_vtm_t *cam);

/* Deterministic camera_loop_handle(); returns non-zero when a frame was
 * emitted. */
int rm_camera_loop_handle(rm_camera_vtm_t *cam, uint64_t now_ms);

/* Protocol handlers (event payload is the canonical internal frame). */
void rm_camera_country_handler(rm_camera_vtm_t *cam, const uint8_t *frame,
                               size_t len);
void rm_camera_get_channel_2018_handler(rm_camera_vtm_t *cam,
                                        const uint8_t *frame, size_t len);
void rm_camera_get_channel_2019_handler(rm_camera_vtm_t *cam,
                                        const uint8_t *frame, size_t len);
void rm_camera_force_set_channel(rm_camera_vtm_t *cam, uint8_t channel);

/* Test accessors. */
uint8_t rm_camera_get_country_code(rm_camera_vtm_t *cam);
uint8_t rm_camera_get_force_channel(rm_camera_vtm_t *cam);
uint32_t rm_camera_get_state(rm_camera_vtm_t *cam);
uint64_t rm_camera_last_send_ms(rm_camera_vtm_t *cam);

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_CAMERA_VTM_H */
