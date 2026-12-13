/*
 * RM MC02 v2 - application supervisor.
 *
 * Owns and wires every subsystem.  The graph is created in topological
 * order and torn down in reverse; start() brings the protocol engine up
 * first (L2), then the domain services (L3) and finally the L4
 * application modules.
 */
#include "rm/app/context.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "rm/core/log.h"
#include "rm/api/api_mode.h"
#ifdef RM_ENABLE_HTTP_API
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

#include "rm/api/api_server.h"
#include "rm/proto/cmd_ids.h"
#include "cJSON.h"
#endif
#include "rm/osal/osal.h"
#include "rm/osal/proc_exec.h"

struct rm_app {
    rm_app_cfg_t cfg;
    rm_hal_t *hal;
    int owns_hal;

    rm_proto_engine_t *engine;
    rm_event_bus_t *bus;

    rm_kv_t *kv; /* one shared param.dat handle, owned here */
    rm_sysparam_t *sysparam;
    rm_robot_cfg_t *robot_cfg;
    rm_game_state_t *game_state;
    rm_game_ctx_t game_ctx;
    rm_power_shooter_t *power;
    rm_errno_db_t *errno_db;
    rm_light_mgr_t *light;
    rm_armor_ir_t *armor;
    rm_camera_vtm_t *camera;
    rm_atsha_svc_t *atsha;
    rm_module_mon_t *module_mon;
    rm_game_mon_t *game_mon;
    rm_hp_engine_t *hp;

    rm_student_if_t *student_if;
    rm_autotest_t *autotest;
    rm_linktest_t *linktest;
    rm_housekeep_t *housekeep;
    rm_hmi_t *hmi;

#ifdef RM_ENABLE_HTTP_API
    rm_api_server_t *api;
    int api_request;
    uint64_t api_probe_ms;
    uint64_t api_retry_ms;
    uint64_t api_restart_ms;
#endif
    int started;
    int lifecycle_last;
    unsigned lifecycle_count;

    /*
     * Golden debug_log_init() configuration snapshot (cluster_08_sysparam
     * init): module id = robot type, source id = robot id, log code 1,
     * severity/flags 0, arg6 = 0x00010001 and arg7 = byte-swapped app
     * version.  debug_log() renders exactly these fields in the 0x002C
     * semicolon header.
     */
    uint8_t log_robot_type;
    uint8_t log_robot_id;
    uint32_t log_app_version_be;
};

#ifdef RM_ENABLE_HTTP_API
static rm_api_status_t app_api_status(void *user)
{
    rm_app_t *app = user;

    return rm_api_server_status(app->api);
}

static void app_api_request(void *user)
{
    rm_app_t *app = user;

    __atomic_store_n(&app->api_request, 1, __ATOMIC_RELEASE);
}

static rm_api_usb_t app_api_probe_usb(void)
{
    struct ifreq req;
    int fd = socket(AF_INET, SOCK_DGRAM | SOCK_CLOEXEC, 0);
    rm_api_usb_t status = RM_API_USB_DOWN;

    if (fd < 0) {
        return status;
    }
    memset(&req, 0, sizeof(req));
    (void)snprintf(req.ifr_name, sizeof(req.ifr_name), "%s", RM_CFG_API_USB_IFACE);
    if (ioctl(fd, SIOCGIFFLAGS, &req) == 0 &&
        (req.ifr_flags & (IFF_UP | IFF_RUNNING)) == (IFF_UP | IFF_RUNNING)) {
        status = RM_API_USB_NO_IP;
        if (ioctl(fd, SIOCGIFADDR, &req) == 0) {
            struct sockaddr_in ip;

            memcpy(&ip, &req.ifr_addr, sizeof(ip));
            if (ip.sin_addr.s_addr == inet_addr(RM_CFG_API_USB_ADDR)) {
                status = RM_API_USB_UP;
            }
        }
    }
    (void)close(fd);
    return status;
}
static void app_api_settled(void *user, uint32_t topic, uint8_t channel,
                            uint8_t detail, float metric, int32_t before, int32_t after)
{
    rm_app_t *app = user;
    cJSON *event = cJSON_CreateObject();
    const char *type;

    if (topic == RM_CMD_ARMOR_HIT) {
        type = "armor_hit";
        cJSON_AddNumberToObject(event, "slot", channel);
        cJSON_AddNumberToObject(event, "armor_id", channel + 1u);
        cJSON_AddNumberToObject(event, "armor_type", detail);
        cJSON_AddNumberToObject(event, "damage", before - after);
        cJSON_AddNumberToObject(event, "hit_value", metric);
    } else if (topic == RM_EVT_SHOOTER_HURT) {
        type = "shooter_violation";
        cJSON_AddNumberToObject(event, "channel", channel);
        cJSON_AddNumberToObject(event, "flags", detail);
        cJSON_AddStringToObject(event, "violation_type",
                               detail == 1u ? "speed_exceeded" :
                               detail == 2u ? "heat_exceeded" :
                               detail == 4u ? "frequency_exceeded" : "multiple");
        cJSON_AddNumberToObject(event, "heat", rm_shooter_get_heat(app->power, channel));
        cJSON_AddNumberToObject(event, "heat_limit",
                               rm_shooter_get_heat_threshold(app->power, channel));
        cJSON_AddNumberToObject(event, "penalty", before - after);
    } else {
        type = "power_violation";
        cJSON_AddNumberToObject(event, "hurt_percent", metric);
        cJSON_AddNumberToObject(event, "penalty", before - after);
    }
    cJSON_AddNumberToObject(event, "hp_before", before);
    cJSON_AddNumberToObject(event, "hp_after", after);
    rm_api_server_event(app->api, type, event, rm_api_timestamp_ms());
}

static void app_api_module_offline(void *user, uint8_t module)
{
    rm_app_t *app = user;
    cJSON *event = cJSON_CreateObject();

    cJSON_AddNumberToObject(event, "id", module);
    cJSON_AddStringToObject(event, "name", rm_module_name_str(module));
    rm_api_server_event(app->api, "module_offline", event, rm_api_timestamp_ms());
}
#endif

