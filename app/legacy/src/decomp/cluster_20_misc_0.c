/* Cluster: misc_0
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00412060_FUN_00412060 BYTES=292 SHA256=92791cf573e336047bd30685cbd44281a34f1377e1abda076e0cf2f8694d438b ===== */
/* 00412060 crt_deregister_tm_clones (was FUN_00412060) */
/* WARNING: Removing unreachable block (ram,0x00412080) */
/* WARNING: Removing unreachable block (ram,0x0041208c) */

void crt_deregister_tm_clones(void) __asm__("FUN_00412060");
void crt_deregister_tm_clones(void)

{
  return;
}



/* ===== UNIT END 00412060_FUN_00412060 ===== */
/* ===== UNIT BEGIN 0041209c_FUN_0041209c BYTES=286 SHA256=fddd53c27149fa257b223b561e79d985a9b3981abe4a9b614aca11ca5b28a530 ===== */
/* 0041209c crt_register_tm_clones (was FUN_0041209c) */
/* WARNING: Removing unreachable block (ram,0x004120c8) */
/* WARNING: Removing unreachable block (ram,0x004120d4) */

void crt_register_tm_clones(void) __asm__("FUN_0041209c");
void crt_register_tm_clones(void)

{
  return;
}



/* ===== UNIT END 0041209c_FUN_0041209c ===== */
/* ===== UNIT BEGIN 004120e4_FUN_004120e4 BYTES=320 SHA256=cb0429b4d01f1d487515c99a51294d0f5418a91789691c919fd34d016b979ee0 ===== */
/* 004120e4 crt_run_global_dtors (was FUN_004120e4) */
/* WARNING: Removing unreachable block (ram,0x00412140) */

void crt_run_global_dtors(void) __asm__("FUN_004120e4");
void crt_run_global_dtors(void)

{
  if (g_app_fini_done == '\0') {
    crt_deregister_tm_clones();
    g_app_fini_done = '\x01';
  }
  return;
}



/* ===== UNIT END 004120e4_FUN_004120e4 ===== */
/* ===== UNIT BEGIN 00412200_FUN_00412200 BYTES=1798 SHA256=8376c3bcd4948b1e6c233efb764ec8bea10530722f367e19d8bb7d7bb454a038 ===== */
/* 00412200 app_main_loop (was FUN_00412200) */
void app_main_loop(void) __asm__("FUN_00412200");
void app_main_loop(void)

{
  bool progress_due;
  bool ir_poll_toggle;
  undefined4 ntp_ip;
  int conn_stat;
  short wifi_tick_countdown;
  short usb_tick_countdown;
  short progress_tick_countdown;
  undefined1 sendcfg_req_buf [24]; /* sendcfg packet scratch */
  undefined1 progress_payload [12]; /* cmd 0x2e progress byte */
  
  IR_init();
  progress_tick_countdown = 10;
  WIFI_Init();
  usb_tick_countdown = 10;
  ntp_ip = sysparam_get_ntp_ip();
  ntp_init(ntp_ip,0);
  wifi_tick_countdown = 0x14;
  ir_poll_toggle = false;
  coredump_init();
  do {
    if (wifi_tick_countdown == 10) {
      wifi_tick_countdown = 9;
      wifi_update_state_pre();
    }
    else {
      if (wifi_tick_countdown == 0) {
        WIFI_UpdateConnStat();
        conn_stat = WIFI_UpdateConnStat();
        wifi_tick_countdown = 0x13;
        if (conn_stat != -2) goto LAB_00412298;
        wifi_tick_countdown = 0xb;
      }
      wifi_tick_countdown = wifi_tick_countdown + -1;
    }
LAB_00412298:
    if (usb_tick_countdown == 0) {
      usb_tick_countdown = 10;
      usb_loop_handler();
    }
    else {
      usb_tick_countdown = usb_tick_countdown + -1;
    }
    progress_due = progress_tick_countdown == 0;
    progress_tick_countdown = progress_tick_countdown + -1;
    if (progress_due) {
      progress_tick_countdown = 10;
      progress_payload[0] = GameState_GetProgress();
      protocol_sendcfg_receiver(sendcfg_req_buf,0xff,7,0x1f);
      protocol_send_v0(sendcfg_req_buf,0x2e,progress_payload,1);
    }
    sleepms(100);
    if (ir_poll_toggle) {
      ir_poll_toggle = false;
    }
    else {
      ir_poll_toggle = true;
      IR_UpdateData();
      IR_GetCode();
    }
  } while( true );
}



