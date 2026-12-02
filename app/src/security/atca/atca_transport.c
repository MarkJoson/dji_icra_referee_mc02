/*
 * RM MC02 v2 - ATSHA204A transport over rm_hal_t->atsha.
 */
#include "rm/security/atca_transport.h"

#include <string.h>

#include "rm/osal/osal.h"

const uint8_t rm_atca_wake_token[4] = {
    RM_CFG_ATSHA_WAKE_B0, RM_CFG_ATSHA_WAKE_B1, RM_CFG_ATSHA_WAKE_B2,
    RM_CFG_ATSHA_WAKE_B3
};

const uint8_t rm_atca_ok_header[4] = {
    RM_CFG_ATSHA_OK_B0, RM_CFG_ATSHA_OK_B1, RM_CFG_ATSHA_OK_B2,
    RM_CFG_ATSHA_OK_B3
};

/* Golden exectimes_204a (.data 0x0048a2e0), 21 u16 entries. */
static const uint16_t k_exec_times[21] = {
    3u, 38u, 0u, 62u, 0u, 43u, 0u, 69u, 2u, 24u, 35u,
    60u, 2u, 0u, 50u, 5u, 22u, 0u, 12u, 0u, 42u
};

uint16_t rm_atca_get_exec_time(uint8_t cmd_index)
{
    if (cmd_index >= (uint8_t)(sizeof(k_exec_times) / sizeof(k_exec_times[0]))) {
        return 0u;
    }
    return k_exec_times[cmd_index];
}

int rm_atca_is_error(const uint8_t *rsp)
{
    uint8_t device_status;

    if (rsp == NULL) {
        return RM_ATCA_BAD_PARAM;
    }
    if (memcmp(rsp, rm_atca_ok_header, sizeof(rm_atca_ok_header)) == 0) {
        return RM_ATCA_SUCCESS;
    }
    if (rsp[0] != 0x04u) {
        /* Data response (e.g. 0x23-byte read); the chip checked the CRC. */
        return RM_ATCA_SUCCESS;
    }
    device_status = rsp[1];
    switch (device_status) {
    case 0x01u:
        return RM_ATCA_CHECKMAC_VERIFY_FAILED;
    case 0x03u:
        return RM_ATCA_PARSE_ERROR;
    case 0x0Fu:
        return RM_ATCA_EXECUTION_ERROR;
    case 0x11u:
        return RM_ATCA_BAD_OPCODE;
    case 0xFFu:
        return RM_ATCA_STATUS_CRC;
    default:
        return RM_ATCA_STATUS_UNKNOWN;
    }
}

const char *rm_atca_status_str(int status)
{
    switch (status) {
    case RM_ATCA_SUCCESS:
        return "success";
    case RM_ATCA_CONFIG_ZONE_LOCKED:
        return "config zone locked";
    case RM_ATCA_DATA_ZONE_LOCKED:
        return "data zone locked";
    case RM_ATCA_WAKE_FAILED:
        return "wake failed";
    case RM_ATCA_CHECKMAC_VERIFY_FAILED:
        return "checkmac verify failed";
    case RM_ATCA_PARSE_ERROR:
        return "parse error";
    case RM_ATCA_STATUS_CRC:
        return "crc error";
    case RM_ATCA_STATUS_UNKNOWN:
        return "status unknown";
    case RM_ATCA_BAD_PARAM:
        return "bad parameter";
    case RM_ATCA_INVALID_ID:
        return "invalid id";
    case RM_ATCA_INVALID_SIZE:
        return "invalid size";
    case RM_ATCA_RX_CRC_ERROR:
        return "rx crc error";
    case RM_ATCA_RX_FAIL:
        return "rx fail";
    case RM_ATCA_RX_NO_RESPONSE:
        return "rx no response";
    case RM_ATCA_COMM_FAIL:
        return "comm fail";
    case RM_ATCA_TIMEOUT:
        return "timeout";
    case RM_ATCA_BAD_OPCODE:
        return "bad opcode";
    case RM_ATCA_EXECUTION_ERROR:
        return "execution error";
    default:
        return "unknown";
    }
}

