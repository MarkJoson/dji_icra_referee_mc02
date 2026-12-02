/*
 * RM MC02 v2 - high-level ATSHA204A service and protocol handlers.
 */
#include "rm/security/atsha_service.h"

#include <stdlib.h>
#include <string.h>

#include "rm/crypto/sha256.h"
#include "rm/osal/osal.h"
#include "rm/security/atcah.h"

#define RM_ATSHA_ZONE_SIZE 0x100u
#define RM_ATSHA_SLOT_SIZE 0x20u
#define RM_ATSHA_SERIAL_BUF 13u

/* Golden .data key blobs (0x00489d50 .. 0x00489dcf). */
const uint8_t rm_atsha_key_zone0[32] = {
    0x39u, 0x9du, 0x56u, 0x5du, 0x04u, 0xa5u, 0x13u, 0x5du,
    0xbcu, 0xe3u, 0x41u, 0x23u, 0xb3u, 0xb4u, 0x20u, 0x2eu,
    0xbeu, 0x2au, 0xccu, 0x1du, 0xfdu, 0xf4u, 0xcfu, 0xd2u,
    0x72u, 0xf9u, 0xb0u, 0x88u, 0xa9u, 0xb9u, 0x7du, 0x50u
};
const uint8_t rm_atsha_key_zone1[32] = {
    0xc2u, 0xe9u, 0x9fu, 0xd9u, 0xb2u, 0xbfu, 0x14u, 0xebu,
    0xcau, 0x04u, 0xf9u, 0xa9u, 0x8eu, 0xe4u, 0x85u, 0xe5u,
    0x70u, 0xfbu, 0x56u, 0x59u, 0x61u, 0x5fu, 0xb9u, 0x44u,
    0x1bu, 0x36u, 0xdau, 0x24u, 0x9cu, 0x45u, 0x0cu, 0xdau
};
const uint8_t rm_atsha_key_zone2[32] = {
    0x98u, 0x95u, 0xd8u, 0xb3u, 0x8fu, 0x11u, 0xb8u, 0x6au,
    0x80u, 0xcfu, 0xf4u, 0xcdu, 0x56u, 0x0cu, 0x88u, 0x05u,
    0x0bu, 0x04u, 0x2bu, 0xf9u, 0xa5u, 0x01u, 0xe9u, 0x3du,
    0x9fu, 0x18u, 0x6du, 0x4au, 0xebu, 0xc0u, 0xedu, 0x79u
};
const uint8_t rm_atsha_key_zone3[32] = {
    0xeeu, 0xc7u, 0xbeu, 0x28u, 0xb2u, 0x93u, 0x1cu, 0x0du,
    0xfeu, 0xbeu, 0x5au, 0x1bu, 0xbeu, 0x7au, 0x58u, 0x2du,
    0x5eu, 0x41u, 0x3cu, 0x57u, 0xd3u, 0x77u, 0x7cu, 0x8fu,
    0x76u, 0x9eu, 0xc2u, 0x5eu, 0x18u, 0x15u, 0x76u, 0x5bu
};

/* Golden config zone image (g_atsha_config_zone_buf, .data 0x00489fd0). */
static const uint8_t k_default_config[RM_ATCAB_CONFIG_SIZE] = {
    0x01u, 0x23u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    0x00u, 0x00u, 0x00u, 0x00u, 0xeeu, 0x55u, 0x00u, 0x00u,
    0xc8u, 0x00u, 0x55u, 0x00u, 0x80u, 0xe0u, 0xc0u, 0x40u,
    0xc0u, 0x40u, 0xc0u, 0x40u, 0x84u, 0xe4u, 0xc4u, 0x44u,
    0xc4u, 0x44u, 0xc4u, 0x44u, 0x88u, 0xe8u, 0xc8u, 0x48u,
    0xc8u, 0x48u, 0xc8u, 0x48u, 0x8cu, 0xecu, 0xccu, 0x4cu,
    0xccu, 0x4cu, 0xccu, 0x4cu, 0xffu, 0x00u, 0xffu, 0x00u,
    0xffu, 0x00u, 0xffu, 0x00u, 0xffu, 0x00u, 0xffu, 0x00u,
    0xffu, 0x00u, 0xffu, 0x00u, 0xffu, 0xffu, 0xffu, 0xffu,
    0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu, 0xffu,
    0xffu, 0xffu, 0xffu, 0xffu, 0x00u, 0x00u, 0x00u, 0x00u
};

