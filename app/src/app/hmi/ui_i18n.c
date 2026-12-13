/*
 * RM MC02 v2 - HMI language tables.
 *
 * English strings reproduce the golden menu labels (verified in the
 * .data/.rodata string table around 0x488f8..0x49848).  Chinese strings
 * are GB2312-encoded so that rm_canvas_gb_text() renders them with the
 * golden 12x12 chinese1212 library.  ui_lang_dynamic_str_load_handle()
 * stores the 0x90-byte block carried by command 0x1418; its first NUL
 * terminated string replaces the dynamic equipment name, exactly like
 * ui_lang_load_dynamicy_str(dynamic_lang_en).
 */
#include "rm/app/hmi.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RM_UI_DYNAMIC_SIZE 0x90u
#define RM_UI_DYNAMIC_FRAME_OFF 0x0fu
#define RM_UI_DYNAMIC_SLOTS 6u

struct rm_ui_i18n {
    rm_ui_lang_t lang;
    int dynamic_loaded;
    uint32_t dynamic_revision;
    uint8_t dynamic[RM_UI_DYNAMIC_SIZE];
    char dynamic_name[RM_UI_DYNAMIC_SIZE + 1u];
    /*
     * Fixed 24-byte bilingual records: English name at record+0 (12
     * bytes) and Chinese name at record+12 (12 bytes).  Slots:
     * X, Y, Z, ExtA, ExtB, ExtC.
     */
    char dynamic_slots_en[RM_UI_DYNAMIC_SLOTS][13];
    char dynamic_slots_zh[RM_UI_DYNAMIC_SLOTS][13];
    unsigned dynamic_slot_count;
    char ext_buf[9][72];
    char robot_name_buf[64];
    char overridden[4][48];
    int overridden_used[4];
};

