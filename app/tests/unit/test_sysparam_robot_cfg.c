/*
 * RM MC02 v2 - sysparam and RobotCfgTab tests.
 */
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "rm/core/endian.h"
#include "rm/core/kvstore.h"
#include "rm/crypto/crc.h"
#include "rm/domain/robot_cfg.h"
#include "rm/domain/sysparam.h"
#include "test_harness.h"

#ifdef RM_TEST_HTTP_API
#include "mongoose.h"
#include "rm/api/api_handlers.h"
#include "rm/api/api_server.h"
#include "rm/domain/game_state.h"
#endif

static char g_dir[64];
static char g_param[128];
static char g_loader[128];

static void setup_paths(void)
{
    int fd;

    (void)snprintf(g_dir, sizeof(g_dir), "/tmp/rm_dom_XXXXXX");
    TEST_ASSERT(mkdtemp(g_dir) != NULL);
    (void)snprintf(g_param, sizeof(g_param), "%s/param.dat", g_dir);
    (void)snprintf(g_loader, sizeof(g_loader), "%s/loader_param", g_dir);
    fd = open(g_loader, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    TEST_ASSERT(fd >= 0);
    if (fd >= 0) {
        static const uint8_t versions[10] = {
            0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x07u, 0x08u,
            0x00u, 0x00u
        };
        TEST_ASSERT_EQ_INT((int)write(fd, versions, sizeof(versions)),
                           (int)sizeof(versions));
        (void)close(fd);
    }
}

static void cleanup_paths(void)
{
    char backup[136];

    (void)snprintf(backup, sizeof(backup), "%s~", g_param);
    (void)unlink(backup);
    (void)unlink(g_param);
    (void)unlink(g_loader);
    (void)rmdir(g_dir);
}

static void copy_fixture(const char *name)
{
    char src[512];
    char buf[1024];
    size_t len;
    int in;
    int out;

    (void)snprintf(src, sizeof(src), "%s/%s", RM_TEST_FIXTURE_DIR, name);
    in = open(src, O_RDONLY);
    TEST_ASSERT(in >= 0);
    out = open(g_param, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    TEST_ASSERT(out >= 0);
    while (in >= 0 && out >= 0) {
        ssize_t got = read(in, buf, sizeof(buf));

        if (got <= 0) {
            break;
        }
        TEST_ASSERT_EQ_INT((int)write(out, buf, (size_t)got), (int)got);
        len = (size_t)got;
        TEST_ASSERT(len > 0u);
    }
    if (in >= 0) {
        (void)close(in);
    }
    if (out >= 0) {
        (void)close(out);
    }
}

static void write_loader_versions(void)
{
    uint8_t versions[10];
    int fd = open(g_loader, O_WRONLY | O_TRUNC);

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

static void test_sysparam_defaults_and_roundtrip(void)
{
    rm_sysparam_cfg_t cfg;
    rm_sysparam_t *sp;
    uint8_t mark[21];
    uint8_t out[21];
    const char *ssid;

    setup_paths();
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = g_param;
    cfg.loader_param_path = g_loader;
    sp = rm_sysparam_create(&cfg);
    TEST_ASSERT(sp != NULL);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_loader_version(sp), 0x01020304u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_app_version(sp), 0x05060708u);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_type(sp), 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_id(sp), 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(sp), 1);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_fun_mask(sp), 0u);
    TEST_ASSERT_STR_EQ(rm_sysparam_get_remember_ssid(sp),
                       "uNkNoWn1297nxiFwp2Lk");

    rm_sysparam_set_robot_id(sp, 101);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_type(sp), 2);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(sp), 2);
    rm_sysparam_set_robot_id(sp, 3);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_type(sp), 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(sp), 1);
    rm_sysparam_set_robot_id(sp, 205);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(sp), 0);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_type(sp), 1);

    rm_sysparam_set_fun_en(sp, 1u, 1);
    rm_sysparam_set_fun_en(sp, 3u, 1);
    TEST_ASSERT(rm_sysparam_get_fun_en(sp, 1u) != 0);
    TEST_ASSERT(rm_sysparam_get_fun_en(sp, 3u) != 0);
    TEST_ASSERT(rm_sysparam_get_fun_en(sp, 2u) == 0);
    rm_sysparam_set_remember_ssid(sp, "RM-TEST-SSID");
    TEST_ASSERT_STR_EQ(rm_sysparam_get_remember_ssid(sp), "RM-TEST-SSID");

    memset(mark, 0, sizeof(mark));
    rm_put_be32(mark, RM_SYSPARAM_MARK_TS_MAGIC);
    rm_put_be32(mark + 4u, RM_SYSPARAM_MARK_TS_DEFAULT_FLAGS);
    mark[8] = 0x5au;
    TEST_ASSERT_EQ_INT(rm_sysparam_set_mark_timestamp(sp, mark), 0);
    rm_sysparam_set_ntp_ip(sp, 0xc0a8017bu);
    rm_sysparam_set_coredump_enable(sp, 1u);
    TEST_ASSERT_EQ_INT(rm_sysparam_save(sp), RM_OK);
    TEST_ASSERT_EQ_INT(rm_sysparam_is_dirty(sp), 0);
    rm_sysparam_destroy(sp);

    sp = rm_sysparam_create(&cfg);
    TEST_ASSERT(sp != NULL);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_id(sp), 205);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_type(sp), 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(sp), 0);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_fun_mask(sp), 0x0au);
    TEST_ASSERT_STR_EQ(rm_sysparam_get_remember_ssid(sp), "RM-TEST-SSID");
    TEST_ASSERT_MEM_EQ(rm_sysparam_get_mark_timestamp(sp, out), mark, 21u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_ntp_ip(sp), 0xc0a8017bu);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_coredump_enable(sp), 1);
    ssid = rm_sysparam_get_remember_ssid(sp);
    TEST_ASSERT(ssid != NULL && strlen(ssid) == 12u);
    rm_sysparam_destroy(sp);
    cleanup_paths();
}