int rm_app_poll_api(rm_app_t *app)
{
#ifdef RM_ENABLE_HTTP_API
    rm_api_status_t status = rm_api_server_status(app->api);
    uint64_t now = rm_now_ms();
    int requested = __atomic_exchange_n(&app->api_request, 0, __ATOMIC_ACQ_REL);
    int enabled = rm_api_mode_enabled();

    if (requested && !enabled) {
        if (rm_api_mode_save_config(1) == RM_OK) {
            rm_game_mon_enable_api(app->game_mon);
            enabled = 1;
            if (rm_game_state_get_work_mode(app->game_state) == 0u) {
                rm_game_enter_offline_mode(&app->game_ctx);
            }
#ifdef __mips__
            {
                const char *argv[] = {"killall", "-q", "wpa_supplicant", "udhcpc", NULL};

                (void)rm_proc_run(argv, 1000u, NULL);
            }
#endif
        } else {
            (void)snprintf(status.error, sizeof(status.error), "Save mode failed");
        }
    } else if (requested && enabled && app->api_restart_ms == 0u) {
        if (rm_api_mode_save_config(0) == RM_OK) {
            app->api_restart_ms = now + 5000u;
            status.error[0] = '\0';
        } else {
            (void)snprintf(status.error, sizeof(status.error), "Save mode failed");
        }
    }
    if (status.enabled != enabled) {
        status.error[0] = '\0';
        app->api_retry_ms = 0u;
        app->api_probe_ms = 0u;
    }
    status.enabled = enabled;
    if (now >= app->api_probe_ms) {
        status.usb = app_api_probe_usb();
        app->api_probe_ms = now + (enabled ? 250u : 1000u);
    }
    if (app->api_restart_ms != 0u) {
        if (now >= app->api_restart_ms) {
            return 1;
        }
        status.restart_seconds = (unsigned)((app->api_restart_ms - now + 999u) / 1000u);
    }

    if (enabled) {
        if (!rm_api_server_is_running(app->api) && now >= app->api_retry_ms) {
            status.service = RM_API_SERVICE_START;
            rm_api_server_set_status(app->api, &status);
            if (rm_api_server_start(app->api) != RM_OK) {
                status.service = RM_API_SERVICE_ERR;
                app->api_retry_ms = now + 1000u;
                (void)snprintf(status.error, sizeof(status.error), "%s",
                               rm_api_server_error_msg(app->api));
                rm_log_warn("API: %s", status.error);
            } else {
                status.service = RM_API_SERVICE_ON;
                status.error[0] = '\0';
            }
        }
    } else {
        rm_api_server_stop(app->api);
        status.service = RM_API_SERVICE_WAIT;
        status.clients = 0u;
    }
    rm_api_server_set_status(app->api, &status);
    if (rm_api_server_is_running(app->api)) {
        rm_api_server_poll(app->api, 10);
        status.clients = (unsigned)rm_api_server_ws_client_count(app->api);
        rm_api_server_set_status(app->api, &status);
    } else {
        rm_sleep_ms(enabled ? 10u : 100u);
    }
#else
    RM_UNUSED(app);
    rm_sleep_ms(100u);
#endif
    return 0;
}

static void app_lifecycle_request(rm_app_t *app, int action)
{
    if (app == NULL) {
        return;
    }
    app->lifecycle_last = action == RM_APP_LIFECYCLE_REBOOT ? 2 : 1;
    app->lifecycle_count++;
    if (app->cfg.lifecycle != NULL) {
        app->cfg.lifecycle(app->cfg.lifecycle_user, action);
    }
}

static void app_lifecycle_exit(void *user)
{
    app_lifecycle_request((rm_app_t *)user, RM_APP_LIFECYCLE_EXIT);
}

static void app_lifecycle_reboot(void *user)
{
    app_lifecycle_request((rm_app_t *)user, RM_APP_LIFECYCLE_REBOOT);
}

static void app_lifecycle_restart(void *user)
{
    app_lifecycle_request((rm_app_t *)user, RM_APP_LIFECYCLE_RESTART);
}

/* ------------------------------------------------------------------ */
/* Cross-module hooks                                                  */
/* ------------------------------------------------------------------ */

static void app_coredump_persist(void *user, int enable);
static void app_sync_identity(rm_app_t *app);

static void app_sync_identity_hook(void *user)
{
    app_sync_identity((rm_app_t *)user);
}

int rm_app_link_policy(void *user, uint8_t port)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->housekeep == NULL) {
        return 1;
    }
    return rm_housekeep_link_allowed(app->housekeep, port);
}

static int app_wifi_connected(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_connected(app->housekeep)
               : 0;
}

static int app_wifi_setup_type(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_setup_ssid_type(app->housekeep)
               : 0;
}

static int app_wifi_cur_type(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_cur_ssid_type(app->housekeep)
               : 0;
}

static int app_wifi_rssi(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_rssi(app->housekeep)
               : 0;
}

static uint8_t app_wifi_rssi_u8(void *user)
{
    int value = app_wifi_rssi(user);

    return (uint8_t)(value < 0 ? 0 : (value > 255 ? 255 : value));
}

static void app_wifi_scan_start(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->housekeep != NULL) {
        (void)rm_housekeep_wifi_scan_start(app->housekeep);
    }
}

static int app_wifi_scan_status(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_scan_status(app->housekeep)
               : 0;
}

static void app_wifi_scan_test_set(void *user, uint8_t mode)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->housekeep != NULL) {
        rm_housekeep_wifi_scan_test_set(app->housekeep, mode);
    }
}

/* 0x1414[13] language_update(): live HMI relabel, wired after HMI create. */
static void app_language_update(void *user, int lang_index)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->hmi != NULL) {
        rm_hmi_set_language(app->hmi, lang_index);
    }
}

static uint32_t app_wifi_scan_count(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_scan_count(app->housekeep)
               : 0u;
}

static const char *app_wifi_scan_ssid(void *user, uint32_t index)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_scan_ssid(app->housekeep, index)
               : "";
}

static const char *app_wifi_ssid(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_ssid(app->housekeep)
               : "";
}

static int app_wifi_signal(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_signal(app->housekeep)
               : 0;
}

static int app_wifi_rate(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->housekeep != NULL
               ? rm_housekeep_wifi_rate(app->housekeep)
               : 0;
}

static int app_wifi_get_ip(void *user, uint8_t out[4])
{
    rm_app_t *app = (rm_app_t *)user;

    if (out == NULL) {
        return -1;
    }
    memset(out, 0, 4u);
    if (app == NULL || app->hal == NULL ||
        app->hal->ops->wifi_get_ip == NULL) {
        return -1;
    }
    return app->hal->ops->wifi_get_ip(app->hal, out) == RM_OK ? 0 : -1;
}

static int app_wifi_get_mac(void *user, uint8_t out[6])
{
    rm_app_t *app = (rm_app_t *)user;

    if (out == NULL) {
        return -1;
    }
    memset(out, 0, 6u);
    if (app == NULL || app->hal == NULL ||
        app->hal->ops->wifi_get_mac == NULL) {
        return -1;
    }
    return app->hal->ops->wifi_get_mac(app->hal, out) == RM_OK ? 0 : -1;
}

/* ------------------------------------------------------------------ */
/* Homekeeping / coredump / country providers used by HMI pages         */
/* ------------------------------------------------------------------ */

static int app_coredump_enable_get(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL && app->sysparam != NULL
               ? (int)rm_sysparam_get_coredump_enable(app->sysparam)
               : 0;
}

static void app_coredump_enable_set(void *user, int enable)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->hal == NULL ||
        app->hal->ops->coredump_enable == NULL) {
        app_coredump_persist(user, enable);
        return;
    }
    (void)app->hal->ops->coredump_enable(app->hal, enable, 1);
}

static void app_coredump_clear(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->hal != NULL &&
        app->hal->ops->coredump_clear != NULL) {
        (void)app->hal->ops->coredump_clear(app->hal);
    }
}

static void app_coredump_test(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->hal == NULL) {
        return;
    }
    /*
     * coredump_test(): controlled dump-producing diagnostic.  The Linux
     * backend raises SIGSEGV to write a core file; the mock backend only
     * records the invocation so tests never terminate the process.
     */
    if (app->hal->ops->coredump_test != NULL) {
        (void)app->hal->ops->coredump_test(app->hal);
    }
}

static int app_coredump_info(void *user, uint32_t *count,
                             uint32_t *size_mb)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->hal == NULL ||
        app->hal->ops->coredump_info == NULL) {
        return -1;
    }
    return app->hal->ops->coredump_info(app->hal, count, size_mb) == RM_OK
               ? 0
               : -1;
}

static uint64_t app_coredump_free_space(void *user)
{
    rm_app_t *app = (rm_app_t *)user;
    uint64_t bytes = 0u;

    if (app != NULL && app->hal != NULL &&
        app->hal->ops->coredump_free_space != NULL) {
        (void)app->hal->ops->coredump_free_space(app->hal, &bytes);
    }
    return bytes;
}

