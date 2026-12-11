/*
 * RM MC02 v2 - protocol command identifiers and payload capacities.
 *
 * Semantic names.  Sources of truth, in order of authority:
 *   1. Referee server source (服务端/RoboMaster_Source/RMServer/Proto/
 *      RobotProtoIDConvertor.cs): wire-id -> server-side message names for
 *      the 0x0000..0x00FF range, plus 0x1416, 0x1500, 0x1A07/0x1A08.
 *   2. Module firmware (RE_Modules/projects/am): module-side names such as
 *      0x1000 (attack report), 0x1010/0x1011 (uid), 0x1017..0x1019.
 *   3. The MC02 handlers themselves (module_mon/game_mon/student_if/...).
 * Some ids carry different meanings on different links (noted inline).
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

/* ---- game / server link (names from the referee server source) ---- */

#define RM_CMD_GAME_CONTROL 0x0002u     /* server: RobotControlAck; MC02:
                                         * game-control subcommands (revive,
                                         * kick-out, power, ...) */
#define RM_CMD_ROBOT_LOGIN 0x0021u      /* server: RobotLoginAck */
#define RM_CMD_CFG_TAB 0x0023u          /* server: ConfigTabAck; MC02:
                                         * robot config tab update */
#define RM_CMD_GAME_STATE_SYNC 0x0024u  /* server: RobotDataSyncAck; MC02:
                                         * game status word (progress, hp,
                                         * server light effect, ...) */
#define RM_CMD_TIME_SYNC 0x0028u        /* MC02: student time-sync request
                                         * (server link: RobotResultAck) */
#define RM_CMD_TIME_SYNC_ALT 0x002Au    /* MC02: same time-sync handler
                                         * (server link: ServerToExt) */
#define RM_CMD_MODULE_LIFE 0x002Fu      /* server: CMD_MoudleLifeReq; am:
                                         * module stats request */
#define RM_CMD_COMM_TEST 0x0030u        /* server: CommunicationTest;
                                         * MC02: autotest request */
#define RM_CMD_SET_MARK_TIMESTAMP 0x0031u /* MC02: mark timestamp set
                                         * (am link: save attack record) */
#define RM_CMD_GET_MARK_TIMESTAMP 0x0032u /* MC02: mark timestamp get
                                         * (am link: report attack) */
#define RM_CMD_NTP_SERVER_IP 0x0037u    /* server: NtpServerIpAck */
#define RM_CMD_LURK_MODE_SET 0x0038u    /* server: LurkModeSet */
#define RM_CMD_QUERY_INFO 0x0080u       /* server: QueryInfo; MC02:
                                         * version info query */
#define RM_CMD_APP_UPDATE_MODE 0x0085u  /* MC02: enter app-update mode */

/* ---- link delay test (server: TestTimeDelay*) ---- */

#define RM_CMD_TEST_DELAY_DOWN_DATA 0x0091u
#define RM_CMD_TEST_DELAY_DOWN_COMPLETE 0x0092u
#define RM_CMD_TEST_DELAY_DOWN_ACK 0x0093u
#define RM_CMD_TEST_DELAY_DOWN_RECORD 0x0094u
#define RM_CMD_TEST_DELAY_ENV_DATA 0x0099u

/* ---- factory autotest (0x0030 is the request, odd ids are the per-
 *      stage requests, even ids the replies, 0x00E0 the observation
 *      push) ---- */

#define RM_CMD_AUTOTEST_REQ_1 0x00E1u
#define RM_CMD_AUTOTEST_REQ_2 0x00E3u
#define RM_CMD_AUTOTEST_REQ_3 0x00E5u
#define RM_CMD_AUTOTEST_REQ_4 0x00E7u
#define RM_CMD_AUTOTEST_REQ_5 0x00E9u
#define RM_CMD_AUTOTEST_REQ_6 0x00EBu
#define RM_CMD_AUTOTEST_REQ_7 0x00EDu
#define RM_CMD_AUTOTEST_REQ_8 0x00EFu

/* ---- server test + protocol link test (golden k_link_test_cmd_*) ---- */

#define RM_CMD_SERVERTEST_REPORT 0x0100u
#define RM_CMD_SERVERTEST_CFG 0x0101u
#define RM_CMD_SERVERTEST_CFG_ACK 0x0102u
#define RM_CMD_LINKTEST_PROBE 0x0103u     /* 114-byte probe, echo 0x0104 */
#define RM_CMD_LINKTEST_ECHO 0x0104u
#define RM_CMD_LINKTEST_PROBE_BIG 0x0105u /* large probe, echo 0x0106    */
#define RM_CMD_LINKTEST_ECHO_BIG 0x0106u

