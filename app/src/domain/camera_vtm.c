/*
 * RM MC02 v2 - VTM camera channel manager.
 */
#include "rm/domain/camera_vtm.h"

#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"

struct rm_camera_vtm {
    rm_camera_vtm_cfg_t cfg;
    rm_mutex_t lock;

    int32_t version; /* g_camera_version: 0, 1 or -1 */
    uint8_t country_code;
    uint8_t cur_channel;
    uint8_t setted_channel;
    uint8_t force_channel;
    uint8_t state; /* g_camera_state */
    uint64_t init_tick_ms;
    uint64_t last_send_ms;
};

static void cam_send(rm_camera_vtm_t *cam, uint8_t version, int v0,
                     uint8_t retry, uint16_t period, uint8_t band,
                     uint8_t crypto, uint16_t cmd, const void *payload,
                     size_t len)
{
    rm_proto_sendcfg_t cfg;

    if (cam->cfg.engine == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = 6u;
    cfg.receiver_module_type = 0u;
    cfg.receiver_module_attr = 0u;
    cfg.version = version;
    cfg.retry = retry;
    cfg.period_ms = period;
    cfg.band = band;
    cfg.crypto = crypto;
    if (v0) {
        (void)rm_proto_send_v0(cam->cfg.engine, &cfg, cmd, payload, len);
    } else {
        (void)rm_proto_send(cam->cfg.engine, &cfg, cmd, payload, len);
    }
}

rm_camera_vtm_t *rm_camera_vtm_create(const rm_camera_vtm_cfg_t *cfg)
{
    rm_camera_vtm_t *cam;

    if (cfg == NULL) {
        return NULL;
    }
    cam = (rm_camera_vtm_t *)calloc(1u, sizeof(*cam));
    if (cam == NULL) {
        return NULL;
    }
    cam->cfg = *cfg;
    if (rm_mutex_init(&cam->lock) != RM_OK) {
        free(cam);
        return NULL;
    }
    cam->version = 0;
    cam->country_code = 0u;
    cam->cur_channel = 0u;
    cam->setted_channel = 0u;
    cam->force_channel = RM_CAMERA_FORCE_NONE;
    cam->state = RM_CAMERA_STATE_OFF;
    return cam;
}

void rm_camera_vtm_destroy(rm_camera_vtm_t *cam)
{
    if (cam == NULL) {
        return;
    }
    (void)rm_mutex_destroy(&cam->lock);
    free(cam);
}

uint32_t rm_camera_get_vtm_channel(rm_camera_vtm_t *cam)
{
    uint32_t auto_channel = 0u;
    uint32_t area_id;
    uint32_t robot_id;
    uint8_t area_class = 0u;

    if (cam == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&cam->lock);
    if (cam->version == 0) {
        area_id = cam->cfg.game_state != NULL
                      ? rm_game_state_get_area(cam->cfg.game_state)
                      : 0u;
        robot_id = cam->cfg.sysparam != NULL
                       ? rm_sysparam_get_robot_id(cam->cfg.sysparam)
                       : 0u;
        if (area_id < 6u) {
            if (area_id == 0u) {
                goto area_zero_or_seven;
            }
            if (robot_id == 6u) {
                auto_channel = 0x0bu;
                goto done;
            }
            if (robot_id == 0x10u) {
                auto_channel = 0x0cu;
                goto done;
            }
            if (((robot_id - 1u) & 0xffu) < 5u) {
                auto_channel = robot_id;
                goto done;
            }
            area_id = robot_id - 5u;
            if (((robot_id - 0x0bu) & 0xffu) > 4u) {
                auto_channel = 0u;
                goto done;
            }
        } else {
            if (area_id != 7u) {
                auto_channel = 0u;
                goto done;
            }
            goto area_zero_or_seven;
        }
        auto_channel = area_id & 0xffu;
    } else if (cam->version == 1) {
        uint32_t area_mask;

        area_id = cam->cfg.game_state != NULL
                      ? rm_game_state_get_area(cam->cfg.game_state)
                      : 0u;
        robot_id = cam->cfg.sysparam != NULL
                       ? rm_sysparam_get_robot_id(cam->cfg.sysparam)
                       : 0u;
        area_mask = 1u << (area_id & 0x1fu);
        if (area_id < 8u) {
            if ((area_mask & 0x81u) == 0u) {
                if ((area_mask & 0x48u) == 0u) {
                    area_class = 0u;
                    if ((area_mask & 0x12u) == 0u) {
                        goto done;
                    }
                } else {
                    area_class = 1u;
                    robot_id = 0u;
                }
            } else {
                area_class = 2u;
                if (cam->country_code != 2u) {
                    if (cam->country_code != 1u) {
                        goto done;
                    }
                    area_class = 1u;
                }
            }
            if (cam->cfg.robot_cfg != NULL) {
                auto_channel =
                    rm_robot_cfg_vtm_ch_get(cam->cfg.robot_cfg, area_class,
                                            robot_id);
            }
        }
    }
    goto done;

area_zero_or_seven:
    if (cam->version != 0) {
        goto done;
    }
    robot_id = cam->cfg.sysparam != NULL
                   ? rm_sysparam_get_robot_id(cam->cfg.sysparam)
                   : 0u;
    if (robot_id == 6u) {
        auto_channel = 0x12u;
        goto done;
    }
    if (robot_id == 0x10u) {
        auto_channel = 0x0eu;
        goto done;
    }
    if (((robot_id - 1u) & 0xffu) < 5u) {
        auto_channel = robot_id + 0x0cu;
    } else {
        if (((robot_id - 0x0bu) & 0xffu) > 4u) {
            auto_channel = 0u;
            goto done;
        }
        auto_channel = 0x1eu - robot_id;
    }
    auto_channel &= 0xffu;

done:
    if (cam->force_channel != RM_CAMERA_FORCE_NONE) {
        auto_channel = cam->force_channel;
    }
    (void)rm_mutex_unlock(&cam->lock);
    return auto_channel;
}

int rm_camera_send_vtm_channel(rm_camera_vtm_t *cam)
{
    int result = -1;
    uint8_t channel;
    int32_t version;

    if (cam == NULL) {
        return -1;
    }
    channel = (uint8_t)rm_camera_get_vtm_channel(cam);
    (void)rm_mutex_lock(&cam->lock);
    cam->setted_channel = channel;
    version = cam->version;
    (void)rm_mutex_unlock(&cam->lock);
    if (version == 0) {
        cam_send(cam, RM_PROTO_VERSION_V0, 1, 1u, 0u, 0u, 0u, RM_CMD_VTM_SET_CHANNEL_V0,
                 &channel, sizeof(channel));
        (void)rm_mutex_lock(&cam->lock);
        cam->last_send_ms = rm_now_ms();
        (void)rm_mutex_unlock(&cam->lock);
        return 0;
    }
    if (version == 1) {
        cam_send(cam, RM_PROTO_VERSION_V1, 0, 2u, 500u, 1u, 2u, RM_CMD_VTM_SET_CHANNEL_V1,
                 &channel, sizeof(channel));
        (void)rm_mutex_lock(&cam->lock);
        cam->last_send_ms = rm_now_ms();
        (void)rm_mutex_unlock(&cam->lock);
        result = 1;
    }
    return result;
}

int rm_camera_update_cur_channel(rm_camera_vtm_t *cam, uint8_t channel)
{
    int changed = 0;

    if (cam == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&cam->lock);
    if (cam->cur_channel != channel) {
        cam->cur_channel = channel;
        changed = 1;
    }
    (void)rm_mutex_unlock(&cam->lock);
    return changed;
}

int32_t rm_camera_get_version(rm_camera_vtm_t *cam)
{
    int32_t value;

    if (cam == NULL) {
        return -1;
    }
    (void)rm_mutex_lock(&cam->lock);
    value = cam->version;
    (void)rm_mutex_unlock(&cam->lock);
    return value;
}

uint8_t rm_camera_get_cur_channel(rm_camera_vtm_t *cam)
{
    uint8_t value;

    if (cam == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&cam->lock);
    value = cam->cur_channel;
    (void)rm_mutex_unlock(&cam->lock);
    return value;
}

void rm_camera_update_channel(rm_camera_vtm_t *cam)
{
    uint8_t channel;

    if (cam == NULL) {
        return;
    }
    channel = (uint8_t)rm_camera_get_vtm_channel(cam);
    (void)rm_mutex_lock(&cam->lock);
    cam->setted_channel = channel;
    (void)rm_mutex_unlock(&cam->lock);
}

uint8_t rm_camera_get_setted_channel(rm_camera_vtm_t *cam)
{
    uint8_t value;

    if (cam == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&cam->lock);
    value = cam->setted_channel;
    (void)rm_mutex_unlock(&cam->lock);
    return value;
}

void rm_camera_online_process(rm_camera_vtm_t *cam)
{
    if (cam == NULL) {
        return;
    }
    (void)rm_mutex_lock(&cam->lock);
    cam->state = RM_CAMERA_STATE_ANNOUNCE;
    (void)rm_mutex_unlock(&cam->lock);
}

void rm_camera_offline_process(rm_camera_vtm_t *cam)
{
    if (cam == NULL) {
        return;
    }
    (void)rm_mutex_lock(&cam->lock);
    cam->state = RM_CAMERA_STATE_OFF;
    (void)rm_mutex_unlock(&cam->lock);
}

static int cam_fun_en(rm_camera_vtm_t *cam)
{
    return cam->cfg.sysparam != NULL
               ? rm_sysparam_get_fun_en(cam->cfg.sysparam, 1u)
               : 0;
}

int rm_camera_loop_handle(rm_camera_vtm_t *cam, uint64_t now_ms)
{
    int sent = 0;
    int status;
    uint8_t channel;

    if (cam == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&cam->lock);
    switch (cam->state) {
    case RM_CAMERA_STATE_ANNOUNCE:
        cam->version = -1;
        cam->country_code = RM_CAMERA_COUNTRY_INVALID;
        cam->cur_channel = 0u;
        cam->setted_channel = 0u;
        (void)rm_mutex_unlock(&cam->lock);
        cam_send(cam, RM_PROTO_VERSION_V1, 0, 2u, 500u, 1u, 0u, RM_CMD_VTM_DETECT,
                 NULL, 0u);
        (void)rm_mutex_lock(&cam->lock);
        cam->init_tick_ms = now_ms;
        cam->state = RM_CAMERA_STATE_DETECT;
        (void)rm_mutex_unlock(&cam->lock);
        return 1;
    case RM_CAMERA_STATE_DETECT:
        if (cam->version != 1) {
            if (now_ms <= cam->init_tick_ms + RM_CAMERA_LOOP_TIMEOUT_MS) {
                (void)rm_mutex_unlock(&cam->lock);
                return 0;
            }
            cam->version = 0;
            cam->state = cam_fun_en(cam) == 0 ? RM_CAMERA_STATE_IDLE
                                              : RM_CAMERA_STATE_SET_CHANNEL;
        } else {
            cam->state = RM_CAMERA_STATE_SET_CHANNEL;
        }
        (void)rm_mutex_unlock(&cam->lock);
        return 0;
    case RM_CAMERA_STATE_SET_CHANNEL:
        (void)rm_mutex_unlock(&cam->lock);
        status = rm_camera_send_vtm_channel(cam);
        (void)rm_mutex_lock(&cam->lock);
        if (status != -1) {
            cam->last_send_ms = now_ms + RM_CAMERA_QUERY_PERIOD_MS;
            cam->state = RM_CAMERA_STATE_QUERY;
            sent = 1;
        } else {
            cam->state = RM_CAMERA_STATE_ANNOUNCE;
        }
        (void)rm_mutex_unlock(&cam->lock);
        return sent;
    case RM_CAMERA_STATE_QUERY:
        if (now_ms <= cam->last_send_ms + RM_CAMERA_QUERY_PERIOD_MS) {
            (void)rm_mutex_unlock(&cam->lock);
            return 0;
        }
        cam->last_send_ms = now_ms;
        channel = cam->setted_channel;
        if (cam->version == 0) {
            (void)rm_mutex_unlock(&cam->lock);
            cam_send(cam, RM_PROTO_VERSION_V0, 1, 1u, 0u, 0u, 0u, RM_CMD_VTM_GET_CHANNEL_2018,
                     NULL, 0u);
            (void)rm_mutex_lock(&cam->lock);
            status = 0;
        } else if (cam->version == 1) {
            (void)rm_mutex_unlock(&cam->lock);
            cam_send(cam, RM_PROTO_VERSION_V1, 0, 2u, 500u, 1u, 0u, RM_CMD_VTM_GET_CHANNEL_2019,
                     &channel, sizeof(channel));
            (void)rm_mutex_lock(&cam->lock);
            status = 1;
        } else {
            status = -1;
        }
        if (status == -1) {
            cam->state = RM_CAMERA_STATE_ANNOUNCE;
            (void)rm_mutex_unlock(&cam->lock);
            return 1;
        }
        if (cam->cur_channel == cam->setted_channel) {
            (void)rm_mutex_unlock(&cam->lock);
            return 1;
        }
        (void)rm_mutex_unlock(&cam->lock);
        status = rm_camera_send_vtm_channel(cam);
        if (status == -1) {
            (void)rm_mutex_lock(&cam->lock);
            cam->state = RM_CAMERA_STATE_ANNOUNCE;
            (void)rm_mutex_unlock(&cam->lock);
        }
        return 1;
    case RM_CAMERA_STATE_IDLE:
        if (cam_fun_en(cam) == 0) {
            (void)rm_mutex_unlock(&cam->lock);
            return 0;
        }
        cam->state = RM_CAMERA_STATE_QUERY;
        (void)rm_mutex_unlock(&cam->lock);
        return 0;
    default:
        (void)rm_mutex_unlock(&cam->lock);
        return 0;
    }
}

void rm_camera_country_handler(rm_camera_vtm_t *cam, const uint8_t *frame,
                               size_t len)
{
    if (cam == NULL || frame == NULL || len < 16u) {
        return;
    }
    (void)rm_mutex_lock(&cam->lock);
    cam->country_code = frame[RM_PROTO_V1_HEADER_LEN];
    cam->version = 1;
    (void)rm_mutex_unlock(&cam->lock);
}

void rm_camera_get_channel_2018_handler(rm_camera_vtm_t *cam,
                                        const uint8_t *frame, size_t len)
{
    if (cam == NULL || frame == NULL || len < 17u) {
        return;
    }
    (void)rm_camera_update_cur_channel(cam, frame[RM_PROTO_V1_HEADER_LEN + 1u]);
}

void rm_camera_get_channel_2019_handler(rm_camera_vtm_t *cam,
                                        const uint8_t *frame, size_t len)
{
    if (cam == NULL || frame == NULL || len < 16u) {
        return;
    }
    (void)rm_camera_update_cur_channel(cam, frame[RM_PROTO_V1_HEADER_LEN]);
}

void rm_camera_force_set_channel(rm_camera_vtm_t *cam, uint8_t channel)
{
    uint8_t setted;

    if (cam == NULL) {
        return;
    }
    (void)rm_mutex_lock(&cam->lock);
    cam->force_channel = channel;
    (void)rm_mutex_unlock(&cam->lock);
    setted = (uint8_t)rm_camera_get_vtm_channel(cam);
    (void)rm_mutex_lock(&cam->lock);
    cam->setted_channel = setted;
    (void)rm_mutex_unlock(&cam->lock);
}

/* ------------------------------------------------------------------ */
/* Diagnostics                                                         */
/* ------------------------------------------------------------------ */

uint8_t rm_camera_get_country_code(rm_camera_vtm_t *cam)
{
    uint8_t value;

    if (cam == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&cam->lock);
    value = cam->country_code;
    (void)rm_mutex_unlock(&cam->lock);
    return value;
}

uint8_t rm_camera_get_force_channel(rm_camera_vtm_t *cam)
{
    uint8_t value;

    if (cam == NULL) {
        return RM_CAMERA_FORCE_NONE;
    }
    (void)rm_mutex_lock(&cam->lock);
    value = cam->force_channel;
    (void)rm_mutex_unlock(&cam->lock);
    return value;
}

uint32_t rm_camera_get_state(rm_camera_vtm_t *cam)
{
    uint32_t value;

    if (cam == NULL) {
        return RM_CAMERA_STATE_OFF;
    }
    (void)rm_mutex_lock(&cam->lock);
    value = cam->state;
    (void)rm_mutex_unlock(&cam->lock);
    return value;
}

uint64_t rm_camera_last_send_ms(rm_camera_vtm_t *cam)
{
    uint64_t value;

    if (cam == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&cam->lock);
    value = cam->last_send_ms;
    (void)rm_mutex_unlock(&cam->lock);
    return value;
}
