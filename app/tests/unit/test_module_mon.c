/*
 * RM MC02 v2 - module monitor / error-code registry tests.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "rm/api/api_mode.h"
#include "rm/core/endian.h"
#include "rm/core/event_bus.h"
#include "rm/domain/armor_ir.h"
#include "rm/domain/camera_vtm.h"
#include "rm/domain/game_state.h"
#include "rm/domain/light_mgr.h"
#include "rm/domain/module_mon.h"
#include "rm/domain/power_shooter.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "rm/hal/hal_mock.h"
#include "rm/osal/osal.h"
#include "rm/proto/cmd_ids.h"
#include "rm/proto/engine.h"
#include "rm/proto/frame.h"
#include "rm/security/atsha_service.h"
#include "test_harness.h"

static const char *k_csv =
    "0,running well.\n"
    "1,flash verify error\n"
    "2,flash read error\n"
    "96,CH0 overload\n"
    "112,sensor error\n"
    "176,lack base\n"
    "255,offline\n";

static int near_f(float a, float b)
{
    float diff = a - b;

    if (diff < 0.0f) {
        diff = -diff;
    }
    return diff < 1e-4f;
}

typedef struct fixture {
    char dir[64];
    char param[128];
    char loader[128];
    char cpuid[160];
    rm_hal_t *hal;
    rm_proto_engine_t *engine;
    rm_event_bus_t *bus;
    rm_sysparam_t *sp;
    rm_robot_cfg_t *rc;
    rm_game_state_t *gs;
    rm_power_shooter_t *ps;
    rm_errno_db_t *db;
    rm_armor_ir_t *ai;
    rm_camera_vtm_t *cam;
    rm_light_mgr_t *light;
    rm_atsha_svc_t *svc;
    rm_module_mon_t *mon;
    uint32_t country;
    unsigned country_set_calls;
    int last_persist;
    uint8_t stream[16384];
    size_t stream_len;
    uint8_t udp_stream[16384];
    size_t udp_stream_len;
} fixture_t;

/* ------------------------------------------------------------------ */
/* Fixture                                                             */
/* ------------------------------------------------------------------ */

static void write_loader(const char *path)
{
    uint8_t versions[10];
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    TEST_ASSERT(fd >= 0);
    rm_put_be32(versions, 0x0500000au);
    rm_put_be32(versions + 4u, 0x07000012u);
    versions[8] = 0u;
    versions[9] = 0u;
    if (fd >= 0) {
        TEST_ASSERT_EQ_INT((int)write(fd, versions, sizeof(versions)), 10);
        (void)close(fd);
    }
}

static uint32_t hook_get_country(void *user)
{
    return ((fixture_t *)user)->country;
}

static uint32_t hook_set_country(void *user, uint32_t code, int persist)
{
    fixture_t *fx = (fixture_t *)user;

    fx->country_set_calls++;
    fx->last_persist = persist;
    fx->country = code;
    return code;
}

static int hook_rootfs(void *user, char *out, size_t cap)
{
    /* Mirrors the supervisor wiring: HAL sys_get_rootfs_version provider. */
    fixture_t *fx = (fixture_t *)user;

    if (fx != NULL && fx->hal != NULL &&
        fx->hal->ops->sys_get_rootfs_version != NULL) {
        return fx->hal->ops->sys_get_rootfs_version(fx->hal, out, cap);
    }
    return -1;
}

static int hook_ext_speed(void *user)
{
    RM_UNUSED(user);
    return 0;
}

/* Sentinel descriptors for the server_if selector test. */
static int hook_server_fd(void *user)
{
    RM_UNUSED(user);
    return 100;
}

static int hook_usb_fd(void *user)
{
    RM_UNUSED(user);
    return 101;
}