static void test_sysparam_loader_missing(void)
{
    rm_sysparam_cfg_t cfg;
    rm_sysparam_t *sp;

    setup_paths();
    (void)unlink(g_loader);
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = g_param;
    cfg.loader_param_path = g_loader;
    sp = rm_sysparam_create(&cfg);
    TEST_ASSERT(sp != NULL);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_loader_version(sp),
                       RM_SYSPARAM_VERSION_INVALID);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_app_version(sp),
                       RM_SYSPARAM_VERSION_INVALID);
    rm_sysparam_destroy(sp);
    cleanup_paths();
}

static void test_sysparam_real_fixture(void)
{
    rm_sysparam_cfg_t cfg;
    rm_sysparam_t *sp;
    uint8_t out[21];
    uint8_t factory[RM_SYSPARAM_FACTORY_RECORD_SIZE];

    setup_paths();
    copy_fixture("param_real.dat");
    write_loader_versions();
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = g_param;
    cfg.loader_param_path = g_loader;
    sp = rm_sysparam_create(&cfg);
    TEST_ASSERT(sp != NULL);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_loader_version(sp), 0x0500000au);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_app_version(sp), 0x07000012u);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_type(sp), 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_id(sp), 1);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(sp), 1);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_fun_mask(sp), 6u);
    TEST_ASSERT_STR_EQ(rm_sysparam_get_remember_ssid(sp),
                       "uNkNoWn1297nxiFwp2Lk");
    TEST_ASSERT_MEM_EQ(rm_sysparam_get_mark_timestamp(sp, out),
                       "\xe4\x09\xff\x5d\x01\x00\x00\x00"
                       "\x00\x00\x00\x00\x00\x00\x00\x00"
                       "\x00\x00\x00\x00\x00",
                       21u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_ntp_ip(sp), 0xc0a8017bu);
    TEST_ASSERT_EQ_INT(rm_sysparam_is_dirty(sp), 0);
    TEST_ASSERT_EQ_INT(rm_sysparam_factory_pending(sp), 0);
    TEST_ASSERT_EQ_INT(rm_kv_get(rm_sysparam_kv(sp), RM_CFG_PARAM_ID_FACTORY,
                                 factory, sizeof(factory)), sizeof(factory));
    TEST_ASSERT_MEM_EQ(factory, "\x07\xe5\x02\x00", sizeof(factory));
    rm_sysparam_destroy(sp);
    cleanup_paths();
}

