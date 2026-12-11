/*
 * RM MC02 v2 - persistent system parameters.
 *
 * Clean-room implementation of the behaviour documented in the golden
 * cluster_08_sysparam.c / cluster_23_misc_3.c units.  No golden globals are
 * referenced; all state lives in rm_sysparam_t.
 */
#include "rm/domain/sysparam.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "rm/core/endian.h"
#include "rm/domain/module_bits.h"
#include "rm/osal/osal.h"

#define SP_OFF_MAGIC 0x00u
#define SP_OFF_LOADER_VERSION 0x04u
#define SP_OFF_APP_VERSION 0x08u
#define SP_OFF_VERSION 0x0cu
#define SP_OFF_ROBOT_TYPE 0x10u
#define SP_OFF_ROBOT_ID 0x11u
#define SP_OFF_IDENTITY_RESERVED 0x12u
#define SP_OFF_SSID 0x15u
#define SP_OFF_FUN_MASK 0x30u
#define SP_OFF_ROBOT_COLOR 0x34u
#define SP_OFF_MARK_TS 0x35u
#define SP_OFF_NTP_IP 0x4cu
#define SP_OFF_COREDUMP 0x50u

#define SP_SAVE_RETRIES 4

struct rm_sysparam {
    rm_mutex_t lock;
    rm_kv_t *kv;
    int owns_kv;
    char *param_path;
    char *loader_param_path;
    uint8_t block[RM_SYSPARAM_BLOCK_SIZE];
    uint32_t loader_version;
    uint32_t app_version;
    uint8_t dirty;
    uint8_t factory_pending;
    int pending_id;
    int pending_type;
};

/* ------------------------------------------------------------------ */
/* Small helpers                                                       */
/* ------------------------------------------------------------------ */

static char *sp_strdup(const char *value)
{
    size_t len;
    char *copy;

    if (value == NULL) {
        return NULL;
    }
    len = strlen(value) + 1u;
    copy = (char *)malloc(len);
    if (copy != NULL) {
        memcpy(copy, value, len);
    }
    return copy;
}

static void sp_block_defaults(rm_sysparam_t *sp)
{
    memset(sp->block, 0, sizeof(sp->block));
    rm_put_be32(sp->block + SP_OFF_MAGIC, RM_SYSPARAM_FORMAT_MAGIC);
    rm_put_be32(sp->block + SP_OFF_VERSION, RM_SYSPARAM_FORMAT_VERSION);
    sp->block[SP_OFF_ROBOT_TYPE] = 1u;
    sp->block[SP_OFF_ROBOT_ID] = 1u;
    sp->block[SP_OFF_IDENTITY_RESERVED] = 1u;
    memcpy(sp->block + SP_OFF_SSID, RM_SYSPARAM_DEFAULT_SSID,
           sizeof(RM_SYSPARAM_DEFAULT_SSID) - 1u);
    sp->block[SP_OFF_ROBOT_COLOR] = 1u;
    rm_put_be32(sp->block + SP_OFF_MARK_TS, RM_SYSPARAM_MARK_TS_MAGIC);
    rm_put_be32(sp->block + SP_OFF_MARK_TS + 4u,
                RM_SYSPARAM_MARK_TS_DEFAULT_FLAGS);
    sp->dirty = 1u;
}

static void sp_set_versions(rm_sysparam_t *sp, uint32_t loader,
                            uint32_t app)
{
    sp->loader_version = loader;
    sp->app_version = app;
    rm_put_be32(sp->block + SP_OFF_LOADER_VERSION, loader);
    rm_put_be32(sp->block + SP_OFF_APP_VERSION, app);
}