static int fixture_init(fixture_t *fx, int with_atsha)
{
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_power_shooter_cfg_t pcfg;
    rm_proto_engine_cfg_t ecfg;
    rm_errno_db_cfg_t dcfg;
    rm_armor_ir_cfg_t acfg;
    rm_camera_vtm_cfg_t ccfg;
    rm_light_mgr_cfg_t lcfg;
    rm_module_mon_cfg_t mcfg;

    memset(fx, 0, sizeof(*fx));
    (void)snprintf(fx->dir, sizeof(fx->dir), "/tmp/rm_mon_XXXXXX");
    if (mkdtemp(fx->dir) == NULL) {
        return -1;
    }
    (void)snprintf(fx->param, sizeof(fx->param), "%s/param.dat", fx->dir);
    (void)snprintf(fx->loader, sizeof(fx->loader), "%s/loader_param",
                   fx->dir);
    (void)snprintf(fx->cpuid, sizeof(fx->cpuid), "%s/armor_cpuid", fx->dir);
    write_loader(fx->loader);
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = fx->param;
    scfg.loader_param_path = fx->loader;
    fx->sp = rm_sysparam_create(&scfg);
    if (fx->sp == NULL || rm_sysparam_init(fx->sp) != RM_OK) {
        return -1;
    }
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.param_path = fx->param;
    rcfg.sysparam = fx->sp;
    fx->rc = rm_robot_cfg_create(&rcfg);
    if (fx->rc == NULL || rm_robot_cfg_load(fx->rc, 1u) != RM_OK) {
        return -1;
    }
    rm_robot_cfg_set_valid(fx->rc, 1u);
    fx->gs = rm_game_state_create();
    if (fx->gs == NULL) {
        return -1;
    }
    fx->hal = rm_hal_create();
    if (fx->hal == NULL) {
        return -1;
    }
    rm_hal_mock_reset(fx->hal);
    memset(&ecfg, 0, sizeof(ecfg));
    ecfg.hal = fx->hal;
    ecfg.robot_type = 1u;
    ecfg.robot_id = 1u;
    ecfg.module_type = 1u;
    fx->engine = rm_proto_engine_create(&ecfg);
    if (fx->engine == NULL) {
        return -1;
    }
    fx->bus = rm_proto_engine_bus(fx->engine);
    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.engine = fx->engine;
    fx->ps = rm_power_shooter_create(&pcfg);
    if (fx->ps == NULL) {
        return -1;
    }
    memset(&dcfg, 0, sizeof(dcfg));
    dcfg.game_state = fx->gs;
    fx->db = rm_errno_db_create(&dcfg);
    if (fx->db == NULL) {
        return -1;
    }
    if (rm_errno_db_load_text(fx->db, k_csv, strlen(k_csv)) != RM_OK) {
        return -1;
    }
    memset(&acfg, 0, sizeof(acfg));
    acfg.hal = fx->hal;
    acfg.bus = fx->bus;
    acfg.engine = fx->engine;
    acfg.sysparam = fx->sp;
    acfg.robot_cfg = fx->rc;
    acfg.game_state = fx->gs;
    acfg.errno_db = fx->db;
    acfg.cpuid_path = fx->cpuid;
    fx->ai = rm_armor_ir_create(&acfg);
    if (fx->ai == NULL || rm_armor_ir_start(fx->ai) != RM_OK) {
        return -1;
    }
    memset(&ccfg, 0, sizeof(ccfg));
    ccfg.engine = fx->engine;
    ccfg.sysparam = fx->sp;
    ccfg.robot_cfg = fx->rc;
    ccfg.game_state = fx->gs;
    fx->cam = rm_camera_vtm_create(&ccfg);
    if (fx->cam == NULL) {
        return -1;
    }
    memset(&lcfg, 0, sizeof(lcfg));
    lcfg.bus = fx->bus;
    lcfg.engine = fx->engine;
    lcfg.sysparam = fx->sp;
    lcfg.robot_cfg = fx->rc;
    lcfg.game_state = fx->gs;
    lcfg.power = fx->ps;
    lcfg.errno_db = fx->db;
    fx->light = rm_light_mgr_create(&lcfg);
    if (fx->light == NULL) {
        return -1;
    }
    if (with_atsha) {
        fx->svc = rm_atsha_svc_create(fx->engine, fx->hal);
        if (fx->svc == NULL || rm_atsha_svc_start(fx->svc) != RM_OK) {
            return -1;
        }
    }
    memset(&mcfg, 0, sizeof(mcfg));
    mcfg.bus = fx->bus;
    mcfg.engine = fx->engine;
    mcfg.hal = fx->hal;
    mcfg.sysparam = fx->sp;
    mcfg.robot_cfg = fx->rc;
    mcfg.game_state = fx->gs;
    mcfg.power = fx->ps;
    mcfg.armor = fx->ai;
    mcfg.camera = fx->cam;
    mcfg.light = fx->light;
    mcfg.atsha = fx->svc;
    mcfg.errno_db = fx->db;
    mcfg.get_country_code = hook_get_country;
    mcfg.set_country_code = hook_set_country;
    mcfg.get_rootfs_version = hook_rootfs;
    mcfg.get_ext_speed_mon_en = hook_ext_speed;
    mcfg.server_sock_fd = hook_server_fd;
    mcfg.usb_fd = hook_usb_fd;
    mcfg.user = fx;
    if (rm_proto_engine_start(fx->engine) != RM_OK) {
        return -1;
    }
    /* Drain the initialisation frames emitted by create(). */
    {
        uint8_t tmp[4096];

        while (rm_hal_mock_serial_take(fx->hal, RM_SERIAL_UART1, tmp,
                                       sizeof(tmp)) > 0u) {
        }
    }
    fx->mon = rm_module_mon_create(&mcfg);
    if (fx->mon == NULL) {
        return -1;
    }
    return 0;
}

static void fixture_deinit(fixture_t *fx)
{
    if (fx->mon != NULL) {
        rm_module_mon_destroy(fx->mon);
    }
    if (fx->svc != NULL) {
        rm_atsha_svc_destroy(fx->svc);
    }
    if (fx->light != NULL) {
        rm_light_mgr_destroy(fx->light);
    }
    if (fx->cam != NULL) {
        rm_camera_vtm_destroy(fx->cam);
    }
    if (fx->ai != NULL) {
        rm_armor_ir_destroy(fx->ai);
    }
    if (fx->engine != NULL) {
        (void)rm_proto_engine_stop(fx->engine);
        rm_proto_engine_destroy(fx->engine);
    }
    if (fx->ps != NULL) {
        rm_power_shooter_destroy(fx->ps);
    }
    if (fx->db != NULL) {
        rm_errno_db_destroy(fx->db);
    }
    if (fx->hal != NULL) {
        rm_hal_destroy(fx->hal);
    }
    if (fx->gs != NULL) {
        rm_game_state_destroy(fx->gs);
    }
    if (fx->rc != NULL) {
        rm_robot_cfg_destroy(fx->rc);
    }
    if (fx->sp != NULL) {
        rm_sysparam_destroy(fx->sp);
    }
    (void)unlink(fx->cpuid);
    (void)unlink(fx->param);
    (void)unlink(fx->loader);
    (void)rmdir(fx->dir);
}

/* ------------------------------------------------------------------ */
/* Frame helpers                                                       */
/* ------------------------------------------------------------------ */