/* ===== UNIT END 00412200_FUN_00412200 ===== */
/* ===== UNIT BEGIN 00412a58_get_ext_speed_mon_en BYTES=443 SHA256=cb25c8b1adab674174a2411aafccc3e631d89e348d38f7ac1861bf981ce7a998 ===== */
/* 00412a58 get_ext_speed_mon_en */

/* file-local function-mask constant */
#define k_fun_mask_ext_speed_mon 8 /* function-mask bit enabling the external speed monitor */

bool get_ext_speed_mon_en(void)

{
  bool enabled;
  
  enabled = false;
  if ((g_sysparam_fun_mask & k_fun_mask_ext_speed_mon) != 0) {
    if (2 < g_sysparam_robot_type - 1) {
      return g_sysparam_robot_type == 5;
    }
    enabled = true;
  }
  return enabled;
}



/* ===== UNIT END 00412a58_get_ext_speed_mon_en ===== */
/* ===== UNIT BEGIN 00412aa4_print_mark_timestamp BYTES=86 SHA256=85398d47ad15981a6b025e62239f6366269049ea2c80765ac0215a4a84428bd8 ===== */
/* 00412aa4 print_mark_timestamp */

void print_mark_timestamp(void)

{
  return;
}



/* ===== UNIT END 00412aa4_print_mark_timestamp ===== */
/* ===== UNIT BEGIN 00412d00_FUN_00412d00 BYTES=653 SHA256=41e584f59dceb31b461726a00fbafd4e6f362d8afa65ca7043e0a8a37246b26a ===== */
/* 00412d00 speed_mon_angle_info_handle (was FUN_00412d00) */
/* event_id: unused; payload: speed-monitor angle data; pose_index: pose slot */

void speed_mon_angle_info_handle(undefined4 event_id,int payload) __asm__("FUN_00412d00");
void speed_mon_angle_info_handle(undefined4 event_id,int payload)

{
  uint pose_index;
  
  pose_index = *(byte *)(payload + 9) & 0x1f;
  if (pose_index < 3) {
    (&g_game_chassis_pose_x)[pose_index * 3] = *(undefined4 *)(payload + 0xf);
  }
  (&g_game_chassis_pose_y)[pose_index * 3] = *(undefined4 *)(payload + 0x13);
  (&g_game_chassis_pose_theta)[pose_index * 3] = *(undefined4 *)(payload + 0x17);
  return;
}



/* ===== UNIT END 00412d00_FUN_00412d00 ===== */
/* ===== UNIT BEGIN 00412d5c_FUN_00412d5c BYTES=321 SHA256=926127c6e0ecad687b83ef20874434c3d68891163bcb891a2915b9fc30731a8c ===== */
/* 00412d5c lurk_state_set_handle (was FUN_00412d5c) */
/* event_id: unused; payload: lurk-state event data */

void lurk_state_set_handle(undefined4 event_id,int payload) __asm__("FUN_00412d5c");
void lurk_state_set_handle(undefined4 event_id,int payload)

{
  lurk_state = *(undefined1 *)(payload + 0xf);
  return;
}



/* ===== UNIT END 00412d5c_FUN_00412d5c ===== */
/* ===== UNIT BEGIN 00413108_FUN_00413108 BYTES=472 SHA256=3505aa1cb80d657a47581ec9a7e4e08aab10e1e500db29ed69ceb7cfd429c30c ===== */
/* 00413108 app_update_mode_enter_handle (was FUN_00413108) */
void app_update_mode_enter_handle(void) __asm__("FUN_00413108");
void app_update_mode_enter_handle(void)

{
  undefined1 sendcfg_req_buf [28]; /* sendcfg packet scratch */
  
  set_ui_refresh_stop(1);
  oled_clear(0);
  buffer_TextPrintf(0,0,0,0,TIPS_UPDATING);
  oled_enable();
  oled_refresh();
  protocol_sendcfg_receiver(sendcfg_req_buf,1,0,0);
  protocol_send_v0(sendcfg_req_buf,0x8f,0,0);
  return;
}