static const char *const k_text_en[RM_UI_TEXT_COUNT] = {
    "MainPage",
    "RealTimeDataPage",
    "Robot ID   Setup",
    "Robot Type Setup",
    "Module     Setup",
    "Game       Setup",
    "WIFI       Setup",
    "Language   Setup",
    "Debug      Option",
    "Read       Version",
    "Develop    Option",
    "Red",
    "Blue",
    "NEUTRAL",
    "Ext Module Setup",
    "Inquire EXT Module ",
    "RFID       Setup  ",
    "VTM Country Code",
    "Special Mode",
    "Coredump File",
    "Armor ID   Setup",
    "Shooter Setup",
    "RFID       Setup",
    "Measure Info",
    "Red RFID Card Write",
    "Blue RFID Card Write",
    "ICRA RFID Card Write",
    "Line 1",
    "Line 2",
    "Line 3",
    "Robot  EquipmentX",
    "Robot  EquipmentY",
    "Robot  EquipmentZ",
    "EquipX",
    "EquipY",
    "EquipZ",
    "ExtA0",
    "ExtA1",
    "ExtA2",
    "ExtB0",
    "ExtB1",
    "ExtB2",
    "ExtC0",
    "ExtC1",
    "ExtC2",
    /* Golden .rodata 0x447528 (LANG_MAIN_FACTORY_TIP).  The missing space
     * in "theserver" and the exact length are significant: oled_show_text()
     * wraps every 21 bytes into the three lines seen on the panel. */
    "Please connect to theserver to update the configuration table",
    "Logging in",
    "WiFi connecting",
    "Fault",
    "%u module",
    "%u modules",
    "%s offline",
    "%s fault %d %s",
    "Module abnormal",
    "Command sent",
    "Rebooting",
    "Reading version",
    "Module not found",
    "Setup success",
    "Save success",
    "Operation failed",
    "Updating...",
    "running well.",
    "offline",
    "English",
    "Chinese",
    "Back",
    "Save",
    "Cancel",
    "Scan WiFi",
    "Connect WiFi",
    "SSID",
    "Password",
    "WiFi MAC",
    "WiFi IP",
    "Robot ID",
    "Robot Type",
    "Max HP",
    "Max Power",
    "Max Heat",
    "Max Speed",
    "Armor ID",
    "Error List",
    "Read Version",
    "VTM Country Code",
    "RFID Write",
    "Cap Measure",
    "Cap Realtime Info",
    "Developer Option",
    "Special Mode",
    "Coredump",
    "Debug",
    "Yes",
    "No",
    "On",
    "Off",
    [RM_UI_TEXT_API_MODE] = "API Mode",
    [RM_UI_TEXT_API_CURRENT_MODE] = "Current mode: %s",
    [RM_UI_TEXT_API_USB_DOWN] = "DOWN",
    [RM_UI_TEXT_API_USB_NO_IP] = "NO IP",
    [RM_UI_TEXT_API_USB_UP] = "UP",
    [RM_UI_TEXT_API_WAIT] = "WAIT",
    [RM_UI_TEXT_API_START] = "START",
    [RM_UI_TEXT_API_ON] = "ON",
    [RM_UI_TEXT_API_ERR] = "ERR",
    [RM_UI_TEXT_API_OFF] = "OFF",
    [RM_UI_TEXT_API_RESTART] = "Restarting in %us",
    [RM_UI_TEXT_API_ENABLE_WIFI] = "Enable WiFi?",
    [RM_UI_TEXT_API_ENABLE] = "Enable API?",
    [RM_UI_TEXT_API_WIFI_RESTART] = "App will restart",
    [RM_UI_TEXT_API_DISABLE_WIFI] = "Stops WiFi control",
    [RM_UI_TEXT_API_CONFIRM] = "OK confirm / Back",
    [RM_UI_TEXT_API_READ_ONLY] = "Read only",
    [RM_UI_TEXT_API_CHANGE_MODE] = "OK change mode",
    [RM_UI_TEXT_API_LISTEN_FAILED] = "Listen %u failed",
    [RM_UI_TEXT_API_SAVE_FAILED] = "Save mode failed",
    [RM_UI_TEXT_ROBOT_STANDARD] = "Robot  Standard",
    [RM_UI_TEXT_ROBOT_HERO] = "Robot  Hero",
    [RM_UI_TEXT_ROBOT_ENGINEER] = "Robot  Engineer",
    [RM_UI_TEXT_ROBOT_SENTRY] = "Robot  Sentry",
    [RM_UI_TEXT_ROBOT_AERIAL] = "Robot  Aerial",
    [RM_UI_TEXT_ROBOT_DART] = "Robot  DartLaunch",
    [RM_UI_TEXT_ROBOT_RADAR] = "Robot  Radar",
    [RM_UI_TEXT_ROBOT_BASE] = "Robot  Base",
    [RM_UI_TEXT_ROBOT_OUTPOST] = "Robot  Outpost",
    [RM_UI_TEXT_VERSION_MAIN] = "Main Control",
    [RM_UI_TEXT_VERSION_ARMOR] = "Armor Module",
    [RM_UI_TEXT_VERSION_POWER] = "Power Manager",
    [RM_UI_TEXT_VERSION_SHOOTER] = "Shooter Setup",
    [RM_UI_TEXT_VERSION_RFID] = "RFID Module",
    [RM_UI_TEXT_VERSION_LIGHT] = "Light Indicator",
    [RM_UI_TEXT_VERSION_VTM] = "Video Transmitter",
    [RM_UI_TEXT_VERSION_LOCATION] = "Locating Module",
    [RM_UI_TEXT_VERSION_CAP] = "Capacitance",
    [RM_UI_TEXT_VERSION_EXT_A] = "Ext Module A",
    [RM_UI_TEXT_VERSION_EXT_B] = "Ext Module B",
    [RM_UI_TEXT_VERSION_EXT_C] = "Ext Module C",
    [RM_UI_TEXT_ARMOR_ID_RESET] = "Armor ID Reset",
    [RM_UI_TEXT_SPEED_MON_ID_RESET] = "Speed Mon ID Reset",
    [RM_UI_TEXT_COMPASS_CALIBRATION] = "Calibrate Compass",
    [RM_UI_TEXT_CAP_MEASURE_START] = "Measure Start",
    [RM_UI_TEXT_CAP_MEASURE_STOP] = "Measure Stop",
    [RM_UI_TEXT_CAP_MEASURE_INFO] = "Measure Info",
    [RM_UI_TEXT_GAME_RESET_HP] = "Reset     HP",
    [RM_UI_TEXT_GAME_MAX_HP] = "MaxHP     Setup",
    [RM_UI_TEXT_GAME_MAX_POWER] = "MaxPower  Setup",
    [RM_UI_TEXT_GAME_MAX_SPEED_17] = "MaxSpeed0 Setup",
    [RM_UI_TEXT_GAME_MAX_SPEED_42] = "MaxSpeed1 Setup",
    [RM_UI_TEXT_GAME_MAX_HEAT_17] = "MaxHeat0  Setup",
    [RM_UI_TEXT_GAME_MAX_HEAT_42] = "MaxHeat1  Setup",
    [RM_UI_TEXT_WIFI_SCAN_MENU] = "Scan",
    [RM_UI_TEXT_WIFI_FORGET_SSID] = "Forget SSID",
    [RM_UI_TEXT_WIFI_CONNECTION_INFO] = "Connect Information",
    [RM_UI_TEXT_DEBUG_MODULE_STATUS] = "Module State Info",
    [RM_UI_TEXT_DEBUG_OTHER_MODULE_SETTINGS] = "Ext Module Setup",
    [RM_UI_TEXT_DEBUG_MOBILE_BARREL] = "Mobile Barrel Setup",
    [RM_UI_TEXT_DEBUG_OFFLINE_DETECTION] = "Module Detection",
    [RM_UI_TEXT_DEBUG_OFFLINE_MODE] = "Offline Mode",
    [RM_UI_TEXT_DEBUG_LIGHT] = "Light Control",
    [RM_UI_TEXT_DEBUG_BULLET_TEST] = "Bullet Test",
    [RM_UI_TEXT_DEBUG_BASE_SHIELD] = "Base Shield",
    [RM_UI_TEXT_MODULE_ARMOR_ID] = "Armor ID Setup",
    [RM_UI_TEXT_MODULE_SPEED_MON] = "Shooter Setup",
    [RM_UI_TEXT_MODULE_RFID] = "RFID Setup",
    [RM_UI_TEXT_EXT_DISPLAY_VERSION] = "Display Version",
    [RM_UI_TEXT_EXT_DISPLAY_SN] = "Display SN",
    [RM_UI_TEXT_TIPS_ARMOR_ID_RESET] = "Armor ID reset",
    [RM_UI_TEXT_TIPS_ARMOR_CONFLICT] = "Armor ID conflict",
    [RM_UI_TEXT_TIPS_RESET_HP_SUCCESS] = "Reset HP success",
    [RM_UI_TEXT_TIPS_COMPASS_CALIBRATING] = "Calibrate compass",
    [RM_UI_TEXT_TIPS_COMPASS_SUCCESS] = "Calibrate Success",
    [RM_UI_TEXT_TIPS_COMPASS_FAILURE] = "Calibrate Failed",
    [RM_UI_TEXT_TIPS_SPEED_MON_RESET] = "Speed Mon ID Reset",
    [RM_UI_TEXT_TIPS_WIFI_SCAN_TIMEOUT] = "WiFi scan timeout",
    [RM_UI_TEXT_TIPS_WIFI_FORGET] = "Forget SSID success",
    [RM_UI_TEXT_TIPS_WIFI_CONNECT_SUCCESS] = "WiFi connect success",
    [RM_UI_TEXT_TIPS_WIFI_CONNECT_TIMEOUT] = "WiFi connect timeout",
    [RM_UI_TEXT_TIPS_WIFI_REMEMBER] = "Remember SSID success",
    [RM_UI_TEXT_TIPS_WIFI_INVALID_SSID] = "Invalid SSID",
};