static int read_transport_cmd(fixture_t *fx, int udp, uint16_t cmd,
                              rm_proto_frame_t *out, uint8_t *payload,
                              size_t cap, uint32_t timeout_ms)
{
    uint8_t *stream = udp ? fx->udp_stream : fx->stream;
    size_t *stream_len = udp ? &fx->udp_stream_len : &fx->stream_len;
    uint64_t deadline = rm_now_ms() + timeout_ms;

    for (;;) {
        size_t off = 0u;

        while (off < *stream_len) {
            rm_proto_frame_t frame;
            size_t consumed = 0u;
            rm_err_t rc;

            if (stream[off] != RM_PROTO_SOF) {
                off++;
                continue;
            }
            rc = rm_proto_frame_decode(stream + off, *stream_len - off,
                                       &frame, &consumed);
            if (rc == RM_ERR_AGAIN) {
                break;
            }
            if (rc != RM_OK || consumed == 0u) {
                off++;
                continue;
            }
            if (frame.cmd_id == cmd) {
                size_t copy = frame.payload_len < cap ? frame.payload_len
                                                      : cap;

                if (out != NULL) {
                    *out = frame;
                }
                if (payload != NULL && copy > 0u) {
                    memcpy(payload, frame.payload, copy);
                }
                memmove(stream, stream + off + consumed,
                        *stream_len - off - consumed);
                *stream_len -= off + consumed;
                return (int)copy;
            }
            off += consumed;
        }
        if (off > 0u) {
            memmove(stream, stream + off, *stream_len - off);
            *stream_len -= off;
        }
        if (rm_now_ms() >= deadline) {
            return -1;
        }
        {
            uint8_t tmp[2048];
            size_t got = udp
                             ? rm_hal_mock_udp_take_sent(fx->hal,
                                                         RM_UDP_ROLE_SERVER,
                                                         tmp, sizeof(tmp))
                             : rm_hal_mock_serial_take(fx->hal,
                                                       RM_SERIAL_UART1, tmp,
                                                       sizeof(tmp));

            if (got == 0u) {
                rm_sleep_ms(2u);
                continue;
            }
            if (*stream_len + got > sizeof(fx->stream)) {
                return -1;
            }
            memcpy(stream + *stream_len, tmp, got);
            *stream_len += got;
        }
    }
}

static int read_cmd(fixture_t *fx, uint16_t cmd, rm_proto_frame_t *out,
                    uint8_t *payload, size_t cap)
{
    return read_transport_cmd(fx, 0, cmd, out, payload, cap, 3000u);
}

/* ------------------------------------------------------------------ */
/* Event probes                                                        */
/* ------------------------------------------------------------------ */

typedef struct probe {
    unsigned count;
    uint8_t data[16];
    size_t len;
} probe_t;

static void probe_cb(rm_event_sub_t *sub, uint32_t topic, const void *payload,
                     size_t len, void *user)
{
    probe_t *probe = (probe_t *)user;

    (void)sub;
    (void)topic;
    probe->count++;
    probe->len = len < sizeof(probe->data) ? len : sizeof(probe->data);
    if (payload != NULL && probe->len > 0u) {
        memcpy(probe->data, payload, probe->len);
    }
}

/* ------------------------------------------------------------------ */
/* Tests                                                               */
/* ------------------------------------------------------------------ */

static void test_errno_csv_and_faults(void)
{
    fixture_t fx;
    rm_errno_fault_t fault;
    uint8_t inuse[16];
    uint64_t mask;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    TEST_ASSERT_STR_EQ(rm_errno_db_get_str(fx.db, 0u), "running well.");
    TEST_ASSERT_STR_EQ(rm_errno_db_get_str(fx.db, 1u), "flash verify error");
    TEST_ASSERT_STR_EQ(rm_errno_db_get_str(fx.db, 96u), "CH0 overload");
    TEST_ASSERT_STR_EQ(rm_errno_db_get_str(fx.db, 255u), "offline");
    TEST_ASSERT_EQ_U64(rm_errno_db_get(fx.db, 5u), 0xffu);

    rm_errno_db_set(fx.db, 0x11u, 96u);
    TEST_ASSERT_EQ_U64(rm_errno_db_get(fx.db, 0x11u), 96u);
    TEST_ASSERT_EQ_U64(rm_game_state_module_errno_get(fx.gs, 0x11u), 96u);
    TEST_ASSERT_STR_EQ(rm_module_status_code_str_get(fx.db, 0x11u),
                       "CH0 overload");

    rm_errno_db_self_set(fx.db, 0x42u);
    TEST_ASSERT_EQ_U64(rm_errno_db_self_get(fx.db), 0x42u);

    rm_game_state_set_module_in_use(fx.gs, 3u,
                                    (1ull << 1) | (1ull << 3) | (1ull << 5));
    rm_errno_db_fault_add(fx.db, 1u);
    rm_errno_db_fault_add(fx.db, 3u);
    rm_errno_db_fault_add(fx.db, 7u);
    rm_errno_db_fault_add(fx.db, 1u); /* duplicate bit does not count */
    rm_errno_db_fault_get(fx.db, &fault);
    TEST_ASSERT_EQ_INT(fault.count, 3);
    mask = rm_errno_db_fault_mask(fx.db);
    TEST_ASSERT_EQ_U64(mask, (1ull << 1) | (1ull << 3) | (1ull << 7));
    rm_errno_db_fault_inuse_get(fx.db, inuse);
    TEST_ASSERT_EQ_INT(inuse[0], 2); /* bits 1 and 3 are in use */
    TEST_ASSERT_EQ_U64(rm_get_be32(inuse + 8), 0u);
    TEST_ASSERT_EQ_U64(rm_get_be32(inuse + 12),
                       (1u << 1) | (1u << 3));
    rm_errno_db_fault_del(fx.db, 1u);
    rm_errno_db_fault_get(fx.db, &fault);
    TEST_ASSERT_EQ_INT(fault.count, 2);
    fixture_deinit(&fx);
}