static void sp_read_loader_param(rm_sysparam_t *sp)
{
    uint8_t buf[RM_SYSPARAM_LOADER_PARAM_READ];
    ssize_t got;
    int fd;

    memset(buf, 0, sizeof(buf));
    fd = open(sp->loader_param_path, O_RDONLY);
    if (fd < 0) {
        sp_set_versions(sp, RM_SYSPARAM_VERSION_INVALID,
                        RM_SYSPARAM_VERSION_INVALID);
        return;
    }
    do {
        got = read(fd, buf, sizeof(buf));
    } while (got < 0 && errno == EINTR);
    if (got < 1) {
        sp_set_versions(sp, RM_SYSPARAM_VERSION_INVALID,
                        RM_SYSPARAM_VERSION_INVALID);
    } else {
        sp_set_versions(sp, rm_get_be32(buf), rm_get_be32(buf + 4u));
    }
    (void)close(fd);
}

static rm_err_t sp_read_factory(rm_sysparam_t *sp, uint8_t rec[4])
{
    ssize_t len;

    memset(rec, 0, RM_SYSPARAM_FACTORY_RECORD_SIZE);
    len = rm_kv_get(sp->kv, RM_CFG_PARAM_ID_FACTORY, rec,
                    RM_SYSPARAM_FACTORY_RECORD_SIZE);
    if (len < 0) {
        return RM_ERR_NOENT;
    }
    return RM_OK;
}

/*
 * Golden param_read()/param_write() move the factory record payload as a
 * whole 32-bit word: sysparam_init() compares factory_param with 0x7e5 and
 * robot_cfg_tab_commit() writes that same word.  A record carrying the
 * vendor encoding 07 e5 02 00 therefore reads back as 0x07e50200 and is
 * treated as factory-pending on every boot.
 */
static rm_err_t sp_write_factory(rm_sysparam_t *sp, uint32_t word)
{
    uint8_t rec[RM_SYSPARAM_FACTORY_RECORD_SIZE];

    rm_put_be32(rec, word);
    return rm_kv_put(sp->kv, RM_CFG_PARAM_ID_FACTORY, rec, sizeof(rec));
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_sysparam_t *rm_sysparam_create(const rm_sysparam_cfg_t *cfg)
{
    rm_sysparam_t *sp;
    const char *param_path = RM_CFG_PATH_PARAM;
    const char *loader_path = RM_CFG_PATH_LOADER_PARAM;
    rm_kv_t *shared_kv = cfg != NULL ? cfg->shared_kv : NULL;

    if (cfg != NULL) {
        if (cfg->param_path != NULL) {
            param_path = cfg->param_path;
        }
        if (cfg->loader_param_path != NULL) {
            loader_path = cfg->loader_param_path;
        }
    }
    if (shared_kv != NULL) {
        param_path = rm_kv_path(shared_kv);
    }
    sp = (rm_sysparam_t *)calloc(1u, sizeof(*sp));
    if (sp == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&sp->lock) != RM_OK) {
        free(sp);
        return NULL;
    }
    sp->pending_id = -1;
    sp->pending_type = -1;
    sp->param_path = sp_strdup(param_path);
    sp->loader_param_path = sp_strdup(loader_path);
    if (sp->param_path == NULL || sp->loader_param_path == NULL) {
        rm_sysparam_destroy(sp);
        return NULL;
    }
    sp->kv = shared_kv != NULL ? shared_kv : rm_kv_open(param_path);
    if (sp->kv == NULL) {
        rm_sysparam_destroy(sp);
        return NULL;
    }
    sp->owns_kv = shared_kv == NULL ? 1 : 0;
    if (rm_sysparam_init(sp) != RM_OK) {
        rm_sysparam_destroy(sp);
        return NULL;
    }
    return sp;
}

rm_kv_t *rm_sysparam_kv(rm_sysparam_t *sp)
{
    return sp == NULL ? NULL : sp->kv;
}

void rm_sysparam_destroy(rm_sysparam_t *sp)
{
    if (sp == NULL) {
        return;
    }
    if (sp->kv != NULL && sp->owns_kv) {
        rm_kv_close(sp->kv);
    }
    sp->kv = NULL;
    rm_mutex_destroy(&sp->lock);
    free(sp->param_path);
    free(sp->loader_param_path);
    free(sp);
}