static const char *const k_text_zh[RM_UI_TEXT_COUNT] = {
    "\xd6\xf7\xbd\xe7\xc3\xe6",
    "\xca\xb5\xca\xb1\xca\xfd\xbe\xdd",
    "\xbb\xfa\xc6\xf7\xc8\xcb\x49\x44\xc9\xe8\xd6\xc3", /* 机器人ID设置 */
    "\xbb\xfa\xc6\xf7\xc8\xcb\xc0\xe0\xd0\xcd\xc9\xe8\xd6\xc3", /* 机器人类型设置 */
    "\xc4\xa3\xbf\xe9\xc9\xe8\xd6\xc3", /* 模块设置 */
    "\xb9\xe6\xd4\xf2\xb2\xce\xca\xfd\xc9\xe8\xd6\xc3", /* 规则参数设置 */
    "\x57\x49\x46\x49\xc9\xe8\xd6\xc3", /* WIFI设置 */
    "\xd3\xef\xd1\xd4\xc9\xe8\xd6\xc3", /* 语言设置 */
    "\xb5\xf7\xca\xd4\xc9\xe8\xd6\xc3", /* 调试设置 */
    "\xb0\xe6\xb1\xbe\xb2\xe9\xd1\xaf", /* 版本查询 */
    "\xbf\xaa\xb7\xa2\xd5\xdf\xd1\xa1\xcf\xee",
    "\xba\xec\xb7\xbd",
    "\xc0\xb6\xb7\xbd",
    "\xd6\xd0\xc1\xa2\xb7\xbd", /* 中立方 */
    "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\xc9\xe8\xd6\xc3",
    "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\xb2\xe9\xd1\xaf", /* 扩展模块查询 */
    "\x52\x46\x49\x44\xd0\xb4\xc8\xeb\xc9\xe8\xd6\xc3",
    "\xcd\xbc\xb4\xab\xb9\xfa\xbc\xd2\xc2\xeb",
    "\xcc\xd8\xca\xe2\xc4\xa3\xca\xbd",
    "\xba\xcb\xd0\xc4\xd7\xaa\xb4\xa2",
    "\xd7\xb0\xbc\xd7\xb1\xe0\xba\xc5\xc9\xe8\xd6\xc3",
    "\xb7\xa2\xc9\xe4\xbb\xfa\xb9\xb9\xc9\xe8\xd6\xc3",
    "\x52\x46\x49\x44\xc9\xe8\xd6\xc3",
    "\xb5\xe7\xc8\xdd\xb2\xe2\xc1\xbf\xd0\xc5\xcf\xa2",
    "\xba\xec\xb7\xbd\x52\x46\x49\x44\xd0\xb4\xc8\xeb",
    "\xc0\xb6\xb7\xbd\x52\x46\x49\x44\xd0\xb4\xc8\xeb",
    "\x49\x43\x52\x41\x20\x52\x46\x49\x44\xd0\xb4\xc8\xeb",
    "\xb5\xda\xd2\xbb\xd0\xd0",
    "\xb5\xda\xb6\xfe\xd0\xd0",
    "\xb5\xda\xc8\xfd\xd0\xd0",
    "\xb5\xc0\xbe\xdf\x58", /* 道具X */
    "\xb5\xc0\xbe\xdf\x59", /* 道具Y */
    "\xb5\xc0\xbe\xdf\x5a", /* 道具Z */
    "\xd7\xb0\xb1\xb8\x58",
    "\xd7\xb0\xb1\xb8\x59",
    "\xd7\xb0\xb1\xb8\x5a",
    "\xc0\xa9\xd5\xb9\x41\x30",
    "\xc0\xa9\xd5\xb9\x41\x31",
    "\xc0\xa9\xd5\xb9\x41\x32",
    "\xc0\xa9\xd5\xb9\x42\x30",
    "\xc0\xa9\xd5\xb9\x42\x31",
    "\xc0\xa9\xd5\xb9\x42\x32",
    "\xc0\xa9\xd5\xb9\x43\x30",
    "\xc0\xa9\xd5\xb9\x43\x31",
    "\xc0\xa9\xd5\xb9\x43\x32",
    /* Golden .rodata 0x447568 (p_lang_chinese_main_factory_tip). */
    "    \xc7\xeb\xc1\xac\xbd\xd3\xb7\xfe\xce\xf1\xc6\xf7          "
    "\xb8\xfc\xd0\xc2\xc5\xe4\xd6\xc3\xb1\xed",
    "\xd5\xfd\xd4\xda\xb5\xc7\xc2\xbc",
    "\xce\xde\xcf\xdf\xc1\xac\xbd\xd3\xd6\xd0",
    "\xd2\xec\xb3\xa3", /* 异常 */
    "%u \xb8\xf6\xc4\xa3\xbf\xe9", /* %u 个模块 */
    "%u \xb8\xf6\xc4\xa3\xbf\xe9", /* %u 个模块 */
    "\x25\x73\x20\xc0\xeb\xcf\xdf",
    "\x25\x73\x20\xb9\xca\xd5\xcf\x20\x25\x64\x20\x25\x73",
    "\xc4\xa3\xbf\xe9\xd2\xec\xb3\xa3",
    "\xc3\xfc\xc1\xee\xd2\xd1\xb7\xa2\xcb\xcd",
    "\xd6\xd8\xc6\xf4\xd6\xd0",
    "\xb6\xc1\xc8\xa1\xb0\xe6\xb1\xbe\xd6\xd0",
    "\xce\xb4\xd5\xd2\xb5\xbd\xc4\xa3\xbf\xe9",
    "\xc9\xe8\xd6\xc3\xb3\xc9\xb9\xa6",
    "\xb1\xa3\xb4\xe6\xb3\xc9\xb9\xa6",
    "\xb2\xd9\xd7\xf7\xca\xa7\xb0\xdc",
    "\xc9\xfd\xbc\xb6\xd6\xd0", /* GB2312 "升级中" */
    "\xd4\xcb\xd0\xd0\xd5\xfd\xb3\xa3",
    "\xc0\xeb\xcf\xdf",
    "English",
    "\xbc\xf2\xcc\xe5\xd6\xd0\xce\xc4", /* 简体中文 */
    "\xb7\xb5\xbb\xd8",
    "\xb1\xa3\xb4\xe6",
    "\xc8\xa1\xcf\xfb",
    "\xc9\xa8\xc3\xe8\xce\xde\xcf\xdf",
    "\xc1\xac\xbd\xd3\xce\xde\xcf\xdf",
    "\xce\xde\xcf\xdf\xc3\xfb\xb3\xc6",
    "\xce\xde\xcf\xdf\xc3\xdc\xc2\xeb",
    "\xce\xde\xcf\xdf\x4d\x41\x43",
    "\xce\xde\xcf\xdf\xb5\xd8\xd6\xb7",
    "\xbb\xfa\xc6\xf7\xc8\xcb\xb1\xe0\xba\xc5",
    "\xbb\xfa\xc6\xf7\xc8\xcb\xc0\xe0\xd0\xcd",
    "\xd7\xee\xb4\xf3\xd1\xaa\xc1\xbf",
    "\xd7\xee\xb4\xf3\xb9\xa6\xc2\xca",
    "\xd7\xee\xb4\xf3\xc8\xc8\xc1\xbf",
    "\xd7\xee\xb4\xf3\xcb\xd9\xb6\xc8",
    "\xd7\xb0\xbc\xd7\xb1\xe0\xba\xc5",
    "\xb4\xed\xce\xf3\xc1\xd0\xb1\xed",
    "\xb6\xc1\xc8\xa1\xb0\xe6\xb1\xbe",
    "\xcd\xbc\xb4\xab\xb9\xfa\xbc\xd2\xc2\xeb",
    "\x52\x46\x49\x44\xd0\xb4\xc8\xeb",
    "\xb5\xe7\xc8\xdd\xb2\xe2\xc1\xbf",
    "\xb5\xe7\xc8\xdd\xca\xb5\xca\xb1\xd0\xc5\xcf\xa2",
    "\xbf\xaa\xb7\xa2\xd5\xdf\xd1\xa1\xcf\xee",
    "\xcc\xd8\xca\xe2\xc4\xa3\xca\xbd",
    "\xba\xcb\xd0\xc4\xd7\xaa\xb4\xa2",
    "\xb5\xf7\xca\xd4",
    "\xca\xc7",
    "\xb7\xf1",
    "\xbf\xaa",
    "\xb9\xd8",
    [RM_UI_TEXT_API_MODE] = "API\xc4\xa3\xca\xbd", /* API模式 */
    [RM_UI_TEXT_API_CURRENT_MODE] = "\xb5\xb1\xc7\xb0\xc4\xa3\xca\xbd %s", /* 当前模式 %s */
    [RM_UI_TEXT_API_USB_DOWN] = "\xce\xb4\xc1\xac\xbd\xd3", /* 未连接 */
    [RM_UI_TEXT_API_USB_NO_IP] = "\xce\xde\xb5\xd8\xd6\xb7", /* 无地址 */
    [RM_UI_TEXT_API_USB_UP] = "\xd2\xd1\xc1\xac\xbd\xd3", /* 已连接 */
    [RM_UI_TEXT_API_WAIT] = "\xb5\xc8\xb4\xfd", /* 等待 */
    [RM_UI_TEXT_API_START] = "\xc6\xf4\xb6\xaf", /* 启动 */
    [RM_UI_TEXT_API_ON] = "\xd4\xcb\xd0\xd0", /* 运行 */
    [RM_UI_TEXT_API_ERR] = "\xd2\xec\xb3\xa3", /* 异常 */
    [RM_UI_TEXT_API_OFF] = "\xb9\xd8\xb1\xd5", /* 关闭 */
    [RM_UI_TEXT_API_RESTART] = "%u\xc3\xeb\xba\xf3\xd6\xd8\xc6\xf4", /* %u秒后重启 */
    [RM_UI_TEXT_API_ENABLE_WIFI] = "\xc7\xd0\xbb\xbb\xb5\xbd\xce\xde\xcf\xdf?", /* 切换到无线? */
    [RM_UI_TEXT_API_ENABLE] = "\xc7\xd0\xbb\xbb\xb5\xbd" "API?", /* 切换到API? */
    [RM_UI_TEXT_API_WIFI_RESTART] = "\xd3\xa6\xd3\xc3\xbd\xab\xd6\xd8\xc6\xf4", /* 应用将重启 */
    [RM_UI_TEXT_API_DISABLE_WIFI] = "\xbd\xab\xcd\xa3\xd3\xc3\xce\xde\xcf\xdf\xbf\xd8\xd6\xc6", /* 将停用无线控制 */
    [RM_UI_TEXT_API_CONFIRM] = "\xc8\xb7\xc8\xcf\xbc\xfc\xbc\xcc\xd0\xf8/\xb7\xb5\xbb\xd8", /* 确认键继续/返回 */
    [RM_UI_TEXT_API_READ_ONLY] = "\xb1\xc8\xc8\xfc\xc7\xf8\xd6\xbb\xb6\xc1", /* 比赛区只读 */
    [RM_UI_TEXT_API_CHANGE_MODE] = "\xb0\xb4\xc8\xb7\xc8\xcf\xbc\xfc\xc7\xd0\xbb\xbb\xc4\xa3\xca\xbd", /* 按确认键切换模式 */
    [RM_UI_TEXT_API_LISTEN_FAILED] = "\xb6\xcb\xbf\xda %u \xbc\xe0\xcc\xfd\xca\xa7\xb0\xdc", /* 端口 %u 监听失败 */
    [RM_UI_TEXT_API_SAVE_FAILED] = "\xb1\xa3\xb4\xe6\xc4\xa3\xca\xbd\xca\xa7\xb0\xdc", /* 保存模式失败 */
    [RM_UI_TEXT_ROBOT_STANDARD] = "\xb2\xbd\xb1\xf8", /* 步兵 */
    [RM_UI_TEXT_ROBOT_HERO] = "\xd3\xa2\xd0\xdb", /* 英雄 */
    [RM_UI_TEXT_ROBOT_ENGINEER] = "\xb9\xa4\xb3\xcc", /* 工程 */
    [RM_UI_TEXT_ROBOT_SENTRY] = "\xc9\xda\xb1\xf8", /* 哨兵 */
    [RM_UI_TEXT_ROBOT_AERIAL] = "\xbf\xd5\xd6\xd0", /* 空中 */
    [RM_UI_TEXT_ROBOT_DART] = "\xb7\xc9\xef\xda", /* 飞镖 */
    [RM_UI_TEXT_ROBOT_RADAR] = "\xc0\xd7\xb4\xef", /* 雷达 */
    [RM_UI_TEXT_ROBOT_BASE] = "\xbb\xf9\xb5\xd8", /* 基地 */
    [RM_UI_TEXT_ROBOT_OUTPOST] = "\xc7\xb0\xc9\xda\xd5\xbe", /* 前哨站 */
    [RM_UI_TEXT_VERSION_MAIN] = "\xd6\xf7\xbf\xd8\xc4\xa3\xbf\xe9", /* 主控模块 */
    [RM_UI_TEXT_VERSION_ARMOR] = "\xd7\xb0\xbc\xd7\xc4\xa3\xbf\xe9", /* 装甲模块 */
    [RM_UI_TEXT_VERSION_POWER] = "\xb5\xe7\xd4\xb4\xb9\xdc\xc0\xed\xc4\xa3\xbf\xe9", /* 电源管理模块 */
    [RM_UI_TEXT_VERSION_SHOOTER] = "\xb2\xe2\xcb\xd9\xc4\xa3\xbf\xe9", /* 测速模块 */
    [RM_UI_TEXT_VERSION_RFID] = "\xb3\xa1\xb5\xd8\xbd\xbb\xbb\xa5\xc4\xa3\xbf\xe9", /* 场地交互模块 */
    [RM_UI_TEXT_VERSION_LIGHT] = "\xb5\xc6\xcc\xf5\xc4\xa3\xbf\xe9", /* 灯条模块 */
    [RM_UI_TEXT_VERSION_VTM] = "\xcd\xbc\xb4\xab\xc4\xa3\xbf\xe9", /* 图传模块 */
    [RM_UI_TEXT_VERSION_LOCATION] = "\xb6\xa8\xce\xbb\xc4\xa3\xbf\xe9", /* 定位模块 */
    [RM_UI_TEXT_VERSION_CAP] = "\xb5\xe7\xc8\xdd\xb9\xdc\xc0\xed\xc4\xa3\xbf\xe9", /* 电容管理模块 */
    [RM_UI_TEXT_VERSION_EXT_A] = "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\x41", /* 扩展模块A */
    [RM_UI_TEXT_VERSION_EXT_B] = "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\x42", /* 扩展模块B */
    [RM_UI_TEXT_VERSION_EXT_C] = "\xc0\xa9\xd5\xb9\xc4\xa3\xbf\xe9\x43", /* 扩展模块C */
    [RM_UI_TEXT_ARMOR_ID_RESET] = "\xd7\xb0\xbc\xd7\x49\x44\xd6\xd8\xd6\xc3", /* 装甲ID重置 */
    [RM_UI_TEXT_SPEED_MON_ID_RESET] = "\xb2\xe2\xcb\xd9\xc4\xa3\xbf\xe9\x49\x44\xd6\xd8\xd6\xc3", /* 测速模块ID重置 */
    [RM_UI_TEXT_COMPASS_CALIBRATION] = "\xb4\xc5\xc1\xa6\xbc\xc6\xd0\xa3\xd7\xbc", /* 磁力计校准 */
    [RM_UI_TEXT_CAP_MEASURE_START] = "\xb2\xe2\xc1\xbf\xbf\xaa\xca\xbc", /* 测量开始 */
    [RM_UI_TEXT_CAP_MEASURE_STOP] = "\xb2\xe2\xc1\xbf\xd6\xd5\xd6\xb9", /* 测量终止 */
    [RM_UI_TEXT_CAP_MEASURE_INFO] = "\xb2\xe2\xc1\xbf\xd0\xc5\xcf\xa2", /* 测量信息 */
    [RM_UI_TEXT_GAME_RESET_HP] = "\xd6\xd8\xd6\xc3\xd1\xaa\xc1\xbf", /* 重置血量 */
    [RM_UI_TEXT_GAME_MAX_HP] = "\xd1\xaa\xc1\xbf\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 血量上限设置 */
    [RM_UI_TEXT_GAME_MAX_POWER] = "\xb9\xa6\xc2\xca\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 功率上限设置 */
    [RM_UI_TEXT_GAME_MAX_SPEED_17] = "\x31\x37\x6d\x6d\xb3\xf5\xca\xbc\xc9\xe4\xcb\xd9\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 17mm初始射速上限设置 */
    [RM_UI_TEXT_GAME_MAX_SPEED_42] = "\x34\x32\x6d\x6d\xb3\xf5\xca\xbc\xc9\xe4\xcb\xd9\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 42mm初始射速上限设置 */
    [RM_UI_TEXT_GAME_MAX_HEAT_17] = "\x31\x37\x6d\x6d\xc8\xc8\xc1\xbf\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 17mm热量上限设置 */
    [RM_UI_TEXT_GAME_MAX_HEAT_42] = "\x34\x32\x6d\x6d\xc8\xc8\xc1\xbf\xc9\xcf\xcf\xde\xc9\xe8\xd6\xc3", /* 42mm热量上限设置 */
    [RM_UI_TEXT_WIFI_SCAN_MENU] = "\xc9\xa8\xc3\xe8", /* 扫描 */
    [RM_UI_TEXT_WIFI_FORGET_SSID] = "\xcd\xfc\xbc\xc7\x53\x53\x49\x44", /* 忘记SSID */
    [RM_UI_TEXT_WIFI_CONNECTION_INFO] = "\xc1\xac\xbd\xd3\xd0\xc5\xcf\xa2", /* 连接信息 */
    [RM_UI_TEXT_DEBUG_MODULE_STATUS] = "\xc4\xa3\xbf\xe9\xd7\xb4\xcc\xac\xc2\xeb", /* 模块状态码 */
    [RM_UI_TEXT_DEBUG_OTHER_MODULE_SETTINGS] = "\xc4\xa3\xbf\xe9\xc6\xe4\xcb\xfb\xc9\xe8\xd6\xc3", /* 模块其他设置 */
    [RM_UI_TEXT_DEBUG_MOBILE_BARREL] = "\xbb\xfa\xb6\xaf\xc7\xb9\xb9\xdc\xc9\xe8\xd6\xc3", /* 机动枪管设置 */
    [RM_UI_TEXT_DEBUG_OFFLINE_DETECTION] = "\xc0\xeb\xcf\xdf\xc4\xa3\xbf\xe9\xbc\xec\xb2\xe2", /* 离线模块检测 */
    [RM_UI_TEXT_DEBUG_OFFLINE_MODE] = "\xc0\xeb\xcf\xdf\xc4\xa3\xca\xbd", /* 离线模式 */
    [RM_UI_TEXT_DEBUG_LIGHT] = "\xd5\xfb\xb3\xb5\xb5\xc6\xd0\xa7\xbf\xd8\xd6\xc6", /* 整车灯效控制 */
    [RM_UI_TEXT_DEBUG_BULLET_TEST] = "\xb7\xa2\xb9\xe2\xd7\xd3\xb5\xaf\xb2\xe2\xca\xd4", /* 发光子弹测试 */
    [RM_UI_TEXT_DEBUG_BASE_SHIELD] = "\xbb\xf9\xb5\xd8\xbb\xa4\xb6\xdc\xbf\xd8\xd6\xc6", /* 基地护盾控制 */
    [RM_UI_TEXT_MODULE_ARMOR_ID] = "\xd7\xb0\xbc\xd7\x49\x44\xc9\xe8\xd6\xc3", /* 装甲ID设置 */
    [RM_UI_TEXT_MODULE_SPEED_MON] = "\xb2\xe2\xcb\xd9\xc4\xa3\xbf\xe9\xc9\xe8\xd6\xc3", /* 测速模块设置 */
    [RM_UI_TEXT_MODULE_RFID] = "\x52\x46\x49\x44\xc4\xa3\xbf\xe9\xc9\xe8\xd6\xc3", /* RFID模块设置 */
    [RM_UI_TEXT_EXT_DISPLAY_VERSION] = "\xc9\xe8\xd6\xc3\xcf\xd4\xca\xbe\xb0\xe6\xb1\xbe", /* 设置显示版本 */
    [RM_UI_TEXT_EXT_DISPLAY_SN] = "\xc9\xe8\xd6\xc3\xcf\xd4\xca\xbe\xd0\xf2\xc1\xd0\xba\xc5", /* 设置显示序列号 */
    [RM_UI_TEXT_TIPS_ARMOR_ID_RESET] = "\xd7\xb0\xbc\xd7\x49\x44\xd6\xd8\xd6\xc3\xb3\xc9\xb9\xa6", /* 装甲ID重置成功 */
    [RM_UI_TEXT_TIPS_ARMOR_CONFLICT] = "\xd7\xb0\xbc\xd7\x49\x44\xb3\xe5\xcd\xbb", /* 装甲ID冲突 */
    [RM_UI_TEXT_TIPS_RESET_HP_SUCCESS] = "\xd6\xd8\xd6\xc3\xd1\xaa\xc1\xbf\xb3\xc9\xb9\xa6", /* 重置血量成功 */
    [RM_UI_TEXT_TIPS_COMPASS_CALIBRATING] = "\xb4\xc5\xc1\xa6\xbc\xc6\xd0\xa3\xd7\xbc\xd6\xd0", /* 磁力计校准中 */
    [RM_UI_TEXT_TIPS_COMPASS_SUCCESS] = "\xb4\xc5\xc1\xa6\xbc\xc6\xd0\xa3\xd7\xbc\xb3\xc9\xb9\xa6", /* 磁力计校准成功 */
    [RM_UI_TEXT_TIPS_COMPASS_FAILURE] = "\xb4\xc5\xc1\xa6\xbc\xc6\xd0\xa3\xd7\xbc\xca\xa7\xb0\xdc", /* 磁力计校准失败 */
    [RM_UI_TEXT_TIPS_SPEED_MON_RESET] = "\xb2\xe2\xcb\xd9\xc4\xa3\xbf\xe9\x49\x44\xd6\xd8\xd6\xc3\xb3\xc9\xb9\xa6", /* 测速模块ID重置成功 */
    [RM_UI_TEXT_TIPS_WIFI_SCAN_TIMEOUT] = "\xc9\xa8\xc3\xe8\xb3\xac\xca\xb1", /* 扫描超时 */
    [RM_UI_TEXT_TIPS_WIFI_FORGET] = "\xcd\xfc\xbc\xc7\x53\x53\x49\x44\xb3\xc9\xb9\xa6", /* 忘记SSID成功 */
    [RM_UI_TEXT_TIPS_WIFI_CONNECT_SUCCESS] = "\xc1\xac\xbd\xd3\xb3\xc9\xb9\xa6", /* 连接成功 */
    [RM_UI_TEXT_TIPS_WIFI_CONNECT_TIMEOUT] = "\xc1\xac\xbd\xd3\xb3\xac\xca\xb1", /* 连接超时 */
    [RM_UI_TEXT_TIPS_WIFI_REMEMBER] = "\xbc\xc7\xd2\xe4\x53\x53\x49\x44\xb3\xc9\xb9\xa6", /* 记忆SSID成功 */
    [RM_UI_TEXT_TIPS_WIFI_INVALID_SSID] = "\x53\x53\x49\x44\xb2\xbb\xba\xcf\xb7\xa8", /* SSID不合法 */
};