/* ---- robot modules (am = armor module firmware names) ---- */

#define RM_CMD_ARMOR_HIT 0x1000u        /* am: attack report (amplitude,
                                         * classifier, event counter) */
#define RM_CMD_ARMOR_CPUID_REQ 0x1010u  /* am: am_cmd_1010_uid */
#define RM_CMD_ARMOR_CFG_RESET 0x1018u  /* am: am_cmd_1018_report; MC02
                                         * sends it to reset plate config */
#define RM_CMD_ARMOR_STATUS 0x1019u     /* am: empty 1 s status report  */
#define RM_CMD_SHOOTER_DETECT 0x1200u   /* shooter speed/freq detection */
#define RM_CMD_IMU_CALIB 0x1203u        /* start/cancel IMU calibration */
#define RM_CMD_ROBOT_POSE 0x1204u       /* chassis pose cache (x,y,theta) */

/* ---- camera / VTM ---- */

#define RM_CMD_VTM_GET_CHANNEL_2018 0x1301u
#define RM_CMD_VTM_DETECT 0x1303u
#define RM_CMD_VTM_GET_CHANNEL_2019 0x1305u

/* ---- system / HMI ---- */

#define RM_CMD_SET_WIFI_MAC 0x1401u
#define RM_CMD_GET_WIFI_MAC 0x1404u
#define RM_CMD_SET_COUNTRY_CODE 0x1406u
#define RM_CMD_GET_COUNTRY_CODE 0x1407u
#define RM_CMD_UI_PAGE_QUERY 0x1410u        /* page name query */
#define RM_CMD_UI_PAGE_ENTER 0x1412u        /* page enter request */
#define RM_CMD_UI_PAGE_ENTER_REPLY 0x1413u
#define RM_CMD_SERVER_TEST 0x1414u          /* server test subcommands */
#define RM_CMD_BUFF_INFO 0x1416u            /* server: CMD_RobotBuffInfoAck */
#define RM_CMD_UI_LANG_BLOCK 0x1418u        /* dynamic language text block */
#define RM_CMD_VTM_TAB_UPDATE 0x1419u
#define RM_CMD_ENV_HEARTBEAT 0x1500u        /* server: EnvHeartBeatReq; am:
                                             * payload is an address assign */
#define RM_CMD_LIGHT_FORWARD 0x1502u        /* light cmd forwarded to LEDs */
#define RM_CMD_GAME_STATUS 0x1600u
#define RM_CMD_GAME_START 0x1700u

/* ---- student interface / power ---- */

#define RM_CMD_STUDENT_CMD 0x1800u          /* server: CustomDataReq */
#define RM_CMD_STUDENT_UI 0x1801u           /* UI packets to the client */
#define RM_CMD_SWITCH_CURRENT 0x1803u
#define RM_CMD_POWER_DATA 0x1805u
#define RM_CMD_MODULE_STATE 0x1807u         /* module status / armor acq id */

/* ---- capacitor (server: CAP_PushCAPInfo / CAP_PushCAPRTInfo) ---- */

#define RM_CMD_CAP_INFO 0x1A07u
#define RM_CMD_CAP_RT_INFO 0x1A08u

/* ---- UI menu data ---- */

#define RM_CMD_UI_MENU_DATA 0x39A0u

#define RM_CMD_WILDCARD 0xFFFFu             /* matches every topic */

/* ------------------------------------------------------------------ */
/* ATSHA204A service commands (0x1408..0x140D + 0x140F).               */
/* The golden ATSHA submission list is exactly 0x1408..0x140D plus     */
/* 0x140F (cluster_05_ui_pages.c:3481).  Command 0x140E belongs to     */
/* module_mon (module_mon_get_rootfs_version_cb) and must never be     */
/* routed to ATSHA.                                                    */
/* ------------------------------------------------------------------ */

#define RM_CMD_ATSHA_GET_CONFIG  0x1408u
#define RM_CMD_ATSHA_SET_CONFIG  0x1409u
#define RM_CMD_ATSHA_GET_DATA    0x140Au
#define RM_CMD_ATSHA_SET_DATA    0x140Bu
#define RM_CMD_ATSHA_LOCK_CONFIG 0x140Cu
#define RM_CMD_ATSHA_LOCK_DATA   0x140Du
/* 0x140F triggers the full ATSHA204A watchdog self-test. */
#define RM_CMD_ATSHA_CHECK       0x140Fu
/* Request for the 16-byte rootfs version reply; owned by module_mon. */
#define RM_CMD_GET_ROOTFS_VERSION 0x140Eu