rm_err_t rm_sysparam_init(rm_sysparam_t *sp)
{
    ssize_t len;
    uint8_t rec[RM_SYSPARAM_FACTORY_RECORD_SIZE];

    if (sp == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&sp->lock);
    memset(sp->block, 0, sizeof(sp->block));
    len = rm_kv_get(sp->kv, RM_CFG_PARAM_ID_SYSPARAM, sp->block,
                    sizeof(sp->block));
    if (len < 0) {
        sp_block_defaults(sp);
    }
    if (rm_get_be32(sp->block + SP_OFF_MAGIC) != RM_SYSPARAM_RESET_MAGIC &&
        rm_get_be32(sp->block + SP_OFF_VERSION) !=
            RM_SYSPARAM_FORMAT_VERSION) {
        sp_block_defaults(sp);
        if (rm_kv_clear(sp->kv) == RM_OK) {
            sp->dirty = 1u;
        }
    }
    sp_read_loader_param(sp);
    if (sp->dirty != 0u) {
        (void)rm_kv_put(sp->kv, RM_CFG_PARAM_ID_SYSPARAM, sp->block,
                        sizeof(sp->block));
    }
    /*
     * Golden sysparam_init(): param_read() fills a 32-bit factory_param
     * (zero when the read fails) and the whole word is compared with
     * k_factory_param_magic.  Anything else means the configuration table
     * has not been received from the server yet.
     */
    memset(rec, 0, sizeof(rec));
    if (sp_read_factory(sp, rec) == RM_OK &&
        rm_get_be32(rec) == RM_SYSPARAM_FACTORY_MAGIC) {
        sp->factory_pending = 0u;
    } else {
        sp->factory_pending = 1u;
        (void)sp_write_factory(sp, RM_SYSPARAM_FACTORY_MAGIC);
    }
    (void)rm_mutex_unlock(&sp->lock);
    return RM_OK;
}

static void sp_persisted_block(rm_sysparam_t *sp, uint8_t *block,
                               int robot_id, int robot_type)
{
    memcpy(block, sp->block, sizeof(sp->block));
    if (robot_id >= 0) {
        block[SP_OFF_ROBOT_ID] = (uint8_t)robot_id;
    }
    if (robot_type >= 0) {
        block[SP_OFF_ROBOT_TYPE] = (uint8_t)robot_type;
    }
}

void rm_sysparam_pending_identity(rm_sysparam_t *sp, int *robot_id, int *robot_type)
{
    (void)rm_mutex_lock(&sp->lock);
    *robot_id = sp->pending_id;
    *robot_type = sp->pending_type;
    (void)rm_mutex_unlock(&sp->lock);
}

rm_err_t rm_sysparam_stage_config(rm_sysparam_t *sp, uint32_t config_id,
                                  const uint8_t *data, size_t len,
                                  int robot_id, int robot_type)
{
    uint8_t block[RM_SYSPARAM_BLOCK_SIZE];
    rm_err_t rc;

    (void)rm_mutex_lock(&sp->lock);
    robot_id = robot_id >= 0 ? robot_id : sp->pending_id;
    robot_type = robot_type >= 0 ? robot_type : sp->pending_type;
    sp_persisted_block(sp, block, robot_id, robot_type);
    if (config_id != 0u) {
        rc = rm_kv_put_pair(sp->kv, config_id, data, len,
                            RM_CFG_PARAM_ID_SYSPARAM, block, sizeof(block));
    } else {
        rc = rm_kv_put_atomic(sp->kv, RM_CFG_PARAM_ID_SYSPARAM, block, sizeof(block));
    }
    if (rc == RM_OK) {
        sp->pending_id = robot_id == sp->block[SP_OFF_ROBOT_ID] ? -1 : robot_id;
        sp->pending_type = robot_type == sp->block[SP_OFF_ROBOT_TYPE] ? -1 : robot_type;
    }
    (void)rm_mutex_unlock(&sp->lock);
    return rc;
}