static const char *i18n_dynamic_slot(const rm_ui_i18n_t *i18n,
                                      unsigned slot, const char *fallback)
{
    const char *value;

    if (!i18n->dynamic_loaded || slot >= RM_UI_DYNAMIC_SLOTS) {
        return fallback;
    }
    value = i18n->lang == RM_UI_LANG_ZH ? i18n->dynamic_slots_zh[slot]
                                        : i18n->dynamic_slots_en[slot];
    return value[0] != '\0' ? value : fallback;
}

static const char *i18n_ext_name(rm_ui_i18n_t *i18n, unsigned group,
                                 unsigned digit, const char *fallback)
{
    const char *base;
    char base_copy[64];

    if (!i18n->dynamic_loaded || group >= 3u) {
        return fallback;
    }
    base = i18n->lang == RM_UI_LANG_ZH
               ? i18n->dynamic_slots_zh[group + 3u]
               : i18n->dynamic_slots_en[group + 3u];
    if (base[0] == '\0') {
        return fallback;
    }
    (void)snprintf(base_copy, sizeof(base_copy), "%s", base);
    (void)snprintf(i18n->ext_buf[group * 3u + digit],
                   sizeof(i18n->ext_buf[0]), "%s%u", base_copy, digit);
    return i18n->ext_buf[group * 3u + digit];
}