/* ===== UNIT END 00413108_FUN_00413108 ===== */
/* ===== UNIT BEGIN 004131e0_FUN_004131e0 BYTES=891 SHA256=70d2c1af73510c90b20b021dbc8c6780197b5ea367f0e154d334b081da0e5704 ===== */
/* 004131e0 login_status_update_handle (was FUN_004131e0) */
/* event_id: unused; payload: login status; status_raw/status: byte-swapped status */

void login_status_update_handle(undefined4 event_id,int payload) __asm__("FUN_004131e0");
void login_status_update_handle(undefined4 event_id,int payload)

{
  uint status_raw;
  uint status;
  
  status_raw = *(uint *)(payload + 0xf);
  status = status_raw << 0x18 | status_raw >> 0x18 | status_raw >> 8 & 0xff00 | (status_raw & 0xff00) << 8;
  if (status == 1) {
    g_game_last_login_status = 3;
  }
  else if (status == 0) {
    RobotCfgTab_SetValid(0);
    g_game_robot_cfg_query_time = 0;
    wifi_connect_test = 1;
    gettimeofday((timeval *)&g_wifi_login_end_sec,(__timezone_ptr_t)0x0);
    g_game_last_login_status = 1;
  }
  else if (status == 2) {
    g_game_last_login_status = (undefined1)(status_raw >> 0x18);
  }
  return;
}



/* ===== UNIT END 004131e0_FUN_004131e0 ===== */
/* ===== UNIT BEGIN 00413564_enterDeadState BYTES=331 SHA256=d3aa7389de0f91cb67987fa5163a157ba9722516bd693c2f666f6764ace0a2a1 ===== */
/* 00413564 enterDeadState */

/* work_mode: mode that decides whether the power channels are disabled */

void enterDeadState(void)

{
  int work_mode;
  
  work_mode = RobotState_GetWorkMode();
  if (work_mode == 1) {
    power_mgr_config(0,1);
    power_mgr_config(1,1);
    power_mgr_config(2,1);
    return;
  }
  return;
}



/* ===== UNIT END 00413564_enterDeadState ===== */
/* ===== UNIT BEGIN 004135b8_enterLiveState BYTES=330 SHA256=d82a5a6463b332326935895268ded4d09a9d0a53742228a1b57bd23ba5a12bf6 ===== */
/* 004135b8 enterLiveState */

/* work_mode: mode that decides whether the power channels are enabled */

void enterLiveState(void)

{
  int work_mode;
  
  work_mode = RobotState_GetWorkMode();
  if (work_mode == 1) {
    power_mgr_config(0,2);
    power_mgr_config(1,2);
    power_mgr_config(2,2);
    return;
  }
  return;
}



/* ===== UNIT END 004135b8_enterLiveState ===== */
/* ===== UNIT BEGIN 004148d8_FUN_004148d8 BYTES=1355 SHA256=37dddcbd5b87eefe3fbfd32b937e5300479b27d2224e9fa0a37091fdf7de9bed ===== */
/* 004148d8 rfid_push_forward_handle (was FUN_004148d8) */
/* file-local RFID-push constants */
#define k_usec_per_sec 1000000 /* microseconds per second for the timestamp conversion */
#define k_rfid_push_payload_len 0x10 /* RFID code + 8-byte timestamp */
#define k_cmd_rfid_push_0x27 0x27 /* server command id for RFID pushes */

void rfid_push_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int *timestamp) __asm__("FUN_004148d8");
void rfid_push_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int *timestamp)

