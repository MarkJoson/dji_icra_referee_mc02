/*
 * RM MC02 v2 - mock HAL integration tests.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "rm/app/hmi.h"
#include "rm/core/endian.h"
#include "rm/crypto/crc.h"
#include "rm/hal/hal_mock.h"
#include "../../src/hal/hal_sysparse.h"
#include "test_harness.h"

static void test_serial(rm_hal_t *hal)
{
    rm_hal_serial_t *uart = NULL;
    rm_hal_serial_t *usb = NULL;
    char buffer[32];
    ssize_t count;

    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(hal->ops->serial_open(hal, RM_SERIAL_UART1,
                                             RM_CFG_SERIAL_BAUD, 8u, 'N',
                                             1u, &uart),
                       RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->serial_open(hal, RM_SERIAL_USB,
                                             RM_CFG_SERIAL_BAUD, 8u, 'N',
                                             1u, &usb),
                       RM_OK);
    TEST_ASSERT(uart != NULL && usb != NULL);

    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(hal, RM_SERIAL_UART1,
                                                 "hello", 5u),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_hal_mock_serial_pending(hal, RM_SERIAL_UART1), 5u);
    memset(buffer, 0, sizeof(buffer));
    count = hal->ops->serial_read(uart, buffer, sizeof(buffer));
    TEST_ASSERT_EQ_INT(count, 5);
    TEST_ASSERT_MEM_EQ(buffer, "hello", 5u);
    TEST_ASSERT_EQ_INT(hal->ops->serial_read(uart, buffer, sizeof(buffer)),
                       0);

    TEST_ASSERT_EQ_INT(hal->ops->serial_write(uart, "world", 5u), 5);
    memset(buffer, 0, sizeof(buffer));
    TEST_ASSERT_EQ_U64(rm_hal_mock_serial_take(hal, RM_SERIAL_UART1,
                                               buffer, sizeof(buffer)),
                       5u);
    TEST_ASSERT_MEM_EQ(buffer, "world", 5u);

    TEST_ASSERT_EQ_INT(rm_hal_mock_serial_inject(hal, RM_SERIAL_USB, "usb",
                                                 3u),
                       RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->serial_read(usb, buffer, sizeof(buffer)),
                       3);
    TEST_ASSERT_MEM_EQ(buffer, "usb", 3u);

    TEST_ASSERT_EQ_INT(hal->ops->serial_close(uart), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->serial_close(usb), RM_OK);
}

static void test_usb_status(rm_hal_t *hal)
{
    int count = -1;

    rm_hal_mock_reset(hal);
    rm_hal_mock_usb_set_pool_count(hal, 35);
    TEST_ASSERT_EQ_INT(hal->ops->usb_pool_count(hal, &count), RM_OK);
    TEST_ASSERT_EQ_INT(count, 35);
    TEST_ASSERT_EQ_INT(hal->ops->usb_reset(hal), RM_OK);
    TEST_ASSERT_EQ_U64(rm_hal_mock_usb_reset_count(hal), 1u);
}

static void test_udp_and_ipc(rm_hal_t *hal)
{
    rm_hal_udp_t *server = NULL;
    rm_hal_ipc_t *ipc = NULL;
    char buffer[64];

    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(hal->ops->udp_open(hal, RM_UDP_ROLE_SERVER,
                                          &server),
                       RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->udp_send(server, "ping", 4u), 4);
    memset(buffer, 0, sizeof(buffer));
    TEST_ASSERT_EQ_U64(rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_SERVER,
                                                 buffer, sizeof(buffer)),
                       4u);
    TEST_ASSERT_MEM_EQ(buffer, "ping", 4u);

    TEST_ASSERT_EQ_INT(rm_hal_mock_udp_inject(hal, RM_UDP_ROLE_SERVER,
                                              "pong", 4u),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_hal_mock_udp_pending(hal, RM_UDP_ROLE_SERVER), 4u);
    TEST_ASSERT_EQ_INT(hal->ops->udp_recv(server, buffer, sizeof(buffer)),
                       4);
    TEST_ASSERT_MEM_EQ(buffer, "pong", 4u);

    TEST_ASSERT_EQ_INT(hal->ops->log_remote_send(hal, 0, "log", 3u), RM_OK);
    TEST_ASSERT_EQ_U64(rm_hal_mock_udp_take_sent(hal, RM_UDP_ROLE_LOG_TEXT,
                                                 buffer, sizeof(buffer)),
                       3u);
    TEST_ASSERT_MEM_EQ(buffer, "log", 3u);
    TEST_ASSERT_EQ_INT(hal->ops->udp_close(server), RM_OK);

    TEST_ASSERT_EQ_INT(hal->ops->ipc_open(hal, &ipc), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->ipc_send(ipc, "req", 3u), 3);
    memset(buffer, 0, sizeof(buffer));
    TEST_ASSERT_EQ_U64(rm_hal_mock_ipc_take_server(hal, buffer,
                                                   sizeof(buffer)),
                       3u);
    TEST_ASSERT_MEM_EQ(buffer, "req", 3u);
    TEST_ASSERT_EQ_INT(rm_hal_mock_ipc_inject(hal, "rsp", 3u), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->ipc_recv(ipc, buffer, sizeof(buffer)), 3);
    TEST_ASSERT_MEM_EQ(buffer, "rsp", 3u);
    TEST_ASSERT_EQ_INT(hal->ops->ipc_close(ipc), RM_OK);
}

static void test_oled(rm_hal_t *hal)
{
    rm_hal_oled_t *oled = NULL;
    uint8_t frame[RM_CFG_OLED_FRAME_SIZE];
    uint8_t readback[RM_CFG_OLED_FRAME_SIZE];
    unsigned i;

    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(hal->ops->oled_open(hal, &oled), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_open_count(hal), 1);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(hal), 1);

    memset(frame, 0x5a, sizeof(frame));
    TEST_ASSERT_EQ_INT(hal->ops->oled_write_frame(oled, frame), RM_OK);
    rm_hal_mock_oled_get_fb(hal, readback);
    TEST_ASSERT_MEM_EQ(readback, frame, sizeof(frame));

    TEST_ASSERT_EQ_INT(hal->ops->oled_read_frame(oled, readback), RM_OK);
    for (i = 0; i < sizeof(readback); i++) {
        TEST_ASSERT_EQ_INT(readback[i], 0u);
    }

    TEST_ASSERT_EQ_INT(hal->ops->oled_ioctl(oled, RM_OLED_IOCTL_INIT),
                       RM_OK);
    TEST_ASSERT_EQ_U64(rm_hal_mock_oled_ioctl_count(hal), 1u);
    rm_hal_mock_oled_get_fb(hal, readback);
    TEST_ASSERT_EQ_INT(readback[0], 0xff);
    TEST_ASSERT_EQ_INT(readback[1023], 0xff);

    TEST_ASSERT_EQ_INT(hal->ops->oled_ioctl(oled, RM_OLED_IOCTL_LOGO),
                       RM_OK);
    rm_hal_mock_oled_get_fb(hal, readback);
    TEST_ASSERT_EQ_INT(readback[0], 11);
    TEST_ASSERT_EQ_INT(readback[1], 48);
    TEST_ASSERT_EQ_INT(hal->ops->oled_ioctl(oled, RM_OLED_IOCTL_CS_ON),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(hal), 0);
    TEST_ASSERT_EQ_INT(hal->ops->oled_ioctl(oled, RM_OLED_IOCTL_CS_OFF),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(hal), 1);
    TEST_ASSERT_EQ_INT(hal->ops->oled_ioctl(oled, 0xdeadbeefu), RM_ERR_IO);
    /* Physical oled_enable()/oled_disable() (0x20006b02/0x20006b03). */
    TEST_ASSERT_EQ_INT(hal->ops->oled_disable(hal), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(hal), 1);
    TEST_ASSERT_EQ_INT(hal->ops->oled_enable(hal), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(hal), 0);
    TEST_ASSERT_EQ_INT(hal->ops->oled_close(oled), RM_OK);
}