static void i18n_refresh_robot_names(rm_ui_i18n_t *i18n)
{
    const char *name;
    const char *y;
    const char *z;

    if (i18n->lang == RM_UI_LANG_ZH) {
        name = i18n->dynamic_loaded
                   ? i18n->dynamic_slots_zh[0]
                   : k_text_zh[RM_UI_TEXT_EQUIPMENT_X];
        y = k_text_zh[RM_UI_TEXT_EQUIPMENT_Y];
        z = k_text_zh[RM_UI_TEXT_EQUIPMENT_Z];
    } else if (i18n->dynamic_loaded) {
        name = i18n->dynamic_name;
        y = k_text_en[RM_UI_TEXT_EQUIPMENT_Y];
        z = k_text_en[RM_UI_TEXT_EQUIPMENT_Z];
    } else {
        name = k_text_en[RM_UI_TEXT_EQUIPMENT_X];
        y = k_text_en[RM_UI_TEXT_EQUIPMENT_Y];
        z = k_text_en[RM_UI_TEXT_EQUIPMENT_Z];
    }
    /*
     * HMI row 11: golden ui_lang_load_dynamicy_str() adds the "Robot  "
     * prefix ONLY in the English branch.  The Chinese branch copies the
     * decoded Chinese name verbatim (no prefix).
     */
    if (i18n->lang == RM_UI_LANG_ZH) {
        (void)snprintf(i18n->robot_name_buf, sizeof(i18n->robot_name_buf),
                       "%.48s", name);
    } else {
        (void)snprintf(i18n->robot_name_buf, sizeof(i18n->robot_name_buf),
                       "Robot  %.48s", name);
    }
    RM_UNUSED(y);
    RM_UNUSED(z);
}