static void test_sysparam_factory_record(void)
{
    static const uint8_t pending[] = {0x07u, 0xe5u, 0x01u, 0xe5u};
    static const uint8_t committed[] = {0x07u, 0xe5u, 0x02u, 0xe5u};
    static const uint8_t legacy[] = {0x00u, 0x00u, 0x07u, 0xe5u};
    static const uint8_t migrated[] = {0x07u, 0xe5u, 0x00u, 0x00u};
    rm_sysparam_cfg_t cfg = {0};
    rm_sysparam_t *sp;
    rm_kv_t *kv;
    uint8_t record[RM_SYSPARAM_FACTORY_RECORD_SIZE];

    setup_paths();
    copy_fixture("param_real.dat");
    kv = rm_kv_open(g_param);
    TEST_ASSERT(kv != NULL);
    cfg.shared_kv = kv;
    cfg.loader_param_path = g_loader;

    TEST_ASSERT_EQ_INT(rm_kv_put(kv, RM_CFG_PARAM_ID_FACTORY, pending,
                                 sizeof(pending)), RM_OK);
    sp = rm_sysparam_create(&cfg);
    TEST_ASSERT(sp != NULL);
    TEST_ASSERT_EQ_INT(rm_sysparam_factory_pending(sp), 1);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, RM_CFG_PARAM_ID_FACTORY, record,
                                 sizeof(record)), sizeof(record));
    TEST_ASSERT_MEM_EQ(record, pending, sizeof(record));

    rm_sysparam_set_factory_pending(sp, 2u);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, RM_CFG_PARAM_ID_FACTORY, record,
                                 sizeof(record)), sizeof(record));
    TEST_ASSERT_MEM_EQ(record, committed, sizeof(record));
    rm_sysparam_destroy(sp);
    sp = rm_sysparam_create(&cfg);
    TEST_ASSERT(sp != NULL);
    TEST_ASSERT_EQ_INT(rm_sysparam_factory_pending(sp), 0);
    rm_sysparam_destroy(sp);

    TEST_ASSERT_EQ_INT(rm_kv_put(kv, RM_CFG_PARAM_ID_FACTORY, legacy,
                                 sizeof(legacy)), RM_OK);
    sp = rm_sysparam_create(&cfg);
    TEST_ASSERT(sp != NULL);
    TEST_ASSERT_EQ_INT(rm_sysparam_factory_pending(sp), 0);
    TEST_ASSERT_EQ_INT(rm_kv_get(kv, RM_CFG_PARAM_ID_FACTORY, record,
                                 sizeof(record)), sizeof(record));
    TEST_ASSERT_MEM_EQ(record, migrated, sizeof(record));
    rm_sysparam_destroy(sp);
    rm_kv_close(kv);
    cleanup_paths();
}

static void test_robot_cfg_real_fixture(void)
{
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_sysparam_t *sp;
    rm_robot_cfg_t *rc;
    rm_robot_health_cfg_t health;
    rm_robot_power_cfg_t power;
    rm_robot_speed_cfg_t speed;
    rm_robot_heat_cfg_t heat;
    uint8_t vtm[RM_ROBOT_VTM_TABLE_SIZE];

    setup_paths();
    copy_fixture("param_real.dat");
    write_loader_versions();
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = g_param;
    scfg.loader_param_path = g_loader;
    sp = rm_sysparam_create(&scfg);
    TEST_ASSERT(sp != NULL);
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.param_path = g_param;
    rcfg.sysparam = sp;
    rc = rm_robot_cfg_create(&rcfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 1u), RM_OK);

    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 100);
    TEST_ASSERT_EQ_INT(health.max_hp, 100);
    TEST_ASSERT_EQ_INT(health.armor_damage[0], 10);
    TEST_ASSERT_EQ_INT(health.armor_damage[1], 100);
    TEST_ASSERT_EQ_INT(health.armor_damage[2], 10);
    rm_robot_cfg_get_power_limit(rc, &power);
    TEST_ASSERT_EQ_INT(power.threshold, 50);
    TEST_ASSERT_EQ_INT(power.limit, 60);
    rm_robot_cfg_get_speed_limit(rc, 0u, &speed);
    TEST_ASSERT(speed.threshold > 14.9f && speed.threshold < 15.1f);
    rm_robot_cfg_get_heat_limit(rc, 0u, &heat);
    TEST_ASSERT_EQ_INT(heat.ratio, 10);
    TEST_ASSERT_EQ_U64(rm_robot_cfg_get_vital_module_mask(rc), 0x13ffeull);

    rm_robot_cfg_vtm_get(rc, vtm);
    TEST_ASSERT_EQ_INT(vtm[0], 0x13);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 0u, 0u), 0x13);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 1u, 0u), 0x00);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 2u, 0u), 0x00);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 2u, 1u), 0x14);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 3u, 0u), 0x00);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 0u, 0x65u), 0x0c);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 0u, 200u), 0x00);

    rm_robot_cfg_destroy(rc);
    rm_sysparam_destroy(sp);
    cleanup_paths();
}