static void test_module_online_offline(void)
{
    fixture_t fx;
    uint8_t frame[0x12];
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    TEST_ASSERT_EQ_U64(rm_game_state_get_module_online_count(fx.gs), 0u);
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 2u; /* module type 2 -> table index 1 */
    frame[9] = 0u;
    frame[15] = 0u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_ENV_HEARTBEAT, frame,
                                     sizeof(frame)) > 0u);
    (void)rm_module_mon_step(fx.mon, 1000u);
    TEST_ASSERT(rm_game_state_module_is_online(fx.gs, 1u) != 0);
    rm_game_state_module_online_add(fx.gs, 1u);
    TEST_ASSERT_EQ_U64(rm_game_state_get_module_online_count(fx.gs), 1u);
    TEST_ASSERT_EQ_U64(rm_errno_db_get(fx.db, 1u), 0u);
    /* The same loop iteration decrements the freshly set counter. */
    TEST_ASSERT_EQ_U64(rm_game_state_module_offline_cnt_get(fx.gs, 1u),
                       RM_MODULE_OFFLINE_CNT - 1u);
    rm_light_mgr_step(fx.light, 1000u);
    rm_light_mgr_step(fx.light, 1050u);
    TEST_ASSERT_EQ_INT(rm_light_mgr_channel_enabled(fx.light, 3u), 1);

    /* A 0x91 error sets the per-module fault bit. */
    frame[15] = 0x91u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_ENV_HEARTBEAT, frame,
                                     sizeof(frame)) > 0u);
    (void)rm_module_mon_step(fx.mon, 1100u);
    TEST_ASSERT_EQ_U64(rm_errno_db_get(fx.db, 1u), 0x91u);
    TEST_ASSERT(rm_errno_db_fault_mask(fx.db) & (1ull << 1));

    /* Offline counter reaches zero after ~50 loop iterations. */
    for (i = 0u; i < 60u; i++) {
        (void)rm_module_mon_step(fx.mon, 1200u + i * 100u);
    }
    TEST_ASSERT_EQ_INT(rm_game_state_module_is_online(fx.gs, 1u), 0);
    rm_game_state_module_online_dec(fx.gs, 1u);
    TEST_ASSERT_EQ_U64(rm_game_state_get_module_online_count(fx.gs), 0u);
    TEST_ASSERT_EQ_U64(rm_errno_db_get(fx.db, 1u), 0xffu);
    TEST_ASSERT_EQ_U64(rm_errno_db_fault_mask(fx.db) & (1ull << 1), 0u);
    fixture_deinit(&fx);
}

static void test_version_info(void)
{
    fixture_t fx;
    rm_proto_frame_t decoded;
    uint8_t payload[64];
    static const uint8_t mac[6] = {0x66u, 0x77u, 0x88u, 0x99u, 0xaau,
                                   0xbbu};
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    rm_hal_mock_wifi_set_mac(fx.hal, mac);
    {
        uint8_t frame[0x29];

        memset(frame, 0, sizeof(frame));
        frame[0] = RM_PROTO_SOF;
        frame[8] = 0x80u;
        frame[9] = 0u;
        TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_QUERY_INFO, frame,
                                         sizeof(frame)) > 0u);
    }
    (void)rm_module_mon_step(fx.mon, 1000u);
    got = read_transport_cmd(&fx, 1, 0x0080u, &decoded, payload,
                             sizeof(payload), 3000u);
    TEST_ASSERT_EQ_INT(got, 0x18);
    TEST_ASSERT_EQ_U64(decoded.version, 0u);
    TEST_ASSERT_EQ_U64(decoded.receiver_robot_type, 0x80u);
    if (got == 0x18) {
        /*
         * Golden mon_version_info_cb() byte-swaps each version word before
         * storing it big-endian (wire order is little-endian), then emits
         * MAC + 6 x 0xff + 4 zero bytes.
         */
        TEST_ASSERT_EQ_U64(rm_get_be32(payload), 0x0a000005u);
        TEST_ASSERT_EQ_U64(rm_get_be32(payload + 4u), 0x12000007u);
        TEST_ASSERT_MEM_EQ(payload + 8u, mac, sizeof(mac));
        TEST_ASSERT_EQ_INT(payload[14], 0xff);
        TEST_ASSERT_EQ_INT(payload[19], 0xff);
        TEST_ASSERT_EQ_INT(payload[20], 0x00);
        TEST_ASSERT_EQ_INT(payload[23], 0x00);
    }
    fixture_deinit(&fx);
}

/*
 * P0-1: 0x140E preserves the fw_printenv trailing newline for short values
 * and still sends 16 zero bytes when the pipeline produced no output
 * (missing key / empty value).
 */
static void test_rootfs_version_newline_and_missing(void)
{
    fixture_t fx;
    rm_proto_frame_t decoded;
    uint8_t payload[32];
    uint8_t frame[0x21];
    int got;
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);

    rm_hal_mock_set_rootfs_version(fx.hal, "V1.0\n");
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 0x80u;
    frame[9] = 0u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GET_ROOTFS_VERSION, frame,
                                     sizeof(frame)) > 0u);
    (void)rm_module_mon_step(fx.mon, 1000u);
    got = read_transport_cmd(&fx, 1, 0x140eu, &decoded, payload,
                             sizeof(payload), 3000u);
    TEST_ASSERT_EQ_INT(got, 16);
    TEST_ASSERT_MEM_EQ(payload, "V1.0\n", 5u);
    for (i = 5u; i < 16u; i++) {
        TEST_ASSERT_EQ_INT(payload[i], 0);
    }
    TEST_ASSERT_EQ_U64(decoded.version, RM_PROTO_VERSION_V0);
    TEST_ASSERT_EQ_U64(decoded.receiver_robot_type, 0x80u);

    /* Empty provider output = missing key: still a 16-zero-byte reply. */
    rm_hal_mock_set_rootfs_version(fx.hal, "");
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GET_ROOTFS_VERSION, frame,
                                     sizeof(frame)) > 0u);
    (void)rm_module_mon_step(fx.mon, 1100u);
    got = read_transport_cmd(&fx, 1, 0x140eu, &decoded, payload,
                             sizeof(payload), 3000u);
    TEST_ASSERT_EQ_INT(got, 16);
    for (i = 0u; i < 16u; i++) {
        TEST_ASSERT_EQ_INT(payload[i], 0);
    }
    fixture_deinit(&fx);
}

static void test_module_poll(void)
{
    fixture_t fx;
    rm_proto_frame_t decoded;
    uint8_t payload[16];
    uint32_t before;
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    before = rm_module_mon_poll_count(fx.mon);
    (void)rm_module_mon_step(fx.mon, 1000u);
    got = read_cmd(&fx, 0x1500u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 1);
    TEST_ASSERT_EQ_INT(payload[0], 0);
    TEST_ASSERT_EQ_U64(decoded.version, 0u);
    TEST_ASSERT_EQ_U64(decoded.receiver_robot_type, 0xffu);
    TEST_ASSERT_EQ_U64(decoded.receiver_module_type, 7u);
    TEST_ASSERT_EQ_U64(rm_module_mon_poll_count(fx.mon), before + 1u);
    (void)rm_module_mon_step(fx.mon, 1100u);
    TEST_ASSERT_EQ_U64(rm_module_mon_poll_count(fx.mon), before + 1u);
    (void)rm_module_mon_step(fx.mon, 1400u);
    TEST_ASSERT_EQ_U64(rm_module_mon_poll_count(fx.mon), before + 2u);
    fixture_deinit(&fx);
}