static size_t build_atsha_cmd(uint8_t *command, uint8_t opcode,
                             uint8_t param1, uint16_t param2,
                             const void *data, size_t data_len)
{
    uint16_t count = (uint16_t)(7u + data_len);

    memset(command, 0, 16u);
    command[0] = 0x03u;
    command[1] = (uint8_t)count;
    command[2] = opcode;
    command[3] = param1;
    rm_put_le16(command + 4, param2);
    if (data_len > 0u) {
        memcpy(command + 6, data, data_len);
    }
    rm_crc16_atca_append(command + 1, (size_t)count - 2u);
    return (size_t)count + 1u;
}

static void test_atsha(rm_hal_t *hal)
{
    rm_hal_atsha_t *atsha = NULL;
    uint8_t command[16];
    uint8_t payload[8];
    uint8_t response[64];
    ssize_t count;
    size_t cmd_len;
    uint16_t crc;

    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(hal->ops->atsha_open(hal, &atsha), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->atsha_wake(atsha), RM_OK);
    TEST_ASSERT_EQ_U64(rm_hal_mock_atsha_wake_count(hal), 1u);

    /* Authentic wake token is returned by the first read. */
    memset(response, 0, sizeof(response));
    count = hal->ops->atsha_read(atsha, response, 4u);
    TEST_ASSERT_EQ_INT(count, 4);
    TEST_ASSERT_MEM_EQ(response, "\x04\x11\x33\x43", 4u);

    /* Read the 32-byte serial block (word address 0, zone config). */
    cmd_len = build_atsha_cmd(command, RM_CFG_ATCA_OP_READ, 0x80u, 0x0000u,
                              NULL, 0u);
    TEST_ASSERT_EQ_INT(hal->ops->atsha_write(atsha, command, cmd_len),
                       (ssize_t)cmd_len);
    TEST_ASSERT_EQ_INT(rm_hal_mock_atsha_last_opcode(hal),
                       (int)RM_CFG_ATCA_OP_READ);
    memset(response, 0, sizeof(response));
    count = hal->ops->atsha_read(atsha, response, RM_CFG_ATSHA_RSP_DATA32);
    TEST_ASSERT_EQ_INT(count, (ssize_t)RM_CFG_ATSHA_RSP_DATA32);
    TEST_ASSERT_EQ_INT(response[0], RM_CFG_ATSHA_RSP_DATA32);
    TEST_ASSERT_MEM_EQ(response + 1, "\x01\x23\x45\x67", 4u);
    TEST_ASSERT_MEM_EQ(response + 9, "\x89\xab\xcd\xef\x01", 5u);
    crc = (uint16_t)((uint16_t)response[33] |
                     (uint16_t)((uint16_t)response[34] << 8));
    TEST_ASSERT_EQ_INT(rm_crc16_atca(response, 33u), crc);

    /* Lock word 0x15 is a 4-byte read (count 7 response). */
    cmd_len = build_atsha_cmd(command, RM_CFG_ATCA_OP_READ, 0x00u,
                              RM_CFG_ATSHA_ADDR_LOCK, NULL, 0u);
    TEST_ASSERT_EQ_INT(hal->ops->atsha_write(atsha, command, cmd_len),
                       (ssize_t)cmd_len);
    memset(response, 0, sizeof(response));
    TEST_ASSERT_EQ_INT(hal->ops->atsha_read(atsha, response, 7u), 7);
    TEST_ASSERT_EQ_INT(response[0], 7u);
    TEST_ASSERT_MEM_EQ(response + 1, "\x00\x00\x00\x00", 4u);
    crc = (uint16_t)((uint16_t)response[5] |
                     (uint16_t)((uint16_t)response[6] << 8));
    TEST_ASSERT_EQ_INT(rm_crc16_atca(response, 5u), crc);

    /* A 4-byte Write returns the 4-byte success packet. */
    memset(payload, 0, sizeof(payload));
    payload[0] = 1u;
    payload[1] = 2u;
    payload[2] = 3u;
    payload[3] = 4u;
    cmd_len = build_atsha_cmd(command, RM_CFG_ATCA_OP_WRITE, 0x00u, 0x0010u,
                              payload, 4u);
    TEST_ASSERT_EQ_INT(hal->ops->atsha_write(atsha, command, cmd_len),
                       (ssize_t)cmd_len);
    TEST_ASSERT_EQ_INT(hal->ops->atsha_read(atsha, response, 4u), 4);
    TEST_ASSERT_MEM_EQ(response, "\x04\x00\x03\x40", 4u);

    TEST_ASSERT_EQ_INT(hal->ops->atsha_close(atsha), RM_OK);
}