rm_err_t rm_sysparam_save(rm_sysparam_t *sp)
{
    uint8_t snapshot[RM_SYSPARAM_BLOCK_SIZE];
    rm_err_t result = RM_OK;
    int attempt;
    uint8_t persisted[RM_SYSPARAM_BLOCK_SIZE];

    if (sp == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&sp->lock);
    sp_persisted_block(sp, persisted, sp->pending_id, sp->pending_type);
    if (sp->dirty != 0u) {
        memset(snapshot, 0, sizeof(snapshot));
        (void)rm_kv_get(sp->kv, RM_CFG_PARAM_ID_SYSPARAM, snapshot,
                        sizeof(snapshot));
        if (memcmp(snapshot, persisted, sizeof(snapshot)) != 0) {
            result = RM_ERR;
            for (attempt = 0; attempt < SP_SAVE_RETRIES; attempt++) {
                (void)rm_kv_put(sp->kv, RM_CFG_PARAM_ID_SYSPARAM, persisted,
                                sizeof(sp->block));
                memset(snapshot, 0, sizeof(snapshot));
                (void)rm_kv_get(sp->kv, RM_CFG_PARAM_ID_SYSPARAM, snapshot,
                                sizeof(snapshot));
                if (memcmp(snapshot, persisted, sizeof(snapshot)) == 0) {
                    sp->dirty = 0u;
                    result = RM_OK;
                    break;
                }
            }
        }
    }
    (void)rm_mutex_unlock(&sp->lock);
    return result;
}

void rm_sysparam_read(rm_sysparam_t *sp)
{
    uint8_t active_id;
    uint8_t active_type;

    if (sp == NULL) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    active_id = sp->block[SP_OFF_ROBOT_ID];
    active_type = sp->block[SP_OFF_ROBOT_TYPE];
    memset(sp->block, 0, sizeof(sp->block));
    (void)rm_kv_get(sp->kv, RM_CFG_PARAM_ID_SYSPARAM, sp->block,
                    sizeof(sp->block));
    if (sp->pending_id >= 0) {
        sp->block[SP_OFF_ROBOT_ID] = active_id;
    }
    if (sp->pending_type >= 0) {
        sp->block[SP_OFF_ROBOT_TYPE] = active_type;
    }
    (void)rm_mutex_unlock(&sp->lock);
}

int rm_sysparam_is_dirty(rm_sysparam_t *sp)
{
    int dirty;

    if (sp == NULL) {
        return 0;
    }
    (void)rm_mutex_lock(&sp->lock);
    dirty = sp->dirty != 0u;
    (void)rm_mutex_unlock(&sp->lock);
    return dirty;
}

/* ------------------------------------------------------------------ */
/* Scalar accessors                                                    */
/* ------------------------------------------------------------------ */

uint32_t rm_sysparam_get_loader_version(rm_sysparam_t *sp)
{
    return sp != NULL ? sp->loader_version : RM_SYSPARAM_VERSION_INVALID;
}

uint32_t rm_sysparam_get_app_version(rm_sysparam_t *sp)
{
    return sp != NULL ? sp->app_version : RM_SYSPARAM_VERSION_INVALID;
}

void rm_sysparam_get_identity(rm_sysparam_t *sp, uint8_t out[5])
{
    if (sp == NULL || out == NULL) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    memcpy(out, sp->block + SP_OFF_ROBOT_TYPE, 5u);
    (void)rm_mutex_unlock(&sp->lock);
}

uint8_t rm_sysparam_get_robot_type(rm_sysparam_t *sp)
{
    uint8_t value;

    if (sp == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sp->lock);
    value = sp->block[SP_OFF_ROBOT_TYPE];
    (void)rm_mutex_unlock(&sp->lock);
    return value;
}

uint8_t rm_sysparam_get_robot_id(rm_sysparam_t *sp)
{
    uint8_t value;

    if (sp == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sp->lock);
    value = sp->block[SP_OFF_ROBOT_ID];
    (void)rm_mutex_unlock(&sp->lock);
    return value;
}

uint8_t rm_sysparam_get_robot_color(rm_sysparam_t *sp)
{
    uint8_t value;

    if (sp == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sp->lock);
    value = sp->block[SP_OFF_ROBOT_COLOR];
    (void)rm_mutex_unlock(&sp->lock);
    return value;
}

