/*
 * RM MC02 v2 - Linux HAL private definitions.
 */
#ifndef RM_HAL_LINUX_INTERNAL_H
#define RM_HAL_LINUX_INTERNAL_H

#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>

#include "rm/hal/hal.h"

typedef struct rm_linux_ctx {
    uint32_t usb_reset_count;
    rm_hal_udp_t *log_text;
    rm_hal_udp_t *log_binary;
    struct rm_hal_serial *serials;
    pid_t wifi_event_pid;
    int wifi_event_fd;
    char wifi_event_buf[512];
    size_t wifi_event_len;
} rm_linux_ctx_t;

struct rm_hal_serial {
    rm_hal_t *hal;
    struct rm_hal_serial *next;
    int fd;
    rm_serial_id_t id;
};

struct rm_hal_udp {
    rm_hal_t *hal;
    int fd;
    rm_udp_role_t role;
    struct sockaddr_in peer;
};

struct rm_hal_ipc {
    int srv_fd;
    int cli_fd;
    struct sockaddr_un srv_addr;
};

struct rm_hal_oled {
    int fd;
};

struct rm_hal_atsha {
    int fd;
};

struct rm_hal_ir {
    int fd;
    int running;
};

/* Cross-file helpers. */
rm_err_t rm_linux_serial_setup(int fd, uint32_t baud, uint8_t data_bits,
                               char parity, uint8_t stop_bits);
void rm_linux_sys_shutdown(rm_hal_t *hal);

#endif /* RM_HAL_LINUX_INTERNAL_H */
