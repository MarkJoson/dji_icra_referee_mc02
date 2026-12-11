#ifndef RM_API_API_MODE_H
#define RM_API_API_MODE_H

#include <stdint.h>

#include "rm/types.h"

typedef enum rm_api_usb {
    RM_API_USB_DOWN,
    RM_API_USB_NO_IP,
    RM_API_USB_UP
} rm_api_usb_t;

typedef enum rm_api_service {
    RM_API_SERVICE_WAIT,
    RM_API_SERVICE_START,
    RM_API_SERVICE_ON,
    RM_API_SERVICE_ERR
} rm_api_service_t;

typedef struct rm_api_status {
    int enabled;
    rm_api_usb_t usb;
    rm_api_service_t service;
    unsigned clients;
    unsigned restart_seconds;
    char error[32];
} rm_api_status_t;

int rm_api_mode_enabled(void);
void rm_api_mode_set_enabled(int enabled);
void rm_api_mode_load_config(void);
rm_err_t rm_api_mode_save_config(int enabled);

#endif