void rm_sysparam_set_robot_type(rm_sysparam_t *sp, uint8_t robot_type)
{
    if (sp == NULL) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    sp->block[SP_OFF_ROBOT_TYPE] = robot_type;
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
}

void rm_sysparam_set_robot_color(rm_sysparam_t *sp, uint8_t robot_color)
{
    if (sp == NULL) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    sp->block[SP_OFF_ROBOT_COLOR] = robot_color;
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
}

void rm_sysparam_set_robot_id(rm_sysparam_t *sp, uint8_t robot_id)
{
    uint32_t robot_type;
    uint8_t lookup_id;
    uint8_t color;

    if (sp == NULL) {
        return;
    }
    robot_type = sp->block[SP_OFF_ROBOT_TYPE];
    if (robot_id < 0xc9u) {
        lookup_id = robot_id;
        if (robot_id > 100u) {
            lookup_id = (uint8_t)(robot_id + 0x9cu);
        }
        switch (lookup_id) {
        case 1:
            robot_type = 2u;
            break;
        case 2:
            robot_type = 3u;
            break;
        case 3:
        case 4:
        case 5:
            robot_type = 1u;
            break;
        case 6:
            robot_type = 5u;
            break;
        case 7:
            robot_type = 4u;
            break;
        case 8:
            robot_type = 6u;
            break;
        case 9:
            robot_type = 7u;
            break;
        case 10:
            robot_type = 0x80u;
            break;
        case 0x0b:
            robot_type = 8u;
            break;
        case 0x0c:
        case 0x0d:
        case 0x0e:
        case 0x0f:
        case 0x10:
        case 0x11:
            /* keep current type */
            break;
        default:
            robot_type = 0u;
            break;
        }
    }
    (void)rm_mutex_lock(&sp->lock);
    if (robot_type - 1u > 2u) {
        uint32_t mask = rm_get_be32(sp->block + SP_OFF_FUN_MASK);

        mask &= ~8u;
        rm_put_be32(sp->block + SP_OFF_FUN_MASK, mask);
    }
    color = 1u;
    if (robot_id > 100u) {
        color = (uint8_t)((robot_id < 0xc9u) ? 2u : 0u);
    }
    sp->block[SP_OFF_ROBOT_TYPE] = (uint8_t)robot_type;
    sp->block[SP_OFF_ROBOT_COLOR] = color;
    sp->block[SP_OFF_ROBOT_ID] = robot_id;
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
}

uint32_t rm_sysparam_get_fun_mask(rm_sysparam_t *sp)
{
    uint32_t value;

    if (sp == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sp->lock);
    value = rm_get_be32(sp->block + SP_OFF_FUN_MASK);
    (void)rm_mutex_unlock(&sp->lock);
    return value;
}

void rm_sysparam_set_fun_mask(rm_sysparam_t *sp, uint32_t fun_mask)
{
    if (sp == NULL) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    rm_put_be32(sp->block + SP_OFF_FUN_MASK, fun_mask);
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
}

void rm_sysparam_set_fun_en(rm_sysparam_t *sp, uint32_t func_id, int enabled)
{
    uint32_t bit;
    uint32_t mask;

    if (sp == NULL) {
        return;
    }
    bit = 1u << (func_id & 0x1fu);
    (void)rm_mutex_lock(&sp->lock);
    mask = rm_get_be32(sp->block + SP_OFF_FUN_MASK);
    if (enabled == 0) {
        mask &= ~bit;
    } else {
        mask |= bit;
    }
    rm_put_be32(sp->block + SP_OFF_FUN_MASK, mask);
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
}

int rm_sysparam_get_fun_en(rm_sysparam_t *sp, uint32_t func_id)
{
    uint32_t mask;

    if (sp == NULL) {
        return 0;
    }
    mask = rm_get_be32(sp->block + SP_OFF_FUN_MASK);
    return (mask & (1u << (func_id & 0x1fu))) != 0u;
}