static void test_robot_cfg_defaults_and_crc(void)
{
    rm_robot_cfg_cfg_t cfg;
    rm_robot_cfg_t *rc;
    rm_robot_health_cfg_t health;
    uint8_t raw[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t corrupted[RM_ROBOT_CFG_WORK_SIZE];
    rm_kv_t *kv;
    uint8_t type;

    setup_paths();
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = g_param;
    rc = rm_robot_cfg_create(&cfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 1u), RM_OK);
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 200);
    TEST_ASSERT_EQ_INT(health.max_hp, 200);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(1u), 2);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(2u), 3);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(3u), 4);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(4u), 6);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(5u), 5);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(0x41u), 8);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(0x42u), 9);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(0x43u), 10);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(0x80u), 7);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_type_to_param_id(9u), 0);
    for (type = 6u; type <= 8u; type++) {
        TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, type), RM_OK);
        TEST_ASSERT_EQ_INT(rm_robot_cfg_get_robot_type(rc), type);
        rm_robot_cfg_get_health(rc, &health);
        TEST_ASSERT(health.max_hp != 0u);
    }

    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 4u), RM_OK);
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 600);
    TEST_ASSERT_EQ_INT(health.max_hp, 600);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 5u), RM_OK);
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 1000);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 0x43u), RM_OK);
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 2000);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 0x80u), RM_OK);
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 2000);

    /* Armor entries are stored as little-endian floats (1.9/4.7/3.5). */
    rm_robot_cfg_load_default(rc, 1u);
    rm_robot_cfg_get_raw(rc, raw);
    {
        float armor0 = rm_get_le_f32(raw + 0xcb);

        TEST_ASSERT(armor0 > 1.89f && armor0 < 1.91f);
    }
    {
        rm_robot_heat_cfg_t heat;
        uint8_t original = raw[0x5cu + 8u];

        rm_robot_cfg_get_heat_limit(rc, 0u, &heat);
        heat.ratio = 37u;
        rm_robot_cfg_set_heat_limit(rc, 0u, &heat);
        rm_robot_cfg_get_raw(rc, raw);
        TEST_ASSERT_EQ_INT(raw[0x5cu + 8u], original);
        TEST_ASSERT_EQ_INT(raw[0x5cu + 0x10u], 37);
    }

    /* Corrupt a persisted config record: load must fall back to defaults. */
    memset(corrupted, 0, sizeof(corrupted));
    kv = rm_kv_open(g_param);
    TEST_ASSERT(kv != NULL);
    TEST_ASSERT_EQ_INT(rm_kv_put(kv, 2u, corrupted, sizeof(corrupted)),
                       RM_OK);
    rm_kv_close(kv);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 1u), RM_OK);
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 200);

    /* Save a valid record and reload it. */
    rm_robot_cfg_get_raw(rc, raw);
    raw[0x08] = 0x01u;
    raw[0x09] = 0x2cu; /* 300 */
    TEST_ASSERT_EQ_INT(rm_robot_cfg_save(rc, 1u, raw), RM_OK);
    TEST_ASSERT(rm_crc16_verify(raw, RM_ROBOT_CFG_WORK_SIZE));
    rm_robot_cfg_destroy(rc);
    rc = rm_robot_cfg_create(&cfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 1u), RM_OK);
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 300);
    rm_robot_cfg_destroy(rc);
    cleanup_paths();
}

/*
 * Inverse of RobotCfgTab_Update's wire transform: turn a canonical
 * (big-endian native) image into the little-endian 0x23 packet body.
 */
static void encode_update_body(const uint8_t *raw, uint8_t *body)
{
    static const unsigned u16_offsets[9] = {
        0x08u, 0x0au, 0x0cu, 0x0eu, 0x10u, 0x12u, 0x14u, 0x16u, 0x18u
    };
    unsigned i;

    memcpy(body, raw, RM_ROBOT_CFG_WORK_SIZE);
    for (i = 0; i < 9u; i++) {
        uint16_t value = rm_get_be16(body + u16_offsets[i]);

        rm_put_le16(body + u16_offsets[i], value);
    }
    for (i = 0; i < 3u; i++) {
        uint8_t *speed = body + 0x26u + i * 0x12u;
        uint8_t *heat = body + 0x5cu + i * 0x13u;
        uint8_t *freq = body + 0x95u + i * 0x12u;
        float sf = rm_get_be_f32(raw + 0x26u + i * 0x12u);
        float ff = rm_get_be_f32(raw + 0x95u + i * 0x12u);
        uint16_t sv = rm_get_be16(raw + 0x26u + i * 0x12u + 4u);
        uint8_t tmp;

        rm_put_le_f32(speed, sf);
        rm_put_le16(speed + 4u, sv);
        rm_put_le16(heat, rm_get_be16(raw + 0x5cu + i * 0x13u));
        rm_put_le16(heat + 2u, rm_get_be16(raw + 0x5cu + i * 0x13u + 2u));
        rm_put_le16(heat + 0x11u,
                    rm_get_be16(raw + 0x5cu + i * 0x13u + 0x11u));
        /* Inverse of (byteswap float, then swap bytes +4/+5). */
        tmp = freq[4];
        freq[4] = freq[5];
        freq[5] = tmp;
        rm_put_le_f32(freq, ff);
    }
}