{
  longlong timestamp_us64;
  void *rfid_buf;
  uint ts_high;
  uint ts_low;
  undefined1 rfid_code_buf [8];
  uint ts_usec_be;
  uint ts_sec_be;
  
  rfid_buf = memcpy(rfid_code_buf,(void *)(payload + 0xf),8);
  if (timestamp == (int *)0x0) {
    ts_sec_be = 0;
    ts_usec_be = 0;
  }
  else {
    timestamp_us64 = (longlong)*timestamp * k_usec_per_sec + (longlong)timestamp[1];
    ts_low = (uint)timestamp_us64;
    ts_high = (uint)((ulonglong)timestamp_us64 >> 0x20);
    ts_usec_be = ts_low * 0x1000000 | ts_low >> 0x18 | (ts_low & 0xff0000) >> 8 | (ts_low & 0xff00) << 8;
    ts_sec_be = ts_high * 0x1000000 | ts_high >> 0x18 | (ts_high & 0xff0000) >> 8 | (ts_high & 0xff00) << 8;
  }
  protocol_send_server(1,0,0,0,k_cmd_rfid_push_0x27,rfid_buf,k_rfid_push_payload_len);
  return;
}



/* ===== UNIT END 004148d8_FUN_004148d8 ===== */
/* ===== UNIT BEGIN 00414d48_FUN_00414d48 BYTES=5522 SHA256=5f6082a921c9802234e1c6f6c95252744024bab246dfb1fcf14d8ae78ac64de9 ===== */
/* 00414d48 speed_mon_data_forward_handle (was FUN_00414d48) */
/* file-local speed-monitor constants */
#define k_slot_index_mask 0x1f /* payload slot index mask */
#define k_speed_slot_count 3 /* tracked speed-monitor slots */
#define k_speed_history_stride 0x6c /* bytes per slot in g_speed_mon_sample_history */
#define k_speed_history_word_stride 0x36 /* 16-bit words per slot */
#define k_speed_history_samples 0x32 /* samples stored per slot */
#define k_speed_history_bytes 100 /* byte span of the stored sample list */
#define k_speed_history_last 0x31 /* last valid sample index */
#define k_speed_payload_len 0x1e /* forwarded 0x26 payload bytes */
#define k_cmd_speed_mon_0x26 0x26 /* server command id for speed-mon data */
#define k_speed_report_interval_ms 500 /* sendcfg attribute interval */
#define k_usec_per_sec 1000000 /* microseconds per second for the timestamp conversion */

void speed_mon_data_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp) __asm__("FUN_00414d48");
void speed_mon_data_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp)