void rm_sysparam_set_remember_ssid(rm_sysparam_t *sp, const char *ssid)
{
    if (sp == NULL || ssid == NULL) {
        return;
    }
    if (strncmp((const char *)(sp->block + SP_OFF_SSID), ssid,
                RM_SYSPARAM_SSID_FIELD_SIZE) == 0) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    memset(sp->block + SP_OFF_SSID, 0, RM_SYSPARAM_SSID_FIELD_SIZE);
    strncpy((char *)(sp->block + SP_OFF_SSID), ssid,
            RM_SYSPARAM_SSID_FIELD_SIZE);
    sp->block[SP_OFF_SSID + RM_SYSPARAM_SSID_FIELD_SIZE - 1u] = 0u;
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
}

const char *rm_sysparam_get_remember_ssid(rm_sysparam_t *sp)
{
    if (sp == NULL) {
        return NULL;
    }
    sp->block[SP_OFF_SSID + RM_SYSPARAM_SSID_FIELD_SIZE - 1u] = 0u;
    return (const char *)(sp->block + SP_OFF_SSID);
}

int rm_sysparam_set_mark_timestamp(rm_sysparam_t *sp, const uint8_t ts[21])
{
    if (sp == NULL || ts == NULL ||
        rm_get_be32(ts) != RM_SYSPARAM_MARK_TS_MAGIC) {
        return -1;
    }
    if (memcmp(sp->block + SP_OFF_MARK_TS, ts,
               RM_SYSPARAM_MARK_TS_SIZE) == 0) {
        return 0;
    }
    (void)rm_mutex_lock(&sp->lock);
    memcpy(sp->block + SP_OFF_MARK_TS, ts, RM_SYSPARAM_MARK_TS_SIZE);
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
    return 0;
}

const uint8_t *rm_sysparam_get_mark_timestamp(rm_sysparam_t *sp,
                                              uint8_t out[21])
{
    uint8_t def[RM_SYSPARAM_MARK_TS_SIZE];

    if (sp == NULL || out == NULL) {
        return NULL;
    }
    if (rm_get_be32(sp->block + SP_OFF_MARK_TS) !=
            RM_SYSPARAM_MARK_TS_MAGIC &&
        sp->block[SP_OFF_MARK_TS + 4u] != 1u) {
        memset(def, 0, sizeof(def));
        rm_put_be32(def, RM_SYSPARAM_MARK_TS_MAGIC);
        rm_put_be32(def + 4u, RM_SYSPARAM_MARK_TS_DEFAULT_FLAGS);
        (void)rm_sysparam_set_mark_timestamp(sp, def);
        (void)rm_sysparam_save(sp);
    }
    (void)rm_mutex_lock(&sp->lock);
    memcpy(out, sp->block + SP_OFF_MARK_TS, RM_SYSPARAM_MARK_TS_SIZE);
    (void)rm_mutex_unlock(&sp->lock);
    return out;
}

uint32_t rm_sysparam_get_ntp_ip(rm_sysparam_t *sp)
{
    uint32_t value;

    if (sp == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sp->lock);
    value = rm_get_be32(sp->block + SP_OFF_NTP_IP);
    (void)rm_mutex_unlock(&sp->lock);
    return value;
}

void rm_sysparam_set_ntp_ip(rm_sysparam_t *sp, uint32_t ntp_ip)
{
    if (sp == NULL || rm_get_be32(sp->block + SP_OFF_NTP_IP) == ntp_ip) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    rm_put_be32(sp->block + SP_OFF_NTP_IP, ntp_ip);
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
    (void)rm_sysparam_save(sp);
}

uint8_t rm_sysparam_get_coredump_enable(rm_sysparam_t *sp)
{
    uint8_t value;

    if (sp == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sp->lock);
    value = sp->block[SP_OFF_COREDUMP];
    (void)rm_mutex_unlock(&sp->lock);
    return value;
}