static void test_robot_cfg_update_and_vtm(void)
{
    rm_robot_cfg_cfg_t cfg;
    rm_robot_cfg_t *rc;
    uint8_t packet[RM_ROBOT_CFG_UPDATE_LEN];
    uint8_t raw[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t vtm[RM_ROBOT_VTM_TABLE_SIZE];
    uint8_t custom[RM_ROBOT_VTM_TABLE_SIZE];
    rm_robot_health_cfg_t health;

    setup_paths();
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = g_param;
    rc = rm_robot_cfg_create(&cfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 1u), RM_OK);
    rm_robot_cfg_get_raw(rc, raw);

    /* Build the 0x23 packet by applying the inverse wire transform. */
    memset(packet, 0, sizeof(packet));
    rm_put_le32(packet, RM_ROBOT_CFG_UPDATE_MAGIC);
    raw[0x08] = 0x01u;
    raw[0x09] = 0x90u; /* initial HP 400 */
    encode_update_body(raw, packet + 4u);
    packet[4u + 0x08u] = 0x90u;
    packet[4u + 0x09u] = 0x01u;
    TEST_ASSERT_EQ_INT(rm_robot_cfg_update(rc, packet, sizeof(packet)),
                       RM_OK);
    /*
     * RobotCfgTab tail: packet offsets 0x147..0x148 (body 0x143..0x144)
     * must carry the CRC16 of the transformed record, both in the
     * intermediate packet image and in the persisted work image.
     */
    TEST_ASSERT(rm_crc16_verify(packet + 4u, RM_ROBOT_CFG_WORK_SIZE));
    {
        uint8_t tailwork[RM_ROBOT_CFG_WORK_SIZE];

        rm_robot_cfg_get_raw(rc, tailwork);
        TEST_ASSERT(rm_crc16_verify(tailwork, RM_ROBOT_CFG_WORK_SIZE));
    }
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 400);
    {
        uint8_t roundtrip[RM_ROBOT_CFG_WORK_SIZE];
        unsigned off;

        rm_robot_cfg_get_raw(rc, roundtrip);
        for (off = 0; off < RM_ROBOT_CFG_WORK_SIZE; off++) {
            if (off == 0x08u || off == 0x09u) {
                continue;
            }
            /*
             * 0x143..0x144 is the CRC16 tail: the golden Save recomputes
             * it after every update, so it is not part of the round-trip
             * field comparison.
             */
            if (off >= RM_ROBOT_CFG_WORK_SIZE - 2u) {
                continue;
            }
            if (roundtrip[off] != raw[off]) {
                (void)fprintf(stderr,
                              "update roundtrip mismatch at %02x: %02x != %02x\n",
                              off, roundtrip[off], raw[off]);
                TEST_ASSERT(0);
                break;
            }
        }
    }
    TEST_ASSERT_EQ_U64(rm_robot_cfg_get_vital_module_mask(rc), 0x13ffeull);

    rm_robot_cfg_vtm_get(rc, vtm);
    TEST_ASSERT_EQ_INT(vtm[0], 0x13);
    memset(custom, 0xa5, sizeof(custom));
    rm_robot_cfg_vtm_update(rc, custom);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 0u, 0u), 0xa5);
    rm_robot_cfg_vtm_reset_def(rc);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 0u, 0u), 0x13);

    rm_robot_cfg_destroy(rc);
    /* Persistence of a custom VTM table through the same kv. */
    rc = rm_robot_cfg_create(&cfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_vtm_ch_get(rc, 0u, 0u), 0x13);
    rm_robot_cfg_destroy(rc);
    cleanup_paths();
}

/*
 * Boundary regression: a real RMServer 0x0023 payload is exactly 0x147
 * bytes (magic + 0x143-byte body, no flash CRC16 tail).  Allocate exactly
 * that many bytes so ASan flags any over-read or over-write; the transform
 * and CRC16 append must stay inside rm_robot_cfg_update()'s private work
 * image.  The caller buffer is only rewritten in place within its length.
 */