/* ------------------------------------------------------------------ */
/* Sent-only wire commands (never registered with the publisher)      */
/* ------------------------------------------------------------------ */

#define RM_CMD_ROBOT_TYPE_ID 0x0004u /* robot type + id reply            */
#define RM_CMD_ROBOT_COLOR 0x0005u   /* robot colour reply               */
#define RM_CMD_LIGHT_COLOR 0x0006u   /* channel colour push (light mgr)  */
#define RM_CMD_ARMOR_HIT_FWD 0x0025u /* armor hit forward to the server
                                      * (server: OnHitReq) */
#define RM_CMD_SPEEDMON_FWD 0x0026u  /* speed-mon data forward
                                      * (server: WeaponFireReq) */
#define RM_CMD_RFID_OBS 0x0027u      /* RFID observation push
                                      * (server: RfidReq) */
#define RM_CMD_STUDENT_FORWARD 0x0029u /* student interface forward
                                      * (server: ExtToServer) */
#define RM_CMD_LIGHT_COLOR_2B 0x002Bu /* per-channel colour set          */
#define RM_CMD_MARK_TS_REPLY 0x0033u  /* mark timestamp reply            */
#define RM_CMD_APP_UPDATE_REPLY 0x008Fu /* app-update-mode empty v0 reply */
#define RM_CMD_AUTOTEST_OBS 0x00E0u   /* autotest observation push       */
#define RM_CMD_AUTOTEST_REPLY_1 0x00E2u
#define RM_CMD_AUTOTEST_REPLY_2 0x00E4u
#define RM_CMD_AUTOTEST_REPLY_3 0x00E6u
#define RM_CMD_AUTOTEST_REPLY_4 0x00E8u
#define RM_CMD_AUTOTEST_REPLY_5 0x00EAu
#define RM_CMD_AUTOTEST_REPLY_6 0x00ECu
#define RM_CMD_AUTOTEST_REPLY_7 0x00EEu
#define RM_CMD_AUTOTEST_REPLY_8 0x00F0u
#define RM_CMD_ARMOR_SET_GROUP 0x1005u /* am: am_cmd_1005_set_group      */
#define RM_CMD_GAME_FINISHED 0x100Au   /* game-finished notice to robot  */
#define RM_CMD_ARMOR_CPUID_REPORT 0x1011u /* am: am_cmd_1011_match_uid   */
#define RM_CMD_ARMOR_CFG_SEND 0x1017u  /* am: am_cmd_1017_thresholds     */
#define RM_CMD_LIGHT_SOLID 0x1154u     /* FE channel 01 B R G 00         */
#define RM_CMD_LIGHT_BAR 0x1156u       /* FE 01 01 level B R G 00        */
#define RM_CMD_LIGHT_CHARGE 0x1157u    /* FE 01 01 00 level 02 01 00 ... */
#define RM_CMD_LIGHT_BLINK 0x1158u     /* FE channel 01 01 32 FF ...     */
#define RM_CMD_LIGHT_REVIVE 0x1160u    /* 02 level 01 01 4B ...          */
#define RM_CMD_LIGHT_RESET 0x1162u     /* {channel}                      */
#define RM_CMD_ROBOT_CFG 0x1202u       /* robot config report            */
#define RM_CMD_VTM_SET_CHANNEL_V0 0x1300u
#define RM_CMD_VTM_SET_CHANNEL_V1 0x1304u
#define RM_CMD_UI_PAGE_QUERY_REPLY 0x1411u
#define RM_CMD_LOCATOR_STATE 0x1705u   /* locator state push             */
#define RM_CMD_LOCATOR_POSE 0x1706u    /* locator pose push              */
#define RM_CMD_POWER_SWITCH 0x1802u    /* power-manager switch-current   */
#define RM_CMD_POWER_THRESHOLD 0x1804u /* threshold + limit floats       */
#define RM_CMD_POWER_BUFFER 0x1806u    /* power buffer state             */
#define RM_CMD_POWER_THRESHOLD_RPT 0x1808u
#define RM_CMD_ROBOT_INFO_1 0x2001u    /* robot info report v1 to server */
#define RM_CMD_ROBOT_INFO_2 0x2002u    /* robot info report v2 to server */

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
