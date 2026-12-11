/*
 * RM MC02 v2 - device configuration constants.
 *
 * Every value below was verified against the golden wifiapp binary and the
 * device-side kernel ABI report (env/analysis/kernel/README.md):
 *   - comm constants: app/src/decomp/cluster_07_comm.c
 *   - sysparam paths/format: app/src/decomp/cluster_08_sysparam.c
 *   - serial/NTP/urandom: app/src/decomp/cluster_25_misc_5.c,
 *     cluster_10_power_shooter.c
 *   - GPIO keys: cluster_05_ui_pages.c / cluster_18_gpio_key.c
 *   - OLED/ATSHA/IR: env/analysis/kernel/README.md
 *
 * Do not "improve" any of these values without a new measurement.
 */
#ifndef RM_CONFIG_H
#define RM_CONFIG_H

#include "rm/types.h"

/* ------------------------------------------------------------------ */
/* Filesystem paths                                                    */
/* ------------------------------------------------------------------ */

#define RM_CFG_DIR_CONFIG          "/etc/robomaster/config"
#define RM_CFG_PATH_PARAM          RM_CFG_DIR_CONFIG "/param.dat"
#define RM_CFG_PATH_LOADER_PARAM   RM_CFG_DIR_CONFIG "/loader_param"
#define RM_CFG_PATH_MODULE_ERRNO   RM_CFG_DIR_CONFIG "/module_state_errno.csv"
#define RM_CFG_PATH_ARMOR_CPUID    RM_CFG_DIR_CONFIG "/armor_cpuid"
#define RM_CFG_PATH_COUNTRY_CODE   RM_CFG_DIR_CONFIG "/country_code"
#define RM_CFG_PATH_CC_WATCHDOG    RM_CFG_DIR_CONFIG "/country_code_watchdog"

#define RM_CFG_PATH_UART1          "/dev/ttyATH0"
#define RM_CFG_PATH_USB_SERIAL     "/dev/ttyGS0"
#define RM_CFG_PATH_OLED           "/dev/rm_oled"
#define RM_CFG_PATH_ATSHA          "/dev/rm_atsha204a"
#define RM_CFG_PATH_IR             "/dev/rm_gpio_ir"
#define RM_CFG_PATH_URANDOM        "/dev/urandom"

#define RM_CFG_PATH_IPC_CLIENT     "/tmp/rm_deamon.client"
#define RM_CFG_PATH_IPC_SERVER     "/tmp/rm_deamon.server"
#define RM_CFG_PATH_WPA_CONF       "/tmp/RM-wpa.conf"
#define RM_CFG_PATH_WIFI_INFO      "/tmp/wifi.info"
#define RM_CFG_PATH_COREDUMP_DIR   "/root/corefile"
#define RM_CFG_PATH_COREDUMP_SCRIPT "/tmp/core_gz.sh"
#define RM_CFG_PATH_CORE_PATTERN   "/proc/sys/kernel/core_pattern"

#define RM_CFG_PATH_GPIO_ROOT      "/sys/class/gpio"
#define RM_CFG_PATH_USB_POOLS      "/sys/devices/platform/ci_hdrc/pools"
#define RM_CFG_USB_POOL_KEY        "ci13xxx_td"

#define RM_CFG_PATH_SYSCTL_CORE_RMEM_DEFAULT "/proc/sys/net/core/rmem_default"
#define RM_CFG_PATH_SYSCTL_CORE_WMEM_DEFAULT "/proc/sys/net/core/wmem_default"
#define RM_CFG_PATH_SYSCTL_CORE_RMEM_MAX     "/proc/sys/net/core/rmem_max"
#define RM_CFG_PATH_SYSCTL_CORE_WMEM_MAX     "/proc/sys/net/core/wmem_max"
#define RM_CFG_PATH_SYSCTL_UDP_MEM           "/proc/sys/net/ipv4/udp_mem"