{
  longlong timestamp_us64;
  undefined4 float_word;
  uint scratch_u32;
  int hist_offset;
  char *p_speed_history;
  int history_entry_index;
  uint timestamp_low;
  char *p_sample;
  unsigned char __pad16[16]; unsigned char __frame[65322];
#define speed_pkt_slot (*( byte * )( __frame + 0 ))
#define speed_pkt_sample_no (*( undefined1 * )( __frame + 1 ))
#define speed_pkt_speed (*( undefined4 * )( __frame + 2 ))
#define speed_pkt_field14 (*( undefined4 * )( __frame + 6 ))
#define speed_pkt_field18 (*( undefined4 * )( __frame + 10 ))
#define speed_pkt_field1c (*( undefined4 * )( __frame + 14 ))
#define speed_pkt_field20 (*( undefined4 * )( __frame + 18 ))
#define speed_ts_sec_be (*( uint * )( __frame + 22 ))
#define speed_ts_usec_be (*( uint * )( __frame + 26 ))

  scratch_u32 = *(byte *)(payload + 9) & k_slot_index_mask;
  if (scratch_u32 < k_speed_slot_count) {
    p_speed_history = &g_speed_mon_sample_history + scratch_u32 * k_speed_history_stride;
    if (*p_speed_history == '\0') {
      *p_speed_history = '\x01';
      hist_offset = 0;
      do {
        history_entry_index = (*(byte *)(payload + 9) & k_slot_index_mask) * k_speed_history_word_stride + hist_offset;
        hist_offset = hist_offset + 1;
        *(undefined2 *)(&g_speed_mon_sample_history + (history_entry_index + 4) * 2) = *(undefined2 *)(payload + 10);
      } while (hist_offset != k_speed_history_samples);
    }
    else {
      hist_offset = 0;
      p_sample = p_speed_history;
      do {
        hist_offset = hist_offset + 2;
        if (*(short_u *)(p_sample + 8) == *(short_u *)(payload + 10)) {
          return;
        }
        p_sample = p_speed_history + hist_offset;
      } while (hist_offset != k_speed_history_bytes);
      *(short_u *)(&g_speed_mon_sample_history + (scratch_u32 * k_speed_history_word_stride + *(int_u *)(&g_speed_mon_sample_history_index + scratch_u32 * k_speed_history_stride) + 4) * 2) =
           *(short_u *)(payload + 10);
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_speed_history_stride;
      *(int_u *)(&g_speed_mon_sample_history_index + hist_offset) = *(int_u *)(&g_speed_mon_sample_history_index + hist_offset) + 1;
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_speed_history_stride;
      if (k_speed_history_last < *(uint *)(&g_speed_mon_sample_history_index + hist_offset)) {
        *(undefined4 *)(&g_speed_mon_sample_history_index + hist_offset) = 0;
      }
    }
  }
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x10));
  *(undefined4 *)(payload + 0x10) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x14));
  *(undefined4 *)(payload + 0x14) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x18));
  *(undefined4 *)(payload + 0x18) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x1c));
  *(undefined4 *)(payload + 0x1c) = float_word;
  speed_pkt_field20 = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x20));
  *(undefined4 *)(payload + 0x20) = speed_pkt_field20;
  speed_pkt_speed = *(undefined4 *)(payload + 0x10);
  speed_pkt_slot = *(byte *)(payload + 9) & k_slot_index_mask;
  speed_pkt_sample_no = *(undefined1 *)(payload + 0xf);
  speed_pkt_field14 = *(undefined4 *)(payload + 0x14);
  speed_pkt_field18 = *(undefined4 *)(payload + 0x18);
  speed_pkt_field1c = *(undefined4 *)(payload + 0x1c);
  if (timestamp == (int_u *)0x0) {
    speed_ts_usec_be = 0;
    speed_ts_sec_be = 0;
  }
  else {
    timestamp_us64 = (longlong)*timestamp * k_usec_per_sec + (longlong)timestamp[1];
    timestamp_low = (uint)timestamp_us64;
    scratch_u32 = (uint)((ulonglong)timestamp_us64 >> 0x20);
    speed_ts_sec_be = timestamp_low * 0x1000000 | timestamp_low >> 0x18 | (timestamp_low & 0xff0000) >> 8 | (timestamp_low & 0xff00) << 8;
    speed_ts_usec_be = scratch_u32 * 0x1000000 | scratch_u32 >> 0x18 | (scratch_u32 & 0xff0000) >> 8 | (scratch_u32 & 0xff00) << 8;
  }
  speed_pkt_speed = HOST_ENDIAN_FLOAT(speed_pkt_speed);
  speed_pkt_field14 = HOST_ENDIAN_FLOAT(speed_pkt_field14);
  speed_pkt_field18 = HOST_ENDIAN_FLOAT(speed_pkt_field18);
  speed_pkt_field1c = HOST_ENDIAN_FLOAT(speed_pkt_field1c);
  speed_pkt_field20 = HOST_ENDIAN_FLOAT(speed_pkt_field20);
  protocol_send_server(2,k_speed_report_interval_ms,1,0,k_cmd_speed_mon_0x26,&speed_pkt_slot,k_speed_payload_len);
  return;
}



/* ===== UNIT END 00414d48_FUN_00414d48 ===== */
/* ===== UNIT BEGIN 0041510c_last_login_status_get BYTES=119 SHA256=506d03a47a0235cdd069281368704b2a3b8d51c44d1586d6135948cded45381d ===== */
/* 0041510c last_login_status_get */

undefined1 last_login_status_get(void)

{
  return g_game_last_login_status;
}



/* ===== UNIT END 0041510c_last_login_status_get ===== */
/* ===== UNIT BEGIN 004163f0_FUN_004163f0 BYTES=317 SHA256=f301e1054850eb2336b604fb613378f56870a8dbc3241ba05d18fcc1b70e58c8 ===== */
/* 004163f0 imu_calib_ack_handle (was FUN_004163f0) */
void imu_calib_ack_handle(undefined4 ctx,int ack_packet) __asm__("FUN_004163f0");
void imu_calib_ack_handle(undefined4 ctx,int ack_packet) /* ctx: unused, ack_packet: calibration ack message */