static void app_light_on(void *user, int on)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->light == NULL) {
        return;
    }
    if (on) {
        rm_light_manager_on(app->light);
    } else {
        rm_light_manager_off(app->light);
    }
}

static void app_bullet_test(void *user, int on)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->light == NULL) {
        return;
    }
    if (on) {
        rm_light_manager_bullet_test_on(app->light);
    } else {
        rm_light_manager_bullet_test_off(app->light);
    }
}

static void app_prepare_work_mode(void *user, uint8_t work_mode)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL) {
        rm_game_prepare_work_mode(&app->game_ctx, work_mode);
    }
}

static void app_enter_offline_mode(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL) {
        rm_game_enter_offline_mode(&app->game_ctx);
    }
}

static void app_ui_enter_game_area(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->hmi != NULL) {
        (void)rm_ui_pages_enter(rm_hmi_pages(app->hmi), 1);
    }
}

static void app_send_kick_state(void *user, uint8_t state)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->module_mon != NULL) {
        rm_module_mon_send_kick_out_state(app->module_mon, state);
    }
}

static void app_send_robot_info(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->module_mon != NULL) {
        rm_module_mon_send_robot_info(app->module_mon, 0xffu, 0u, 0x1fu);
    }
}

static void app_wifi_connect_type(void *user, uint8_t ssid_type)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->housekeep != NULL) {
        rm_housekeep_connect_type(app->housekeep, ssid_type);
    }
}

static void app_wifi_connect_ssid(void *user, const char *ssid)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->housekeep != NULL) {
        rm_housekeep_connect_ssid(app->housekeep, ssid);
    }
}

static uint8_t app_wifi_setup_type_u8(void *user)
{
    int value = app_wifi_setup_type(user);

    return (uint8_t)(value < 0 ? 0 : (value > 255 ? 255 : value));
}

static int app_get_rootfs_version(void *user, char *out, size_t cap)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->hal == NULL ||
        app->hal->ops->sys_get_rootfs_version == NULL) {
        return -1;
    }
    return app->hal->ops->sys_get_rootfs_version(app->hal, out, cap);
}

/* 0x1406/0x1407 providers: real U-Boot env + board country switch. */
static uint32_t app_get_country_code(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->hal == NULL ||
        app->hal->ops->sys_get_country_code == NULL) {
        return 0u;
    }
    return app->hal->ops->sys_get_country_code(app->hal);
}

static uint32_t app_set_country_code(void *user, uint32_t code, int persist)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->hal == NULL ||
        app->hal->ops->sys_set_country_code == NULL) {
        return 0u;
    }
    /*
     * Golden module_mon_set_country_code_cb(): update the U-Boot env
     * (persist != 0) or the runtime /etc/robomaster/config/country_code
     * (persist == 0) and reply with the read-back value.  The Wi-Fi radio
     * reload (switch_to_country_code) belongs to the Wi-Fi setup path,
     * never to the 0x1406 reply callback.
     */
    return app->hal->ops->sys_set_country_code(app->hal, code, persist);
}

/* camera_update_channel() on work-mode transitions. */
static void app_camera_update(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->camera != NULL) {
        rm_camera_update_channel(app->camera);
    }
}

/* enter/leave kick-out: module_mon drops/restores 0x1600 + IR command. */
static void app_kick_out_active(void *user, int active)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->module_mon != NULL) {
        rm_module_mon_set_kick_out(app->module_mon, active);
    }
}

static void app_revive_progress(void *user, uint16_t progress)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->light != NULL) {
        rm_light_manager_set_revive_progress(app->light, progress);
    }
}

static void app_armor_reset_cfg(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->armor != NULL) {
        rm_armor_reset_cfg(app->armor);
    }
}

/* 0x0085: freeze the HMI and paint the updating tip. */
static void app_app_update_mode(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->hmi != NULL) {
        rm_hmi_show_update_screen(app->hmi);
    }
}

/* IR developer option: unhide/hide the HMI developer menu. */
static void app_developer_option_cmd(void *user, int enable)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->hmi != NULL) {
        rm_ui_pages_developer_option(rm_hmi_pages(app->hmi), enable);
    }
}

static uint8_t app_wifi_cur_type_u8(void *user)
{
    int value = app_wifi_cur_type(user);

    return (uint8_t)(value < 0 ? 0 : (value > 255 ? 255 : value));
}

/* set_coredump_enable(enable, persist != 0) sysparam half. */
static void app_coredump_persist(void *user, int enable)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app != NULL && app->sysparam != NULL) {
        rm_sysparam_set_coredump_enable(app->sysparam,
                                        enable != 0 ? 1u : 0u);
    }
}

/*
 * Production UDP remote log transport: text lines go to 0xF296
 * (192.168.1.2:62102) and binary records to 0xF297 (192.168.1.4:62103)
 * through the HAL log sockets.  Golden debug_log() drops severities above
 * its threshold (4), so FATAL-only records are not forwarded as text.
 */
#define APP_LOG_CMD_TEXT 0x002cu
#define APP_LOG_CMD_BINARY 0x002du
#define APP_LOG_RECEIVER_TEXT 0x82u   /* static route -> PERIPH_SVRSOCK_LOG */
#define APP_LOG_RECEIVER_BINARY 0x83u /* static route -> LOG_BINARY */

/*
 * Golden cluster_08_sysparam.c calls debug_log_severit_set(4); the
 * cluster_17_err_log.c debug_log() body only transmits when
 * severity <= that threshold.  Records above it are still written to the
 * local sinks (that happens before the remote callback), but must never
 * become a UDP 0x002C frame.
 */
#define APP_LOG_REMOTE_MAX_SEVERITY 4u

/* Golden debug_log() module-id table: {id, name}, 8 entries. */
static const char *app_log_module_name(uint8_t robot_type)
{
    switch (robot_type) {
    case 0x00u:
        return "Invalid";
    case 0x01u:
        return "Standard";
    case 0x02u:
        return "Hero";
    case 0x03u:
        return "Engineer";
    case 0x04u:
        return "Sentry";
    case 0x05u:
        return "Aerial";
    case 0x80u:
        return "Base";
    case 0xffu:
        return "All";
    default:
        return NULL;
    }
}

/*
 * Golden source table: {source id, severity class, name}, 12 entries.
 * debug_log_init(..., log_code=1, severity=0, flags=0, ...) makes the
 * lookup key (1, 0), i.e. the header's source field is always "MC02".
 */
typedef struct app_log_source_entry {
    uint8_t id;
    uint8_t severity_class;
    const char *name;
} app_log_source_entry_t;

static const app_log_source_entry_t k_app_log_sources[] = {
    {1u, 0u, "MC02"},  {2u, 0u, "AM02"}, {2u, 1u, "AM12"},
    {3u, 0u, "SM01"},  {3u, 1u, "SM11"}, {4u, 0u, "FI02"},
    {6u, 0u, "VT02"},  {6u, 1u, "VT12"}, {15u, 0u, "PM01"},
    {5u, 0u, "LI01"},  {14u, 0u, "UW01"}, {255u, 0u, "All"}
};

static const char *app_log_source_name(uint8_t id, uint8_t severity_class)
{
    size_t i;

    for (i = 0u; i < sizeof(k_app_log_sources) / sizeof(k_app_log_sources[0]);
         i++) {
        if (k_app_log_sources[i].id == id &&
            k_app_log_sources[i].severity_class == severity_class) {
            return k_app_log_sources[i].name;
        }
    }
    return NULL;
}