/* Values written by svrsock_config_socket(); exact strings from wifiapp. */
#define RM_CFG_SYSCTL_SOCK_MEM_VALUE "3407872"
#define RM_CFG_SYSCTL_UDP_MEM_VALUE  "178926 238571 4194304"
#define RM_CFG_SOCKET_BUFFER_SIZE    0x100000u /* 1 MiB, as in the golden app */

/* ------------------------------------------------------------------ */
/* Networking                                                          */
/* ------------------------------------------------------------------ */

#define RM_CFG_PEER_IP              RM_IP4(192, 168, 1, 2)
#define RM_CFG_LOG_BINARY_IP        RM_IP4(192, 168, 1, 4)

/* udp server socket: bind :60000, peer 192.168.1.2:0xf295 */
#define RM_CFG_UDP_SERVER_PORT      60000u
#define RM_CFG_UDP_SERVER_PEER_PORT 0xf295u /* 62101 */

/* rmtool socket: bind :60001, peer 192.168.1.2:0xf30e */
#define RM_CFG_UDP_RMTOOL_PORT      60001u /* 0xea61 */
#define RM_CFG_UDP_RMTOOL_PEER_PORT 0xf30eu /* 62222 */

/* text/binary remote log sockets */
#define RM_CFG_UDP_LOG_TEXT_PORT     0xf296u /* 62102 */
#define RM_CFG_UDP_LOG_BINARY_PORT   0xf297u /* 62103 */

/* UNIX datagram IPC endpoint used by rm_deamon. */
#define RM_CFG_IPC_SUN_PATH_COPY_LEN 0x6bu /* 107: golden strncpy length */
#define RM_CFG_IPC_SOCKADDR_LEN      0x6eu /* 110: sizeof(struct sockaddr_un) */

/* HTTP API server (distributed control mode) */
#define RM_CFG_HTTP_API_PORT         8080u
#define RM_CFG_HTTP_API_MODE_PATH    RM_CFG_DIR_CONFIG "/api_mode"
#define RM_CFG_WS_API_PORT           8081u
#define RM_CFG_API_USB_IFACE         "usb0"
#define RM_CFG_API_USB_ADDR          "192.168.77.1"

/* ------------------------------------------------------------------ */
/* UART / USB serial                                                   */
/* ------------------------------------------------------------------ */

#define RM_CFG_SERIAL_BAUD       2000000u
#define RM_CFG_SERIAL_DATA_BITS  8u
#define RM_CFG_SERIAL_PARITY     'N'
#define RM_CFG_SERIAL_STOP_BITS  1u

/* usb_loop_handler() pool high/low water marks. */
#define RM_CFG_USB_POOL_HIGH 0x22 /* > 34 triggers a USB reset */
#define RM_CFG_USB_POOL_LOW  0x23 /* < 35 clears the reset state */

/* ------------------------------------------------------------------ */
/* OLED  (/dev/rm_oled, major 260 minor 1)                             */
/* ------------------------------------------------------------------ */

#define RM_CFG_OLED_FRAME_SIZE 1024u
#define RM_OLED_IOCTL_INIT     0x20006b00u /* re-init + full-on frame */
#define RM_OLED_IOCTL_LOGO     0x20006b01u /* draw built-in LOGO_BMP */
#define RM_OLED_IOCTL_CS_ON    0x20006b02u /* gpio17 = 0 */
#define RM_OLED_IOCTL_CS_OFF   0x20006b03u /* gpio17 = 1 */

/* ------------------------------------------------------------------ */
/* ATSHA204A (/dev/rm_atsha204a, major 261 minor 1)                    */
/* ------------------------------------------------------------------ */

#define RM_CFG_ATSHA_IOCTL_WAKE 0x80046b01u
#define RM_CFG_ATSHA_WAKE_DELAY_MS 3u
#define RM_CFG_ATSHA_I2C_WRITE_ADDR 0xC8u
#define RM_CFG_ATSHA_I2C_READ_ADDR  0xC9u

