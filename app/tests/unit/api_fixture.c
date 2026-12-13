/* Host-only loopback fixture for the public REST and WS contract tests. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#include "rm/api/api_server.h"
#include "rm/app/context.h"
#include "rm/osal/osal.h"

static volatile sig_atomic_t stopped;

static void finish(int signal_number)
{
    (void)signal_number;
    stopped = 1;
}

int main(int argc, char **argv)
{
    rm_app_cfg_t app_cfg = {0};
    rm_api_server_cfg_t cfg = {0};
    rm_api_status_t status = {0};
    rm_game_ctx_t game_ctx = {0};
    rm_app_t *app;
    rm_api_server_t *api;

    if (argc != 5) {
        return 2;
    }
    app_cfg.param_path = argv[1];
    app_cfg.loader_param_path = argv[2];
    app_cfg.skip_hmi = 1;
    app = rm_app_create_with(&app_cfg);
    if (app == NULL) {
        return 2;
    }
    cfg.address = getenv("MC02_TEST_BIND");
    cfg.config_volatile = getenv("MC02_TEST_VOLATILE") != NULL;
    cfg.port = (uint16_t)strtoul(argv[3], NULL, 10);
    cfg.ws_port = (uint16_t)strtoul(argv[4], NULL, 10);
    cfg.game_state = rm_app_game_state(app);
    cfg.robot_cfg = rm_app_robot_cfg(app);
    cfg.sysparam = rm_app_sysparam(app);
    cfg.errno_db = rm_app_errno_db(app);
    cfg.power_shooter = rm_app_power(app);
    cfg.light_mgr = rm_app_light(app);
    game_ctx.state = cfg.game_state;
    game_ctx.robot_cfg = cfg.robot_cfg;
    game_ctx.sysparam = cfg.sysparam;
    game_ctx.power = cfg.power_shooter;
    cfg.armor_ir = rm_app_armor(app);
    rm_api_mode_set_enabled(1);
    rm_game_enter_offline_mode(&game_ctx);
    rm_game_state_set_shoot_heat(cfg.game_state, 0u, 25.0f);
    rm_shooter_set_heat(cfg.power_shooter, 0u, 25.0f);
    api = rm_api_server_create(&cfg);
    if (api == NULL || rm_api_server_start(api) != RM_OK) {
        if (api != NULL) {
            (void)fprintf(stderr, "%s\n", rm_api_server_error_msg(api));
        }
        rm_api_server_destroy(api);
        rm_app_destroy(app);
        return 3;
    }
    (void)signal(SIGTERM, finish);
    status.enabled = 1;
    status.usb = getenv("MC02_TEST_USB_UP") != NULL ? RM_API_USB_UP : RM_API_USB_DOWN;
    status.service = RM_API_SERVICE_ON;
    while (!stopped) {
        status.clients = (unsigned)rm_api_server_ws_client_count(api);
        rm_api_server_set_status(api, &status);
        rm_api_server_poll(api, 5);
        rm_light_mgr_step(cfg.light_mgr, rm_now_ms());
    }
    rm_api_server_destroy(api);
    rm_app_destroy(app);
    return 0;
}