void rm_sysparam_set_coredump_enable(rm_sysparam_t *sp, uint8_t enable)
{
    if (sp == NULL || sp->block[SP_OFF_COREDUMP] == enable) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    sp->block[SP_OFF_COREDUMP] = enable;
    sp->dirty = 1u;
    (void)rm_mutex_unlock(&sp->lock);
    (void)rm_sysparam_save(sp);
}

uint8_t rm_sysparam_factory_pending(rm_sysparam_t *sp)
{
    uint8_t value;

    if (sp == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&sp->lock);
    value = sp->factory_pending;
    (void)rm_mutex_unlock(&sp->lock);
    return value;
}

void rm_sysparam_set_factory_pending(rm_sysparam_t *sp, uint8_t pending)
{
    if (sp == NULL) {
        return;
    }
    (void)rm_mutex_lock(&sp->lock);
    sp->factory_pending = pending;
    /*
     * Golden robot_cfg_tab_commit() persists the committed marker word
     * (0x7e5) regardless of the in-RAM state: 2 means "committed in this
     * session", 0 means "committed on a previous boot".  sysparam_init()
     * also rewrites the same marker when it first sees a pending record.
     */
    (void)sp_write_factory(sp, RM_SYSPARAM_FACTORY_MAGIC);
    (void)rm_mutex_unlock(&sp->lock);
}

void rm_sysparam_show(rm_sysparam_t *sp)
{
    RM_UNUSED(sp);
}

/* ------------------------------------------------------------------ */
/* String / module lookup tables                                       */
/* ------------------------------------------------------------------ */

const char *rm_robot_type_str(uint8_t robot_type)
{
    switch (robot_type) {
    case 1:
        return "Standard";
    case 2:
        return "Hero";
    case 3:
        return "Engineer";
    case 4:
        return "Sentry";
    case 5:
        return "Aerial";
    case 6:
        return "DartLaunch";
    case 7:
        return "Radar";
    case 8:
        return "Outpost";
    case 0x41:
        return "EquipX";
    case 0x42:
        return "EquipY";
    case 0x43:
        return "EquipZ";
    case 0x80:
        return "Base";
    default:
        return "Invalid";
    }
}

static const char *const k_red_names[34] = {
    "Red 1",   "Red 2",   "Red 3",   "Red 4",   "Red 5",   "Red 6",
    "Red 7",   "Red 8",   "Red 9",   "Red 10",  "Red 11",  "Red 12",
    "Red 13",  "Red 14",  "Red 15",  "Red 16",  "Red 17",  "Blue 1",
    "Blue 2",  "Blue 3",  "Blue 4",  "Blue 5",  "Blue 6",  "Blue 7",
    "Blue 8",  "Blue 9",  "Blue 10", "Blue 11", "Blue 12", "Blue 13",
    "Blue 14", "Blue 15", "Blue 16", "Blue 16"
};

static const char *const k_neutral_names[10] = {
    "Neutral 1", "Neutral 2", "Neutral 3", "Neutral 4", "Neutral 5",
    "Neutral 6", "Neutral 7", "Neutral 8", "Neutral 9", "Neutral 10"
};

const char *rm_robot_name_str(uint8_t robot_id)
{
    uint32_t id = robot_id;

    if (id < 0xc9u) {
        if (id > 100u) {
            id = (id - 0x53u) & 0xffu;
        }
        if (id == 0u || id > 0x22u) {
            return "Invalid";
        }
        return k_red_names[id - 1u];
    }
    id = (id + 0x38u) & 0xffu;
    if (id == 0u || id > 10u) {
        return "Invalid";
    }
    return k_neutral_names[id - 1u];
}

const char *rm_robot_name_str_dynamic(uint8_t robot_id, char *buf,
                                      size_t cap)
{
    uint32_t id = robot_id;

    if (buf == NULL || cap == 0u) {
        return "Invalid";
    }
    if (id < 0x65u) {
        (void)snprintf(buf, cap, "Red %u", (unsigned)id);
    } else {
        (void)snprintf(buf, cap, "Blue %u", (unsigned)(id - 100u));
    }
    return buf;
}