static void test_robot_cfg_update_exact_wire_len(void)
{
    rm_robot_cfg_cfg_t cfg;
    rm_robot_cfg_t *rc;
    uint8_t encoded[RM_ROBOT_CFG_UPDATE_LEN];
    uint8_t raw[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t work[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t *packet;
    rm_robot_health_cfg_t health;

    setup_paths();
    memset(&cfg, 0, sizeof(cfg));
    cfg.param_path = g_param;
    rc = rm_robot_cfg_create(&cfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 1u), RM_OK);
    rm_robot_cfg_get_raw(rc, raw);
    raw[0x08] = 0x01u;
    raw[0x09] = 0x90u; /* initial HP 400 */
    raw[0x0a] = 0x01u;
    raw[0x0b] = 0xf4u; /* maximum HP 500 */

    /* Build the wire payload through the 0x149-byte scratch image. */
    memset(encoded, 0, sizeof(encoded));
    rm_put_le32(encoded, RM_ROBOT_CFG_UPDATE_MAGIC);
    encode_update_body(raw, encoded + RM_ROBOT_CFG_UPDATE_BODY);

    packet = (uint8_t *)malloc(RM_ROBOT_CFG_UPDATE_WIRE_LEN);
    TEST_ASSERT(packet != NULL);
    if (packet == NULL) {
        rm_robot_cfg_destroy(rc);
        cleanup_paths();
        return;
    }
    memcpy(packet, encoded, RM_ROBOT_CFG_UPDATE_WIRE_LEN);
    rm_robot_cfg_set_valid(rc, 1u);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_update(rc, packet,
                                           RM_ROBOT_CFG_UPDATE_WIRE_LEN),
                       RM_OK);
    TEST_ASSERT(rm_robot_cfg_get_valid(rc));
    rm_robot_cfg_get_health(rc, &health);
    TEST_ASSERT_EQ_INT(health.cur_hp, 400);
    TEST_ASSERT_EQ_INT(health.max_hp, 500);
    rm_robot_cfg_get_raw(rc, work);
    TEST_ASSERT(rm_crc16_verify(work, RM_ROBOT_CFG_WORK_SIZE));
    /* Compatibility copy-back: magic untouched, body == work body. */
    TEST_ASSERT_EQ_U64(rm_get_le32(packet), RM_ROBOT_CFG_UPDATE_MAGIC);
    TEST_ASSERT_MEM_EQ(packet + RM_ROBOT_CFG_UPDATE_BODY, work,
                       RM_ROBOT_CFG_WIRE_BODY_SIZE);

    /* One byte short of the wire payload must be rejected and invalidate. */
    rm_robot_cfg_set_valid(rc, 1u);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_update(
                           rc, packet,
                           RM_ROBOT_CFG_UPDATE_WIRE_LEN - 1u),
                       RM_ERR_PARAM);
    TEST_ASSERT(!rm_robot_cfg_get_valid(rc));

    free(packet);
    rm_robot_cfg_destroy(rc);
    cleanup_paths();
}

static void test_lookup_tables(void)
{
    uint8_t info[2];

    TEST_ASSERT_STR_EQ(rm_robot_type_str(1u), "Standard");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(2u), "Hero");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(3u), "Engineer");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(4u), "Sentry");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(5u), "Aerial");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(6u), "DartLaunch");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(7u), "Radar");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(8u), "Outpost");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(0x41u), "EquipX");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(0x42u), "EquipY");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(0x43u), "EquipZ");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(0x80u), "Base");
    TEST_ASSERT_STR_EQ(rm_robot_type_str(0u), "Invalid");

    TEST_ASSERT_STR_EQ(rm_robot_name_str(1u), "Red 1");
    TEST_ASSERT_STR_EQ(rm_robot_name_str(17u), "Red 17");
    TEST_ASSERT_STR_EQ(rm_robot_name_str(101u), "Blue 1");
    TEST_ASSERT_STR_EQ(rm_robot_name_str(117u), "Blue 16");
    TEST_ASSERT_STR_EQ(rm_robot_name_str(118u), "Invalid");
    TEST_ASSERT_STR_EQ(rm_robot_name_str(201u), "Neutral 1");
    TEST_ASSERT_STR_EQ(rm_robot_name_str(210u), "Neutral 10");
    TEST_ASSERT_STR_EQ(rm_robot_name_str(211u), "Invalid");

    TEST_ASSERT_STR_EQ(rm_module_name_str(0u), "LightInd");
    TEST_ASSERT_STR_EQ(rm_module_name_str(1u), "Armor0");
    TEST_ASSERT_STR_EQ(rm_module_name_str(15u), "Camera");
    TEST_ASSERT_STR_EQ(rm_module_name_str(16u), "Locator");
    TEST_ASSERT_STR_EQ(rm_module_name_str(17u), "PowerMgr");
    TEST_ASSERT_STR_EQ(rm_module_name_str(18u), "CapMgr");
    TEST_ASSERT_STR_EQ(rm_module_name_str(31u), "ExtC2");
    TEST_ASSERT_STR_EQ(rm_module_name_str(32u), "Server");
    TEST_ASSERT_STR_EQ(rm_module_name_str(33u), "Invalid");

    info[0] = 0x02u;
    info[1] = 0x03u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 4);
    info[0] = 0x03u;
    info[1] = 0x02u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x0d);
    info[0] = 0x04u;
    info[1] = 0x00u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x0e);
    info[0] = 0x06u;
    info[1] = 0x00u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x0f);
    info[0] = 0x0fu;
    info[1] = 0x00u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x11);
    info[0] = 0x20u;
    info[1] = 0x06u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x19);
    info[0] = 0x21u;
    info[1] = 0x02u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x1c);
    info[0] = 0x22u;
    info[1] = 0x02u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x1f);
    info[0] = 0x80u;
    info[1] = 0x00u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), 0x20);
    info[0] = 0x80u;
    info[1] = 0x01u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), -1);
    info[0] = 0x11u;
    info[1] = 0x00u;
    TEST_ASSERT_EQ_INT(rm_transform_idx_to_module_type(info), -1);
}

