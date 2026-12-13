/*
 * RM MC02 v2 - in-memory mock HAL for host unit/integration tests.
 *
 * Every device surface is emulated with deterministic in-memory state.
 * The ATSHA responder produces real CryptoAuth packets including the
 * CRC-16 (poly 0x8005) trailer.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/crypto/sha256.h"
#include "rm/security/atcah.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"

#define MOCK_STREAM_BUF 8192u
#define MOCK_UDP_BUF 4096u
#define MOCK_IPC_BUF 4096u
#define MOCK_IR_DEPTH RM_CFG_IR_QUEUE_DEPTH
#define MOCK_ENV_KEYS 16u
#define MOCK_ENV_KEY_LEN 32u
#define MOCK_ENV_VALUE_LEN 64u
#define MOCK_WIFI_EVENTS 8u
#define MOCK_WIFI_EVENT_LEN 128u
#define MOCK_WIFI_SCAN_LEN 1024u
#define MOCK_WIFI_TEXT_LEN 64u

typedef struct rm_mock_state {
    uint8_t serial_to_host[2][MOCK_STREAM_BUF];
    size_t serial_to_host_len[2];
    uint8_t serial_from_host[2][MOCK_STREAM_BUF];
    size_t serial_from_host_len[2];

    uint8_t udp_rx[4][MOCK_UDP_BUF];
    size_t udp_rx_len[4];
    uint8_t udp_sent[4][MOCK_UDP_BUF];
    size_t udp_sent_len[4];

    uint8_t ipc_server_rx[MOCK_IPC_BUF];
    size_t ipc_server_rx_len;
    uint8_t ipc_client_rx[MOCK_IPC_BUF];
    size_t ipc_client_rx_len;
    int ipc_opened;

    uint8_t oled_fb[RM_CFG_OLED_FRAME_SIZE];
    uint32_t oled_ioctls;
    int oled_opens;
    int oled_cs;
    int oled_initialized;
    int oled_logo;
    int oled_opened;

    uint8_t atsha_serial[32];
    size_t atsha_serial_len;
    uint8_t atsha_cmd[128];
    size_t atsha_cmd_len;
    uint8_t atsha_rsp[128];
    size_t atsha_rsp_len;
    uint8_t atsha_opcode;
    int atsha_fail;
    uint32_t atsha_wake_count;
    uint32_t atsha_counter;
    uint8_t atsha_config[0x58];
    uint8_t atsha_data[16][32];
    uint8_t atsha_tempkey[32];
    int atsha_tempkey_valid;
    int atsha_sha_active;
    uint8_t atsha_sha_buf[640];
    size_t atsha_sha_len;
    int atsha_wake_pending;

    uint8_t ir_queue[MOCK_IR_DEPTH][RM_CFG_IR_RECORD_SIZE];
    size_t ir_count;
    int ir_running;

    uint8_t gpio_value[256];
    uint8_t gpio_exported[256];
    uint8_t gpio_direction[256];
    char gpio_edge[256][8];

    uint8_t wifi_ip[4];
    uint8_t wifi_mac[6];
    int wifi_mac_fail;
    char wifi_scan[MOCK_WIFI_SCAN_LEN];
    char wifi_ssid[MOCK_WIFI_TEXT_LEN];
    char wifi_psk[MOCK_WIFI_TEXT_LEN];
    int wifi_scan_ssid;
    int wifi_connected;
    char wifi_events[MOCK_WIFI_EVENTS][MOCK_WIFI_EVENT_LEN];
    size_t wifi_event_count;
    int wifi_event_open;

    char env_key[MOCK_ENV_KEYS][MOCK_ENV_KEY_LEN];
    char env_value[MOCK_ENV_KEYS][MOCK_ENV_VALUE_LEN];
    size_t env_count;

    char rootfs_version[16];

    int usb_pool_count;
    uint32_t usb_reset_count;
    rm_err_t usb_open_error;

    int country_set_fail;
    uint32_t country_switch_count;

    int ntp_running;
    int ntp_start_fail;
    uint32_t ntp_main;
    uint32_t ntp_backup;

    int coredump_enabled;
    uint32_t coredump_count;
    uint32_t coredump_size_mb;
    uint32_t coredump_test_count;

    uint32_t rand_state;
} rm_mock_state_t;

typedef struct rm_mock_ctx {
    rm_mutex_t mutex;
    rm_mock_state_t state;
} rm_mock_ctx_t;

struct rm_hal_serial {
    rm_mock_ctx_t *ctx;
    rm_serial_id_t id;
};

struct rm_hal_udp {
    rm_mock_ctx_t *ctx;
    rm_udp_role_t role;
};

struct rm_hal_ipc {
    rm_mock_ctx_t *ctx;
};

struct rm_hal_oled {
    rm_mock_ctx_t *ctx;
};

struct rm_hal_atsha {
    rm_mock_ctx_t *ctx;
};

struct rm_hal_ir {
    rm_mock_ctx_t *ctx;
};

static const uint8_t k_mock_ok_packet[4] = {
    RM_CFG_ATSHA_OK_B0, RM_CFG_ATSHA_OK_B1,
    RM_CFG_ATSHA_OK_B2, RM_CFG_ATSHA_OK_B3
};

/* Golden config zone image and key blobs (see atsha_service.c). */
static const uint8_t k_mock_atsha_config[0x58] = {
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

static const uint8_t k_mock_atsha_key[4][32] = {
    {0x39u, 0x9du, 0x56u, 0x5du, 0x04u, 0xa5u, 0x13u, 0x5du,
     0xbcu, 0xe3u, 0x41u, 0x23u, 0xb3u, 0xb4u, 0x20u, 0x2eu,
     0xbeu, 0x2au, 0xccu, 0x1du, 0xfdu, 0xf4u, 0xcfu, 0xd2u,
     0x72u, 0xf9u, 0xb0u, 0x88u, 0xa9u, 0xb9u, 0x7du, 0x50u},
    {0xc2u, 0xe9u, 0x9fu, 0xd9u, 0xb2u, 0xbfu, 0x14u, 0xebu,
     0xcau, 0x04u, 0xf9u, 0xa9u, 0x8eu, 0xe4u, 0x85u, 0xe5u,
     0x70u, 0xfbu, 0x56u, 0x59u, 0x61u, 0x5fu, 0xb9u, 0x44u,
     0x1bu, 0x36u, 0xdau, 0x24u, 0x9cu, 0x45u, 0x0cu, 0xdau},
    {0x98u, 0x95u, 0xd8u, 0xb3u, 0x8fu, 0x11u, 0xb8u, 0x6au,
     0x80u, 0xcfu, 0xf4u, 0xcdu, 0x56u, 0x0cu, 0x88u, 0x05u,
     0x0bu, 0x04u, 0x2bu, 0xf9u, 0xa5u, 0x01u, 0xe9u, 0x3du,
     0x9fu, 0x18u, 0x6du, 0x4au, 0xebu, 0xc0u, 0xedu, 0x79u},
    {0xeeu, 0xc7u, 0xbeu, 0x28u, 0xb2u, 0x93u, 0x1cu, 0x0du,
     0xfeu, 0xbeu, 0x5au, 0x1bu, 0xbeu, 0x7au, 0x58u, 0x2du,
     0x5eu, 0x41u, 0x3cu, 0x57u, 0xd3u, 0x77u, 0x7cu, 0x8fu,
     0x76u, 0x9eu, 0xc2u, 0x5eu, 0x18u, 0x15u, 0x76u, 0x5bu}
};

static const uint8_t k_mock_default_serial[9] = {
    0x01u, 0x23u, 0x45u, 0x67u, 0x89u,
    0xabu, 0xcdu, 0xefu, 0x01u
};

static rm_mock_ctx_t *mock_ctx_of(rm_hal_t *hal)
{
    return (rm_mock_ctx_t *)hal->ctx;
}

static void copy_string(char *dst, size_t cap, const char *src)
{
    size_t length;

    if (cap == 0u) {
        return;
    }
    length = strlen(src);
    if (length >= cap) {
        length = cap - 1u;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

static size_t buffer_append(uint8_t *buffer, size_t *used, size_t cap,
                            const void *data, size_t len)
{
    size_t space = cap - *used;
    size_t accepted = len < space ? len : space;

    if (accepted > 0u) {
        memcpy(buffer + *used, data, accepted);
        *used += accepted;
    }
    return accepted;
}

static size_t buffer_pop(uint8_t *buffer, size_t *used, void *out, size_t len)
{
    size_t available = *used;
    size_t taken = len < available ? len : available;

    if (taken > 0u) {
        memcpy(out, buffer, taken);
        memmove(buffer, buffer + taken, available - taken);
        *used -= taken;
    }
    return taken;
}

static void mock_state_defaults(rm_mock_state_t *s)
{
    unsigned i;

    memset(s, 0, sizeof(*s));
    for (i = 0; i < 256u; i++) {
        s->gpio_value[i] = 1u; /* released / high */
        copy_string(s->gpio_edge[i], sizeof(s->gpio_edge[i]), "none");
    }
    memcpy(s->atsha_serial, k_mock_default_serial,
           sizeof(k_mock_default_serial));
    s->atsha_serial_len = sizeof(k_mock_default_serial);
    memcpy(s->atsha_config, k_mock_atsha_config,
           sizeof(s->atsha_config));
    memcpy(s->atsha_config, k_mock_default_serial, 4u);
    memcpy(s->atsha_config + 8, k_mock_default_serial + 4, 5u);
    s->wifi_ip[0] = 192u;
    s->wifi_ip[1] = 168u;
    s->wifi_ip[2] = 1u;
    s->wifi_ip[3] = 10u;
    s->wifi_mac[0] = 0x02u;
    s->wifi_mac[5] = 0x01u;
    s->oled_cs = 1;
    s->rand_state = 0x12345678u;
    copy_string(s->rootfs_version, sizeof(s->rootfs_version), "V2.0.0");
}

static void mock_ctx_init(rm_mock_ctx_t *ctx)
{
    (void)rm_mutex_init(&ctx->mutex);
    mock_state_defaults(&ctx->state);
}

static void mock_lock(rm_mock_ctx_t *ctx)
{
    (void)rm_mutex_lock(&ctx->mutex);
}

static void mock_unlock(rm_mock_ctx_t *ctx)
{
    (void)rm_mutex_unlock(&ctx->mutex);
}

/* ------------------------------------------------------------------ */
/* Serial                                                              */
/* ------------------------------------------------------------------ */

static rm_err_t mock_serial_open(rm_hal_t *hal, rm_serial_id_t id,
                                 uint32_t baud, uint8_t data_bits,
                                 char parity, uint8_t stop_bits,
                                 rm_hal_serial_t **out)
{
    rm_hal_serial_t *serial;

    RM_UNUSED(baud);
    RM_UNUSED(data_bits);
    RM_UNUSED(parity);
    RM_UNUSED(stop_bits);
    if (hal == NULL || out == NULL || (unsigned)id > 1u) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    if (id == RM_SERIAL_USB) {
        rm_err_t error;

        mock_lock(mock_ctx_of(hal));
        error = mock_ctx_of(hal)->state.usb_open_error;
        mock_unlock(mock_ctx_of(hal));
        if (error != RM_OK) {
            return error;
        }
    }
    serial = (rm_hal_serial_t *)calloc(1u, sizeof(*serial));
    if (serial == NULL) {
        return RM_ERR_NOMEM;
    }
    serial->ctx = mock_ctx_of(hal);
    serial->id = id;
    *out = serial;
    return RM_OK;
}

static ssize_t mock_serial_read(rm_hal_serial_t *serial, void *buf, size_t len)
{
    size_t taken;

    if (serial == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    mock_lock(serial->ctx);
    taken = buffer_pop(serial->ctx->state.serial_to_host[
                           (unsigned)serial->id],
                       &serial->ctx->state.serial_to_host_len[
                           (unsigned)serial->id],
                       buf, len);
    mock_unlock(serial->ctx);
    return (ssize_t)taken;
}

static ssize_t mock_serial_write(rm_hal_serial_t *serial, const void *buf,
                                 size_t len)
{
    size_t accepted;

    if (serial == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    mock_lock(serial->ctx);
    accepted = buffer_append(serial->ctx->state.serial_from_host[
                                 (unsigned)serial->id],
                             &serial->ctx->state.serial_from_host_len[
                                 (unsigned)serial->id],
                             MOCK_STREAM_BUF, buf, len);
    mock_unlock(serial->ctx);
    return (ssize_t)accepted;
}

static int mock_serial_fd(rm_hal_serial_t *serial)
{
    (void)serial;
    return -1;
}

static rm_err_t mock_serial_close(rm_hal_serial_t *serial)
{
    if (serial == NULL) {
        return RM_ERR_PARAM;
    }
    free(serial);
    return RM_OK;
}

static rm_err_t mock_usb_pool_count(rm_hal_t *hal, int *count)
{
    if (hal == NULL || count == NULL) {
        return RM_ERR_PARAM;
    }
    *count = mock_ctx_of(hal)->state.usb_pool_count;
    return RM_OK;
}

static rm_err_t mock_usb_reset(rm_hal_t *hal)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_ctx_of(hal)->state.usb_reset_count++;
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* UDP / IPC / remote log                                              */
/* ------------------------------------------------------------------ */

static rm_err_t mock_udp_open(rm_hal_t *hal, rm_udp_role_t role,
                              rm_hal_udp_t **out)
{
    rm_hal_udp_t *udp;

    if (hal == NULL || out == NULL || (unsigned)role > 3u) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    udp = (rm_hal_udp_t *)calloc(1u, sizeof(*udp));
    if (udp == NULL) {
        return RM_ERR_NOMEM;
    }
    udp->ctx = mock_ctx_of(hal);
    udp->role = role;
    *out = udp;
    return RM_OK;
}

static ssize_t mock_udp_send(rm_hal_udp_t *udp, const void *buf, size_t len)
{
    size_t accepted;
    unsigned role;

    if (udp == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    role = (unsigned)udp->role;
    mock_lock(udp->ctx);
    accepted = buffer_append(udp->ctx->state.udp_sent[role],
                             &udp->ctx->state.udp_sent_len[role],
                             MOCK_UDP_BUF, buf, len);
    mock_unlock(udp->ctx);
    return (ssize_t)accepted;
}

static ssize_t mock_udp_recv(rm_hal_udp_t *udp, void *buf, size_t len)
{
    size_t taken;
    unsigned role;

    if (udp == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    role = (unsigned)udp->role;
    mock_lock(udp->ctx);
    taken = buffer_pop(udp->ctx->state.udp_rx[role],
                       &udp->ctx->state.udp_rx_len[role], buf, len);
    mock_unlock(udp->ctx);
    return (ssize_t)taken;
}

static int mock_udp_fd(rm_hal_udp_t *udp)
{
    (void)udp;
    return -1;
}

static rm_err_t mock_udp_close(rm_hal_udp_t *udp)
{
    if (udp == NULL) {
        return RM_ERR_PARAM;
    }
    free(udp);
    return RM_OK;
}

static rm_err_t mock_net_tune(rm_hal_t *hal)
{
    RM_UNUSED(hal);
    return RM_OK;
}

static rm_err_t mock_log_remote_send(rm_hal_t *hal, int binary,
                                     const void *data, size_t len)
{
    rm_mock_state_t *state;
    unsigned role = binary ? 3u : 2u;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    (void)buffer_append(state->udp_sent[role], &state->udp_sent_len[role],
                        MOCK_UDP_BUF, data, len);
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_ipc_open(rm_hal_t *hal, rm_hal_ipc_t **out)
{
    rm_hal_ipc_t *ipc;

    if (hal == NULL || out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    ipc = (rm_hal_ipc_t *)calloc(1u, sizeof(*ipc));
    if (ipc == NULL) {
        return RM_ERR_NOMEM;
    }
    ipc->ctx = mock_ctx_of(hal);
    mock_lock(ipc->ctx);
    ipc->ctx->state.ipc_opened = 1;
    mock_unlock(ipc->ctx);
    *out = ipc;
    return RM_OK;
}

static ssize_t mock_ipc_send(rm_hal_ipc_t *ipc, const void *buf, size_t len)
{
    size_t accepted;

    if (ipc == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    mock_lock(ipc->ctx);
    accepted = buffer_append(ipc->ctx->state.ipc_server_rx,
                             &ipc->ctx->state.ipc_server_rx_len,
                             MOCK_IPC_BUF, buf, len);
    mock_unlock(ipc->ctx);
    return (ssize_t)accepted;
}

static ssize_t mock_ipc_recv(rm_hal_ipc_t *ipc, void *buf, size_t len)
{
    size_t taken;

    if (ipc == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    mock_lock(ipc->ctx);
    taken = buffer_pop(ipc->ctx->state.ipc_client_rx,
                       &ipc->ctx->state.ipc_client_rx_len, buf, len);
    mock_unlock(ipc->ctx);
    return (ssize_t)taken;
}

static int mock_ipc_fd(rm_hal_ipc_t *ipc)
{
    (void)ipc;
    return -1;
}

static rm_err_t mock_ipc_close(rm_hal_ipc_t *ipc)
{
    if (ipc == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(ipc->ctx);
    ipc->ctx->state.ipc_opened = 0;
    mock_unlock(ipc->ctx);
    free(ipc);
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* OLED                                                                */
/* ------------------------------------------------------------------ */

static rm_err_t mock_oled_open(rm_hal_t *hal, rm_hal_oled_t **out)
{
    rm_hal_oled_t *oled;

    if (hal == NULL || out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    oled = (rm_hal_oled_t *)calloc(1u, sizeof(*oled));
    if (oled == NULL) {
        return RM_ERR_NOMEM;
    }
    oled->ctx = mock_ctx_of(hal);
    mock_lock(oled->ctx);
    oled->ctx->state.oled_opens++;
    oled->ctx->state.oled_opened = 1;
    mock_unlock(oled->ctx);
    *out = oled;
    return RM_OK;
}

static rm_err_t mock_oled_write_frame(
    rm_hal_oled_t *oled, const uint8_t frame[RM_CFG_OLED_FRAME_SIZE])
{
    if (oled == NULL || frame == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(oled->ctx);
    memcpy(oled->ctx->state.oled_fb, frame, RM_CFG_OLED_FRAME_SIZE);
    mock_unlock(oled->ctx);
    return RM_OK;
}

static rm_err_t mock_oled_read_frame(
    rm_hal_oled_t *oled, uint8_t frame[RM_CFG_OLED_FRAME_SIZE])
{
    if (oled == NULL || frame == NULL) {
        return RM_ERR_PARAM;
    }
    /* The kernel driver zeroes its framebuffer before copying it out. */
    mock_lock(oled->ctx);
    memset(oled->ctx->state.oled_fb, 0,
           RM_CFG_OLED_FRAME_SIZE);
    mock_unlock(oled->ctx);
    memset(frame, 0, RM_CFG_OLED_FRAME_SIZE);
    return RM_OK;
}

static rm_err_t mock_oled_ioctl(rm_hal_oled_t *oled, uint32_t cmd)
{
    rm_mock_state_t *state;
    size_t i;

    if (oled == NULL) {
        return RM_ERR_PARAM;
    }
    state = &oled->ctx->state;
    mock_lock(oled->ctx);
    switch (cmd) {
    case RM_OLED_IOCTL_INIT:
        state->oled_initialized = 1;
        memset(state->oled_fb, 0xff, sizeof(state->oled_fb));
        break;
    case RM_OLED_IOCTL_LOGO:
        state->oled_logo = 1;
        for (i = 0; i < sizeof(state->oled_fb); i++) {
            state->oled_fb[i] = (uint8_t)(i * 37u + 11u);
        }
        break;
    case RM_OLED_IOCTL_CS_ON:
        state->oled_cs = 0;
        break;
    case RM_OLED_IOCTL_CS_OFF:
        state->oled_cs = 1;
        break;
    default:
        mock_unlock(oled->ctx);
        return RM_ERR_IO;
    }
    state->oled_ioctls++;
    mock_unlock(oled->ctx);
    return RM_OK;
}

static rm_err_t mock_oled_enable(rm_hal_t *hal)
{
    rm_mock_state_t *state;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    state->oled_cs = 0;
    state->oled_ioctls++;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_oled_disable(rm_hal_t *hal)
{
    rm_mock_state_t *state;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    state->oled_cs = 1;
    state->oled_ioctls++;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_oled_close(rm_hal_oled_t *oled)
{
    if (oled == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(oled->ctx);
    oled->ctx->state.oled_opened = 0;
    mock_unlock(oled->ctx);
    free(oled);
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* ATSHA204A responder                                                 */
/* ------------------------------------------------------------------ */

static void mock_atsha_ok(rm_mock_state_t *state)
{
    memcpy(state->atsha_rsp, k_mock_ok_packet, sizeof(k_mock_ok_packet));
    state->atsha_rsp_len = sizeof(k_mock_ok_packet);
}

static void mock_atsha_status(rm_mock_state_t *state, uint8_t status)
{
    state->atsha_rsp[0] = 0x04u;
    state->atsha_rsp[1] = status;
    rm_crc16_atca_append(state->atsha_rsp, 2u);
    state->atsha_rsp_len = 4u;
}

static void mock_atsha_data(rm_mock_state_t *state, uint32_t total,
                            const uint8_t *data, size_t data_len, int crc)
{
    if (total > sizeof(state->atsha_rsp) || data_len + 3u != total) {
        mock_atsha_ok(state);
        return;
    }
    state->atsha_rsp[0] = (uint8_t)total;
    if (data_len > 0u) {
        memcpy(state->atsha_rsp + 1u, data, data_len);
    }
    if (crc) {
        rm_crc16_atca_append(state->atsha_rsp, 1u + data_len);
    }
    state->atsha_rsp_len = total;
}

static const uint8_t *mock_atsha_key(uint16_t key_id)
{
    return k_mock_atsha_key[key_id & 3u];
}

static void mock_atsha_nonce(rm_mock_state_t *state, const uint8_t *cmd,
                             uint8_t mode)
{
    uint8_t rand_out[32];
    uint8_t digest[55];
    unsigned i;

    if (mode < 2u) {
        for (i = 0; i < 32u; i++) {
            state->rand_state ^= state->rand_state << 13;
            state->rand_state ^= state->rand_state >> 17;
            state->rand_state ^= state->rand_state << 5;
            rand_out[i] = (uint8_t)state->rand_state;
        }
        memcpy(digest, rand_out, 32u);
        memcpy(digest + 32, cmd + 6, 20u);
        digest[52] = 0x16u;
        digest[53] = mode;
        digest[54] = 0u;
        rm_sha256(digest, sizeof(digest), state->atsha_tempkey);
        state->atsha_tempkey_valid = 1;
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, rand_out, 32u, 1);
    } else if (mode == 3u) {
        memcpy(state->atsha_tempkey, cmd + 6, 32u);
        state->atsha_tempkey_valid = 1;
        mock_atsha_ok(state);
    } else {
        mock_atsha_status(state, 0x03u);
    }
}

static void mock_atsha_gen_dig(rm_mock_state_t *state, const uint8_t *cmd,
                               uint8_t mode, uint16_t key_id,
                               size_t data_len)
{
    uint8_t block[96];
    int has_other = (mode == 2u && data_len >= 4u);

    memset(block, 0, sizeof(block));
    if (state->atsha_tempkey_valid) {
        memcpy(block, state->atsha_tempkey, 32u);
    }
    block[32] = 0x15u;
    block[33] = mode;
    block[34] = (uint8_t)(key_id & 0xffu);
    block[35] = (uint8_t)(key_id >> 8);
    if (has_other) {
        memcpy(block + 39, cmd + 6, 4u);
    }
    rm_sha256(block, sizeof(block), state->atsha_tempkey);
    state->atsha_tempkey_valid = 1;
    mock_atsha_ok(state);
}

static void mock_atsha_checkmac(rm_mock_state_t *state, const uint8_t *cmd,
                                uint8_t mode, uint16_t key_id)
{
    const uint8_t *key = mock_atsha_key(key_id);
    const uint8_t *challenge;
    const uint8_t *response = cmd + 6 + 32;
    const uint8_t *other = cmd + 6 + 64;
    uint8_t block[88];
    uint8_t expected[32];
    unsigned i;

    if ((mode & 1u) != 0u) {
        if (!state->atsha_tempkey_valid) {
            mock_atsha_status(state, 0x01u);
            return;
        }
        challenge = state->atsha_tempkey;
        /*
         * Golden layout: the chip serial fills the num_in role and the
         * wire OtherData field fills the other_data role
         * (cluster_13_atcah_atsha.c:484-493, golden 0x42f214/0x42f234).
         * Never mirror a caller that swaps them.
         */
        rm_atcah_build_checkmac_message(state->atsha_serial, other, NULL, 0,
                                        block + 64);
    } else {
        challenge = cmd + 6;
        /* Mode 0 carries no serial in num_in; OtherData supplies bytes. */
        rm_atcah_build_checkmac_message(NULL, other, NULL, 0, block + 64);
    }
    memcpy(block, key, 32u);
    memcpy(block + 32, challenge, 32u);
    rm_sha256(block, sizeof(block), expected);
    for (i = 0; i < 32u; i++) {
        if (expected[i] != response[i]) {
            mock_atsha_status(state, 0x01u);
            return;
        }
    }
    mock_atsha_ok(state);
}

static void mock_atsha_read_cmd(rm_mock_state_t *state, const uint8_t *cmd)
{
    uint8_t mode = cmd[3];
    uint16_t addr = rm_get_le16(cmd + 4);
    uint8_t zone = (uint8_t)(mode & 3u);
    int read32 = (mode & 0x80u) != 0u;
    uint8_t out[32];
    uint32_t off;
    size_t size = read32 ? 32u : 4u;
    size_t i;

    memset(out, 0, sizeof(out));
    if (zone == 0u || zone == 1u) {
        off = (uint32_t)addr * 4u;
        if (off < sizeof(state->atsha_config)) {
            size_t copy = sizeof(state->atsha_config) - off;

            if (copy > size) {
                copy = size;
            }
            memcpy(out, state->atsha_config + off, copy);
        }
    } else if (zone == 2u) {
        off = (uint32_t)((addr >> 3) & 0x1fu) * 32u +
              (uint32_t)((addr >> 8) & 3u) * 32u +
              (uint32_t)(addr & 7u) * 4u;
        if (off < 16u * 32u) {
            size_t copy = 16u * 32u - off;

            if (copy > size) {
                copy = size;
            }
            memcpy(out, &state->atsha_data[off / 32u][off % 32u], copy);
        }
        if (read32 && state->atsha_tempkey_valid) {
            for (i = 0; i < 32u; i++) {
                out[i] ^= state->atsha_tempkey[i];
            }
        }
    } else {
        mock_atsha_status(state, 0x03u);
        return;
    }
    if (read32) {
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, out, 32u, 1);
    } else {
        mock_atsha_data(state, 7u, out, 4u, 1);
    }
}

static void mock_atsha_write_cmd(rm_mock_state_t *state, const uint8_t *cmd,
                                 size_t data_len)
{
    uint8_t mode = cmd[3];
    uint16_t addr = rm_get_le16(cmd + 4);
    uint8_t zone = (uint8_t)(mode & 3u);
    int write32 = (mode & 0x80u) != 0u;
    uint32_t off;

    if (zone == 2u && write32) {
        off = (uint32_t)((addr >> 3) & 0x1fu) * 32u +
              (uint32_t)((addr >> 8) & 3u) * 32u +
              (uint32_t)(addr & 7u) * 4u;
        /* The slot stores ciphertext; Read with mode bit 7 decrypts it. */
        if (off < 16u * 32u) {
            memcpy(&state->atsha_data[off / 32u][off % 32u], cmd + 6, 32u);
        }
    } else if (zone == 0u || zone == 1u) {
        off = (uint32_t)addr * 4u;
        if (off + 4u <= sizeof(state->atsha_config) && data_len >= 4u) {
            memcpy(state->atsha_config + off, cmd + 6, 4u);
        }
    }
    mock_atsha_ok(state);
}

static void mock_atsha_sha_cmd(rm_mock_state_t *state, const uint8_t *cmd,
                               uint8_t mode, size_t data_len)
{
    uint8_t digest[32];

    if (mode == 0u) {
        state->atsha_sha_len = 0u;
        state->atsha_sha_active = 1;
        mock_atsha_ok(state);
        return;
    }
    if (!state->atsha_sha_active ||
        data_len > sizeof(state->atsha_sha_buf) - state->atsha_sha_len) {
        mock_atsha_status(state, 0x03u);
        return;
    }
    if (data_len > 0u) {
        memcpy(state->atsha_sha_buf + state->atsha_sha_len, cmd + 6,
               data_len);
        state->atsha_sha_len += data_len;
    }
    if (mode == 2u) {
        /* The host already appended SHA padding and the length field. */
        rm_sha256_raw(state->atsha_sha_buf, state->atsha_sha_len, digest);
        state->atsha_sha_active = 0;
        state->atsha_sha_len = 0u;
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, digest, 32u, 1);
    } else if (mode == 1u || mode == 5u) {
        /* Non-final SHA modes that expect the 0x23-byte response. */
        memset(digest, 0, sizeof(digest));
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, digest, 32u, 1);
    } else {
        mock_atsha_ok(state);
    }
}

static void mock_atsha_build(rm_mock_state_t *state, uint8_t opcode,
                             const uint8_t *cmd, size_t cmd_len)
{
    uint8_t data[72];
    uint16_t param2 = rm_get_le16(cmd + 4);
    size_t data_len = cmd_len >= 8u ? cmd_len - 8u : 0u;

    memset(data, 0, sizeof(data));
    if (state->atsha_fail) {
        mock_atsha_status(state, 0x01u);
        return;
    }
    switch (opcode) {
    case RM_CFG_ATCA_OP_READ:
        mock_atsha_read_cmd(state, cmd);
        break;
    case RM_CFG_ATCA_OP_NONCE:
        mock_atsha_nonce(state, cmd, cmd[3]);
        break;
    case RM_CFG_ATCA_OP_MAC: {
        const uint8_t *key = mock_atsha_key(param2);
        uint8_t block[88];
        uint8_t message[24];

        rm_atcah_build_mac_message(cmd[3], param2, NULL, NULL, message);
        memcpy(block, key, 32u);
        if ((cmd[3] & 1u) != 0u) {
            memcpy(block + 32, state->atsha_tempkey, 32u);
        } else {
            memcpy(block + 32, cmd + 6, 32u);
        }
        memcpy(block + 64, message, sizeof(message));
        rm_sha256(block, sizeof(block), data);
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, data, 32u, 1);
        break;
    }
    case RM_CFG_ATCA_OP_CHECKMAC:
        mock_atsha_checkmac(state, cmd, cmd[3], param2);
        break;
    case RM_CFG_ATCA_OP_HMAC: {
        const uint8_t *key = mock_atsha_key(param2);
        uint8_t block[64];

        memcpy(block, key, 32u);
        if (state->atsha_tempkey_valid) {
            memcpy(block + 32, state->atsha_tempkey, 32u);
        }
        rm_sha256(block, sizeof(block), data);
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, data, 32u, 1);
        break;
    }
    case RM_CFG_ATCA_OP_GENDIG:
        mock_atsha_gen_dig(state, cmd, cmd[3], param2, data_len);
        break;
    case RM_CFG_ATCA_OP_WRITE:
        mock_atsha_write_cmd(state, cmd, data_len);
        break;
    case RM_CFG_ATCA_OP_RANDOM: {
        unsigned i;

        for (i = 0; i < 32u; i++) {
            state->rand_state ^= state->rand_state << 13;
            state->rand_state ^= state->rand_state >> 17;
            state->rand_state ^= state->rand_state << 5;
            data[i] = (uint8_t)state->rand_state;
        }
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, data, 32u, 1);
        break;
    }
    case RM_CFG_ATCA_OP_COUNTER:
        data[0] = (uint8_t)state->atsha_counter;
        data[1] = (uint8_t)(state->atsha_counter >> 8);
        data[2] = (uint8_t)(state->atsha_counter >> 16);
        data[3] = (uint8_t)(state->atsha_counter >> 24);
        state->atsha_counter++;
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_COUNTER, data, 4u, 1);
        break;
    case RM_CFG_ATCA_OP_INFO:
        data[2] = 0x03u;
        data[3] = 0x40u;
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_INFO, data, 4u, 1);
        break;
    case RM_CFG_ATCA_OP_GENKEY: {
        unsigned i;

        for (i = 0; i < 72u; i++) {
            data[i] = (uint8_t)(0x5au + i);
        }
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_GENKEY, data, 72u, 1);
        break;
    }
    case RM_CFG_ATCA_OP_SIGN: {
        unsigned i;

        for (i = 0; i < 64u; i++) {
            data[i] = (uint8_t)(0xa5u + i);
        }
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_SIGN, data, 64u, 1);
        break;
    }
    case RM_CFG_ATCA_OP_ECDH: {
        unsigned i;

        for (i = 0; i < 32u; i++) {
            data[i] = (uint8_t)(0x3cu + i);
        }
        mock_atsha_data(state, RM_CFG_ATSHA_RSP_DATA32, data, 32u, 1);
        break;
    }
    case RM_CFG_ATCA_OP_UPDATE_EXTRA:
        if (cmd[3] == 0u) {
            state->atsha_config[0x54] = (uint8_t)param2;
        } else if (cmd[3] == 1u) {
            state->atsha_config[0x55] = (uint8_t)param2;
        }
        mock_atsha_ok(state);
        break;
    case RM_CFG_ATCA_OP_LOCK:
        if (cmd[3] == 0x80u) {
            state->atsha_config[0x55] = 0x00u;
        } else if (cmd[3] == 0x81u) {
            state->atsha_config[0x54] = 0x00u;
        } else if ((cmd[3] & 2u) != 0u) {
            uint8_t slot = (uint8_t)((cmd[3] >> 2) & 0x0fu);

            if (slot < 8u) {
                state->atsha_config[0x56] &=
                    (uint8_t)~(1u << slot);
            } else {
                state->atsha_config[0x57] &=
                    (uint8_t)~(1u << (slot - 8u));
            }
        }
        mock_atsha_ok(state);
        break;
    case RM_CFG_ATCA_OP_SHA:
        mock_atsha_sha_cmd(state, cmd, cmd[3], data_len);
        break;
    case RM_CFG_ATCA_OP_PAUSE:
    case RM_CFG_ATCA_OP_DERIVEKEY:
    case RM_CFG_ATCA_OP_VERIFY:
    case RM_CFG_ATCA_OP_PRIVWRITE:
        mock_atsha_ok(state);
        break;
    default:
        mock_atsha_ok(state);
        break;
    }
}

static rm_err_t mock_atsha_open(rm_hal_t *hal, rm_hal_atsha_t **out)
{
    rm_hal_atsha_t *atsha;

    if (hal == NULL || out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    atsha = (rm_hal_atsha_t *)calloc(1u, sizeof(*atsha));
    if (atsha == NULL) {
        return RM_ERR_NOMEM;
    }
    atsha->ctx = mock_ctx_of(hal);
    *out = atsha;
    return RM_OK;
}

static rm_err_t mock_atsha_wake(rm_hal_atsha_t *atsha)
{
    if (atsha == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(atsha->ctx);
    atsha->ctx->state.atsha_wake_count++;
    atsha->ctx->state.atsha_rsp_len = 0u;
    atsha->ctx->state.atsha_wake_pending = 1;
    mock_unlock(atsha->ctx);
    return RM_OK;
}

static ssize_t mock_atsha_read(rm_hal_atsha_t *atsha, void *buf, size_t len)
{
    rm_mock_state_t *state;
    size_t response_len;
    size_t copy;

    if (atsha == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    state = &atsha->ctx->state;
    mock_lock(atsha->ctx);
    if (state->atsha_wake_pending) {
        if (len < 4u) {
            mock_unlock(atsha->ctx);
            return RM_ERR_PROTOCOL;
        }
        memcpy(buf, "\x04\x11\x33\x43", 4u);
        if (len > 4u) {
            memset((uint8_t *)buf + 4, 0, len - 4u);
        }
        state->atsha_wake_pending = 0;
        mock_unlock(atsha->ctx);
        return (ssize_t)len;
    }
    if (state->atsha_rsp_len == 0u) {
        mock_unlock(atsha->ctx);
        return 0;
    }
    response_len = state->atsha_rsp_len;
    if (len < response_len) {
        mock_unlock(atsha->ctx);
        return RM_ERR_PROTOCOL;
    }
    copy = response_len;
    memcpy(buf, state->atsha_rsp, copy);
    if (len > copy) {
        memset((uint8_t *)buf + copy, 0, len - copy);
    }
    state->atsha_rsp_len = 0u;
    mock_unlock(atsha->ctx);
    return (ssize_t)len;
}

static ssize_t mock_atsha_write(rm_hal_atsha_t *atsha, const void *buf,
                                size_t len)
{
    rm_mock_state_t *state;
    const uint8_t *cmd = (const uint8_t *)buf;

    if (atsha == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    state = &atsha->ctx->state;
    mock_lock(atsha->ctx);
    if (len == 1u) {
        state->atsha_opcode = cmd[0];
        state->atsha_cmd_len = 0u;
        state->atsha_rsp_len = 0u;
        mock_unlock(atsha->ctx);
        return (ssize_t)len;
    }
    if (len > sizeof(state->atsha_cmd)) {
        len = sizeof(state->atsha_cmd);
    }
    memcpy(state->atsha_cmd, cmd, len);
    state->atsha_cmd_len = len;
    state->atsha_wake_pending = 0;
    if (len >= 3u && cmd[0] == 0x03u && cmd[1] >= 3u &&
        (size_t)cmd[1] + 1u <= len) {
        uint8_t opcode = cmd[2];
        uint16_t count = cmd[1];
        uint16_t crc = rm_crc16_atca(cmd + 1, (size_t)count - 2u);
        uint16_t stored =
            (uint16_t)((uint16_t)cmd[count - 1] |
                       ((uint16_t)cmd[count] << 8));

        state->atsha_opcode = opcode;
        if (crc != stored) {
            mock_atsha_status(state, 0x03u);
        } else {
            mock_atsha_build(state, opcode, cmd, (size_t)count + 1u);
        }
    } else {
        mock_atsha_ok(state);
    }
    mock_unlock(atsha->ctx);
    return (ssize_t)len;
}

static rm_err_t mock_atsha_close(rm_hal_atsha_t *atsha)
{
    if (atsha == NULL) {
        return RM_ERR_PARAM;
    }
    free(atsha);
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* IR                                                                  */
/* ------------------------------------------------------------------ */

static rm_err_t mock_ir_open(rm_hal_t *hal, rm_hal_ir_t **out)
{
    rm_hal_ir_t *ir;

    if (hal == NULL || out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    ir = (rm_hal_ir_t *)calloc(1u, sizeof(*ir));
    if (ir == NULL) {
        return RM_ERR_NOMEM;
    }
    ir->ctx = mock_ctx_of(hal);
    *out = ir;
    return RM_OK;
}

static rm_err_t mock_ir_start(rm_hal_ir_t *ir)
{
    if (ir == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(ir->ctx);
    ir->ctx->state.ir_running = 1;
    mock_unlock(ir->ctx);
    return RM_OK;
}

static rm_err_t mock_ir_stop(rm_hal_ir_t *ir)
{
    if (ir == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(ir->ctx);
    ir->ctx->state.ir_running = 0;
    mock_unlock(ir->ctx);
    return RM_OK;
}

static ssize_t mock_ir_read(rm_hal_ir_t *ir, void *record, size_t len)
{
    rm_mock_state_t *state;

    if (ir == NULL || record == NULL || len < RM_CFG_IR_RECORD_SIZE) {
        return RM_ERR_PARAM;
    }
    state = &ir->ctx->state;
    mock_lock(ir->ctx);
    if (state->ir_count == 0u) {
        mock_unlock(ir->ctx);
        return 0;
    }
    memcpy(record, state->ir_queue[0], RM_CFG_IR_RECORD_SIZE);
    memmove(state->ir_queue[0], state->ir_queue[1],
            (state->ir_count - 1u) * RM_CFG_IR_RECORD_SIZE);
    state->ir_count--;
    mock_unlock(ir->ctx);
    return (ssize_t)RM_CFG_IR_RECORD_SIZE;
}

static rm_err_t mock_ir_close(rm_hal_ir_t *ir)
{
    if (ir == NULL) {
        return RM_ERR_PARAM;
    }
    free(ir);
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* GPIO                                                                */
/* ------------------------------------------------------------------ */

static rm_err_t mock_gpio_export(rm_hal_t *hal, unsigned pin)
{
    if (hal == NULL || pin >= 256u) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.gpio_exported[pin] = 1u;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_gpio_unexport(rm_hal_t *hal, unsigned pin)
{
    if (hal == NULL || pin >= 256u) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.gpio_exported[pin] = 0u;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_gpio_direction(rm_hal_t *hal, unsigned pin, int out)
{
    if (hal == NULL || pin >= 256u) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.gpio_direction[pin] = out ? 1u : 0u;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_gpio_write(rm_hal_t *hal, unsigned pin, int value)
{
    if (hal == NULL || pin >= 256u) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.gpio_value[pin] = value ? 1u : 0u;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static int mock_gpio_read(rm_hal_t *hal, unsigned pin)
{
    int value;

    if (hal == NULL || pin >= 256u) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    value = (int)mock_ctx_of(hal)->state.gpio_value[pin];
    mock_unlock(mock_ctx_of(hal));
    return value;
}

static rm_err_t mock_gpio_edge(rm_hal_t *hal, unsigned pin, int mode)
{
    static const char *const names[4] = {"none", "rising", "falling",
                                         "both"};

    if (hal == NULL || pin >= 256u || mode < 0 || mode > 3) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    copy_string(mock_ctx_of(hal)->state.gpio_edge[pin],
                sizeof(mock_ctx_of(hal)->state.gpio_edge[pin]),
                names[mode]);
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* Wi-Fi                                                               */
/* ------------------------------------------------------------------ */

static rm_err_t mock_wifi_get_ip(rm_hal_t *hal, uint8_t ip[4])
{
    if (hal == NULL || ip == NULL) {
        return RM_ERR_PARAM;
    }
    memcpy(ip, mock_ctx_of(hal)->state.wifi_ip, 4u);
    return RM_OK;
}

static rm_err_t mock_wifi_set_ip(rm_hal_t *hal, const char *ip_or_null)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    RM_UNUSED(ip_or_null);
    return RM_OK;
}

static rm_err_t mock_wifi_set_ip_dhcp(rm_hal_t *hal,
                                      const char *hostname_or_null)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    RM_UNUSED(hostname_or_null);
    return RM_OK;
}

static rm_err_t mock_wifi_get_mac(rm_hal_t *hal, uint8_t mac[6])
{
    int fail;

    if (hal == NULL || mac == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    fail = mock_ctx_of(hal)->state.wifi_mac_fail;
    if (fail == 0) {
        memcpy(mac, mock_ctx_of(hal)->state.wifi_mac, 6u);
    }
    mock_unlock(mock_ctx_of(hal));
    return fail != 0 ? RM_ERR_IO : RM_OK;
}

static rm_err_t mock_wifi_set_mac(rm_hal_t *hal, const char *mac, int persist)
{
    RM_UNUSED(persist);
    if (hal == NULL || mac == NULL) {
        return RM_ERR_PARAM;
    }
    return RM_OK;
}

static rm_err_t mock_wifi_scan(rm_hal_t *hal, char *out, size_t cap,
                               size_t *out_len)
{
    size_t length;

    if (hal == NULL || out == NULL || out_len == NULL || cap == 0u) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    length = strlen(mock_ctx_of(hal)->state.wifi_scan);
    if (length >= cap) {
        length = cap - 1u;
    }
    memcpy(out, mock_ctx_of(hal)->state.wifi_scan, length);
    out[length] = '\0';
    *out_len = length;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_wifi_connect(rm_hal_t *hal, const char *ssid,
                                  const char *psk, int scan_ssid)
{
    if (hal == NULL || ssid == NULL || psk == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    copy_string(mock_ctx_of(hal)->state.wifi_ssid, MOCK_WIFI_TEXT_LEN, ssid);
    copy_string(mock_ctx_of(hal)->state.wifi_psk, MOCK_WIFI_TEXT_LEN, psk);
    mock_ctx_of(hal)->state.wifi_scan_ssid = scan_ssid ? 1 : 0;
    mock_ctx_of(hal)->state.wifi_connected = 1;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_wifi_event_start(rm_hal_t *hal)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.wifi_event_open = 1;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static int mock_wifi_event_read(rm_hal_t *hal, char *line, size_t cap)
{
    rm_mock_state_t *state;
    size_t length;

    if (hal == NULL || line == NULL || cap == 0u) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    if (!state->wifi_event_open || state->wifi_event_count == 0u) {
        mock_unlock(mock_ctx_of(hal));
        return 0;
    }
    length = strlen(state->wifi_events[0]);
    if (length >= cap) {
        length = cap - 1u;
    }
    memcpy(line, state->wifi_events[0], length);
    line[length] = '\0';
    memmove(state->wifi_events[0], state->wifi_events[1],
            (state->wifi_event_count - 1u) * MOCK_WIFI_EVENT_LEN);
    state->wifi_event_count--;
    mock_unlock(mock_ctx_of(hal));
    return (int)length;
}

static rm_err_t mock_wifi_event_stop(rm_hal_t *hal)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.wifi_event_open = 0;
    mock_ctx_of(hal)->state.wifi_event_count = 0u;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* NTP                                                                 */
/* ------------------------------------------------------------------ */

static rm_err_t mock_ntp_start(rm_hal_t *hal, uint32_t main_ip,
                               uint32_t backup_ip)
{
    int fail;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    fail = mock_ctx_of(hal)->state.ntp_start_fail;
    if (fail != 0) {
        mock_unlock(mock_ctx_of(hal));
        return RM_ERR_IO;
    }
    mock_ctx_of(hal)->state.ntp_running = 1;
    mock_ctx_of(hal)->state.ntp_main = main_ip;
    mock_ctx_of(hal)->state.ntp_backup = backup_ip;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_ntp_stop(rm_hal_t *hal)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.ntp_running = 0;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_ntp_is_running(rm_hal_t *hal, uint32_t main_ip,
                                    uint32_t backup_ip, int *running)
{
    rm_mock_state_t *state;

    if (hal == NULL || running == NULL) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    *running = state->ntp_running && state->ntp_main == main_ip &&
               state->ntp_backup == backup_ip;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* Environment / urandom / coredump                                    */
/* ------------------------------------------------------------------ */

static int env_find(rm_mock_state_t *state, const char *key)
{
    size_t i;

    for (i = 0; i < state->env_count; i++) {
        if (strcmp(state->env_key[i], key) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static rm_err_t mock_env_get(rm_hal_t *hal, const char *key, char *buf,
                             size_t cap)
{
    rm_mock_state_t *state;
    int index;

    if (hal == NULL || key == NULL || buf == NULL || cap == 0u) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    index = env_find(state, key);
    if (index < 0) {
        buf[0] = '\0';
        mock_unlock(mock_ctx_of(hal));
        return RM_ERR_NOENT;
    }
    copy_string(buf, cap, state->env_value[index]);
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_env_set(rm_hal_t *hal, const char *key,
                             const char *value)
{
    rm_mock_state_t *state;
    int index;

    if (hal == NULL || key == NULL || value == NULL ||
        strlen(key) >= MOCK_ENV_KEY_LEN) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    index = env_find(state, key);
    if (index < 0) {
        if (state->env_count >= MOCK_ENV_KEYS) {
            mock_unlock(mock_ctx_of(hal));
            return RM_ERR_NOSPC;
        }
        index = (int)state->env_count;
        state->env_count++;
        copy_string(state->env_key[index], MOCK_ENV_KEY_LEN, key);
    }
    copy_string(state->env_value[index], MOCK_ENV_VALUE_LEN, value);
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static uint32_t mock_sys_get_country_code(rm_hal_t *hal)
{
    char value[32];

    memset(value, 0, sizeof(value));
    if (mock_env_get(hal, "country_code", value, sizeof(value)) != RM_OK) {
        return 0u;
    }
    return (uint32_t)strtoul(value, NULL, 10);
}

static uint32_t mock_sys_set_country_code(rm_hal_t *hal, uint32_t code,
                                          int persist)
{
    char text[16];
    int fail;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    fail = mock_ctx_of(hal)->state.country_set_fail;
    mock_unlock(mock_ctx_of(hal));
    if (fail != 0) {
        return 0u;
    }
    (void)snprintf(text, sizeof(text), "%u", (unsigned)code);
    if (mock_env_set(hal, "country_code", text) != RM_OK) {
        return 0u;
    }
    (void)persist;
    return mock_sys_get_country_code(hal);
}

static rm_err_t mock_sys_switch_country_code(rm_hal_t *hal, uint32_t code)
{
    RM_UNUSED(code);
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.country_switch_count++;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static int mock_sys_get_rootfs_version(rm_hal_t *hal, char *out, size_t cap)
{
    rm_mock_state_t *state;

    if (hal == NULL || out == NULL || cap == 0u) {
        return -1;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    memset(out, 0, cap);
    memcpy(out, state->rootfs_version,
           strlen(state->rootfs_version) < cap
               ? strlen(state->rootfs_version)
               : cap);
    mock_unlock(mock_ctx_of(hal));
    return 0;
}

static rm_err_t mock_random_bytes(rm_hal_t *hal, void *buf, size_t len)
{
    rm_mock_state_t *state;
    uint8_t *out = (uint8_t *)buf;
    size_t i;

    if (hal == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    for (i = 0; i < len; i++) {
        uint32_t x = state->rand_state;

        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        state->rand_state = x;
        out[i] = (uint8_t)x;
    }
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_coredump_enable(rm_hal_t *hal, int enable, int persist)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    if (persist != 0 && hal->coredump_persist != NULL) {
        hal->coredump_persist(hal->coredump_persist_user, enable != 0);
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.coredump_enabled = enable ? 1 : 0;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_coredump_clear(rm_hal_t *hal)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.coredump_count = 0u;
    mock_ctx_of(hal)->state.coredump_size_mb = 0u;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_coredump_info(rm_hal_t *hal, uint32_t *count,
                                   uint32_t *size_mb)
{
    if (hal == NULL || count == NULL || size_mb == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    *count = mock_ctx_of(hal)->state.coredump_count;
    *size_mb = mock_ctx_of(hal)->state.coredump_size_mb;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static rm_err_t mock_coredump_free_space(rm_hal_t *hal, uint64_t *bytes)
{
    if (hal == NULL || bytes == NULL) {
        return RM_ERR_PARAM;
    }
    *bytes = 1024ull * 1024ull * 1024ull;
    return RM_OK;
}

static rm_err_t mock_coredump_test(rm_hal_t *hal)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.coredump_test_count++;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

static void mock_destroy(rm_hal_t *hal)
{
    rm_mock_ctx_t *ctx;

    if (hal == NULL) {
        return;
    }
    ctx = mock_ctx_of(hal);
    (void)rm_mutex_destroy(&ctx->mutex);
    free(ctx);
    free(hal);
}

static const rm_hal_ops_t k_mock_ops = {
    .name = "mock",
    .destroy = mock_destroy,
    .serial_open = mock_serial_open,
    .serial_read = mock_serial_read,
    .serial_write = mock_serial_write,
    .serial_close = mock_serial_close,
    .serial_fd = mock_serial_fd,
    .usb_pool_count = mock_usb_pool_count,
    .usb_reset = mock_usb_reset,
    .udp_open = mock_udp_open,
    .udp_send = mock_udp_send,
    .udp_recv = mock_udp_recv,
    .udp_close = mock_udp_close,
    .udp_fd = mock_udp_fd,
    .net_tune = mock_net_tune,
    .log_remote_send = mock_log_remote_send,
    .ipc_open = mock_ipc_open,
    .ipc_send = mock_ipc_send,
    .ipc_recv = mock_ipc_recv,
    .ipc_close = mock_ipc_close,
    .ipc_fd = mock_ipc_fd,
    .oled_open = mock_oled_open,
    .oled_write_frame = mock_oled_write_frame,
    .oled_read_frame = mock_oled_read_frame,
    .oled_ioctl = mock_oled_ioctl,
    .oled_close = mock_oled_close,
    .oled_enable = mock_oled_enable,
    .oled_disable = mock_oled_disable,
    .atsha_open = mock_atsha_open,
    .atsha_wake = mock_atsha_wake,
    .atsha_read = mock_atsha_read,
    .atsha_write = mock_atsha_write,
    .atsha_close = mock_atsha_close,
    .ir_open = mock_ir_open,
    .ir_start = mock_ir_start,
    .ir_stop = mock_ir_stop,
    .ir_read = mock_ir_read,
    .ir_close = mock_ir_close,
    .gpio_export = mock_gpio_export,
    .gpio_unexport = mock_gpio_unexport,
    .gpio_direction = mock_gpio_direction,
    .gpio_write = mock_gpio_write,
    .gpio_read = mock_gpio_read,
    .gpio_edge = mock_gpio_edge,
    .wifi_get_ip = mock_wifi_get_ip,
    .wifi_set_ip = mock_wifi_set_ip,
    .wifi_set_ip_dhcp = mock_wifi_set_ip_dhcp,
    .wifi_get_mac = mock_wifi_get_mac,
    .wifi_set_mac = mock_wifi_set_mac,
    .wifi_scan = mock_wifi_scan,
    .wifi_connect = mock_wifi_connect,
    .wifi_event_start = mock_wifi_event_start,
    .wifi_event_read = mock_wifi_event_read,
    .wifi_event_stop = mock_wifi_event_stop,
    .ntp_start = mock_ntp_start,
    .ntp_stop = mock_ntp_stop,
    .ntp_is_running = mock_ntp_is_running,
    .env_get = mock_env_get,
    .env_set = mock_env_set,
    .sys_get_rootfs_version = mock_sys_get_rootfs_version,
    .sys_get_country_code = mock_sys_get_country_code,
    .sys_set_country_code = mock_sys_set_country_code,
    .sys_switch_country_code = mock_sys_switch_country_code,
    .random_bytes = mock_random_bytes,
    .coredump_enable = mock_coredump_enable,
    .coredump_clear = mock_coredump_clear,
    .coredump_info = mock_coredump_info,
    .coredump_free_space = mock_coredump_free_space,
    .coredump_test = mock_coredump_test
};

rm_hal_t *rm_hal_create(void)
{
    rm_hal_t *hal = (rm_hal_t *)calloc(1u, sizeof(*hal));
    rm_mock_ctx_t *ctx = (rm_mock_ctx_t *)calloc(1u, sizeof(*ctx));

    if (hal == NULL || ctx == NULL) {
        free(hal);
        free(ctx);
        return NULL;
    }
    mock_ctx_init(ctx);
    hal->ops = &k_mock_ops;
    hal->ctx = ctx;
    memset(&hal->key_state, 0, sizeof(hal->key_state));
    return hal;
}

void rm_hal_destroy(rm_hal_t *hal)
{
    if (hal != NULL && hal->ops != NULL && hal->ops->destroy != NULL) {
        hal->ops->destroy(hal);
    }
}

const char *rm_hal_name(const rm_hal_t *hal)
{
    if (hal == NULL || hal->ops == NULL) {
        return "null";
    }
    return hal->ops->name;
}

/* ------------------------------------------------------------------ */
/* Test inspection / injection API                                     */
/* ------------------------------------------------------------------ */

void rm_hal_mock_reset(rm_hal_t *hal)
{
    rm_mock_ctx_t *ctx;

    if (hal == NULL) {
        return;
    }
    ctx = mock_ctx_of(hal);
    mock_lock(ctx);
    mock_state_defaults(&ctx->state);
    mock_unlock(ctx);
}

rm_err_t rm_hal_mock_serial_inject(rm_hal_t *hal, rm_serial_id_t id,
                                   const void *data, size_t len)
{
    rm_mock_ctx_t *ctx;
    size_t accepted;

    if (hal == NULL || (unsigned)id > 1u || (len > 0u && data == NULL)) {
        return RM_ERR_PARAM;
    }
    ctx = mock_ctx_of(hal);
    mock_lock(ctx);
    accepted = buffer_append(ctx->state.serial_to_host[(unsigned)id],
                             &ctx->state.serial_to_host_len[(unsigned)id],
                             MOCK_STREAM_BUF, data, len);
    mock_unlock(ctx);
    return accepted == len ? RM_OK : RM_ERR_NOSPC;
}

size_t rm_hal_mock_serial_take(rm_hal_t *hal, rm_serial_id_t id, void *out,
                               size_t cap)
{
    rm_mock_ctx_t *ctx;
    size_t taken;

    if (hal == NULL || (unsigned)id > 1u ||
        (cap > 0u && out == NULL)) {
        return 0u;
    }
    ctx = mock_ctx_of(hal);
    mock_lock(ctx);
    taken = buffer_pop(ctx->state.serial_from_host[(unsigned)id],
                       &ctx->state.serial_from_host_len[(unsigned)id],
                       out, cap);
    mock_unlock(ctx);
    return taken;
}

size_t rm_hal_mock_serial_pending(rm_hal_t *hal, rm_serial_id_t id)
{
    size_t value;

    if (hal == NULL || (unsigned)id > 1u) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.serial_to_host_len[(unsigned)id];
    mock_unlock(mock_ctx_of(hal));
    return value;
}

rm_err_t rm_hal_mock_udp_inject(rm_hal_t *hal, rm_udp_role_t role,
                                const void *data, size_t len)
{
    rm_mock_ctx_t *ctx;
    size_t accepted;

    if (hal == NULL || (unsigned)role > 3u ||
        (len > 0u && data == NULL)) {
        return RM_ERR_PARAM;
    }
    ctx = mock_ctx_of(hal);
    mock_lock(ctx);
    accepted = buffer_append(ctx->state.udp_rx[(unsigned)role],
                             &ctx->state.udp_rx_len[(unsigned)role],
                             MOCK_UDP_BUF, data, len);
    mock_unlock(ctx);
    return accepted == len ? RM_OK : RM_ERR_NOSPC;
}

size_t rm_hal_mock_udp_take_sent(rm_hal_t *hal, rm_udp_role_t role,
                                 void *out, size_t cap)
{
    rm_mock_ctx_t *ctx;
    size_t taken;

    if (hal == NULL || (unsigned)role > 3u ||
        (cap > 0u && out == NULL)) {
        return 0u;
    }
    ctx = mock_ctx_of(hal);
    mock_lock(ctx);
    taken = buffer_pop(ctx->state.udp_sent[(unsigned)role],
                       &ctx->state.udp_sent_len[(unsigned)role], out, cap);
    mock_unlock(ctx);
    return taken;
}

size_t rm_hal_mock_udp_pending(rm_hal_t *hal, rm_udp_role_t role)
{
    size_t value;

    if (hal == NULL || (unsigned)role > 3u) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.udp_rx_len[(unsigned)role];
    mock_unlock(mock_ctx_of(hal));
    return value;
}

size_t rm_hal_mock_ipc_take_server(rm_hal_t *hal, void *out, size_t cap)
{
    rm_mock_ctx_t *ctx;
    size_t taken;

    if (hal == NULL || (cap > 0u && out == NULL)) {
        return 0u;
    }
    ctx = mock_ctx_of(hal);
    mock_lock(ctx);
    taken = buffer_pop(ctx->state.ipc_server_rx,
                       &ctx->state.ipc_server_rx_len, out, cap);
    mock_unlock(ctx);
    return taken;
}

rm_err_t rm_hal_mock_ipc_inject(rm_hal_t *hal, const void *data, size_t len)
{
    rm_mock_ctx_t *ctx;
    size_t accepted;

    if (hal == NULL || (len > 0u && data == NULL)) {
        return RM_ERR_PARAM;
    }
    ctx = mock_ctx_of(hal);
    mock_lock(ctx);
    accepted = buffer_append(ctx->state.ipc_client_rx,
                             &ctx->state.ipc_client_rx_len,
                             MOCK_IPC_BUF, data, len);
    mock_unlock(ctx);
    return accepted == len ? RM_OK : RM_ERR_NOSPC;
}

void rm_hal_mock_oled_get_fb(rm_hal_t *hal,
                             uint8_t fb[RM_CFG_OLED_FRAME_SIZE])
{
    if (hal == NULL || fb == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    memcpy(fb, mock_ctx_of(hal)->state.oled_fb, RM_CFG_OLED_FRAME_SIZE);
    mock_unlock(mock_ctx_of(hal));
}

uint32_t rm_hal_mock_oled_ioctl_count(rm_hal_t *hal)
{
    uint32_t value;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.oled_ioctls;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

int rm_hal_mock_oled_cs(rm_hal_t *hal)
{
    int value;

    if (hal == NULL) {
        return -1;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.oled_cs;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

int rm_hal_mock_oled_open_count(rm_hal_t *hal)
{
    int value;

    if (hal == NULL) {
        return 0;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.oled_opens;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

void rm_hal_mock_atsha_set_serial(rm_hal_t *hal, const uint8_t *serial,
                                  size_t len)
{
    rm_mock_state_t *state;

    if (hal == NULL || serial == NULL) {
        return;
    }
    if (len > 32u) {
        len = 32u;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    memcpy(state->atsha_serial, serial, len);
    state->atsha_serial_len = len;
    if (len >= 9u) {
        memcpy(state->atsha_config, serial, 4u);
        memcpy(state->atsha_config + 8, serial + 4, 5u);
    }
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_atsha_set_fail(rm_hal_t *hal, int fail)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.atsha_fail = fail != 0;
    mock_unlock(mock_ctx_of(hal));
}

int rm_hal_mock_atsha_last_opcode(rm_hal_t *hal)
{
    int value;

    if (hal == NULL) {
        return -1;
    }
    mock_lock(mock_ctx_of(hal));
    value = (int)mock_ctx_of(hal)->state.atsha_opcode;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

size_t rm_hal_mock_atsha_last_command(rm_hal_t *hal, uint8_t *out,
                                      size_t cap)
{
    rm_mock_state_t *state;
    size_t length;

    if (hal == NULL || (cap > 0u && out == NULL)) {
        return 0u;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    length = state->atsha_cmd_len < cap ? state->atsha_cmd_len : cap;
    if (length > 0u) {
        memcpy(out, state->atsha_cmd, length);
    }
    mock_unlock(mock_ctx_of(hal));
    return length;
}

uint32_t rm_hal_mock_atsha_wake_count(rm_hal_t *hal)
{
    uint32_t value;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.atsha_wake_count;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

rm_err_t rm_hal_mock_ir_inject(rm_hal_t *hal, uint8_t type, uint32_t code)
{
    rm_mock_state_t *state;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    if (state->ir_count >= MOCK_IR_DEPTH) {
        memmove(state->ir_queue[0], state->ir_queue[1],
                (MOCK_IR_DEPTH - 1u) * RM_CFG_IR_RECORD_SIZE);
        state->ir_count--;
    }
    memset(state->ir_queue[state->ir_count], 0, RM_CFG_IR_RECORD_SIZE);
    state->ir_queue[state->ir_count][0] = type;
    rm_put_be32(&state->ir_queue[state->ir_count][4], code);
    state->ir_count++;
    mock_unlock(mock_ctx_of(hal));
    return RM_OK;
}

int rm_hal_mock_ir_running(rm_hal_t *hal)
{
    int value;

    if (hal == NULL) {
        return 0;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.ir_running;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

void rm_hal_mock_gpio_set(rm_hal_t *hal, unsigned pin, int value)
{
    if (hal == NULL || pin >= 256u) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.gpio_value[pin] = value ? 1u : 0u;
    mock_unlock(mock_ctx_of(hal));
}

int rm_hal_mock_gpio_get(rm_hal_t *hal, unsigned pin)
{
    int value;

    if (hal == NULL || pin >= 256u) {
        return -1;
    }
    mock_lock(mock_ctx_of(hal));
    value = (int)mock_ctx_of(hal)->state.gpio_value[pin];
    mock_unlock(mock_ctx_of(hal));
    return value;
}

void rm_hal_mock_wifi_set_ip(rm_hal_t *hal, const uint8_t ip[4])
{
    if (hal == NULL || ip == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    memcpy(mock_ctx_of(hal)->state.wifi_ip, ip, 4u);
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_wifi_set_mac_fail(rm_hal_t *hal, int fail)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.wifi_mac_fail = fail != 0;
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_wifi_set_mac(rm_hal_t *hal, const uint8_t mac[6])
{
    if (hal == NULL || mac == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    memcpy(mock_ctx_of(hal)->state.wifi_mac, mac, 6u);
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_wifi_set_scan(rm_hal_t *hal, const char *ssids_newline)
{
    if (hal == NULL || ssids_newline == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    copy_string(mock_ctx_of(hal)->state.wifi_scan, MOCK_WIFI_SCAN_LEN,
                ssids_newline);
    mock_unlock(mock_ctx_of(hal));
}

int rm_hal_mock_wifi_last_connect(rm_hal_t *hal, char *ssid, size_t ssid_cap,
                                  char *psk, size_t psk_cap,
                                  int *scan_ssid)
{
    rm_mock_state_t *state;

    if (hal == NULL) {
        return -1;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    if (!state->wifi_connected) {
        mock_unlock(mock_ctx_of(hal));
        return -1;
    }
    if (ssid != NULL && ssid_cap > 0u) {
        copy_string(ssid, ssid_cap, state->wifi_ssid);
    }
    if (psk != NULL && psk_cap > 0u) {
        copy_string(psk, psk_cap, state->wifi_psk);
    }
    if (scan_ssid != NULL) {
        *scan_ssid = state->wifi_scan_ssid;
    }
    mock_unlock(mock_ctx_of(hal));
    return 0;
}

void rm_hal_mock_wifi_event_inject(rm_hal_t *hal, const char *line)
{
    rm_mock_state_t *state;

    if (hal == NULL || line == NULL) {
        return;
    }
    state = &mock_ctx_of(hal)->state;
    mock_lock(mock_ctx_of(hal));
    if (state->wifi_event_count < MOCK_WIFI_EVENTS) {
        copy_string(state->wifi_events[state->wifi_event_count],
                    MOCK_WIFI_EVENT_LEN, line);
        state->wifi_event_count++;
    }
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_usb_set_pool_count(rm_hal_t *hal, int count)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.usb_pool_count = count;
    mock_unlock(mock_ctx_of(hal));
}

uint32_t rm_hal_mock_usb_reset_count(rm_hal_t *hal)
{
    uint32_t value;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.usb_reset_count;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

void rm_hal_mock_ntp_set_start_fail(rm_hal_t *hal, int fail)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.ntp_start_fail = fail != 0;
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_ntp_set_running(rm_hal_t *hal, int running)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.ntp_running = running != 0;
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_usb_set_open_fail(rm_hal_t *hal, int fail)
{
    rm_hal_mock_usb_set_open_error(hal, fail ? RM_ERR_IO : RM_OK);
}

void rm_hal_mock_usb_set_open_error(rm_hal_t *hal, rm_err_t error)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.usb_open_error = error;
    mock_unlock(mock_ctx_of(hal));
}

void rm_hal_mock_country_set_fail(rm_hal_t *hal, int fail)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.country_set_fail = fail != 0;
    mock_unlock(mock_ctx_of(hal));
}

uint32_t rm_hal_mock_country_switch_count(rm_hal_t *hal)
{
    uint32_t value;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.country_switch_count;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

void rm_hal_mock_env_inject(rm_hal_t *hal, const char *key,
                            const char *value)
{
    if (hal == NULL || key == NULL || value == NULL) {
        return;
    }
    (void)mock_env_set(hal, key, value);
}

void rm_hal_mock_set_rootfs_version(rm_hal_t *hal, const char *version)
{
    if (hal == NULL || version == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    copy_string(mock_ctx_of(hal)->state.rootfs_version,
                sizeof(mock_ctx_of(hal)->state.rootfs_version), version);
    mock_unlock(mock_ctx_of(hal));
}

int rm_hal_mock_ntp_running(rm_hal_t *hal)
{
    int value;

    if (hal == NULL) {
        return 0;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.ntp_running;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

uint32_t rm_hal_mock_ntp_main_ip(rm_hal_t *hal)
{
    uint32_t value;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.ntp_main;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

uint32_t rm_hal_mock_ntp_backup_ip(rm_hal_t *hal)
{
    uint32_t value;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.ntp_backup;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

uint32_t rm_hal_mock_coredump_test_count(rm_hal_t *hal)
{
    uint32_t value;

    if (hal == NULL) {
        return 0u;
    }
    mock_lock(mock_ctx_of(hal));
    value = mock_ctx_of(hal)->state.coredump_test_count;
    mock_unlock(mock_ctx_of(hal));
    return value;
}

void rm_hal_mock_coredump_set(rm_hal_t *hal, int enabled, uint32_t count,
                              uint32_t size_mb)
{
    if (hal == NULL) {
        return;
    }
    mock_lock(mock_ctx_of(hal));
    mock_ctx_of(hal)->state.coredump_enabled = enabled ? 1 : 0;
    mock_ctx_of(hal)->state.coredump_count = count;
    mock_ctx_of(hal)->state.coredump_size_mb = size_mb;
    mock_unlock(mock_ctx_of(hal));
}