static rm_err_t app_log_remote(void *user, int binary,
                               const rm_log_meta_t *meta, const void *data,
                               size_t len)
{
    rm_app_t *app = (rm_app_t *)user;
    uint8_t frame[RM_PROTO_MAX_FRAME];
    uint8_t text[RM_PROTO_MAX_PAYLOAD];
    const void *payload = data;
    size_t payload_len = len;
    size_t total = 0u;
    rm_err_t rc;

    if (app == NULL || app->hal == NULL || app->engine == NULL ||
        app->hal->ops->log_remote_send == NULL ||
        (len > 0u && data == NULL)) {
        return RM_ERR_PARAM;
    }
    if (rm_api_mode_enabled()) {
#ifdef RM_ENABLE_HTTP_API
        if (!binary && app->api != NULL && meta != NULL && meta->severity >= RM_LOG_WARN) {
            cJSON *event = cJSON_CreateObject();
            char message[257];

            if (len > sizeof(message) - 1u) {
                len = sizeof(message) - 1u;
            }
            (void)snprintf(message, sizeof(message), "%.*s", (int)len,
                           data != NULL ? (const char *)data : "");
            cJSON_AddStringToObject(event, "level", meta->severity == RM_LOG_WARN ?
                                   "warn" : meta->severity == RM_LOG_ERROR ? "error" : "fatal");
            cJSON_AddStringToObject(event, "module", "wifiapp");
            cJSON_AddStringToObject(event, "message", message);
            rm_api_server_event(app->api, "log", event, rm_api_timestamp_ms());
        }
#endif
        return RM_OK;
    }
    if (!binary) {
        uint32_t severity = RM_LOG_ERROR;
        const char *module_name;
        const char *source_name;
        int prefix;

        /*
         * P0-3 / P1-11: reproduce debug_log_init() + debug_log() exactly.
         * The header fields are NOT the v2 call site (file/line/func):
         *   module name      <- robot type module table
         *   source id        <- robot id
         *   source name      <- source table[(log code 1, class 0)]
         *   flags            <- 0 (debug_log_init severity/flags = 0)
         *   arg6             <- 0x00010001 (debug_log_init literal)
         *   arg7             <- byte-swapped sysparam app version
         *   severity         <- debug_log() call argument
         * A module id absent from the golden 8-entry table makes
         * debug_log() return -1 without transmitting.
         */
        module_name = app_log_module_name(app->log_robot_type);
        source_name = app_log_source_name(1u, 0u);
        if (module_name == NULL || source_name == NULL) {
            return RM_OK;
        }
        if (meta != NULL) {
            severity = (uint32_t)meta->severity;
        }
        /*
         * Golden debug_log() gates the whole transmit path on
         * severity <= threshold, so FATAL (5) and above are suppressed
         * remotely instead of being clamped to ERROR.  Local logging has
         * already happened in log_emit_text() before this callback.
         */
        if (severity > APP_LOG_REMOTE_MAX_SEVERITY) {
            return RM_OK;
        }
        prefix = snprintf((char *)text, sizeof(text),
                          "%s;%d;%s;%d;%08x;%08x;%d;", module_name,
                          (int)app->log_robot_id, source_name, 0,
                          0x00010001u, (unsigned)app->log_app_version_be,
                          (int)severity);
        if (prefix < 0 || (size_t)prefix >= sizeof(text)) {
            return RM_ERR_NOMEM;
        }
        if (len > sizeof(text) - (size_t)prefix - 1u) {
            len = sizeof(text) - (size_t)prefix - 1u;
        }
        if (len > 0u) {
            memcpy(text + (size_t)prefix, data, len);
        }
        payload = text;
        payload_len = (size_t)prefix + len;
    }
    /*
     * Golden debug_log()/debug_log_binary(): sendcfg_receiver(0x82/0x83)
     * + protocol_send_v0(0x2C/0x2D).  Encode the complete v0 frame (CRC8
     * + CRC16) and hand it to the matching UDP log socket.
     */
    rc = rm_proto_encode_v0(app->engine,
                            binary ? APP_LOG_RECEIVER_BINARY
                                   : APP_LOG_RECEIVER_TEXT,
                            binary ? APP_LOG_CMD_BINARY : APP_LOG_CMD_TEXT,
                            payload, payload_len, frame, sizeof(frame),
                            &total);
    if (rc != RM_OK) {
        return rc;
    }
    return app->hal->ops->log_remote_send(app->hal, binary, frame, total);
}


static int app_server_sock_fd(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL ? rm_proto_engine_port_fd(app->engine,
                                                 RM_PROTO_PORT_SERVER)
                       : -1;
}

static int app_usb_fd(void *user)
{
    rm_app_t *app = (rm_app_t *)user;

    return app != NULL ? rm_proto_engine_port_fd(app->engine,
                                                 RM_PROTO_PORT_USB)
                       : -1;
}

/*
 * GPIO 0/1 are shared between the OLED SPI bus and the ATSHA I2C bus on
 * AR9342 (env/analysis/kernel/README.md sections 2.1 and 3.1).  Every
 * ATSHA transaction pauses OLED SPI traffic through the HMI bus mutex.
 */
static void app_oled_pause(void *user, int pause)
{
    rm_app_t *app = (rm_app_t *)user;

    if (app == NULL || app->hal == NULL) {
        return;
    }
    if (pause != 0) {
        if (app->hmi != NULL) {
            rm_hmi_oled_lock(app->hmi);
        }
        if (app->hal->ops->oled_disable != NULL) {
            (void)app->hal->ops->oled_disable(app->hal);
        }
    } else {
        if (app->hal->ops->oled_enable != NULL) {
            (void)app->hal->ops->oled_enable(app->hal);
        }
        if (app->hmi != NULL) {
            rm_hmi_oled_unlock(app->hmi);
        }
    }
}

/* ------------------------------------------------------------------ */
/* Configuration helpers                                               */
/* ------------------------------------------------------------------ */

static rm_err_t app_load_config(rm_app_t *app)
{
    uint8_t robot_type;

    robot_type = rm_sysparam_get_robot_type(app->sysparam);
    if (app->cfg.robot_type != 0u) {
        robot_type = app->cfg.robot_type;
    }
    if (robot_type == 0u) {
        robot_type = 1u;
    }
    if (rm_robot_cfg_load(app->robot_cfg, robot_type) != RM_OK) {
        if (rm_robot_cfg_load_default(app->robot_cfg, robot_type) != RM_OK) {
            return RM_ERR;
        }
    }
    /*
     * Cold boot must not synthesise a valid RobotCfgTab: the golden
     * RobotCfgTab_SetValid(1) happens only when a 0x0023 update is
     * accepted.  Loading the persisted defaults for HP/power is fine.
     */
    {
        rm_robot_health_cfg_t health;

        memset(&health, 0, sizeof(health));
        rm_robot_cfg_get_health(app->robot_cfg, &health);
        rm_game_state_set_cur_hp(app->game_state, health.cur_hp);
        rm_game_state_set_max_hp(app->game_state, health.max_hp);
    }
    /*
     * The server module (0x20) becomes online only when a module-state /
     * game-state packet from sender module type 0x80 arrives and
     * module_mon marks it online; never at boot.
     */
    return RM_OK;
}