/* Expected 4-byte wake token and success status packet. */
#define RM_CFG_ATSHA_WAKE_B0 0x04u
#define RM_CFG_ATSHA_WAKE_B1 0x11u
#define RM_CFG_ATSHA_WAKE_B2 0x33u
#define RM_CFG_ATSHA_WAKE_B3 0x43u
#define RM_CFG_ATSHA_OK_B0   0x04u
#define RM_CFG_ATSHA_OK_B1   0x00u
#define RM_CFG_ATSHA_OK_B2   0x03u
#define RM_CFG_ATSHA_OK_B3   0x40u

/* ATCA opcodes used by the mock responder (full set in the kernel report). */
#define RM_CFG_ATCA_OP_PAUSE       0x01u
#define RM_CFG_ATCA_OP_READ        0x02u
#define RM_CFG_ATCA_OP_MAC         0x08u
#define RM_CFG_ATCA_OP_HMAC        0x11u
#define RM_CFG_ATCA_OP_WRITE       0x12u
#define RM_CFG_ATCA_OP_GENDIG      0x15u
#define RM_CFG_ATCA_OP_NONCE       0x16u
#define RM_CFG_ATCA_OP_LOCK        0x17u
#define RM_CFG_ATCA_OP_RANDOM      0x1bu
#define RM_CFG_ATCA_OP_DERIVEKEY   0x1cu
#define RM_CFG_ATCA_OP_UPDATE_EXTRA 0x20u
#define RM_CFG_ATCA_OP_COUNTER     0x24u
#define RM_CFG_ATCA_OP_CHECKMAC    0x28u
#define RM_CFG_ATCA_OP_INFO        0x30u
#define RM_CFG_ATCA_OP_GENKEY      0x40u
#define RM_CFG_ATCA_OP_SIGN        0x41u
#define RM_CFG_ATCA_OP_ECDH        0x43u
#define RM_CFG_ATCA_OP_VERIFY      0x45u
#define RM_CFG_ATCA_OP_PRIVWRITE   0x46u
#define RM_CFG_ATCA_OP_SHA         0x47u

/* Response lengths requested by the golden app (kernel README section 3.6). */
#define RM_CFG_ATSHA_RSP_OK        4u
#define RM_CFG_ATSHA_RSP_DATA32    0x23u /* 35: count + 32 data + CRC16 */
#define RM_CFG_ATSHA_RSP_COUNTER   7u
#define RM_CFG_ATSHA_RSP_GENKEY    0x4bu /* 75 */
#define RM_CFG_ATSHA_RSP_SIGN      0x43u /* 67: count + 64 sig + CRC16 */
#define RM_CFG_ATSHA_RSP_VERIFY    4u
#define RM_CFG_ATSHA_RSP_INFO      7u

/* Read word addresses used for lock probing (kernel README 3.7). */
#define RM_CFG_ATSHA_ADDR_SERIAL   0x0000u
#define RM_CFG_ATSHA_ADDR_LOCK     0x0015u
#define RM_CFG_ATSHA_ADDR_SLOT_LOCK 0x0016u
#define RM_CFG_ATSHA_UNLOCKED_BYTE 0x55u /* 'U' */

/* ------------------------------------------------------------------ */
/* IR receiver (/dev/rm_gpio_ir, major 98 minor 0)                     */
/* ------------------------------------------------------------------ */

#define RM_CFG_IR_IOCTL_START 0x20005300u
#define RM_CFG_IR_IOCTL_STOP  0x20005301u
#define RM_CFG_IR_RECORD_SIZE 8u
#define RM_CFG_IR_TYPE_DATA   1u /* NEC data frame */
#define RM_CFG_IR_TYPE_REPEAT 2u /* NEC repeat frame */
/* Driver kfifo is 0x20 bytes = four 8-byte records. */
#define RM_CFG_IR_QUEUE_DEPTH 4u

