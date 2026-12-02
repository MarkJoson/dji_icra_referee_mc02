/*
 * RM MC02 v2 - protocol command identifiers and payload capacities.
 *
 * The 70 entries below are the exact (cmd_id, max_payload) pairs passed to
 * event_publisher_init()/pro_cmd_reg() by pro_cmd_reg_init() in
 * app/src/decomp/cluster_02_pro_cmd.c (golden address 0x0043e41c).
 * The maximum payload is the publisher's msg_size: subscribers to a topic
 * are created with exactly this size, and each dispatch publishes that many
 * bytes of the frame buffer (header included, as the golden pro_cmd_publish_*
 * wrappers do).
 *
 * Byte-exact mapping table (cmd_id -> max payload):
 *   0x0002/0x15  0x0021/0x15  0x0023/0x15A 0x0024/0x55
 *   0x0028/0x93  0x002A/0x93  0x002F/0x111 0x0030/0x12
 *   0x0031/0x26  0x0032/0x12  0x0037/0x15  0x0038/0x13
 *   0x0080/0x29  0x0085/0x11  0x0091/0x200 0x0092/0x200
 *   0x0099/0x200 0x00E1/0x75  0x00E3/0x75  0x00E5/0x75
 *   0x00E7/0x75  0x00E9/0x75  0x00EB/0x75  0x00ED/0x75
 *   0x00EF/0x75  0x0100/0x200 0x0101/0x1F  0x0102/0x15
 *   0x1000/0x1A  0x1010/0x1D  0x1018/0x1D  0x1019/0x12
 *   0x1200/0x26  0x1203/0x12  0x1204/0x1D  0x1301/0x14
 *   0x1303/0x12  0x1305/0x12  0x1401/0x17  0x1404/0x17
 *   0x1406/0x15  0x1407/0x15  0x1408/0x12  0x1409/0x31
 *   0x140A/0x12  0x140B/0x112 0x140C/0x12  0x140D/0x12
 *   0x140E/0x21  0x140F/0x12  0x1410/0x12  0x1412/0x27
 *   0x1413/0x15  0x1414/0x3D  0x1416/0x92  0x1418/0xA1
 *   0x1419/0x50  0x1500/0x12  0x1502/0x12  0x1600/0x19
 *   0x1700/0x25  0x1800/0x93  0x1801/0x93  0x1803/0x14
 *   0x1805/0x41  0x1807/0x22  0x1A07/0x2D  0x1A08/0x31
 *   0x39A0/0x23  0xFFFF/0x12
 */
#ifndef RM_PROTO_CMD_IDS_H
#define RM_PROTO_CMD_IDS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Registered protocol commands (70)                                   */
/* ------------------------------------------------------------------ */