static void app_game_ctx_init(rm_app_t *app)
{
    memset(&app->game_ctx, 0, sizeof(app->game_ctx));
    app->game_ctx.state = app->game_state;
    app->game_ctx.sysparam = app->sysparam;
    app->game_ctx.robot_cfg = app->robot_cfg;
    app->game_ctx.power = app->power;
    app->game_ctx.user = app;
    app->game_ctx.wifi_connect_type = app_wifi_connect_type;
    app->game_ctx.wifi_connect_ssid = app_wifi_connect_ssid;
    app->game_ctx.wifi_get_setup_type = app_wifi_setup_type_u8;
    app->game_ctx.wifi_get_cur_type = app_wifi_cur_type_u8;
    app->game_ctx.ui_enter_game_area = app_ui_enter_game_area;
    app->game_ctx.send_kick_state = app_send_kick_state;
    app->game_ctx.send_robot_info = app_send_robot_info;
    app->game_ctx.camera_update = app_camera_update;
    app->game_ctx.kick_out_active = app_kick_out_active;
    app->game_ctx.revive_progress = app_revive_progress;
    app->game_ctx.armor_reset_cfg = app_armor_reset_cfg;
    app->game_ctx.app_update_mode = app_app_update_mode;
}

/* ------------------------------------------------------------------ */
/* Create                                                              */
/* ------------------------------------------------------------------ */

static rm_err_t app_create_engine(rm_app_t *app)
{
    rm_proto_engine_cfg_t ecfg;
    uint8_t robot_type;
    uint8_t robot_id;

    robot_type = rm_sysparam_get_robot_type(app->sysparam);
    robot_id = rm_sysparam_get_robot_id(app->sysparam);
    if (app->cfg.robot_type != 0u) {
        robot_type = app->cfg.robot_type;
    }
    if (app->cfg.robot_id != 0u) {
        robot_id = app->cfg.robot_id;
    }
    memset(&ecfg, 0, sizeof(ecfg));
    ecfg.hal = app->hal;
    ecfg.link_policy = rm_app_link_policy;
    ecfg.link_policy_user = app;
    ecfg.robot_type = robot_type;
    ecfg.robot_id = robot_id;
    ecfg.module_type = app->cfg.module_type != 0u ? app->cfg.module_type
                                                  : 1u;
    ecfg.module_attr = app->cfg.module_attr;
    app->engine = rm_proto_engine_create(&ecfg);
    if (app->engine == NULL) {
        return RM_ERR_NOMEM;
    }
    app->bus = rm_proto_engine_bus(app->engine);
    return RM_OK;
}

static rm_err_t app_create_domains(rm_app_t *app)
{
    rm_power_shooter_cfg_t pcfg;
    rm_errno_db_cfg_t dcfg;
    rm_light_mgr_cfg_t lcfg;
    rm_armor_ir_cfg_t acfg;
    rm_camera_vtm_cfg_t ccfg;
    const char *cpuid_path = app->cfg.cpuid_path;
    const char *errno_path = app->cfg.errno_csv_path;

    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.engine = app->engine;
    app->power = rm_power_shooter_create(&pcfg);
    if (app->power == NULL) {
        return RM_ERR_NOMEM;
    }
    memset(&dcfg, 0, sizeof(dcfg));
    dcfg.game_state = app->game_state;
    app->errno_db = rm_errno_db_create(&dcfg);
    if (app->errno_db == NULL) {
        return RM_ERR_NOMEM;
    }
    if (errno_path == NULL) {
        errno_path = RM_CFG_PATH_MODULE_ERRNO;
    }
    (void)rm_errno_db_load_file(app->errno_db, errno_path);

    memset(&lcfg, 0, sizeof(lcfg));
    lcfg.bus = app->bus;
    lcfg.engine = app->engine;
    lcfg.sysparam = app->sysparam;
    lcfg.robot_cfg = app->robot_cfg;
    lcfg.game_state = app->game_state;
    lcfg.power = app->power;
    lcfg.errno_db = app->errno_db;
    app->light = rm_light_mgr_create(&lcfg);
    if (app->light == NULL) {
        return RM_ERR_NOMEM;
    }

    memset(&acfg, 0, sizeof(acfg));
    acfg.hal = app->hal;
    acfg.bus = app->bus;
    acfg.engine = app->engine;
    acfg.sysparam = app->sysparam;
    acfg.robot_cfg = app->robot_cfg;
    acfg.game_state = app->game_state;
    acfg.light = app->light;
    acfg.errno_db = app->errno_db;
    acfg.cpuid_path = cpuid_path;
    acfg.prepare_work_mode = app_prepare_work_mode;
    acfg.enter_offline_mode = app_enter_offline_mode;
    acfg.user = app;
    app->armor = rm_armor_ir_create(&acfg);
    if (app->armor == NULL) {
        return RM_ERR_NOMEM;
    }

    memset(&ccfg, 0, sizeof(ccfg));
    ccfg.engine = app->engine;
    ccfg.sysparam = app->sysparam;
    ccfg.robot_cfg = app->robot_cfg;
    ccfg.game_state = app->game_state;
    app->camera = rm_camera_vtm_create(&ccfg);
    if (app->camera == NULL) {
        return RM_ERR_NOMEM;
    }
    app->atsha = rm_atsha_svc_create(app->engine, app->hal);
    return app->atsha != NULL ? RM_OK : RM_ERR_NOMEM;
}

static rm_err_t app_create_services(rm_app_t *app)
{
    rm_module_mon_cfg_t mcfg;
    rm_game_mon_cfg_t gcfg;
    rm_hp_engine_cfg_t hcfg;

    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.bus = app->bus;
    hcfg.state = app->game_state;
    hcfg.robot_cfg = app->robot_cfg;
    hcfg.power = app->power;
#ifdef RM_ENABLE_HTTP_API
    hcfg.settled = app_api_settled;
    hcfg.user = app;
#endif
    app->hp = rm_hp_engine_create(&hcfg);
    if (app->hp == NULL) {
        return RM_ERR_NOMEM;
    }

    memset(&gcfg, 0, sizeof(gcfg));
    gcfg.bus = app->bus;
    gcfg.engine = app->engine;
    gcfg.hal = app->hal;
    gcfg.state = app->game_state;
    gcfg.robot_cfg = app->robot_cfg;
    gcfg.sysparam = app->sysparam;
    gcfg.power = app->power;
    gcfg.hooks = app->game_ctx;
    gcfg.wifi_connected = app_wifi_connected;
    gcfg.wifi_rssi = app_wifi_rssi_u8;
    gcfg.wifi_cur_type = app_wifi_cur_type;
    gcfg.wifi_setup_type = app_wifi_setup_type;
    app->game_mon = rm_game_mon_create(&gcfg);
    if (app->game_mon == NULL) {
        return RM_ERR_NOMEM;
    }

    memset(&mcfg, 0, sizeof(mcfg));
    mcfg.bus = app->bus;
    mcfg.engine = app->engine;
    mcfg.hal = app->hal;
    mcfg.sysparam = app->sysparam;
    mcfg.robot_cfg = app->robot_cfg;
    mcfg.game_state = app->game_state;
    mcfg.power = app->power;
    mcfg.armor = app->armor;
    mcfg.camera = app->camera;
    mcfg.light = app->light;
    mcfg.atsha = app->atsha;
    mcfg.errno_db = app->errno_db;
    mcfg.game_ctx = app->game_ctx;
    mcfg.get_rootfs_version = app_get_rootfs_version;
    mcfg.get_country_code = app_get_country_code;
    mcfg.set_country_code = app_set_country_code;
    mcfg.developer_option_cmd = app_developer_option_cmd;
    mcfg.server_sock_fd = app_server_sock_fd;
    mcfg.usb_fd = app_usb_fd;
#ifdef RM_ENABLE_HTTP_API
    mcfg.module_offline = app_api_module_offline;
#endif
    mcfg.user = app;
    app->module_mon = rm_module_mon_create(&mcfg);
    return app->module_mon != NULL ? RM_OK : RM_ERR_NOMEM;
}