static void test_shooter_and_power_hurt(void)
{
    fixture_t fx;
    probe_t shooter;
    probe_t power;
    rm_event_sub_t *sub1 = NULL;
    rm_event_sub_t *sub2 = NULL;
    rm_robot_heat_cfg_t heat;
    rm_robot_speed_cfg_t speed;
    rm_robot_speed_cfg_t freq;
    rm_robot_power_cfg_t pcfg;
    uint8_t frame[0x41];

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    rm_game_state_set_work_mode(fx.gs, 1);
    memset(&shooter, 0, sizeof(shooter));
    memset(&power, 0, sizeof(power));
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(fx.bus, RM_EVT_SHOOTER_HURT,
                                              8u, 4u, probe_cb, &shooter,
                                              &sub1),
                       RM_OK);
    TEST_ASSERT_EQ_INT(rm_event_bus_subscribe(fx.bus, RM_EVT_POWER_HURT, 4u,
                                              4u, probe_cb, &power, &sub2),
                       RM_OK);

    memset(&heat, 0, sizeof(heat));
    memset(&speed, 0, sizeof(speed));
    memset(&freq, 0, sizeof(freq));
    heat.threshold = 5u;
    heat.cd = 10u;
    speed.threshold = 10.0f;
    rm_shooter_calc_init(fx.ps, 0u, &heat, &speed, &freq);
    rm_shooter_set_speed_threshold(fx.ps, 0u, 10.0f);
    rm_shooter_set_heat(fx.ps, 0u, 0.0f);

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[9] = 0u;
    rm_put_le_f32(frame + 16u, 20.0f);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_SHOOTER_DETECT, frame,
                                     0x26u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1000u);
    TEST_ASSERT(rm_event_bus_dispatch(sub1, NULL, 0u, NULL, 0u) == RM_OK);
    TEST_ASSERT_EQ_INT(shooter.count, 1);
    TEST_ASSERT_EQ_INT(shooter.data[0], 0);
    TEST_ASSERT(near_f(rm_shooter_get_heat(fx.ps, 0u), 9.0f));
    TEST_ASSERT(near_f(rm_game_state_get_shoot_heat(fx.gs, 0u), 9.0f));

    /* 0x1805 power telemetry -> power calculation -> 0x20000001 hurt. */
    memset(&pcfg, 0, sizeof(pcfg));
    pcfg.threshold = 100u;
    pcfg.limit = 120u;
    pcfg.level[0] = 0u;
    pcfg.level[1] = 10u;
    pcfg.level[2] = 20u;
    pcfg.level[3] = 10u;
    pcfg.level[4] = 40u;
    pcfg.level[5] = 20u;
    rm_power_mgr_calc_init(fx.ps, &pcfg);
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    rm_put_le_f32(frame + 15u + 8u, 150.0f);
    frame[2] = 0x2fu;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_POWER_DATA, frame, 0x41u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1050u);
    TEST_ASSERT(near_f(rm_power_get_power(fx.ps), 0.0f));
    frame[2] = 0x30u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_POWER_DATA, frame,
                                     0x41u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1100u);
    TEST_ASSERT(rm_event_bus_dispatch(sub2, NULL, 0u, NULL, 0u) == RM_OK);
    TEST_ASSERT_EQ_INT(power.count, 1);
    TEST_ASSERT(near_f(*(const float *)power.data, 2.0f));

    (void)rm_event_bus_unsubscribe(sub1);
    (void)rm_event_bus_unsubscribe(sub2);
    fixture_deinit(&fx);
}

static void test_base_telemetry_and_armor_forward(void)
{
    static const uint8_t expected[] = {4, 0x34, 0x12, 0x78, 0x56, 0x34, 0x12, 25, 1, 0, 0};
    fixture_t fx;
    uint8_t armor[0x1a] = {0};
    uint8_t report[16];

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    rm_sysparam_set_robot_type(fx.sp, 0x80u);
    rm_game_state_set_progress(fx.gs, 4u);
    rm_game_state_set_remain_time(fx.gs, 0x1234u);
    rm_game_state_set_utc_time(fx.gs, 0x12345678u);
    rm_game_state_set_max_hp(fx.gs, 100);
    rm_game_state_set_cur_hp(fx.gs, 25);
    rm_game_state_set_alive_state(fx.gs, 1u);
    armor[0] = RM_PROTO_SOF;
    armor[15u + 8u] = 0xfeu;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_ARMOR_HIT, armor, sizeof(armor)) > 0u);
    (void)rm_module_mon_step(fx.mon, 1000u);
    TEST_ASSERT_EQ_INT(read_cmd(&fx, RM_CMD_ROBOT_INFO_2, NULL, report, sizeof(report)), 9);
    TEST_ASSERT_EQ_INT(report[8], 2);
    TEST_ASSERT_EQ_INT(read_cmd(&fx, RM_CMD_ROBOT_INFO_1, NULL, report, sizeof(report)),
                       sizeof(expected));
    TEST_ASSERT_MEM_EQ(report, expected, sizeof(expected));
    fixture_deinit(&fx);
}