rm_ui_i18n_t *rm_ui_i18n_create(void)
{
    rm_ui_i18n_t *i18n = (rm_ui_i18n_t *)calloc(1u, sizeof(*i18n));

    if (i18n == NULL) {
        return NULL;
    }
    i18n->lang = RM_UI_LANG_EN;
    memset(i18n->dynamic_name, 0, sizeof(i18n->dynamic_name));
    i18n_refresh_robot_names(i18n);
    return i18n;
}

void rm_ui_i18n_destroy(rm_ui_i18n_t *i18n)
{
    free(i18n);
}

void rm_ui_i18n_set_lang(rm_ui_i18n_t *i18n, rm_ui_lang_t lang)
{
    if (i18n == NULL) {
        return;
    }
    i18n->lang = lang == RM_UI_LANG_ZH ? RM_UI_LANG_ZH : RM_UI_LANG_EN;
    i18n_refresh_robot_names(i18n);
}

rm_ui_lang_t rm_ui_i18n_lang(const rm_ui_i18n_t *i18n)
{
    return i18n == NULL ? RM_UI_LANG_EN : i18n->lang;
}

void rm_ui_i18n_language_update(rm_ui_i18n_t *i18n, int lang_index)
{
    if (i18n == NULL) {
        return;
    }
    /* Golden sysparam_get_fun_en(2): 1 selects the static Chinese table. */
    rm_ui_i18n_set_lang(i18n, lang_index == 1 ? RM_UI_LANG_ZH
                                              : RM_UI_LANG_EN);
}

