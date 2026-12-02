/*
 * RM MC02 v2 - wifiapp_v2 entry point.
 *
 * Boots the application context, runs until SIGINT/SIGTERM and then tears
 * every subsystem down in order.  SIGPIPE is ignored so that a vanished
 * UDP peer or IPC socket cannot terminate the process.
 */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/app/context.h"
#include "rm/osal/osal.h"

static volatile sig_atomic_t g_stop_flag;
static volatile sig_atomic_t g_reboot_requested;

static void on_signal(int signo)
{
    (void)signo;
    g_stop_flag = 1;
}

/* Clean supervisor lifecycle hook: exit the loop, optionally reboot. */
static void on_lifecycle(void *user, int action)
{
    (void)user;
    g_stop_flag = 1;
    if (action == 1) {
        g_reboot_requested = 1;
    }
}

int main(void)
{
    rm_app_t *app;
    rm_app_cfg_t cfg;

    (void)signal(SIGINT, on_signal);
    (void)signal(SIGTERM, on_signal);
    (void)signal(SIGPIPE, SIG_IGN);

    memset(&cfg, 0, sizeof(cfg));
    cfg.lifecycle = on_lifecycle;
    app = rm_app_create_with(&cfg);
    if (app == NULL) {
        (void)fprintf(stderr, "wifiapp_v2: application init failed\n");
        return 1;
    }
    if (rm_app_start(app) != RM_OK) {
        (void)fprintf(stderr, "wifiapp_v2: application start failed\n");
        rm_app_destroy(app);
        return 1;
    }
    while (!g_stop_flag) {
        rm_sleep_ms(100u);
    }
    (void)rm_app_stop(app);
    rm_app_destroy(app);
    if (g_reboot_requested) {
        int rc = system("reboot");

        (void)rc;
    }
    return 0;
}