static void test_ir(rm_hal_t *hal)
{
    rm_hal_ir_t *ir = NULL;
    uint8_t record[RM_CFG_IR_RECORD_SIZE];

    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(hal->ops->ir_open(hal, &ir), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->ir_start(ir), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_ir_running(hal), 1);
    TEST_ASSERT_EQ_INT(rm_hal_mock_ir_inject(hal, RM_CFG_IR_TYPE_DATA,
                                             0xa1b2c3d4u),
                       RM_OK);
    memset(record, 0, sizeof(record));
    TEST_ASSERT_EQ_INT(hal->ops->ir_read(ir, record, sizeof(record)),
                       (ssize_t)RM_CFG_IR_RECORD_SIZE);
    TEST_ASSERT_EQ_INT(record[0], RM_CFG_IR_TYPE_DATA);
    TEST_ASSERT_EQ_U64(rm_get_be32(record + 4), 0xa1b2c3d4u);
    TEST_ASSERT_EQ_INT(hal->ops->ir_read(ir, record, sizeof(record)), 0);
    TEST_ASSERT_EQ_INT(hal->ops->ir_stop(ir), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_ir_running(hal), 0);
    TEST_ASSERT_EQ_INT(hal->ops->ir_close(ir), RM_OK);
}

static void test_gpio_and_keys(rm_hal_t *hal)
{
    uint32_t events;
    unsigned i;

    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(rm_hal_key_init(hal), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_key_read_raw(hal, RM_CFG_GPIO_KEY0_PIN), 1);

    /* Short press on key 0 (GPIO 11): event 0x10, release 0x21. */
    rm_hal_mock_gpio_set(hal, RM_CFG_GPIO_KEY0_PIN, 0);
    events = rm_hal_key_read(hal);
    TEST_ASSERT_EQ_U64(events, 0u);
    events = rm_hal_key_read(hal);
    TEST_ASSERT_EQ_U64(events, 0u);
    events = rm_hal_key_read(hal);
    TEST_ASSERT_EQ_INT((int)(events & 0xffu), RM_CFG_KEY_EV_SHORT);
    rm_hal_mock_gpio_set(hal, RM_CFG_GPIO_KEY0_PIN, 1);
    events = rm_hal_key_read(hal);
    TEST_ASSERT_EQ_INT((int)(events & 0xffu), RM_CFG_KEY_EV_LONG_RELEASE);

    /* Long press: hold beyond 0x50 polls, then release -> 0x20. */
    rm_hal_mock_gpio_set(hal, RM_CFG_GPIO_KEY0_PIN, 0);
    for (i = 0; i < 100u; i++) {
        events = rm_hal_key_read(hal);
    }
    TEST_ASSERT_EQ_INT((int)(events & 0xffu), RM_CFG_KEY_EV_HOLD);
    rm_hal_mock_gpio_set(hal, RM_CFG_GPIO_KEY0_PIN, 1);
    events = rm_hal_key_read(hal);
    TEST_ASSERT_EQ_INT((int)(events & 0xffu), RM_CFG_KEY_EV_LONG);

    TEST_ASSERT_EQ_INT(hal->ops->gpio_edge(hal, RM_CFG_GPIO_KEY0_PIN,
                                           RM_CFG_GPIO_EDGE_BOTH),
                       RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->gpio_direction(hal, RM_CFG_GPIO_KEY0_PIN,
                                                0),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_key_deinit(hal), RM_OK);
}