static void test_api_heat_report(void)
{
    fixture_t fx;
    rm_robot_heat_cfg_t heat = {.threshold = 100u, .ratio = 10u, .cd = 20u};
    rm_robot_speed_cfg_t speed = {.threshold = 15.0f};
    rm_robot_speed_cfg_t freq = {0};
    uint8_t report[12];

    rm_api_mode_set_enabled(1);
    if (!rm_api_mode_enabled()) {
        return;
    }
    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    rm_game_state_set_work_mode(fx.gs, 2);
    rm_game_state_set_shoot_heat_threshold(fx.gs, 2u, 100.0f);
    rm_shooter_calc_init(fx.ps, 2u, &heat, &speed, &freq);
    rm_shooter_set_heat(fx.ps, 2u, 10.0f);
    (void)rm_module_mon_step(fx.mon, 1000u);
    TEST_ASSERT(near_f(rm_game_state_get_shoot_heat(fx.gs, 2u), 8.0f));
    TEST_ASSERT_EQ_INT(read_cmd(&fx, RM_CMD_ROBOT_CFG, NULL, report, sizeof(report)),
                       sizeof(report));
    TEST_ASSERT(near_f(rm_get_le_f32(report), 8.0f));
    TEST_ASSERT(near_f(rm_get_le_f32(report + 4u), 100.0f));
    TEST_ASSERT(near_f(rm_get_le_f32(report + 8u), 15.0f));
    rm_game_state_set_work_mode(fx.gs, 0);
    rm_game_state_set_shoot_heat(fx.gs, 2u, 73.0f);
    {
        uint8_t shot[0x26] = {0};

        shot[9] = 2u;
        rm_put_le_f32(shot + 16, 12.0f);
        TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_SHOOTER_DETECT, shot, sizeof(shot)) > 0u);
    }
    (void)rm_module_mon_step(fx.mon, 1100u);
    TEST_ASSERT(near_f(rm_game_state_get_shoot_heat(fx.gs, 2u), 73.0f));
    TEST_ASSERT(near_f(rm_shooter_get_heat(fx.ps, 2u), 16.0f));
    rm_shooter_set_heat(fx.ps, 2u, 0.0f);
    (void)rm_module_mon_step(fx.mon, 1200u);
    TEST_ASSERT(near_f(rm_game_state_get_shoot_heat(fx.gs, 2u), 73.0f));
    rm_game_state_set_work_mode(fx.gs, 2u);
    (void)rm_module_mon_step(fx.mon, 1300u);
    TEST_ASSERT(near_f(rm_game_state_get_shoot_heat(fx.gs, 2u), 0.0f));
    rm_shooter_set_heat(fx.ps, 0u, 10.0f);
    rm_game_state_set_shoot_heat(fx.gs, 1u, 51.0f);
    (void)rm_module_mon_step(fx.mon, 1400u);
    TEST_ASSERT(near_f(rm_game_state_get_shoot_heat(fx.gs, 1u), 0.0f));
    fixture_deinit(&fx);
    rm_api_mode_set_enabled(0);
}

static void test_config_handlers(void)
{
    fixture_t fx;
    rm_proto_frame_t decoded;
    uint8_t payload[64];
    uint8_t frame[0x30];
    uint8_t ts[21];
    static const uint8_t mac[6] = {0x66u, 0x77u, 0x88u, 0x99u, 0xaau,
                                   0xbbu};
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);

    /* Country set (0x1406) and get (0x1407). */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    rm_put_le32(frame + 15u, 0x184u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_SET_COUNTRY_CODE, frame,
                                     0x15u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1000u);
    got = read_cmd(&fx, 0x1406u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 1);
    TEST_ASSERT_EQ_INT(payload[0], 0);
    TEST_ASSERT_EQ_INT(fx.country_set_calls, 2);
    TEST_ASSERT_EQ_INT(fx.last_persist, 0);
    TEST_ASSERT_EQ_U64(fx.country, 0x184u);

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GET_COUNTRY_CODE, frame,
                                     0x15u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1100u);
    got = read_cmd(&fx, 0x1407u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 4);
    TEST_ASSERT_EQ_U64(rm_get_le32(payload), 0x184u);

    /* Wi-Fi MAC get (0x1404) / set (0x1401). */
    rm_hal_mock_wifi_set_mac(fx.hal, mac);
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GET_WIFI_MAC, frame,
                                     0x17u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1200u);
    got = read_cmd(&fx, 0x1404u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 6);
    TEST_ASSERT_MEM_EQ(payload, mac, sizeof(mac));

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    memcpy(frame + 15u, mac, sizeof(mac));
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_SET_WIFI_MAC, frame,
                                     0x17u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1300u);
    got = read_cmd(&fx, 0x1401u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 1);
    TEST_ASSERT_EQ_INT(payload[0], 0);

    /* Mark timestamp set (0x0031) / get (0x0032 -> reply 0x0033). */
    memset(ts, 0, sizeof(ts));
    rm_put_be32(ts, RM_SYSPARAM_MARK_TS_MAGIC);
    rm_put_be32(ts + 4u, 0x01000000u);
    ts[8] = 0x5au;
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    memcpy(frame + 15u, ts, sizeof(ts));
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_SET_MARK_TIMESTAMP, frame,
                                     0x26u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1400u);
    TEST_ASSERT_MEM_EQ(rm_sysparam_get_mark_timestamp(fx.sp, payload), ts,
                       sizeof(ts));

    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GET_MARK_TIMESTAMP, frame,
                                     0x12u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1500u);
    got = read_cmd(&fx, 0x0033u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 21);
    TEST_ASSERT_MEM_EQ(payload, ts, sizeof(ts));
    fixture_deinit(&fx);
}

static void test_kick_out_state_wire(void)
{
    fixture_t fx;
    rm_proto_frame_t decoded;
    uint8_t payload[64];
    uint8_t want[19];
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    rm_sysparam_set_robot_id(fx.sp, 1u);
    rm_module_mon_send_kick_out_state(fx.mon, 7u);
    got = read_cmd(&fx, 0x1705u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 3);
    TEST_ASSERT_EQ_INT(payload[0], 7);
    TEST_ASSERT_EQ_INT(payload[1], 0);
    TEST_ASSERT_EQ_INT(payload[2], 0x0e);
    TEST_ASSERT_EQ_U64(decoded.version, 0u);
    TEST_ASSERT_EQ_U64(decoded.receiver_robot_type, 0x0eu);

    memset(want, 0, sizeof(want));
    want[0] = 7u;
    rm_put_le_f32(want + 7u, 28.0f);
    rm_put_le_f32(want + 15u, 15.0f);
    got = read_cmd(&fx, 0x1706u, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 19);
    TEST_ASSERT_MEM_EQ(payload, want, sizeof(want));
    TEST_ASSERT_EQ_U64(decoded.receiver_module_type, 1u);
    fixture_deinit(&fx);
}