const char *rm_ui_i18n_str(const rm_ui_i18n_t *i18n, rm_ui_text_id_t id)
{
    unsigned index;

    if (i18n == NULL || id < 0 || id >= RM_UI_TEXT_COUNT) {
        return "";
    }
    index = (unsigned)id;
    if (i18n->lang == RM_UI_LANG_EN) {
        switch (id) {
        case RM_UI_TEXT_EQUIPMENT_X:
            return i18n_dynamic_slot(i18n, 0u, k_text_en[index]);
        case RM_UI_TEXT_EQUIPMENT_Y:
            return i18n_dynamic_slot(i18n, 1u, k_text_en[index]);
        case RM_UI_TEXT_EQUIPMENT_Z:
            return i18n_dynamic_slot(i18n, 2u, k_text_en[index]);
        case RM_UI_TEXT_ROBOT_TYPE_10:
            return i18n->dynamic_loaded ? i18n->robot_name_buf
                                        : k_text_en[index];
        case RM_UI_TEXT_ROBOT_TYPE_11: {
            rm_ui_i18n_t *mutable_i18n = (rm_ui_i18n_t *)i18n;
            char name[64];

            (void)snprintf(name, sizeof(name), "%s",
                           i18n_dynamic_slot(i18n, 1u,
                                             k_text_en[
                                                 RM_UI_TEXT_EQUIPMENT_Y]));
            (void)snprintf(mutable_i18n->ext_buf[0],
                           sizeof(mutable_i18n->ext_buf[0]), "Robot  %s",
                           name);
            return mutable_i18n->ext_buf[0];
        }
        case RM_UI_TEXT_ROBOT_TYPE_12: {
            rm_ui_i18n_t *mutable_i18n = (rm_ui_i18n_t *)i18n;
            char name[64];

            (void)snprintf(name, sizeof(name), "%s",
                           i18n_dynamic_slot(i18n, 2u,
                                             k_text_en[
                                                 RM_UI_TEXT_EQUIPMENT_Z]));
            (void)snprintf(mutable_i18n->ext_buf[1],
                           sizeof(mutable_i18n->ext_buf[0]), "Robot  %s",
                           name);
            return mutable_i18n->ext_buf[1];
        }
        case RM_UI_TEXT_MODULE_EXT_A0:
        case RM_UI_TEXT_MODULE_EXT_A1:
        case RM_UI_TEXT_MODULE_EXT_A2:
            return i18n_ext_name((rm_ui_i18n_t *)i18n, 0u,
                                 index - RM_UI_TEXT_MODULE_EXT_A0,
                                 k_text_en[index]);
        case RM_UI_TEXT_MODULE_EXT_B0:
        case RM_UI_TEXT_MODULE_EXT_B1:
        case RM_UI_TEXT_MODULE_EXT_B2:
            return i18n_ext_name((rm_ui_i18n_t *)i18n, 1u,
                                 index - RM_UI_TEXT_MODULE_EXT_B0,
                                 k_text_en[index]);
        case RM_UI_TEXT_MODULE_EXT_C0:
        case RM_UI_TEXT_MODULE_EXT_C1:
        case RM_UI_TEXT_MODULE_EXT_C2:
            return i18n_ext_name((rm_ui_i18n_t *)i18n, 2u,
                                 index - RM_UI_TEXT_MODULE_EXT_C0,
                                 k_text_en[index]);
        default:
            break;
        }
    }
    if (i18n->lang == RM_UI_LANG_ZH) {
        /*
         * P1-11 / HMI row 11: the 0x1418 block carries a 12-byte Chinese
         * name at record + 12.  Chinese equipment and ext-module labels
         * must use that decoded slot exactly like the English path, not
         * silently fall back to the compiled-in GB2312 strings.
         */
        switch (id) {
        case RM_UI_TEXT_EQUIPMENT_X:
            return i18n_dynamic_slot(i18n, 0u, k_text_zh[index]);
        case RM_UI_TEXT_EQUIPMENT_Y:
            return i18n_dynamic_slot(i18n, 1u, k_text_zh[index]);
        case RM_UI_TEXT_EQUIPMENT_Z:
            return i18n_dynamic_slot(i18n, 2u, k_text_zh[index]);
        case RM_UI_TEXT_ROBOT_TYPE_10:
            return i18n->dynamic_loaded
                       ? i18n->robot_name_buf
                       : k_text_zh[RM_UI_TEXT_ROBOT_TYPE_10];
        case RM_UI_TEXT_ROBOT_TYPE_11:
            /*
             * Golden Chinese branch copies the Y name directly; the
             * "Robot  " prefix belongs to the English branch only.
             */
            return i18n_dynamic_slot(i18n, 1u, k_text_zh[index]);
        case RM_UI_TEXT_ROBOT_TYPE_12:
            return i18n_dynamic_slot(i18n, 2u, k_text_zh[index]);
        case RM_UI_TEXT_MODULE_EXT_A0:
        case RM_UI_TEXT_MODULE_EXT_A1:
        case RM_UI_TEXT_MODULE_EXT_A2:
            return i18n_ext_name((rm_ui_i18n_t *)i18n, 0u,
                                 index - RM_UI_TEXT_MODULE_EXT_A0,
                                 k_text_zh[index]);
        case RM_UI_TEXT_MODULE_EXT_B0:
        case RM_UI_TEXT_MODULE_EXT_B1:
        case RM_UI_TEXT_MODULE_EXT_B2:
            return i18n_ext_name((rm_ui_i18n_t *)i18n, 1u,
                                 index - RM_UI_TEXT_MODULE_EXT_B0,
                                 k_text_zh[index]);
        case RM_UI_TEXT_MODULE_EXT_C0:
        case RM_UI_TEXT_MODULE_EXT_C1:
        case RM_UI_TEXT_MODULE_EXT_C2:
            return i18n_ext_name((rm_ui_i18n_t *)i18n, 2u,
                                 index - RM_UI_TEXT_MODULE_EXT_C0,
                                 k_text_zh[index]);
        default:
            break;
        }
    }
    return i18n->lang == RM_UI_LANG_ZH ? k_text_zh[index]
                                       : k_text_en[index];
}