static rm_err_t app_create_l4(rm_app_t *app)
{
    rm_student_if_cfg_t scfg;
    rm_autotest_cfg_t acfg;
    rm_linktest_cfg_t lcfg;
    rm_housekeep_cfg_t hcfg;
    rm_hmi_cfg_t ucfg;

    memset(&scfg, 0, sizeof(scfg));
    scfg.bus = app->bus;
    scfg.engine = app->engine;
    scfg.game_state = app->game_state;
    scfg.power = app->power;
    scfg.sysparam = app->sysparam;
    scfg.robot_cfg = app->robot_cfg;
    scfg.tick_ms = app->cfg.student_tick_ms;
    app->student_if = rm_student_if_create(&scfg);
    if (app->student_if == NULL) {
        return RM_ERR_NOMEM;
    }

    memset(&acfg, 0, sizeof(acfg));
    acfg.bus = app->bus;
    acfg.engine = app->engine;
    acfg.hal = app->hal;
    acfg.game_state = app->game_state;
    acfg.power = app->power;
    acfg.sysparam = app->sysparam;
    acfg.robot_cfg = app->robot_cfg;
    acfg.module_mon = app->module_mon;
    acfg.armor = app->armor;
    acfg.camera = app->camera;
    acfg.wifi_scan_start = app_wifi_scan_start;
    acfg.wifi_scan_status = app_wifi_scan_status;
    acfg.wifi_scan_count = app_wifi_scan_count;
    acfg.wifi_scan_ssid = app_wifi_scan_ssid;
    acfg.wifi_rssi = app_wifi_rssi;
    acfg.camera_update = app_camera_update;
    acfg.user = app;
    acfg.tick_ms = app->cfg.autotest_tick_ms;
    app->autotest = rm_autotest_create(&acfg);
    if (app->autotest == NULL) {
        return RM_ERR_NOMEM;
    }

    memset(&lcfg, 0, sizeof(lcfg));
    lcfg.bus = app->bus;
    lcfg.engine = app->engine;
    lcfg.hal = app->hal;
    lcfg.sysparam = app->sysparam;
    lcfg.game_ctx = &app->game_ctx;
    lcfg.camera = app->camera;
    lcfg.armor = app->armor;
    lcfg.wifi_scan_start = app_wifi_scan_start;
    lcfg.wifi_scan_ssid_test_set = app_wifi_scan_test_set;
    lcfg.wifi_scan_status = app_wifi_scan_status;
    lcfg.wifi_signal = app_wifi_signal;
    lcfg.wifi_rssi = app_wifi_rssi;
    lcfg.wifi_rate = app_wifi_rate;
    lcfg.wifi_ssid_type = app_wifi_cur_type;
    lcfg.wifi_ssid = app_wifi_ssid;
    lcfg.sync_identity = app_sync_identity_hook;
    lcfg.reboot = app_lifecycle_reboot;
    lcfg.exit_app = app_lifecycle_exit;
    lcfg.language_update = app_language_update;
    lcfg.user = app;
    lcfg.tick_ms = app->cfg.linktest_tick_ms;
    app->linktest = rm_linktest_create(&lcfg);
    if (app->linktest == NULL) {
        return RM_ERR_NOMEM;
    }

    memset(&hcfg, 0, sizeof(hcfg));
    hcfg.hal = app->hal;
    hcfg.bus = app->bus;
    hcfg.engine = app->engine;
    hcfg.sysparam = app->sysparam;
    hcfg.robot_cfg = app->robot_cfg;
    hcfg.game_state = app->game_state;
    hcfg.armor = app->armor;
    hcfg.errno_db = app->errno_db;
    hcfg.module_mon = app->module_mon;
    hcfg.game_ctx = &app->game_ctx;
    hcfg.game_area = app->cfg.game_area;
    hcfg.skip_ntp = app->cfg.skip_ntp;
    hcfg.skip_iwinfo = app->cfg.skip_iwinfo;
    hcfg.tick_ms = app->cfg.housekeep_tick_ms;
    app->housekeep = rm_housekeep_create(&hcfg);
    if (app->housekeep == NULL) {
        return RM_ERR_NOMEM;
    }

#ifdef RM_ENABLE_HTTP_API
    {
        rm_api_server_cfg_t api = {0};

        api.port = RM_CFG_HTTP_API_PORT;
        api.ws_port = RM_CFG_WS_API_PORT;
        api.config_volatile = app->cfg.param_path == NULL &&
                              access(RM_CFG_DIR_CONFIG, F_OK) != 0;
        api.sysparam = app->sysparam;
        api.errno_db = app->errno_db;
        api.game_state = app->game_state;
        api.armor_ir = app->armor;
        api.light_mgr = app->light;
        api.robot_cfg = app->robot_cfg;
        api.power_shooter = app->power;
        app->api = rm_api_server_create(&api);
        if (app->api == NULL) {
            return RM_ERR_NOMEM;
        }
    }
#endif
    if (app->cfg.skip_hmi) {
        return RM_OK;
    }
    memset(&ucfg, 0, sizeof(ucfg));
    ucfg.bus = app->bus;
    ucfg.engine = app->engine;
    ucfg.hal = app->hal;
    ucfg.sysparam = app->sysparam;
    ucfg.robot_cfg = app->robot_cfg;
    ucfg.game_state = app->game_state;
    ucfg.power = app->power;
    ucfg.module_mon = app->module_mon;
    ucfg.errno_db = app->errno_db;
    ucfg.armor = app->armor;
    ucfg.camera = app->camera;
    ucfg.game_mon = app->game_mon;
    ucfg.light = app->light;
    ucfg.engine = app->engine;
    ucfg.atsha = app->atsha;
    ucfg.kv = app->kv;
    ucfg.wifi_connected = app_wifi_connected;
    ucfg.wifi_setup_ssid_type = app_wifi_setup_type;
    ucfg.wifi_cur_ssid_type = app_wifi_cur_type;
    ucfg.wifi_rssi = app_wifi_rssi;
    ucfg.wifi_scan_start = app_wifi_scan_start;
    ucfg.wifi_scan_status = app_wifi_scan_status;
    ucfg.wifi_scan_count = app_wifi_scan_count;
    ucfg.wifi_scan_ssid = app_wifi_scan_ssid;
    ucfg.wifi_cur_ssid = app_wifi_ssid;
    ucfg.wifi_cur_signal = app_wifi_signal;
    ucfg.wifi_cur_rate = app_wifi_rate;
    ucfg.wifi_connect_ssid = app_wifi_connect_ssid;
    ucfg.wifi_connect_type = app_wifi_connect_type;
    ucfg.wifi_get_ip = app_wifi_get_ip;
    ucfg.wifi_get_mac = app_wifi_get_mac;
#ifdef RM_ENABLE_HTTP_API
    ucfg.api_status = app_api_status;
    ucfg.api_request = app_api_request;
#endif
    ucfg.restart = app_lifecycle_restart;
    ucfg.sync_identity = app_sync_identity_hook;
    ucfg.camera_update = app_camera_update;
    ucfg.prepare_work_mode = app_prepare_work_mode;
    ucfg.enter_offline_mode = app_enter_offline_mode;
    ucfg.light_on = app_light_on;
    ucfg.bullet_test = app_bullet_test;
    ucfg.coredump_enable_get = app_coredump_enable_get;
    ucfg.coredump_enable_set = app_coredump_enable_set;
    ucfg.coredump_clear = app_coredump_clear;
    ucfg.coredump_test = app_coredump_test;
    ucfg.coredump_info = app_coredump_info;
    ucfg.coredump_free_space = app_coredump_free_space;
    ucfg.country_code_get = app_get_country_code;
    ucfg.country_code_set = app_set_country_code;
    ucfg.user = app;
    ucfg.game_area = app->cfg.game_area;
    ucfg.tick_ms = app->cfg.hmi_tick_ms;
    app->hmi = rm_hmi_create(&ucfg);
    if (app->hmi == NULL) {
        return RM_ERR_NOMEM;
    }
    /* 0x1414[11] OLED writes share the HMI's OLED bus guard. */
    rm_linktest_set_hmi(app->linktest, app->hmi);
    return RM_OK;
}