static void test_atsha_routing(void)
{
    fixture_t fx;
    rm_proto_frame_t decoded;
    uint8_t payload[32];
    uint8_t frame[0x21];
    uint32_t wakes;
    int got;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 1), 0);

    /*
     * 0x140E belongs exclusively to module_mon: exactly one 16-byte v0
     * rootfs reply and no ATSHA transaction at all.
     */
    rm_hal_mock_set_rootfs_version(fx.hal, "V9.9.9");
    wakes = rm_hal_mock_atsha_wake_count(fx.hal);
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    frame[9] = 0u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GET_ROOTFS_VERSION,
                                     frame, sizeof(frame)) > 0u);
    (void)rm_module_mon_step(fx.mon, 1000u);
    got = read_cmd(&fx, 0x140Eu, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 16);
    TEST_ASSERT_EQ_U64(decoded.version, 0u);
    TEST_ASSERT_EQ_U64(decoded.cmd_id, 0x140Eu);
    TEST_ASSERT_MEM_EQ(payload, "V9.9.9", 6u);
    TEST_ASSERT_EQ_U64(payload[6], 0u);
    TEST_ASSERT_EQ_U64(rm_hal_mock_atsha_wake_count(fx.hal), wakes);
    /* No second reply from a stray ATSHA handler. */
    TEST_ASSERT_EQ_INT(read_transport_cmd(&fx, 0, 0x140Eu, &decoded, payload,
                                          sizeof(payload), 200u),
                       -1);

    /* 0x140F still runs the ATSHA watchdog self-test. */
    memset(frame, 0, sizeof(frame));
    frame[0] = RM_PROTO_SOF;
    frame[8] = 5u;
    frame[9] = 0u;
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_ATSHA_CHECK, frame,
                                     0x12u) > 0u);
    (void)rm_module_mon_step(fx.mon, 1100u);
    got = read_cmd(&fx, 0x140Fu, &decoded, payload, sizeof(payload));
    TEST_ASSERT_EQ_INT(got, 1);
    TEST_ASSERT_EQ_U64(decoded.version, 0u);
    TEST_ASSERT(rm_hal_mock_atsha_wake_count(fx.hal) > wakes);
    fixture_deinit(&fx);
}

/* Blocking take from one mock serial stream. */
static size_t wait_serial_id(fixture_t *fx, rm_serial_id_t id, void *out,
                             size_t cap, uint32_t timeout_ms)
{
    uint64_t deadline = rm_now_ms() + timeout_ms;

    while (rm_now_ms() < deadline) {
        size_t got = rm_hal_mock_serial_take(fx->hal, id, out, cap);

        if (got > 0u) {
            return got;
        }
        rm_sleep_ms(1u);
    }
    return 0u;
}

/*
 * server_if_tmp(): server-bound traffic switches to the USB gadget for
 * 1500 ms (golden g_com_server_if_fd == g_com_usb_fd + stimer 0x5dc) and
 * returns to the Server UDP socket on timer expiry.
 */