struct rm_atsha_svc {
    rm_proto_engine_t *engine;
    rm_hal_t *hal;
    rm_atcab_t atcab;
    int started;
    rm_mutex_t lock; /* serializes chip access + OLED bus arbitration */
    rm_atsha_oled_pause_cb_t oled_pause;
    void *oled_pause_user;
    uint8_t config[RM_ATCAB_CONFIG_SIZE];
    uint8_t data_zone[2][RM_ATSHA_ZONE_SIZE];
};

/* Both helpers are called with svc->lock held. */
static void svc_oled_pause(rm_atsha_svc_t *svc)
{
    if (svc->oled_pause != NULL) {
        svc->oled_pause(svc->oled_pause_user, 1);
    }
}

static void svc_oled_resume(rm_atsha_svc_t *svc)
{
    if (svc->oled_pause != NULL) {
        svc->oled_pause(svc->oled_pause_user, 0);
    }
}

/* ------------------------------------------------------------------ */
/* Reply helper (protocol_send_v0 + sendcfg from the request header)   */
/* ------------------------------------------------------------------ */

static void svc_reply(rm_atsha_svc_t *svc, const uint8_t *req, uint16_t cmd,
                      const void *data, size_t len)
{
    rm_proto_sendcfg_t cfg;

    if (svc == NULL || svc->engine == NULL || req == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.version = RM_PROTO_VERSION_V0;
    cfg.receiver_robot_type = req[8];
    cfg.receiver_module_type = (uint8_t)(req[9] >> 5);
    cfg.receiver_module_attr = (uint8_t)(req[9] & 0x1fu);
    cfg.retry = 1u;
    cfg.period_ms = 0u;
    (void)rm_proto_send_v0(svc->engine, &cfg, cmd, data, len);
}

/* ------------------------------------------------------------------ */
/* Zone helpers                                                        */
/* ------------------------------------------------------------------ */

int rm_atsha_data_zone_is_locked(rm_atsha_svc_t *svc)
{
    int locked = 0;

    if (svc == NULL) {
        return 0;
    }
    if (rm_atcab_is_locked(&svc->atcab, 1u, &locked) != RM_ATCA_SUCCESS) {
        return 0;
    }
    return locked;
}

static int zone_locked(rm_atsha_svc_t *svc, uint8_t zone, int *locked_out)
{
    if (rm_atcab_is_locked(&svc->atcab, zone, locked_out) != RM_ATCA_SUCCESS) {
        return -1;
    }
    return 0;
}

int rm_atsha_lock_config_zone(rm_atsha_svc_t *svc)
{
    int locked = 0;
    int status;

    if (svc == NULL) {
        return 2;
    }
    status = zone_locked(svc, 0u, &locked);
    if (status != 0) {
        return 2;
    }
    if (locked) {
        return 1;
    }
    status = rm_atcab_lock_config_zone(&svc->atcab);
    return status == RM_ATCA_SUCCESS ? 0 : 2;
}

int rm_atsha_lock_data_zone(rm_atsha_svc_t *svc)
{
    int config_locked = 0;
    int data_locked = 0;
    int status;

    if (svc == NULL) {
        return 3;
    }
    if (zone_locked(svc, 0u, &config_locked) != 0 ||
        zone_locked(svc, 1u, &data_locked) != 0) {
        return 3;
    }
    if (!config_locked) {
        return 1;
    }
    if (data_locked) {
        return 2;
    }
    status = rm_atcab_lock_data_zone(&svc->atcab);
    return status == RM_ATCA_SUCCESS ? 0 : 3;
}

/* atsha204a_write_slot(): 0 ok, 1 config unlocked, 2 data locked, 3 error. */
static int svc_write_slot(rm_atsha_svc_t *svc, uint16_t slot,
                          const uint8_t *data)
{
    int config_locked = 0;
    int data_locked = 0;
    int status;

    if (zone_locked(svc, 0u, &config_locked) != 0 ||
        zone_locked(svc, 1u, &data_locked) != 0) {
        return 3;
    }
    if (!config_locked) {
        return 1;
    }
    if (data_locked) {
        return 2;
    }
    status = rm_atcab_write_zone(&svc->atcab, 2u, slot, 0u, 0u, data,
                                 RM_ATSHA_SLOT_SIZE);
    return status == RM_ATCA_SUCCESS ? 0 : 3;
}

static int svc_read_enc_data(rm_atsha_svc_t *svc, uint16_t slot,
                             uint8_t *data, uint8_t block,
                             const uint8_t *key)
{
    if (!rm_atsha_data_zone_is_locked(svc)) {
        return -1;
    }
    return rm_atcab_read_encrypted(&svc->atcab, slot, data, block, key) ==
                   RM_ATCA_SUCCESS
               ? 0
               : -1;
}

/* ------------------------------------------------------------------ */
/* Protocol handlers                                                   */
/* ------------------------------------------------------------------ */

static void handle_get_config(rm_atsha_svc_t *svc, const uint8_t *req,
                              size_t len)
{
    uint8_t payload[RM_ATSHA_SLOT_SIZE];

    (void)len;
    (void)rm_atcab_read_config_zone(&svc->atcab, svc->config);
    memcpy(payload, svc->config, sizeof(payload));
    svc_reply(svc, req, RM_CMD_ATSHA_GET_CONFIG, payload, sizeof(payload));
}

static void handle_set_config(rm_atsha_svc_t *svc, const uint8_t *req,
                              size_t len)
{
    uint8_t result = 2u;
    int locked = 0;

    (void)len;
    memcpy(svc->config + 0x14, req + RM_PROTO_V1_HEADER_LEN, 32u);
    if (zone_locked(svc, 0u, &locked) == 0) {
        result = 1u;
        if (!locked) {
            result = rm_atcab_write_config_zone(&svc->atcab, svc->config) ==
                             RM_ATCA_SUCCESS
                         ? 0u
                         : 2u;
        }
    }
    svc_reply(svc, req, RM_CMD_ATSHA_SET_CONFIG, &result, 1u);
}

static void handle_get_data(rm_atsha_svc_t *svc, const uint8_t *req,
                            size_t len)
{
    uint8_t reply[1u + RM_ATSHA_ZONE_SIZE];
    uint8_t zone_sel;
    uint8_t *zone;
    unsigned slot;

    (void)len;
    zone_sel = req[RM_PROTO_V1_HEADER_LEN];
    zone = svc->data_zone[zone_sel == 1u ? 1 : 0];
    memset(zone, 0, RM_ATSHA_ZONE_SIZE);
    if (zone_sel == 0u) {
        for (slot = 0u; slot < 8u; slot++) {
            const uint8_t *key = slot < 4u ? rm_atsha_key_zone0
                                           : rm_atsha_key_zone1;
            uint8_t block = (uint8_t)(slot < 4u ? 0u : 4u);

            (void)svc_read_enc_data(svc, (uint16_t)slot,
                                    zone + (slot - 0u) * RM_ATSHA_SLOT_SIZE,
                                    block, key);
        }
    } else if (zone_sel == 1u) {
        for (slot = 8u; slot < 16u; slot++) {
            const uint8_t *key = slot < 12u ? rm_atsha_key_zone2
                                            : rm_atsha_key_zone3;
            uint8_t block = (uint8_t)(slot < 12u ? 8u : 12u);

            (void)svc_read_enc_data(svc, (uint16_t)slot,
                                    zone + (slot - 8u) * RM_ATSHA_SLOT_SIZE,
                                    block, key);
        }
    }
    reply[0] = zone_sel;
    memcpy(reply + 1, zone, RM_ATSHA_ZONE_SIZE);
    svc_reply(svc, req, RM_CMD_ATSHA_GET_DATA, reply, sizeof(reply));
}

static void handle_set_data(rm_atsha_svc_t *svc, const uint8_t *req,
                            size_t len)
{
    uint8_t result = 0u;
    uint8_t zone_sel;
    uint8_t *zone;
    unsigned slot;
    unsigned first;

    (void)len;
    zone_sel = req[RM_PROTO_V1_HEADER_LEN];
    if (zone_sel != 0u && zone_sel != 1u) {
        result = 1u;
        svc_reply(svc, req, RM_CMD_ATSHA_SET_DATA, &result, 1u);
        return;
    }
    zone = svc->data_zone[zone_sel == 1u ? 1 : 0];
    memcpy(zone, req + RM_PROTO_V1_HEADER_LEN + 1u, RM_ATSHA_ZONE_SIZE);
    first = zone_sel == 0u ? 0u : 8u;
    for (slot = first; slot < first + 8u; slot++) {
        result = (uint8_t)svc_write_slot(
            svc, (uint16_t)slot,
            zone + (slot - first) * RM_ATSHA_SLOT_SIZE);
        if (result != 0u) {
            break;
        }
    }
    svc_reply(svc, req, RM_CMD_ATSHA_SET_DATA, &result, 1u);
}

static void handle_lock_config(rm_atsha_svc_t *svc, const uint8_t *req,
                               size_t len)
{
    uint8_t result = (uint8_t)rm_atsha_lock_config_zone(svc);

    (void)len;
    svc_reply(svc, req, RM_CMD_ATSHA_LOCK_CONFIG, &result, 1u);
}

static void handle_lock_data(rm_atsha_svc_t *svc, const uint8_t *req,
                             size_t len)
{
    uint8_t result = (uint8_t)rm_atsha_lock_data_zone(svc);

    (void)len;
    svc_reply(svc, req, RM_CMD_ATSHA_LOCK_DATA, &result, 1u);
}

static int svc_watchdog_locked(rm_atsha_svc_t *svc);

static void handle_check(rm_atsha_svc_t *svc, const uint8_t *req, size_t len)
{
    uint8_t result = svc_watchdog_locked(svc) == 0 ? 0u : 1u;

    (void)len;
    svc_reply(svc, req, RM_CMD_ATSHA_CHECK, &result, 1u);
}

static int atsha_topic_owned(uint32_t topic)
{
    switch (topic) {
    case RM_CMD_ATSHA_GET_CONFIG:
    case RM_CMD_ATSHA_SET_CONFIG:
    case RM_CMD_ATSHA_GET_DATA:
    case RM_CMD_ATSHA_SET_DATA:
    case RM_CMD_ATSHA_LOCK_CONFIG:
    case RM_CMD_ATSHA_LOCK_DATA:
    case RM_CMD_ATSHA_CHECK:
        return 1;
    default:
        return 0;
    }
}

/* Single dispatch path; svc->lock is not held by the caller. */
static void svc_event_cb(rm_event_inbox_t *inbox, uint32_t topic,
                         const void *payload, size_t len, void *user)
{
    rm_atsha_svc_t *svc = (rm_atsha_svc_t *)user;
    const uint8_t *req = (const uint8_t *)payload;

    (void)inbox;
    if (svc == NULL || req == NULL || !atsha_topic_owned(topic)) {
        return;
    }
    (void)rm_mutex_lock(&svc->lock);
    svc_oled_pause(svc);
    switch (topic) {
    case RM_CMD_ATSHA_GET_CONFIG:
        handle_get_config(svc, req, len);
        break;
    case RM_CMD_ATSHA_SET_CONFIG:
        handle_set_config(svc, req, len);
        break;
    case RM_CMD_ATSHA_GET_DATA:
        handle_get_data(svc, req, len);
        break;
    case RM_CMD_ATSHA_SET_DATA:
        handle_set_data(svc, req, len);
        break;
    case RM_CMD_ATSHA_LOCK_CONFIG:
        handle_lock_config(svc, req, len);
        break;
    case RM_CMD_ATSHA_LOCK_DATA:
        handle_lock_data(svc, req, len);
        break;
    case RM_CMD_ATSHA_CHECK:
        handle_check(svc, req, len);
        break;
    default:
        break;
    }
    svc_oled_resume(svc);
    (void)rm_mutex_unlock(&svc->lock);
}

/* ------------------------------------------------------------------ */
/* Watchdog                                                            */
/* ------------------------------------------------------------------ */

/* Caller holds svc->lock and has paused the OLED bus. */
static int svc_watchdog_locked(rm_atsha_svc_t *svc)
{
    uint8_t seed[32];
    uint8_t mac[32];
    uint8_t challenge[RM_ATSHA_SERIAL_BUF];
    uint8_t serial[RM_ATSHA_SERIAL_BUF];
    uint8_t nonce_in[RM_ATCA_NUMIN_SIZE];
    uint8_t rand_out[32];
    rm_atcah_tempkey_t tempkey;
    rm_atcah_nonce_params_t nonce;
    rm_atcah_check_mac_params_t check;
    int status;

    if (svc == NULL) {
        return -1;
    }
    if (!rm_atsha_data_zone_is_locked(svc)) {
        return -1;
    }

    memset(seed, 0x55, sizeof(seed));
    status = rm_atcab_mac(&svc->atcab, 0u, 0u, seed, mac);
    if (status != RM_ATCA_SUCCESS) {
        return -1;
    }

    memset(challenge, 0, sizeof(challenge));
    challenge[0] = 0x08u;
    status = rm_atcab_checkmac(&svc->atcab, 0u, 0u, seed, mac, challenge);
    if (status != RM_ATCA_SUCCESS) {
        return -1;
    }

    memset(serial, 0, sizeof(serial));
    status = rm_atcab_read_serial_number(&svc->atcab, serial);
    if (status != RM_ATCA_SUCCESS) {
        return -1;
    }

    memset(nonce_in, 0, sizeof(nonce_in));
    memset(rand_out, 0, sizeof(rand_out));
    status = rm_atcab_nonce_rand(&svc->atcab, nonce_in, rand_out);
    if (status != RM_ATCA_SUCCESS) {
        return -1;
    }
    memset(&tempkey, 0, sizeof(tempkey));
    memset(&nonce, 0, sizeof(nonce));
    nonce.mode = 0u;
    nonce.nonce_in = nonce_in;
    nonce.rand_out = rand_out;
    nonce.tempkey = &tempkey;
    status = rm_atcah_nonce(&nonce);
    if (status != RM_ATCA_SUCCESS) {
        return -1;
    }

    {
        unsigned i;

        for (i = 0; i < sizeof(challenge); i++) {
            challenge[i] = (uint8_t)(i - 0x10u);
        }
    }
    /*
     * Golden 0x42f214/0x42f234: parameter +4 (num_in) is the chip serial
     * and parameter +0x10 (other_data) is the 13-byte challenge.  The chip
     * knows its own serial, so the wire "other data" field carries the
     * challenge; swapping these roles makes the MAC mismatch.
     */
    memset(&check, 0, sizeof(check));
    check.mode = 1u;
    check.key_id = 0u;
    check.num_in = serial;
    check.mac_out = mac;
    check.other_data = challenge;
    check.key = rm_atsha_key_zone0;
    check.tempkey = &tempkey;
    status = rm_atcah_check_mac(&check);
    if (status != RM_ATCA_SUCCESS) {
        return -1;
    }
    status = rm_atcab_checkmac(&svc->atcab, 1u, 0u, NULL, mac, challenge);
    if (status != RM_ATCA_SUCCESS) {
        return -1;
    }
    (void)rm_atcab_release(&svc->atcab);
    return 0;
}

int rm_atsha_watchdog(rm_atsha_svc_t *svc)
{
    int status;

    if (svc == NULL) {
        return -1;
    }
    (void)rm_mutex_lock(&svc->lock);
    svc_oled_pause(svc);
    status = svc_watchdog_locked(svc);
    svc_oled_resume(svc);
    (void)rm_mutex_unlock(&svc->lock);
    return status;
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_atsha_svc_t *rm_atsha_svc_create(rm_proto_engine_t *engine, rm_hal_t *hal)
{
    rm_atsha_svc_t *svc;

    if (engine == NULL || hal == NULL) {
        return NULL;
    }
    svc = (rm_atsha_svc_t *)calloc(1u, sizeof(*svc));
    if (svc == NULL) {
        return NULL;
    }
    if (rm_mutex_init(&svc->lock) != RM_OK) {
        free(svc);
        return NULL;
    }
    svc->engine = engine;
    svc->hal = hal;
    memcpy(svc->config, k_default_config, sizeof(svc->config));
    return svc;
}

void rm_atsha_svc_set_oled_pause(rm_atsha_svc_t *svc,
                                 rm_atsha_oled_pause_cb_t cb, void *user)
{
    if (svc == NULL) {
        return;
    }
    (void)rm_mutex_lock(&svc->lock);
    svc->oled_pause = cb;
    svc->oled_pause_user = user;
    (void)rm_mutex_unlock(&svc->lock);
}

void rm_atsha_svc_destroy(rm_atsha_svc_t *svc)
{
    if (svc == NULL) {
        return;
    }
    rm_atsha_svc_stop(svc);
    (void)rm_mutex_destroy(&svc->lock);
    free(svc);
}

rm_err_t rm_atsha_svc_start(rm_atsha_svc_t *svc)
{
    if (svc == NULL || svc->engine == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&svc->lock);
    if (svc->started) {
        (void)rm_mutex_unlock(&svc->lock);
        return RM_ERR_STATE;
    }
    if (rm_atcab_open(&svc->atcab, svc->hal) != RM_ATCA_SUCCESS) {
        (void)rm_mutex_unlock(&svc->lock);
        return RM_ERR_IO;
    }
    svc->started = 1;
    (void)rm_mutex_unlock(&svc->lock);
    return RM_OK;
}

void rm_atsha_svc_stop(rm_atsha_svc_t *svc)
{
    if (svc == NULL) {
        return;
    }
    (void)rm_mutex_lock(&svc->lock);
    if (!svc->started) {
        (void)rm_mutex_unlock(&svc->lock);
        return;
    }
    rm_atcab_close(&svc->atcab);
    svc->started = 0;
    (void)rm_mutex_unlock(&svc->lock);
}

size_t rm_atsha_svc_poll(rm_atsha_svc_t *svc, uint32_t timeout_ms)
{
    (void)svc;
    (void)timeout_ms;
    return 0u;
}

rm_err_t rm_atsha_svc_dispatch(rm_atsha_svc_t *svc, uint32_t topic,
                               const void *frame, size_t len)
{
    int started;

    if (svc == NULL || frame == NULL || !atsha_topic_owned(topic)) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&svc->lock);
    started = svc->started;
    (void)rm_mutex_unlock(&svc->lock);
    if (!started) {
        return RM_ERR_STATE;
    }
    svc_event_cb(NULL, topic, frame, len, svc);
    return RM_OK;
}

const uint8_t *rm_atsha_svc_config_image(rm_atsha_svc_t *svc,
                                         size_t *len_out)
{
    if (svc == NULL) {
        return NULL;
    }
    if (len_out != NULL) {
        *len_out = sizeof(svc->config);
    }
    return svc->config;
}

const uint8_t *rm_atsha_svc_data_zone(rm_atsha_svc_t *svc, int zone_index)
{
    if (svc == NULL || zone_index < 0 || zone_index > 1) {
        return NULL;
    }
    return svc->data_zone[zone_index];
}