static void test_wifi_env_ntp(rm_hal_t *hal)
{
    static const uint8_t ip[4] = {10u, 0u, 0u, 1u};
    static const uint8_t mac[6] = {0x11u, 0x22u, 0x33u, 0x44u, 0x55u,
                                   0x66u};
    uint8_t value[8];
    char text[64];
    char ssid[64];
    char psk[64];
    int scan_ssid = -1;
    size_t length = 0u;

    rm_hal_mock_reset(hal);
    TEST_ASSERT_EQ_INT(hal->ops->wifi_get_ip(hal, value), RM_OK);
    TEST_ASSERT_MEM_EQ(value, "\xc0\xa8\x01\x0a", 4u);
    rm_hal_mock_wifi_set_ip(hal, ip);
    TEST_ASSERT_EQ_INT(hal->ops->wifi_get_ip(hal, value), RM_OK);
    TEST_ASSERT_MEM_EQ(value, ip, 4u);
    rm_hal_mock_wifi_set_mac(hal, mac);
    TEST_ASSERT_EQ_INT(hal->ops->wifi_get_mac(hal, value), RM_OK);
    TEST_ASSERT_MEM_EQ(value, mac, 6u);

    TEST_ASSERT_EQ_INT(hal->ops->wifi_set_ip(hal, "192.168.1.5"), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->wifi_set_ip_dhcp(hal, "RM"), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->wifi_set_mac(hal, "aa:bb:cc:dd:ee:ff", 0),
                       RM_OK);

    rm_hal_mock_wifi_set_scan(hal, "alpha\nbeta\n");
    TEST_ASSERT_EQ_INT(hal->ops->wifi_scan(hal, text, sizeof(text),
                                           &length),
                       RM_OK);
    TEST_ASSERT_STR_EQ(text, "alpha\nbeta\n");
    TEST_ASSERT_EQ_U64(length, 11u);

    TEST_ASSERT_EQ_INT(hal->ops->wifi_connect(hal, "RM-TEST", "password", 1),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_wifi_last_connect(hal, ssid,
                                                     sizeof(ssid), psk,
                                                     sizeof(psk),
                                                     &scan_ssid),
                       0);
    TEST_ASSERT_STR_EQ(ssid, "RM-TEST");
    TEST_ASSERT_STR_EQ(psk, "password");
    TEST_ASSERT_EQ_INT(scan_ssid, 1);

    TEST_ASSERT_EQ_INT(hal->ops->wifi_event_start(hal), RM_OK);
    rm_hal_mock_wifi_event_inject(hal, "connected 1234");
    TEST_ASSERT_EQ_INT(hal->ops->wifi_event_read(hal, text, sizeof(text)),
                       14);
    TEST_ASSERT_STR_EQ(text, "connected 1234");
    TEST_ASSERT_EQ_INT(hal->ops->wifi_event_stop(hal), RM_OK);

    rm_hal_mock_env_inject(hal, "country_code", "191");
    TEST_ASSERT_EQ_INT(hal->ops->env_get(hal, "country_code", text,
                                         sizeof(text)),
                       RM_OK);
    TEST_ASSERT_STR_EQ(text, "191");
    TEST_ASSERT_EQ_INT(hal->ops->env_set(hal, "firmware_version", "1.2.3"),
                       RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->env_get(hal, "firmware_version", text,
                                         sizeof(text)),
                       RM_OK);
    TEST_ASSERT_STR_EQ(text, "1.2.3");
    TEST_ASSERT_EQ_INT(hal->ops->env_get(hal, "missing", text,
                                         sizeof(text)),
                       RM_ERR_NOENT);

    memset(value, 0, sizeof(value));
    TEST_ASSERT_EQ_INT(hal->ops->random_bytes(hal, value, sizeof(value)),
                       RM_OK);
    TEST_ASSERT(memcmp(value, "\0\0\0\0\0\0\0\0", sizeof(value)) != 0);
    TEST_ASSERT_EQ_INT(hal->ops->random_bytes(hal, value, sizeof(value)),
                       RM_OK);

    TEST_ASSERT_EQ_INT(hal->ops->ntp_start(hal, RM_IP4(10, 0, 0, 1),
                                           RM_IP4(10, 0, 0, 2)),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_ntp_running(hal), 1);
    TEST_ASSERT_EQ_U64(rm_hal_mock_ntp_main_ip(hal), RM_IP4(10, 0, 0, 1));
    TEST_ASSERT_EQ_U64(rm_hal_mock_ntp_backup_ip(hal),
                       RM_IP4(10, 0, 0, 2));
    {
        int running = 0;

        TEST_ASSERT_EQ_INT(hal->ops->ntp_is_running(hal, RM_IP4(10, 0, 0, 1),
                                                    RM_IP4(10, 0, 0, 2),
                                                    &running),
                           RM_OK);
        TEST_ASSERT_EQ_INT(running, 1);
        TEST_ASSERT_EQ_INT(hal->ops->ntp_is_running(hal, RM_IP4(1, 2, 3, 4),
                                                    RM_IP4(1, 2, 3, 4),
                                                    &running),
                           RM_OK);
        TEST_ASSERT_EQ_INT(running, 0);
    }
    TEST_ASSERT_EQ_INT(hal->ops->ntp_stop(hal), RM_OK);
    TEST_ASSERT_EQ_INT(rm_hal_mock_ntp_running(hal), 0);
}