static void i18n_copy_record(char *dst, const uint8_t *src)
{
    size_t length = 0u;

    while (length < 12u && src[length] != '\0') {
        length++;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

rm_err_t rm_ui_i18n_load_block(rm_ui_i18n_t *i18n, const uint8_t *block,
                               size_t len)
{
    unsigned slot;

    if (i18n == NULL || block == NULL || len < RM_UI_DYNAMIC_SIZE) {
        return RM_ERR_PARAM;
    }
    memcpy(i18n->dynamic, block, RM_UI_DYNAMIC_SIZE);
    /*
     * ui_lang_load_dynamicy_str(): the 0x90-byte block is six fixed
     * 24-byte bilingual records (12-byte English + 12-byte Chinese):
     * EquipX, EquipY, EquipZ, ExtA, ExtB, ExtC.  Decode each record at
     * its fixed offset; never scan for NUL-terminated strings, which
     * would shift every following slot when a record is empty.
     */
    memset(i18n->dynamic_slots_en, 0, sizeof(i18n->dynamic_slots_en));
    memset(i18n->dynamic_slots_zh, 0, sizeof(i18n->dynamic_slots_zh));
    for (slot = 0u; slot < RM_UI_DYNAMIC_SLOTS; slot++) {
        const uint8_t *record = i18n->dynamic + slot * 24u;

        i18n_copy_record(i18n->dynamic_slots_en[slot], record);
        i18n_copy_record(i18n->dynamic_slots_zh[slot], record + 12u);
    }
    i18n->dynamic_slot_count = RM_UI_DYNAMIC_SLOTS;
    memset(i18n->dynamic_name, 0, sizeof(i18n->dynamic_name));
    (void)snprintf(i18n->dynamic_name, sizeof(i18n->dynamic_name), "%s",
                   i18n->dynamic_slots_en[0]);
    i18n->dynamic_loaded = 1;
    i18n->dynamic_revision++;
    i18n_refresh_robot_names(i18n);
    return RM_OK;
}

rm_err_t rm_ui_i18n_load_dynamic(rm_ui_i18n_t *i18n, const uint8_t *frame,
                                 size_t len)
{
    if (i18n == NULL || frame == NULL ||
        len < RM_UI_DYNAMIC_FRAME_OFF + RM_UI_DYNAMIC_SIZE) {
        return RM_ERR_PARAM;
    }
    return rm_ui_i18n_load_block(i18n, frame + RM_UI_DYNAMIC_FRAME_OFF,
                                 RM_UI_DYNAMIC_SIZE);
}

int rm_ui_i18n_dynamic_loaded(const rm_ui_i18n_t *i18n)
{
    return i18n == NULL ? 0 : i18n->dynamic_loaded;
}

uint32_t rm_ui_i18n_dynamic_revision(const rm_ui_i18n_t *i18n)
{
    return i18n == NULL ? 0u : i18n->dynamic_revision;
}

void rm_ui_i18n_set_slot(rm_ui_i18n_t *i18n, unsigned slot, const char *text)
{
    unsigned i;

    if (i18n == NULL || text == NULL) {
        return;
    }
    for (i = 0u; i < 4u; i++) {
        if (i18n->overridden_used[i] && i18n->overridden[i][0] != '\0') {
            continue;
        }
        i18n->overridden_used[i] = 1;
        (void)snprintf(i18n->overridden[i], sizeof(i18n->overridden[i]),
                       "%.47s", text);
        RM_UNUSED(slot);
        return;
    }
}