rm_app_t *rm_app_create_with(const rm_app_cfg_t *cfg)
{
    rm_app_t *app = (rm_app_t *)calloc(1u, sizeof(*app));
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    const char *effective_param;
    int param_fallback = 0;

    if (app == NULL) {
        return NULL;
    }
    if (cfg != NULL) {
        app->cfg = *cfg;
    }
    if (app->cfg.hal != NULL) {
        app->hal = app->cfg.hal;
        app->owns_hal = 0;
    } else {
        app->hal = rm_hal_create();
        app->owns_hal = 1;
    }
    if (app->hal == NULL) {
        rm_app_destroy(app);
        return NULL;
    }

    /*
     * One shared rm_kv_t for the whole param.dat, exactly like the golden
     * default handle: sysparam and robot_cfg must never hold two file
     * descriptors/locks on the same pathname, otherwise a size-changing
     * rebuild+rename on one side leaves the other writing to the unlinked
     * old inode.
     */
    effective_param = app->cfg.param_path != NULL ? app->cfg.param_path
                                                  : RM_CFG_PATH_PARAM;
    app->kv = rm_kv_open(app->cfg.param_path);
    if (app->kv == NULL && app->cfg.param_path == NULL) {
        struct stat st;

        /*
         * The golden param_init() silently continues when
         * /etc/robomaster/config does not exist (the QEMU harness has no
         * /etc prefix mapping).  Fall back to a writable /tmp store so the
         * application still boots with valid parameter semantics -- but
         * ONLY when the config directory is truly absent.  If it exists
         * (even read-only, full, or with a corrupt/locked param.dat),
         * silently diverting saves to volatile /tmp would lose the
         * operator's configuration, so the normal open error is returned.
         */
        if (stat(RM_CFG_DIR_CONFIG, &st) != 0 && errno == ENOENT) {
            app->kv = rm_kv_open("/tmp/rm_v2_param.dat");
            effective_param = "/tmp/rm_v2_param.dat";
            param_fallback = 1;
        }
    }
    if (app->kv == NULL) {
        rm_app_destroy(app);
        return NULL;
    }
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = effective_param;
    scfg.loader_param_path = param_fallback
                                 ? "/tmp/rm_v2_loader_param"
                                 : app->cfg.loader_param_path;
    scfg.shared_kv = app->kv;
    app->sysparam = rm_sysparam_create(&scfg);
    if (app->sysparam == NULL) {
        rm_app_destroy(app);
        return NULL;
    }
    /*
     * P0-3: snapshot the golden debug_log_init() arguments.  The golden
     * init runs once at startup and keeps these values for every later
     * debug_log() call, so the remote 0x002C header is stable even if the
     * identity parameters are edited before a restart.
     */
    app->log_robot_type = rm_sysparam_get_robot_type(app->sysparam);
    app->log_robot_id = rm_sysparam_get_robot_id(app->sysparam);
    {
        uint32_t appver = rm_sysparam_get_app_version(app->sysparam);

        /* Golden byte-swap of sysparam_get_appver() for arg7. */
        app->log_app_version_be =
            ((appver & 0x000000ffu) << 24) |
            ((appver & 0x0000ff00u) << 8) |
            ((appver & 0x00ff0000u) >> 8) |
            ((appver & 0xff000000u) >> 24);
    }
    /* coredump persist != 0 must update the parameter block too. */
    app->hal->coredump_persist = app_coredump_persist;
    app->hal->coredump_persist_user = app;
    /* Production text/binary UDP log sinks (0xF296 / 0xF297). */
    rm_log_set_remote(app_log_remote, app);
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.param_path = effective_param;
    rcfg.sysparam = app->sysparam;
    rcfg.shared_kv = app->kv;
    app->robot_cfg = rm_robot_cfg_create(&rcfg);
    app->game_state = rm_game_state_create();
    if (app->robot_cfg == NULL || app->game_state == NULL) {
        rm_app_destroy(app);
        return NULL;
    }
    if (app_load_config(app) != RM_OK) {
        rm_app_destroy(app);
        return NULL;
    }
    if (app_create_engine(app) != RM_OK) {
        rm_app_destroy(app);
        return NULL;
    }
    if (app_create_domains(app) != RM_OK) {
        rm_app_destroy(app);
        return NULL;
    }
    app_game_ctx_init(app);
    if (app_create_services(app) != RM_OK) {
        rm_app_destroy(app);
        return NULL;
    }
    if (app_create_l4(app) != RM_OK) {
        rm_app_destroy(app);
        return NULL;
    }
    return app;
}

rm_app_t *rm_app_create(void)
{
    return rm_app_create_with(NULL);
}

/* ------------------------------------------------------------------ */
/* Start / stop                                                        */
/* ------------------------------------------------------------------ */

static void app_sync_identity(rm_app_t *app)
{
    uint8_t robot_type;
    uint8_t robot_id;

    robot_type = rm_sysparam_get_robot_type(app->sysparam);
    robot_id = rm_sysparam_get_robot_id(app->sysparam);
    if (app->cfg.robot_type != 0u) {
        robot_type = app->cfg.robot_type;
    }
    if (app->cfg.robot_id != 0u) {
        robot_id = app->cfg.robot_id;
    }
    rm_proto_engine_set_local_identity(app->engine, robot_type, robot_id);
}

rm_err_t rm_app_start(rm_app_t *app)
{
    rm_err_t rc;

    if (app == NULL) {
        return RM_ERR_PARAM;
    }
    if (app->started) {
        return RM_OK;
    }
    app_sync_identity(app);
    if (rm_api_mode_enabled()) {
        rm_game_enter_offline_mode(&app->game_ctx);
    }
    rc = rm_proto_engine_start(app->engine);
    if (rc != RM_OK) {
        return rc;
    }
    /* Mark started immediately so the failure path below unwinds the
     * engine and every service that was already started. */
    app->started = 1;
    if (app->atsha != NULL) {
        rm_atsha_svc_set_oled_pause(app->atsha, app_oled_pause, app);
        (void)rm_atsha_svc_start(app->atsha);
    }
    if (app->armor != NULL) {
        (void)rm_armor_ir_start(app->armor);
    }
    if (rm_light_mgr_start(app->light) != RM_OK ||
        rm_hp_engine_start(app->hp) != RM_OK ||
        rm_game_mon_start(app->game_mon) != RM_OK ||
        rm_module_mon_start(app->module_mon) != RM_OK) {
        (void)rm_app_stop(app);
        return RM_ERR;
    }
    if (!app->cfg.no_threads) {
        (void)rm_student_if_start(app->student_if);
        (void)rm_autotest_start(app->autotest);
        (void)rm_linktest_start(app->linktest);
        (void)rm_housekeep_start(app->housekeep);
        if (app->hmi != NULL) {
            (void)rm_hmi_start(app->hmi);
        }
    }
    return RM_OK;
}