static void test_coredump(rm_hal_t *hal)
{
    uint32_t count = 0u;
    uint32_t size_mb = 0u;
    uint64_t bytes = 0u;

    rm_hal_mock_reset(hal);
    rm_hal_mock_coredump_set(hal, 1, 3u, 7u);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_info(hal, &count, &size_mb),
                       RM_OK);
    TEST_ASSERT_EQ_U64(count, 3u);
    TEST_ASSERT_EQ_U64(size_mb, 7u);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_clear(hal), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_info(hal, &count, &size_mb),
                       RM_OK);
    TEST_ASSERT_EQ_U64(count, 0u);
    TEST_ASSERT_EQ_U64(size_mb, 0u);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_enable(hal, 0, 0), RM_OK);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_free_space(hal, &bytes), RM_OK);
    TEST_ASSERT_EQ_U64(bytes, 1024ull * 1024ull * 1024ull);

    /*
     * coredump_test() is a controlled dump-producing diagnostic: the
     * mock backend records the invocation instead of aborting.
     */
    TEST_ASSERT(hal->ops->coredump_test != NULL);
    TEST_ASSERT_EQ_U64(rm_hal_mock_coredump_test_count(hal), 0u);
    TEST_ASSERT_EQ_INT(hal->ops->coredump_test(hal), RM_OK);
    TEST_ASSERT_EQ_U64(rm_hal_mock_coredump_test_count(hal), 1u);
}