/* ------------------------------------------------------------------ */
/* GPIO keys (/sys/class/gpio)                                         */
/* ------------------------------------------------------------------ */

#define RM_CFG_GPIO_KEY_COUNT 4u
#define RM_CFG_GPIO_KEY0_PIN  11u /* 0x0b */
#define RM_CFG_GPIO_KEY1_PIN  12u /* 0x0c */
#define RM_CFG_GPIO_KEY2_PIN  14u /* 0x0e */
#define RM_CFG_GPIO_KEY3_PIN  16u /* 0x10 */

/* gpio_edge() mode indices (string table: none/rising/falling/both). */
#define RM_CFG_GPIO_EDGE_NONE    0
#define RM_CFG_GPIO_EDGE_RISING  1
#define RM_CFG_GPIO_EDGE_FALLING 2
#define RM_CFG_GPIO_EDGE_BOTH    3

/* Debounce thresholds from key_scan() (tick counts, one call per poll). */
#define RM_CFG_KEY_LONG_PRESS_TICKS 0x50u
#define RM_CFG_KEY_REPEAT_TICKS     0x28u
#define RM_CFG_KEY_REPEAT2_TICKS    0x14u
#define RM_CFG_KEY_EV_RELEASE       0x01u
#define RM_CFG_KEY_EV_SHORT         0x10u
#define RM_CFG_KEY_EV_LONG          0x20u
#define RM_CFG_KEY_EV_LONG_RELEASE  0x21u
#define RM_CFG_KEY_EV_HOLD          0x02u

/* ------------------------------------------------------------------ */
/* Wi-Fi                                                               */
/* ------------------------------------------------------------------ */

#define RM_CFG_WIFI_IFACE        "wlan0"
#define RM_CFG_WIFI_WPA_IFACE    "nl80211"
#define RM_CFG_WIFI_SCAN_CMD     "iwinfo"
#define RM_CFG_SIOCGIFADDR       0x8915
#define RM_CFG_SIOCGIFHWADDR     0x8927

/* ------------------------------------------------------------------ */
/* NTP (busybox ntpd, exact argv built by ntp_build_start_cmd)         */
/* ------------------------------------------------------------------ */

#define RM_CFG_NTP_PROGRAM "ntpd"

/* ------------------------------------------------------------------ */
/* Persistent parameter store (cluster_08_sysparam.c)                  */
/* ------------------------------------------------------------------ */

#define RM_CFG_PARAM_RECORD_SIZE  12u /* {u32 next_off; u32 rec_size; u32 id} BE */
#define RM_CFG_PARAM_FILE_MODE    0644
#define RM_CFG_PARAM_ID_SYSPARAM  1u
#define RM_CFG_PARAM_ID_FACTORY   0x0du
#define RM_CFG_SYSPARAM_BLOCK_SIZE 0x54u
#define RM_CFG_SYSPARAM_FORMAT_MAGIC 0x18u
#define RM_CFG_FACTORY_PARAM_MAGIC 0x7e5u
#define RM_CFG_LOADER_PARAM_READ_LEN 10u /* two native u32 words */

/* ------------------------------------------------------------------ */
/* Misc                                                                */
/* ------------------------------------------------------------------ */

#define RM_CFG_COREDUMP_MAX_FILES 10u
#define RM_CFG_TMP_PATH_LEN       128u

/* ABI/format sanity checks. */
RM_STATIC_ASSERT(RM_CFG_PARAM_RECORD_SIZE == 12u, param_record_is_12_bytes);
RM_STATIC_ASSERT(RM_CFG_OLED_FRAME_SIZE == 1024u, oled_frame_is_1024_bytes);
RM_STATIC_ASSERT(RM_CFG_IR_RECORD_SIZE == 8u, ir_record_is_8_bytes);
RM_STATIC_ASSERT(RM_CFG_ATSHA_RSP_DATA32 == 35u, atsha_data32_response_is_35);

#endif /* RM_CONFIG_H */