/*
 * Regression for the two-descriptor param.dat bug: sysparam and robot_cfg
 * alternate writes while the store performs size-changing rebuild+rename
 * operations and record deletion/reinsertion.  With one shared rm_kv_t
 * (golden default handle + mutex) no update may be lost.
 */
static void test_shared_kv_alternating_writes(void)
{
    rm_kv_t *kv;
    rm_sysparam_cfg_t scfg;
    rm_robot_cfg_cfg_t rcfg;
    rm_sysparam_t *sp;
    rm_robot_cfg_t *rc;
    uint8_t image[RM_ROBOT_CFG_WORK_SIZE];
    uint8_t scratch[32];
    size_t len;
    unsigned i;

    setup_paths();
    write_loader_versions();
    kv = rm_kv_open(g_param);
    TEST_ASSERT(kv != NULL);
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = g_param;
    scfg.loader_param_path = g_loader;
    scfg.shared_kv = kv;
    sp = rm_sysparam_create(&scfg);
    TEST_ASSERT(sp != NULL);
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.shared_kv = kv;
    rcfg.sysparam = sp;
    rc = rm_robot_cfg_create(&rcfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load_default(rc, 1u), RM_OK);

    for (i = 0u; i < 20u; i++) {
        /* sysparam write (fixed 0x54-byte record). */
        rm_sysparam_set_robot_id(sp, (uint8_t)(i + 1u));
        TEST_ASSERT_EQ_INT(rm_sysparam_save(sp), RM_OK);

        /* robot_cfg write (0x145-byte record). */
        rm_robot_cfg_get_raw(rc, image);
        image[1] = (uint8_t)i;
        TEST_ASSERT_EQ_INT(rm_robot_cfg_save(rc, 1u, image), RM_OK);

        /* Size-changing record forces rebuild through "<path>~" + rename. */
        len = 8u + (i % 7u);
        memset(scratch, (int)i, sizeof(scratch));
        TEST_ASSERT_EQ_INT(rm_kv_put(kv, 0x77u, scratch, len), RM_OK);

        /* Alternate again, then delete/reinsert both records. */
        rm_sysparam_set_robot_color(sp, (uint8_t)(i + 2u));
        TEST_ASSERT_EQ_INT(rm_sysparam_save(sp), RM_OK);
        TEST_ASSERT_EQ_INT(rm_kv_remove(kv, 0x77u), RM_OK);
        if (i == 7u) {
            /* Robot type 1 persists as param id 2. */
            TEST_ASSERT_EQ_INT(rm_kv_remove(kv, 2u), RM_OK);
            TEST_ASSERT_EQ_INT(
                rm_kv_remove(kv, RM_CFG_PARAM_ID_SYSPARAM), RM_OK);
            rm_sysparam_set_robot_id(sp, (uint8_t)(i + 1u));
            TEST_ASSERT_EQ_INT(rm_sysparam_save(sp), RM_OK);
        }
        TEST_ASSERT_EQ_INT(rm_robot_cfg_save(rc, 1u, image), RM_OK);
    }

    /* Same-handle reads see every update. */
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(sp), 20u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_color(sp), 21u);
    rm_robot_cfg_load(rc, 1u);
    rm_robot_cfg_get_raw(rc, image);
    TEST_ASSERT_EQ_U64(image[1], 19u);

    /* Reopen from disk: alternating writes survived every rename. */
    rm_robot_cfg_destroy(rc);
    rm_sysparam_destroy(sp);
    rm_kv_close(kv);

    kv = rm_kv_open(g_param);
    TEST_ASSERT(kv != NULL);
    memset(&scfg, 0, sizeof(scfg));
    scfg.param_path = g_param;
    scfg.loader_param_path = g_loader;
    scfg.shared_kv = kv;
    sp = rm_sysparam_create(&scfg);
    TEST_ASSERT(sp != NULL);
    memset(&rcfg, 0, sizeof(rcfg));
    rcfg.shared_kv = kv;
    rcfg.sysparam = sp;
    rc = rm_robot_cfg_create(&rcfg);
    TEST_ASSERT(rc != NULL);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_id(sp), 20u);
    TEST_ASSERT_EQ_U64(rm_sysparam_get_robot_color(sp), 21u);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(rc, 1u), RM_OK);
    rm_robot_cfg_get_raw(rc, image);
    TEST_ASSERT_EQ_U64(image[1], 19u);

    rm_robot_cfg_destroy(rc);
    rm_sysparam_destroy(sp);
    rm_kv_close(kv);
    cleanup_paths();
}