/* P0-1: golden fw_printenv/awk/strncpy emulation. */
static void test_rootfs_capture_parser(void)
{
    char out[16];
    unsigned i;

    memset(out, 0xaa, sizeof(out));
    TEST_ASSERT_EQ_INT(
        rm_hal_parse_rootfs_capture("country_code=388\n"
                                    "firmware_version=V1.0.0\n",
                                    out, sizeof(out)),
        0);
    TEST_ASSERT_MEM_EQ(out, "V1.0.0\n", 7u);
    for (i = 7u; i < sizeof(out); i++) {
        TEST_ASSERT_EQ_INT(out[i], 0);
    }

    /* Missing key: all-zero reply, still success. */
    memset(out, 0xaa, sizeof(out));
    TEST_ASSERT_EQ_INT(
        rm_hal_parse_rootfs_capture("country_code=388\n", out,
                                    sizeof(out)),
        0);
    for (i = 0u; i < sizeof(out); i++) {
        TEST_ASSERT_EQ_INT(out[i], 0);
    }

    /* awk -F= takes field 2 only: a second '=' truncates the value. */
    memset(out, 0, sizeof(out));
    TEST_ASSERT_EQ_INT(
        rm_hal_parse_rootfs_capture("firmware_version=1.2=3\n", out,
                                    sizeof(out)),
        0);
    TEST_ASSERT_MEM_EQ(out, "1.2\n", 4u);

    /*
     * P0-1: the second-'=' search is bounded to the grep-selected line.
     * A later "other=x" entry must not be mistaken for a field separator
     * in the firmware_version value: the reply is exactly the 16-byte
     * "V1\n" + zero padding, never "V1\nother\n".
     */
    memset(out, 0xaa, sizeof(out));
    TEST_ASSERT_EQ_INT(
        rm_hal_parse_rootfs_capture("firmware_version=V1\nother=x\n", out,
                                    sizeof(out)),
        0);
    TEST_ASSERT_EQ_INT(out[0], 'V');
    TEST_ASSERT_EQ_INT(out[1], '1');
    TEST_ASSERT_EQ_INT(out[2], '\n');
    for (i = 3u; i < sizeof(out); i++) {
        TEST_ASSERT_EQ_INT(out[i], 0);
    }

    /* 16-byte destination is a hard cap (golden strncpy). */
    memset(out, 0, sizeof(out));
    TEST_ASSERT_EQ_INT(
        rm_hal_parse_rootfs_capture(
            "firmware_version=0123456789abcdef\n", out, sizeof(out)),
        0);
    TEST_ASSERT_MEM_EQ(out, "0123456789abcdef", 16u);
}