rm_err_t rm_app_stop(rm_app_t *app)
{
    if (app == NULL) {
        return RM_ERR_PARAM;
    }
    if (!app->started) {
        return RM_OK;
    }
#ifdef RM_ENABLE_HTTP_API
    rm_api_server_stop(app->api);
    rm_light_api_reset(app->light);
#endif
    if (app->hmi != NULL) {
        rm_hmi_stop(app->hmi);
    }
    if (app->housekeep != NULL) {
        rm_housekeep_stop(app->housekeep);
    }
    if (app->linktest != NULL) {
        rm_linktest_stop(app->linktest);
    }
    if (app->autotest != NULL) {
        rm_autotest_stop(app->autotest);
    }
    if (app->student_if != NULL) {
        rm_student_if_stop(app->student_if);
    }
    if (app->module_mon != NULL) {
        rm_module_mon_stop(app->module_mon);
    }
    if (app->game_mon != NULL) {
        (void)rm_game_mon_stop(app->game_mon);
    }
    if (app->hp != NULL) {
        (void)rm_hp_engine_stop(app->hp);
    }
    if (app->light != NULL) {
        rm_light_mgr_stop(app->light);
    }
    if (app->armor != NULL) {
        rm_armor_ir_stop(app->armor);
    }
    if (app->atsha != NULL) {
        rm_atsha_svc_stop(app->atsha);
    }
    (void)rm_proto_engine_stop(app->engine);
    app->started = 0;
    return RM_OK;
}

void rm_app_destroy(rm_app_t *app)
{
    if (app == NULL) {
        return;
    }
    (void)rm_app_stop(app);
    rm_log_set_remote(NULL, NULL);
#ifdef RM_ENABLE_HTTP_API
    rm_api_server_destroy(app->api);
#endif
    if (app->hal != NULL && app->hal->coredump_persist_user == app) {
        app->hal->coredump_persist = NULL;
        app->hal->coredump_persist_user = NULL;
    }
    if (app->hmi != NULL) {
        rm_hmi_destroy(app->hmi);
    }
    if (app->housekeep != NULL) {
        rm_housekeep_destroy(app->housekeep);
    }
    if (app->linktest != NULL) {
        rm_linktest_destroy(app->linktest);
    }
    if (app->autotest != NULL) {
        rm_autotest_destroy(app->autotest);
    }
    if (app->student_if != NULL) {
        rm_student_if_destroy(app->student_if);
    }
    if (app->module_mon != NULL) {
        rm_module_mon_destroy(app->module_mon);
    }
    if (app->game_mon != NULL) {
        rm_game_mon_destroy(app->game_mon);
    }
    if (app->hp != NULL) {
        rm_hp_engine_destroy(app->hp);
    }
    if (app->light != NULL) {
        rm_light_mgr_destroy(app->light);
    }
    if (app->armor != NULL) {
        rm_armor_ir_destroy(app->armor);
    }
    if (app->atsha != NULL) {
        rm_atsha_svc_destroy(app->atsha);
    }
    if (app->camera != NULL) {
        rm_camera_vtm_destroy(app->camera);
    }
    if (app->power != NULL) {
        rm_power_shooter_destroy(app->power);
    }
    if (app->errno_db != NULL) {
        rm_errno_db_destroy(app->errno_db);
    }
    if (app->game_state != NULL) {
        rm_game_state_destroy(app->game_state);
    }
    if (app->robot_cfg != NULL) {
        rm_robot_cfg_destroy(app->robot_cfg);
    }
    if (app->sysparam != NULL) {
        rm_sysparam_destroy(app->sysparam);
    }
    if (app->kv != NULL) {
        /* Both borrowers above are gone; the supervisor owns the handle. */
        rm_kv_close(app->kv);
        app->kv = NULL;
    }
    if (app->engine != NULL) {
        /* Also clears any frames queued by create()-time sends when the
         * application was never started. */
        (void)rm_proto_engine_stop(app->engine);
        rm_proto_engine_destroy(app->engine);
    }
    if (app->hal != NULL && app->owns_hal) {
        rm_hal_destroy(app->hal);
    }
    free(app);
}

int rm_app_is_started(const rm_app_t *app)
{
    return app != NULL && app->started;
}

size_t rm_app_step_housekeep(rm_app_t *app, uint64_t now_ms)
{
    if (app == NULL || app->housekeep == NULL) {
        return 0u;
    }
    app_sync_identity(app);
    return rm_housekeep_step(app->housekeep, now_ms);
}

/* ------------------------------------------------------------------ */
/* Accessors                                                           */
/* ------------------------------------------------------------------ */

#define APP_ACCESSOR(type, name, field)                                    \
    type *name(const rm_app_t *app)                                        \
    {                                                                      \
        return app == NULL ? NULL : app->field;                            \
    }

APP_ACCESSOR(rm_hal_t, rm_app_hal, hal)
APP_ACCESSOR(rm_proto_engine_t, rm_app_engine, engine)
APP_ACCESSOR(rm_event_bus_t, rm_app_bus, bus)
APP_ACCESSOR(rm_sysparam_t, rm_app_sysparam, sysparam)
APP_ACCESSOR(rm_robot_cfg_t, rm_app_robot_cfg, robot_cfg)
APP_ACCESSOR(rm_game_state_t, rm_app_game_state, game_state)
APP_ACCESSOR(rm_power_shooter_t, rm_app_power, power)
APP_ACCESSOR(rm_errno_db_t, rm_app_errno_db, errno_db)
APP_ACCESSOR(rm_light_mgr_t, rm_app_light, light)
APP_ACCESSOR(rm_armor_ir_t, rm_app_armor, armor)
APP_ACCESSOR(rm_camera_vtm_t, rm_app_camera, camera)
APP_ACCESSOR(rm_module_mon_t, rm_app_module_mon, module_mon)
APP_ACCESSOR(rm_game_mon_t, rm_app_game_mon, game_mon)
APP_ACCESSOR(rm_hp_engine_t, rm_app_hp_engine, hp)
APP_ACCESSOR(rm_student_if_t, rm_app_student_if, student_if)
APP_ACCESSOR(rm_autotest_t, rm_app_autotest, autotest)
APP_ACCESSOR(rm_linktest_t, rm_app_linktest, linktest)
APP_ACCESSOR(rm_housekeep_t, rm_app_housekeep, housekeep)
APP_ACCESSOR(rm_hmi_t, rm_app_hmi, hmi)

rm_game_ctx_t *rm_app_game_ctx(rm_app_t *app)
{
    return app == NULL ? NULL : &app->game_ctx;
}

int rm_app_lifecycle_last(const rm_app_t *app)
{
    return app == NULL ? 0 : app->lifecycle_last;
}

unsigned rm_app_lifecycle_count(const rm_app_t *app)
{
    return app == NULL ? 0u : app->lifecycle_count;
}