static void test_server_if_selector(void)
{
    fixture_t fx;
    rm_proto_frame_t decoded;
    uint8_t transport[256];
    uint8_t drain[512];
    size_t got;
    size_t consumed = 0u;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    while (rm_hal_mock_udp_take_sent(fx.hal, RM_UDP_ROLE_SERVER, drain,
                                     sizeof(drain)) > 0u) {
    }
    while (rm_hal_mock_serial_take(fx.hal, RM_SERIAL_USB, drain,
                                   sizeof(drain)) > 0u) {
    }

    /* Baseline: receiver 0x80 goes to Server UDP. */
    TEST_ASSERT_EQ_INT(rm_proto_send_server(fx.engine, 1u, 0u, 0u, 0u,
                                            0x0099u, "AB", 2u),
                       RM_OK);
    got = 0u;
    {
        uint64_t deadline = rm_now_ms() + 3000u;

        while (got == 0u && rm_now_ms() < deadline) {
            got = rm_hal_mock_udp_take_sent(fx.hal, RM_UDP_ROLE_SERVER,
                                            transport, sizeof(transport));
            if (got == 0u) {
                rm_sleep_ms(1u);
            }
        }
    }
    TEST_ASSERT(got > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(transport, got, &decoded,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(decoded.cmd_id, 0x0099u);

    /* server_if_tmp() window. */
    (void)rm_module_mon_step(fx.mon, 5000u);
    TEST_ASSERT_EQ_INT(rm_module_mon_server_if_get(fx.mon), 100);
    rm_module_mon_server_if_tmp(fx.mon);
    TEST_ASSERT_EQ_INT(rm_module_mon_server_if_get(fx.mon), 101);
    /* The physical selector is separate from the protocol override. */
    TEST_ASSERT_EQ_INT(rm_proto_engine_server_if_tmp(fx.engine), 1);
    TEST_ASSERT_EQ_U64(rm_proto_engine_server_port(fx.engine), 0u);

    TEST_ASSERT_EQ_INT(rm_proto_send_server(fx.engine, 1u, 0u, 0u, 0u,
                                            0x0099u, "CD", 2u),
                       RM_OK);
    got = wait_serial_id(&fx, RM_SERIAL_USB, transport,
                         sizeof(transport), 3000u);
    TEST_ASSERT(got > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(transport, got, &decoded,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_EQ_U64(decoded.cmd_id, 0x0099u);
    TEST_ASSERT_EQ_U64(decoded.payload_len, 2u);
    TEST_ASSERT_MEM_EQ(decoded.payload, "CD", 2u);
    /* Nothing leaked to the Server UDP socket during the window. */
    TEST_ASSERT_EQ_U64(rm_hal_mock_udp_take_sent(fx.hal,
                                                 RM_UDP_ROLE_SERVER, drain,
                                                 sizeof(drain)),
                       0u);

    /* 1500 ms stimer expiry restores the Server UDP socket. */
    (void)rm_module_mon_step(fx.mon, 6501u);
    TEST_ASSERT_EQ_INT(rm_module_mon_server_if_get(fx.mon), 100);
    TEST_ASSERT_EQ_INT(rm_proto_engine_server_if_tmp(fx.engine), 0);
    TEST_ASSERT_EQ_U64(rm_proto_engine_server_port(fx.engine), 0u);

    TEST_ASSERT_EQ_INT(rm_proto_send_server(fx.engine, 1u, 0u, 0u, 0u,
                                            0x0099u, "EF", 2u),
                       RM_OK);
    got = 0u;
    {
        uint64_t deadline = rm_now_ms() + 3000u;

        while (got == 0u && rm_now_ms() < deadline) {
            got = rm_hal_mock_udp_take_sent(fx.hal, RM_UDP_ROLE_SERVER,
                                            transport, sizeof(transport));
            if (got == 0u) {
                rm_sleep_ms(1u);
            }
        }
    }
    TEST_ASSERT(got > 0u);
    TEST_ASSERT_EQ_INT(rm_proto_frame_decode(transport, got, &decoded,
                                             &consumed),
                       RM_OK);
    TEST_ASSERT_MEM_EQ(decoded.payload, "EF", 2u);

    /*
     * An explicit 0x1414[12] server_port override survives a
     * server_if_tmp()/expiry cycle: the timer clears only the physical
     * selector, never the protocol override.
     */
    rm_proto_engine_set_server_port(fx.engine, 1u);
    rm_module_mon_server_if_tmp(fx.mon);
    TEST_ASSERT_EQ_U64(rm_proto_engine_server_port(fx.engine), 1u);
    (void)rm_module_mon_step(fx.mon, 8002u);
    TEST_ASSERT_EQ_INT(rm_proto_engine_server_if_tmp(fx.engine), 0);
    TEST_ASSERT_EQ_U64(rm_proto_engine_server_port(fx.engine), 1u);
    rm_proto_engine_set_server_port(fx.engine, 0u);

    fixture_deinit(&fx);
}

/*
 * P1-1: leave_kick_out_mode() reattaches 0x1600/0x20000003 with golden
 * depth 1, and the total inbox capacity covers the sum of the per-topic
 * caps so a burst on one topic can never reject another topic's first
 * event.
 */
static void test_kick_out_reattach_and_inbox_capacity(void)
{
    fixture_t fx;
    uint8_t payload[0x21];
    unsigned i;

    TEST_ASSERT_EQ_INT(fixture_init(&fx, 0), 0);
    TEST_ASSERT_EQ_INT(rm_module_mon_topic_attached(fx.mon, RM_CMD_GAME_STATUS),
                       1);
    TEST_ASSERT_EQ_INT(
        rm_module_mon_topic_attached(fx.mon, RM_EVT_IR_COMMAND), 1);

    /* Enter/leave kick-out mode: both topics are removed then restored. */
    rm_module_mon_set_kick_out(fx.mon, 1);
    TEST_ASSERT_EQ_INT(rm_module_mon_topic_attached(fx.mon, RM_CMD_GAME_STATUS),
                       0);
    TEST_ASSERT_EQ_INT(
        rm_module_mon_topic_attached(fx.mon, RM_EVT_IR_COMMAND), 0);
    rm_module_mon_set_kick_out(fx.mon, 0);
    TEST_ASSERT_EQ_INT(rm_module_mon_topic_attached(fx.mon, RM_CMD_GAME_STATUS),
                       1);
    TEST_ASSERT_EQ_INT(
        rm_module_mon_topic_attached(fx.mon, RM_EVT_IR_COMMAND), 1);

    /*
     * max_queued == 1: a second 0x1600 event is rejected while the first
     * is still queued (the inbox itself is far from full).
     */
    memset(payload, 0, sizeof(payload));
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GAME_STATUS, payload,
                                     0x19u) >= 1u);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(fx.bus, RM_CMD_GAME_STATUS, payload,
                                            0x19u),
                       0u);
    /* Same golden depth for the IR command topic (4-byte payload). */
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_EVT_IR_COMMAND, payload,
                                     4u) >= 1u);
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(fx.bus, RM_EVT_IR_COMMAND,
                                            payload, 4u),
                       0u);

    /*
     * Fill one topic to its own 64-event cap, then prove an unrelated
     * topic can still enqueue its first event.  A 64-entry global inbox
     * would have rejected this publish.
     */
    for (i = 0u; i < 64u; i++) {
        TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_ENV_HEARTBEAT, payload,
                                         0x12u) >= 1u);
    }
    TEST_ASSERT_EQ_U64(rm_event_bus_publish(fx.bus, RM_CMD_ENV_HEARTBEAT, payload,
                                            0x12u),
                       0u);
    TEST_ASSERT(rm_event_bus_publish(fx.bus, RM_CMD_GET_ROOTFS_VERSION, payload,
                                     0x21u) >= 1u);

    fixture_deinit(&fx);
}

int main(void)
{
    RUN_TEST(test_errno_csv_and_faults);
    RUN_TEST(test_module_online_offline);
    RUN_TEST(test_version_info);
    RUN_TEST(test_rootfs_version_newline_and_missing);
    RUN_TEST(test_module_poll);
    RUN_TEST(test_shooter_and_power_hurt);
    RUN_TEST(test_base_telemetry_and_armor_forward);
    RUN_TEST(test_api_heat_report);
    RUN_TEST(test_config_handlers);
    RUN_TEST(test_kick_out_state_wire);
    RUN_TEST(test_kick_out_reattach_and_inbox_capacity);
    RUN_TEST(test_atsha_routing);
    RUN_TEST(test_server_if_selector);
    return rm_test_summary("test_module_mon");
}