/* ------------------------------------------------------------------ */
/* Canvas startup ordering (golden gui_loop: enable -> init)           */
/* ------------------------------------------------------------------ */

typedef struct oled_trace {
    const rm_hal_ops_t *real;
    int seq;
    int enable_seq;
    int open_seq;
    int init_seq;
} oled_trace_t;

static oled_trace_t *g_oled_trace;

static rm_err_t trace_oled_enable(rm_hal_t *hal)
{
    g_oled_trace->enable_seq = ++g_oled_trace->seq;
    return g_oled_trace->real->oled_enable(hal);
}

static rm_err_t trace_oled_open(rm_hal_t *hal, rm_hal_oled_t **out)
{
    g_oled_trace->open_seq = ++g_oled_trace->seq;
    return g_oled_trace->real->oled_open(hal, out);
}

static rm_err_t trace_oled_ioctl(rm_hal_oled_t *oled, uint32_t cmd)
{
    if (cmd == RM_OLED_IOCTL_INIT) {
        g_oled_trace->init_seq = ++g_oled_trace->seq;
    }
    return g_oled_trace->real->oled_ioctl(oled, cmd);
}

static void test_canvas_start_enables_oled_first(rm_hal_t *hal)
{
    static rm_hal_ops_t traced_ops;
    oled_trace_t trace;
    rm_canvas_t *canvas;

    rm_hal_mock_reset(hal);
    traced_ops = *hal->ops;
    traced_ops.oled_enable = trace_oled_enable;
    traced_ops.oled_open = trace_oled_open;
    traced_ops.oled_ioctl = trace_oled_ioctl;

    memset(&trace, 0, sizeof(trace));
    trace.real = hal->ops;
    g_oled_trace = &trace;
    hal->ops = &traced_ops;

    canvas = rm_canvas_create(hal);
    TEST_ASSERT(canvas != NULL);
    TEST_ASSERT_EQ_INT(rm_canvas_start(canvas), RM_OK);
    TEST_ASSERT_EQ_INT(rm_canvas_is_open(canvas), 1);

    /*
     * Golden gui_loop(): oled_enable() (CS_ON) strictly precedes
     * oled_init()'s open + RM_OLED_IOCTL_INIT sequence.
     */
    TEST_ASSERT_EQ_INT(trace.enable_seq, 1);
    TEST_ASSERT_EQ_INT(trace.open_seq, 2);
    TEST_ASSERT_EQ_INT(trace.init_seq, 3);
    TEST_ASSERT(trace.enable_seq < trace.init_seq);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_open_count(hal), 1);
    TEST_ASSERT_EQ_INT(rm_hal_mock_oled_cs(hal), 0);

    rm_canvas_destroy(canvas);
    hal->ops = trace.real;
    g_oled_trace = NULL;
}

int main(void)
{
    rm_hal_t *hal = rm_hal_create();

    TEST_ASSERT(hal != NULL);
    if (hal == NULL) {
        return rm_test_summary("test_mock_hal");
    }
    TEST_ASSERT_STR_EQ(rm_hal_name(hal), "mock");
    TEST_ASSERT_EQ_INT(rm_hal_net_tune(hal), RM_OK);

    RUN_TEST_ARGS(test_serial, hal);
    RUN_TEST_ARGS(test_usb_status, hal);
    RUN_TEST_ARGS(test_udp_and_ipc, hal);
    RUN_TEST_ARGS(test_oled, hal);
    RUN_TEST_ARGS(test_atsha, hal);
    RUN_TEST_ARGS(test_ir, hal);
    RUN_TEST_ARGS(test_gpio_and_keys, hal);
    RUN_TEST_ARGS(test_wifi_env_ntp, hal);
    RUN_TEST_ARGS(test_coredump, hal);
    RUN_TEST_ARGS(test_canvas_start_enables_oled_first, hal);
    RUN_TEST(test_rootfs_capture_parser);

    rm_hal_destroy(hal);
    return rm_test_summary("test_mock_hal");
}