{
  imuCalibAck = *(undefined1 *)(ack_packet + 0xf);
  return;
}



/* ===== UNIT END 004163f0_FUN_004163f0 ===== */
/* ===== UNIT BEGIN 00417828_FUN_00417828 BYTES=9120 SHA256=294382496598de9eb0c7638592272f98103ed8203dc561814627433aca8b173f ===== */
/* 00417828 FUN_00417828 (added from Ghidra) */

/* WARNING: Removing unreachable block (ram,0x00417ebc) */

/* file-local main-page constants */
#define k_ui_event_refresh 1 /* page refresh event bit */
#define k_ui_event_poll_mask 3 /* refresh (1) | redraw (2) event bits polled by this page */
#define k_ui_main_page_scroll_state 0x48afac /* main-page scroll_text state object */
#define k_ui_wifi_signal_max_bars 5 /* wifi signal icon level is clamped to 5 bars */
#define k_ui_wifi_rssi_full_scale 0x46 /* rssi scale (70 dBm) used by the 5-bar mapping */
#define k_ui_icon_entry_stride 8 /* step between icon table entries */
#define k_module_errno_offline 0xff /* module_state_errno_get result for an offline/absent module */
#define k_module_server_id 0x20 /* module-online bit for the server link */
#define k_main_page_module_last 0x20 /* last module slot visited by the fault scroller */
#define k_main_page_module_limit 0x21 /* one past the last module slot */

void FUN_00417828(undefined4 page) /* page: main-page UI page object */