static const char *const k_module_names[0x21] = {
    "LightInd", "Armor0",  "Armor1",  "Armor2",  "Armor3",  "Armor4",
    "Armor5",   "Armor6",  "Armor7",  "Armor8",  "Armor9",  "SpeedMon0",
    "SpeedMon1","SpeedMon2","RFID",   "Camera",  "Locator", "PowerMgr",
    "CapMgr",   "ExtA0",   "ExtA1",   "ExtA2",   "ExtA3",   "ExtA4",
    "ExtA5",    "ExtA6",   "ExtB0",   "ExtB1",   "ExtB2",   "ExtC0",
    "ExtC1",    "ExtC1",   "Server"
};

const char *rm_module_name_str(uint32_t module_index)
{
    if (module_index < RM_ARRAY_SIZE(k_module_names)) {
        return k_module_names[module_index];
    }
    return "Invalid";
}

int rm_transform_idx_to_module_type(const uint8_t module_info[2])
{
    uint8_t type;
    uint8_t sub;

    if (module_info == NULL) {
        return -1;
    }
    type = module_info[0];
    sub = (uint8_t)(module_info[1] & 0x1fu);
    switch (type) {
    case RM_WIRE_MOD_LOCATOR:
        return sub == 0u ? (int)RM_MODULE_LOCATOR_IDX : -1;
    case RM_WIRE_MOD_RFID:
        return sub == 0u ? (int)RM_MODULE_RFID_IDX : -1;
    case RM_WIRE_MOD_ARMOR:
        return sub < 10u ? (int)sub + 1 : -1;
    case RM_WIRE_MOD_SPEEDMON:
        return sub < 3u ? (int)sub + (int)RM_MODULE_SPEEDMON_FIRST : -1;
    case RM_WIRE_MOD_LIGHT_IND:
        return sub == 0u ? (int)RM_MODULE_LIGHT_IDX : -1;
    case RM_WIRE_MOD_CAMERA:
        return sub == 0u ? (int)RM_MODULE_CAMERA_IDX : -1;
    case RM_WIRE_MOD_EXT_A:
        return sub < 7u ? (int)sub + (int)RM_MODULE_EXT_A_FIRST : -1;
    case RM_WIRE_MOD_EXT_B:
        return sub < 3u ? (int)sub + (int)RM_MODULE_EXT_B_FIRST : -1;
    case RM_WIRE_MOD_EXT_C:
        return sub < 3u ? (int)sub + (int)RM_MODULE_EXT_C_FIRST : -1;
    case RM_WIRE_MOD_POWERMGR:
        return sub == 0u ? (int)RM_MODULE_POWERMGR_IDX : -1;
    case RM_WIRE_MOD_CAPMGR:
        return sub == 0u ? (int)RM_MODULE_CAPMGR_IDX : -1;
    case RM_WIRE_MOD_SERVER:
        return sub == 0u ? (int)RM_MODULE_SERVER_IDX : -1;
    default:
        return -1;
    }
}

void rm_update_random_ip_addr(rm_hal_t *hal, uint8_t robot_id,
                              uint8_t addr[4])
{
    uint8_t last;
    uint8_t random_byte = 0u;
    int have_random = 0;

    if (addr == NULL) {
        return;
    }
    robot_id &= 0xffu;
    if ((uint8_t)(robot_id - 1u) < 200u) {
        if (robot_id > 11u) {
            last = 0u;
            if (robot_id < 0x70u) {
                last = (uint8_t)((int8_t)((int)robot_id - 100) * 5 + 70);
            }
        } else {
            last = (uint8_t)((int8_t)robot_id << 2);
        }
        last = (uint8_t)((int8_t)robot_id + (int8_t)last + 15);
    } else {
        last = (uint8_t)(1 + 4 + 15);
    }
    if (hal != NULL &&
        rm_hal_random_bytes(hal, &random_byte, 1u) == RM_OK) {
        have_random = 1;
    }
    if (!have_random) {
        random_byte = (uint8_t)(rand() & 0xff);
    }
    addr[3] = (uint8_t)(last + random_byte % 5u);
}