#define RM_CMD_0002 0x0002u
#define RM_CMD_0021 0x0021u
#define RM_CMD_0023 0x0023u
#define RM_CMD_0024 0x0024u
#define RM_CMD_0028 0x0028u
#define RM_CMD_002A 0x002Au
#define RM_CMD_002F 0x002Fu
#define RM_CMD_0030 0x0030u
#define RM_CMD_0031 0x0031u
#define RM_CMD_0032 0x0032u
#define RM_CMD_0037 0x0037u
#define RM_CMD_0038 0x0038u
#define RM_CMD_0080 0x0080u
#define RM_CMD_0085 0x0085u
#define RM_CMD_0091 0x0091u
#define RM_CMD_0092 0x0092u
#define RM_CMD_0099 0x0099u
#define RM_CMD_00E1 0x00E1u
#define RM_CMD_00E3 0x00E3u
#define RM_CMD_00E5 0x00E5u
#define RM_CMD_00E7 0x00E7u
#define RM_CMD_00E9 0x00E9u
#define RM_CMD_00EB 0x00EBu
#define RM_CMD_00ED 0x00EDu
#define RM_CMD_00EF 0x00EFu
#define RM_CMD_0100 0x0100u
#define RM_CMD_0101 0x0101u
#define RM_CMD_0102 0x0102u
#define RM_CMD_0103 0x0103u
#define RM_CMD_0104 0x0104u
#define RM_CMD_0105 0x0105u
#define RM_CMD_0106 0x0106u
#define RM_CMD_1000 0x1000u
#define RM_CMD_1010 0x1010u
#define RM_CMD_1018 0x1018u
#define RM_CMD_1019 0x1019u
#define RM_CMD_1200 0x1200u
#define RM_CMD_1203 0x1203u
#define RM_CMD_1204 0x1204u
#define RM_CMD_1301 0x1301u
#define RM_CMD_1303 0x1303u
#define RM_CMD_1305 0x1305u
#define RM_CMD_1401 0x1401u
#define RM_CMD_1404 0x1404u
#define RM_CMD_1406 0x1406u
#define RM_CMD_1407 0x1407u
#define RM_CMD_1408 0x1408u
#define RM_CMD_1409 0x1409u
#define RM_CMD_140A 0x140Au
#define RM_CMD_140B 0x140Bu
#define RM_CMD_140C 0x140Cu
#define RM_CMD_140D 0x140Du
#define RM_CMD_140E 0x140Eu
#define RM_CMD_140F 0x140Fu
#define RM_CMD_1410 0x1410u
#define RM_CMD_1412 0x1412u
#define RM_CMD_1413 0x1413u
#define RM_CMD_1414 0x1414u
#define RM_CMD_1416 0x1416u
#define RM_CMD_1418 0x1418u
#define RM_CMD_1419 0x1419u
#define RM_CMD_1500 0x1500u
#define RM_CMD_1502 0x1502u
#define RM_CMD_1600 0x1600u
#define RM_CMD_1700 0x1700u
#define RM_CMD_1800 0x1800u
#define RM_CMD_1801 0x1801u
#define RM_CMD_1803 0x1803u
#define RM_CMD_1805 0x1805u
#define RM_CMD_1807 0x1807u
#define RM_CMD_1A07 0x1A07u
#define RM_CMD_1A08 0x1A08u
#define RM_CMD_39A0 0x39A0u
#define RM_CMD_FFFF 0xFFFFu

/*
 * ATSHA204A service commands handled by atsha_service.c.  The golden
 * ATSHA submission list is exactly 0x1408..0x140D plus 0x140F
 * (cluster_05_ui_pages.c:3481).  Command 0x140E belongs to module_mon
 * (module_mon_get_rootfs_version_cb) and must never be routed to ATSHA.
 */
#define RM_CMD_ATSHA_GET_CONFIG  RM_CMD_1408
#define RM_CMD_ATSHA_SET_CONFIG  RM_CMD_1409
#define RM_CMD_ATSHA_GET_DATA    RM_CMD_140A
#define RM_CMD_ATSHA_SET_DATA    RM_CMD_140B
#define RM_CMD_ATSHA_LOCK_CONFIG RM_CMD_140C
#define RM_CMD_ATSHA_LOCK_DATA   RM_CMD_140D
/* 0x140F triggers the full ATSHA204A watchdog self-test. */
#define RM_CMD_ATSHA_CHECK       RM_CMD_140F
/* Request for the 16-byte rootfs version reply; owned by module_mon. */
#define RM_CMD_GET_ROOTFS_VERSION RM_CMD_140E

/* ------------------------------------------------------------------ */
/* Internal synthetic event ids (not on the wire)                      */
/* ------------------------------------------------------------------ */

/* Published by the power/shooter damage path (cluster_08_sysparam.c). */
#define RM_EVT_POWER_HURT   0x20000001u /* 4-byte payload */
#define RM_EVT_SHOOTER_HURT 0x20000002u /* 8-byte payload */
/* Published by the IR receiver path (cluster_11_armor_ir.c). */
#define RM_EVT_IR_COMMAND   0x20000003u /* 4-byte payload */

typedef struct rm_cmd_spec {
    uint16_t cmd_id;
    uint16_t max_len;
} rm_cmd_spec_t;

/* Sorted built-in table (70 entries) and binary search. */
const rm_cmd_spec_t *rm_cmd_spec_table(size_t *count_out);
const rm_cmd_spec_t *rm_cmd_spec_find(uint16_t cmd_id);

#ifdef __cplusplus
}
#endif

#endif /* RM_PROTO_CMD_IDS_H */