#ifdef RM_TEST_HTTP_API
static void put_color(rm_api_server_t *server, const char *json, const char *applied)
{
    struct mg_connection connection = {0};
    struct mg_http_message request = {0};

    request.headers[0].name = mg_str("Content-Type");
    request.headers[0].value = mg_str("application/json");
    request.body = mg_str(json);
    rm_api_handle_put_config(&connection, &request, server);
    TEST_ASSERT(memmem(connection.send.buf, connection.send.len, "HTTP/1.1 200", 12u) != NULL);
    TEST_ASSERT(memmem(connection.send.buf, connection.send.len, applied, strlen(applied)) != NULL);
    mg_iobuf_free(&connection.send);
}

static void test_api_robot_color_persistence(void)
{
    rm_sysparam_cfg_t scfg = {0};
    rm_robot_cfg_cfg_t rcfg = {0};
    rm_api_server_cfg_t acfg = {0};
    rm_api_server_t *server;
    rm_kv_t *kv;

    setup_paths();
    kv = rm_kv_open(g_param);
    TEST_ASSERT(kv != NULL);
    scfg.param_path = g_param;
    scfg.loader_param_path = g_loader;
    scfg.shared_kv = kv;
    acfg.sysparam = rm_sysparam_create(&scfg);
    rcfg.sysparam = acfg.sysparam;
    rcfg.shared_kv = kv;
    acfg.robot_cfg = rm_robot_cfg_create(&rcfg);
    acfg.game_state = rm_game_state_create();
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load_default(acfg.robot_cfg, 1u), RM_OK);
    server = rm_api_server_create(&acfg);
    TEST_ASSERT(server != NULL);

    put_color(server, "{\"robot_id\":9,\"robot_color\":2}", "\"applied\":[\"robot_color\"]");
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(acfg.sysparam), 2);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_get_color(acfg.robot_cfg), 2);
    rm_sysparam_set_robot_color(acfg.sysparam, 1u);
    put_color(server, "{\"robot_color\":2}", "\"applied\":[\"robot_color\"]");
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(acfg.sysparam), 2);
    rm_api_server_destroy(server);
    rm_robot_cfg_destroy(acfg.robot_cfg);
    rm_sysparam_destroy(acfg.sysparam);
    rm_kv_close(kv);

    kv = rm_kv_open(g_param);
    TEST_ASSERT(kv != NULL);
    scfg.shared_kv = kv;
    rcfg.shared_kv = kv;
    acfg.sysparam = rm_sysparam_create(&scfg);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_id(acfg.sysparam), 9);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(acfg.sysparam), 2);
    rcfg.sysparam = acfg.sysparam;
    acfg.robot_cfg = rm_robot_cfg_create(&rcfg);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(acfg.robot_cfg, 1u), RM_OK);
    acfg.config_volatile = 1;
    server = rm_api_server_create(&acfg);
    TEST_ASSERT(server != NULL);
    put_color(server, "{\"robot_color\":0}", "\"applied\":[\"robot_color\"]");
    TEST_ASSERT_EQ_INT(rm_robot_cfg_get_color(acfg.robot_cfg), 0);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(acfg.sysparam), 0);
    rm_sysparam_read(acfg.sysparam);
    TEST_ASSERT_EQ_INT(rm_sysparam_get_robot_color(acfg.sysparam), 2);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_load(acfg.robot_cfg, 1u), RM_OK);
    TEST_ASSERT_EQ_INT(rm_robot_cfg_get_color(acfg.robot_cfg), 2);

    rm_api_server_destroy(server);
    rm_robot_cfg_destroy(acfg.robot_cfg);
    rm_sysparam_destroy(acfg.sysparam);
    rm_game_state_destroy(acfg.game_state);
    rm_kv_close(kv);
    cleanup_paths();
}
#endif

int main(void)
{
#ifdef RM_TEST_HTTP_API
    RUN_TEST(test_api_robot_color_persistence);
#endif
    RUN_TEST(test_sysparam_defaults_and_roundtrip);
    RUN_TEST(test_sysparam_loader_missing);
    RUN_TEST(test_sysparam_real_fixture);
    RUN_TEST(test_sysparam_factory_record);
    RUN_TEST(test_robot_cfg_real_fixture);
    RUN_TEST(test_robot_cfg_defaults_and_crc);
    RUN_TEST(test_robot_cfg_update_and_vtm);
    RUN_TEST(test_robot_cfg_update_exact_wire_len);
    RUN_TEST(test_lookup_tables);
    RUN_TEST(test_shared_kv_alternating_writes);
    return rm_test_summary("sysparam_robot_cfg");
}
