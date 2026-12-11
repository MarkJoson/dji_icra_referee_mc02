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
#include <unistd.h>

#include "rm/api/api_mode.h"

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

int main(int argc, char **argv)
{
    rm_app_t *app;
    rm_app_cfg_t cfg;
    int restart = 0;

    (void)argc;

    (void)signal(SIGINT, on_signal);
    (void)signal(SIGTERM, on_signal);
    (void)signal(SIGPIPE, SIG_IGN);

    memset(&cfg, 0, sizeof(cfg));
    cfg.lifecycle = on_lifecycle;
    rm_api_mode_load_config();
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
    while (!g_stop_flag && !(restart = rm_app_poll_api(app))) {
        rm_sleep_ms(rm_api_mode_enabled() ? 10u : 100u);
    }
    (void)rm_app_stop(app);
    rm_app_destroy(app);
    if (restart) {
        execv("/proc/self/exe", argv);
        perror("wifiapp_v2: restart");
        return 1;
    }
    if (g_reboot_requested) {
        int rc = system("reboot");

        (void)rc;
    }
    return 0;
}