{
  uint tmp_word; /* reused scratch: module errno / work mode / fun mask */
  int tmp_i; /* reused scratch: rssi, ssid type, event flag */
  int conn_ssid_type; /* currently connected ssid type */
  int tmp_rc; /* event flag/call result, reused as network icon index */
  int event_conn_type; /* connected ssid type inside the redraw path */
  undefined1 *msg_format; /* status line format string */
  undefined4 module_name; /* module name string */
  undefined4 module_errno; /* module errno value */
  undefined4 status_str; /* module status code string */
  uint shift_result; /* result of the 64-bit module-mask shift */
  uint signal_level; /* wifi signal bar level 1..5 (briefly holds a cached module state) */
  char fault_count; /* number of offline + fault modules */
  byte scan_index; /* current module fault-scroller index */
  byte next_scan_index; /* candidate next scroller index while searching */
  char fault_inuse_buf [8]; /* module_state_errno_fault_inuse_get output buffer */
  uint fault_mask_hi; /* fault mask high word written into fault_inuse_buf */
  uint fault_mask_lo; /* fault mask low word written into fault_inuse_buf */
  char real_offline_buf [8]; /* RobotState_ModuleGetRealOffline output buffer */
  uint offline_mask_hi; /* offline mask high word written into real_offline_buf */
  uint offline_mask_lo; /* offline mask low word written into real_offline_buf */
  uint offline_hi_copy; /* working copy of offline_mask_hi */
  uint offline_lo_copy; /* working copy of offline_mask_lo */
  uint fault_hi_copy; /* working copy of fault_mask_hi */
  int scan_dir; /* module scan direction: 0 = forward, else backward */
  uint bad_module_mask_hi; /* combined offline|fault mask high word */
  uint bad_module_mask_lo; /* combined offline|fault mask low word */

  if ((g_sysparam_factory_pending == '\x01') && (beginning_flag != '\0')) {
    oled_clear(0);
    oled_show_text(0,0,0x80,0x40,2,MAIN_FACTORY_TIP);
    goto LAB_00417e6c;
  }
  RobotState_ModuleGetRealOffline(real_offline_buf);
  module_state_errno_fault_inuse_get(fault_inuse_buf);
  fault_count = real_offline_buf[0];
  offline_hi_copy = offline_mask_hi;
  offline_lo_copy = offline_mask_lo;
  fault_hi_copy = fault_mask_hi;
  if (((cRam00488730 != fault_inuse_buf[0]) || (cRam00488731 != real_offline_buf[0])) ||
     (signal_level = (uint)bRam0048872f, tmp_word = module_state_errno_get(g_main_page_module_scan_index), signal_level != tmp_word)) {
    cRam00488730 = fault_inuse_buf[0];
    cRam00488731 = real_offline_buf[0];
    bRam0048872f = module_state_errno_get(g_main_page_module_scan_index);
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_word = RobotState_GetWorkMode();
  if (bRam0048872e != tmp_word) {
    bRam0048872e = (byte)tmp_word;
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_i = WIFI_GetCurRssi();
  if (tmp_i == 0) {
    tmp_i = WIFI_GetSetupSsidType();
    conn_ssid_type = WIFI_GetCurConnSsidType();
    signal_level = 0;
    if ((tmp_i == conn_ssid_type) && (tmp_i = WIFI_GetCurConnSsidType(), tmp_i != 0)) {
      tmp_i = 1;
      goto LAB_00417ea8;
    }
  }
  else {
LAB_00417ea8:
    signal_level = (uint)(tmp_i * k_ui_wifi_signal_max_bars) / k_ui_wifi_rssi_full_scale + 1;
  }
  if (k_ui_wifi_signal_max_bars < signal_level) {
    signal_level = k_ui_wifi_signal_max_bars;
  }
  if (bRam0048872d != signal_level) {
    bRam0048872d = (byte)signal_level;
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_i = WIFI_GetSetupSsidType();
  conn_ssid_type = WIFI_GetCurConnSsidType();
  if ((iRam0048afa4 != tmp_i) || (iRam0048afa0 != conn_ssid_type)) {
    iRam0048afa0 = conn_ssid_type;
    iRam0048afa4 = tmp_i;
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_rc = UiPageGetEvent(page,k_ui_event_poll_mask);
  if (tmp_rc != 0) {
    fault_count = fault_inuse_buf[0] + fault_count;
    if (fault_count == '\0') {
      scroll_text_clear(k_ui_main_page_scroll_state);
      oled_show_picture(0,0,&k_ui_main_page_full_image,0);
      tmp_rc = WIFI_GetSetupSsidType();
      if (tmp_rc != 0) {
        tmp_rc = WIFI_GetSetupSsidType();
        event_conn_type = WIFI_GetCurConnSsidType();
        if (tmp_rc == event_conn_type) {
          tmp_rc = RobotState_ModuleIsOnLine(k_module_server_id);
          if (tmp_rc != 0) goto LAB_00417d94;
          msg_format = MAIN_PAGE_LOGGING_IN;
        }
        else {
          msg_format = MAIN_PAGE_WIFI_CONNECTING;
        }
        buffer_TextPrintf(0,0,0x34,0,msg_format);
      }
    }
    else {
      oled_clear(0);
      oled_show_picture(0x10,10,&k_ui_main_page_fault_icon,0);
      if (fault_count == '\x01') {
        msg_format = MAIN_PAGE_SINGLE_MODULE_STRFMT;
      }
      else {
        msg_format = MAIN_PAGE_MUTI_MODULE_STRFMT;
      }
      buffer_TextPrintf(0,0x3c,0x12,0,msg_format,fault_count);
      buffer_TextPrintf(0,0x40,0x22,0,MAIN_PAGE_MODULE_FAULT);
      scan_dir = (int)g_main_page_module_scan_dir;
      bad_module_mask_hi = fault_hi_copy | offline_hi_copy;
      bad_module_mask_lo = bad_module_mask_lo | offline_lo_copy;
      scan_index = g_main_page_module_scan_index;
      while (__lshrdi3(bad_module_mask_hi,bad_module_mask_lo,scan_index), (shift_result & 1) == 0) {
        if (scan_dir == 0) {
          next_scan_index = scan_index + 1;
          scan_index = 0;
        }
        else {
          next_scan_index = scan_index - 1;
          scan_index = k_main_page_module_last;
        }
        if (next_scan_index < k_main_page_module_limit) {
          scan_index = next_scan_index;
        }
      }
      g_main_page_module_scan_index = scan_index;
      if (fault_count == '\x01') {
        tmp_rc = module_state_errno_get(scan_index);
        if (tmp_rc == k_module_errno_offline) {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          scroll_text(k_ui_main_page_scroll_state,0,0x34,0x80,2,100,MAIN_PAGE_MODULE_OFFLINE_STRFMT,module_name);
        }
        else {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          module_errno = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_status_code_str_get(status_str);
          scroll_text(k_ui_main_page_scroll_state,0,0x34,0x80,2,100,MAIN_PAGE_MODULE_FAULT_STRFMT,module_name,module_errno,status_str);
        }
      }
      else {
        tmp_rc = module_state_errno_get(scan_index);
        if (tmp_rc == k_module_errno_offline) {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          scroll_text(k_ui_main_page_scroll_state,0xc,0x34,0x74,2,100,MAIN_PAGE_MODULE_OFFLINE_STRFMT,module_name);
        }
        else {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          module_errno = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_status_code_str_get(status_str);
          scroll_text(k_ui_main_page_scroll_state,0xc,0x34,0x74,2,100,MAIN_PAGE_MODULE_FAULT_STRFMT,module_name,module_errno,status_str);
        }
        oled_show_picture(0,0x34,&k_ui_main_page_module_list_icon,0);
      }
    }
LAB_00417d94:
    if (tmp_i != 0) {
      if ((tmp_i == 4) || ((tmp_rc = 4, tmp_i != 5 && (tmp_rc = 0, tmp_i == 2)))) {
        tmp_rc = 2;
      }
      if (tmp_i == conn_ssid_type) {
        tmp_rc = tmp_rc + 1;
      }
      oled_show_picture(0x5c,0,&k_ui_main_page_network_icon_table + tmp_rc * k_ui_icon_entry_stride,0);
    }
    oled_show_picture(0x68,0,&k_ui_main_page_wifi_signal_icon_table + signal_level * k_ui_icon_entry_stride,0);
    if (tmp_word != 2) {
      oled_show_picture(2,0,&k_ui_main_page_hp_icon,0);
    }
    tmp_word = sysparam_get_fun_mask();
    if ((tmp_word & 8) != 0) {
      oled_show_picture(0x74,0xc,&k_ui_main_page_base_shield_icon,0);
    }
    UiPageCleanEvent(page,k_ui_event_refresh);
  }
  scroll_text_refresh(k_ui_main_page_scroll_state);
LAB_00417e6c:
  oled_refresh();
  return;
}



/* ===== UNIT END 00417828_FUN_00417828 ===== */
/* ===== UNIT BEGIN 00417ecc_FUN_00417ecc BYTES=197 SHA256=3432c231832c94cadb100810f58e628519d64a778655ca800be8d0863087d8b8 ===== */
/* 00417ecc FUN_00417ecc (added from Ghidra) */

void FUN_00417ecc(void)

{
  if ((g_sysparam_factory_pending == '\x01') && (beginning_flag != '\0')) {
    beginning_flag = '\0';
  }
  return;
}



/* ===== UNIT END 00417ecc_FUN_00417ecc ===== */
/* ===== UNIT BEGIN 0041853c_FUN_0041853c BYTES=920 SHA256=597151c6e9ce236f81c781baa76e686ca71b553d67caabf468ab198995e3a585 ===== */
/* 0041853c read_version_module_info_handle (was FUN_0041853c) */
#define k_ui_module_id_mask 0x1f
void read_version_module_info_handle(undefined4 ctx,int packet,int msg_size) __asm__("FUN_0041853c");
void read_version_module_info_handle(undefined4 ctx,int packet,int msg_size) /* ctx: unused, packet: module info, msg_size: message size */

{
  uint sn_raw; /* serial number, network order */
  uint module_id; /* module id from packet */
  
  printf("@@ type:%d id:%d msgSize:%d\r\n",(uint)*(byte *)(packet + 8),
         *(byte *)(packet + 9) & k_ui_module_id_mask,msg_size);
  if ((*(byte *)(packet + 8) == g_ui_read_version_module_type) &&
     (module_id = *(byte *)(packet + 9) & k_ui_module_id_mask, module_id < 0x10)) {
    sn_raw = *(uint *)(packet + 0x13);
    (&g_ui_read_version_table)[module_id] =
         sn_raw << 0x18 | sn_raw >> 0x18 | sn_raw >> 8 & 0xff00 | (sn_raw & 0xff00) << 8;
  }
  return;
}



/* ===== UNIT END 0041853c_FUN_0041853c ===== */