rm_err_t rm_atca_transport_open(rm_atca_transport_t *transport,
                                rm_hal_t *hal)
{
    rm_err_t rc;

    if (transport == NULL || hal == NULL || hal->ops->atsha_open == NULL) {
        return RM_ERR_PARAM;
    }
    memset(transport, 0, sizeof(*transport));
    transport->hal = hal;
    if (rm_mutex_init(&transport->lock) != RM_OK) {
        return RM_ERR_IO;
    }
    rc = hal->ops->atsha_open(hal, &transport->dev);
    if (rc != RM_OK) {
        (void)rm_mutex_destroy(&transport->lock);
        transport->hal = NULL;
        return rc;
    }
    return RM_OK;
}

void rm_atca_transport_close(rm_atca_transport_t *transport)
{
    if (transport == NULL) {
        return;
    }
    if (transport->dev != NULL && transport->hal != NULL) {
        (void)transport->hal->ops->atsha_close(transport->dev);
        transport->dev = NULL;
    }
    (void)rm_mutex_destroy(&transport->lock);
    transport->hal = NULL;
}

int rm_atca_wake(rm_atca_transport_t *transport)
{
    uint8_t token[4];
    ssize_t nread;

    if (transport == NULL || transport->dev == NULL ||
        transport->hal == NULL) {
        return RM_ATCA_WAKE_FAILED;
    }
    if (transport->hal->ops->atsha_wake(transport->dev) != RM_OK) {
        return RM_ATCA_WAKE_FAILED;
    }
    nread = transport->hal->ops->atsha_read(transport->dev, token,
                                            sizeof(token));
    if (nread < (ssize_t)sizeof(token) ||
        memcmp(token, rm_atca_wake_token, sizeof(token)) != 0) {
        return RM_ATCA_WAKE_FAILED;
    }
    return RM_ATCA_SUCCESS;
}

int rm_atca_send(rm_atca_transport_t *transport,
                 const rm_atca_packet_t *packet)
{
    uint8_t wire[RM_ATCA_PKT_CAP];
    size_t len;

    if (transport == NULL || packet == NULL || transport->dev == NULL ||
        transport->hal == NULL) {
        return RM_ATCA_COMM_FAIL;
    }
    if (packet->count < 3u || packet->count >= RM_ATCA_PKT_CAP) {
        return RM_ATCA_BAD_PARAM;
    }
    memcpy(wire, packet->buf, (size_t)packet->count + 1u);
    /* atsend(): packet[0] is the I2C word address (3 = command). */
    wire[0] = 0x03u;
    len = (size_t)packet->count + 1u;
    if (transport->hal->ops->atsha_write(transport->dev, wire, len) < 0) {
        return RM_ATCA_COMM_FAIL;
    }
    return RM_ATCA_SUCCESS;
}

int rm_atca_receive(rm_atca_transport_t *transport, void *buf, size_t length)
{
    ssize_t nread;

    if (transport == NULL || transport->dev == NULL ||
        transport->hal == NULL || (length > 0u && buf == NULL)) {
        return RM_ATCA_RX_FAIL;
    }
    nread = transport->hal->ops->atsha_read(transport->dev, buf, length);
    if (nread < 0) {
        return RM_ATCA_RX_FAIL;
    }
    return RM_ATCA_SUCCESS;
}

int rm_atca_idle(rm_atca_transport_t *transport)
{
    uint8_t idle = 0x02u;

    if (transport == NULL || transport->dev == NULL) {
        return RM_ATCA_COMM_FAIL;
    }
    (void)transport->hal->ops->atsha_write(transport->dev, &idle, 1u);
    rm_sleep_ms(1u);
    return RM_ATCA_SUCCESS;
}

int rm_atca_sleep(rm_atca_transport_t *transport)
{
    uint8_t sleep_cmd = 0x01u;

    if (transport == NULL || transport->dev == NULL) {
        return RM_ATCA_COMM_FAIL;
    }
    (void)transport->hal->ops->atsha_write(transport->dev, &sleep_cmd, 1u);
    rm_sleep_ms(1u);
    return RM_ATCA_SUCCESS;
}
