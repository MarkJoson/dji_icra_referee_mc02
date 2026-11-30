/* 00413c08 game_mon_loop (was FUN_00413c08) */
/* file-local game-monitor constants */
#define k_game_telemetry_packet_size 0x71 /* bytes of the 0x20 server telemetry packet */
#define k_armor_hit_history_size 0x438 /* g_armor_hit_history table bytes */
#define k_speed_mon_history_size 0x144 /* g_speed_mon_sample_history table bytes */
#define k_stimer_period_infinite 0xffffffff /* stimer "no timeout" period */
#define k_server_heartbeat_timeout_ms 5000 /* heartbeat considered stale after 5 s */
#define k_cfg_query_interval_ms 500 /* interval between robot-config queries */
#define k_cfg_query_elapsed_threshold 499 /* 500 ms minus one tick */
#define k_telemetry_elapsed_threshold 99 /* 100 ms minus one tick */
#define k_lang_query_elapsed_threshold 999 /* 1000 ms minus one tick */

void game_mon_loop(void) __asm__("FUN_00413c08");
void game_mon_loop(void)

{
  undefined4 round_half_f;
  int call_rv;
  undefined1 errno_byte;
  undefined4 float_word;
  uint packed_tmp;
  uint swap_tmp;
  uint pose_x_lowbyte;
  undefined8 ntp_us64;
  unsigned char __pad16[16]; unsigned char __frame[65743];
#define tele_hp (*( ushort * )( __frame + 0 ))
#define tele_voltage_ch0 (*( undefined4 * )( __frame + 2 ))
#define tele_current_ch0 (*( undefined4 * )( __frame + 6 ))
#define tele_power_ch0 (*( undefined4 * )( __frame + 10 ))
#define tele_power_buffer_ch0 (*( undefined4 * )( __frame + 14 ))
#define tele_voltage_ch1 (*( undefined4 * )( __frame + 18 ))
#define tele_power_ch1 (*( undefined4 * )( __frame + 22 ))
#define tele_voltage_ch2 (*( undefined4 * )( __frame + 26 ))
#define tele_power_ch2 (*( undefined4 * )( __frame + 30 ))
#define tele_rssi (*( undefined1 * )( __frame + 34 ))
#define tele_pose_word_cc (*( uint * )( __frame + 36 ))
#define tele_pose_word_c8 (*( uint * )( __frame + 40 ))
#define tele_pose_word_c4 (*( undefined4 * )( __frame + 44 ))
#define tele_moderr_0x0f (*( undefined1 * )( __frame + 48 ))
#define tele_moderr_0x00 (*( undefined1 * )( __frame + 49 ))
#define tele_moderr_0xff (*( undefined1 * )( __frame + 50 ))
#define tele_moderr_0x0b (*( undefined1 * )( __frame + 51 ))
#define tele_moderr_0x0c (*( undefined1 * )( __frame + 52 ))
#define tele_moderr_0x0d (*( undefined1 * )( __frame + 53 ))
#define tele_moderr_0x10 (*( undefined1 * )( __frame + 54 ))
#define tele_moderr_0x01 (*( undefined1 * )( __frame + 55 ))
#define tele_moderr_0x02 (*( undefined1 * )( __frame + 56 ))
#define tele_moderr_0x03 (*( undefined1 * )( __frame + 57 ))
#define tele_moderr_0x04 (*( undefined1 * )( __frame + 58 ))
#define tele_moderr_0x05 (*( undefined1 * )( __frame + 59 ))
#define tele_moderr_0x06 (*( undefined1 * )( __frame + 60 ))
#define tele_moderr_0x07 (*( undefined1 * )( __frame + 61 ))
#define tele_moderr_0x08 (*( undefined1 * )( __frame + 62 ))
#define tele_moderr_0x09 (*( undefined1 * )( __frame + 63 ))
#define tele_moderr_0x0a (*( undefined1 * )( __frame + 64 ))
#define tele_moderr_0x12 (*( undefined1 * )( __frame + 65 ))
#define tele_moderr_slot66 (*( undefined1 * )( __frame + 66 ))
#define tele_moderr_slot67 (*( undefined1 * )( __frame + 67 ))
#define tele_moderr_slot68 (*( undefined1 * )( __frame + 68 ))
#define tele_moderr_0x1a (*( undefined1 * )( __frame + 73 ))
#define tele_moderr_0x1b (*( undefined1 * )( __frame + 74 ))
#define tele_moderr_0x1c (*( undefined1 * )( __frame + 75 ))
#define tele_moderr_0x1d (*( undefined1 * )( __frame + 76 ))
#define tele_moderr_0x1e (*( undefined1 * )( __frame + 77 ))
#define tele_moderr_0x1f (*( undefined1 * )( __frame + 78 ))
#define tele_moderr_pad1 (*( undefined1 * )( __frame + 79 ))
#define tele_moderr_pad2 (*( undefined1 * )( __frame + 80 ))
#define tele_moderr_pad3 (*( undefined1 * )( __frame + 81 ))
#define tele_pose_x_raw (*( undefined4 * )( __frame + 94 ))
#define tele_switch_state0 (*( undefined1 * )( __frame + 102 ))
#define tele_switch_state1 (*( undefined1 * )( __frame + 103 ))
#define tele_switch_state2 (*( undefined1 * )( __frame + 104 ))
#define tele_ntp_sec_be (*( uint * )( __frame + 105 ))
#define tele_ntp_usec_be (*( uint * )( __frame + 109 ))
#define tx_word0 (*( undefined4 * )( __frame + 156 ))
#define tx_word4 (*( uint * )( __frame + 160 ))
#define tx_word8 (*( undefined4 * )( __frame + 164 ))
#define tx_pair_hi (*( undefined2 * )( __frame + 170 ))
#define tx_pair_lo (*( undefined2 * )( __frame + 172 ))
#define switch_state_buf0 (*( undefined1 * )( __frame + 184 ))
#define switch_state_buf1 (*( undefined1 * )( __frame + 185 ))
#define switch_state_buf2 (*( undefined1 * )( __frame + 186 ))
#define byte3_mask (*( uint * )( __frame + 192 ))

  undefined1 mac_tail_store;

  undefined1 uwb_pose_payload [12]; /* UWB pose data from the 0x1700 event */

  undefined1 event_req_buf [15];
  undefined1 event_payload_src [25];

  undefined1 mac_buf_short [2];

  undefined1 mac_buf_full [2];
  undefined1 mac_tail_src [6];

  wifi_get_mac(mac_buf_full);
  memset(&tele_hp,0,k_game_telemetry_packet_size);
  memcpy(&mac_tail_store,mac_tail_src,4);
  memset(&g_armor_hit_history,0,k_armor_hit_history_size);
  memset(&g_speed_mon_sample_history,0,k_speed_mon_history_size);
  g_game_find_robot_timer = stimer_creat("findRobot",k_stimer_period_infinite,0,0,game_state_find_robot_timeout_cb);
  g_game_chassis_power_off_timer = stimer_creat("chassis power off",k_stimer_period_infinite,0,0,power_mgr_chassis_off_timeout_cb);
  g_game_gimbal_power_off_timer = stimer_creat("gimbal power off",k_stimer_period_infinite,0,0,power_mgr_gimbal_off_timeout_cb);
  g_game_shooter_power_off_timer = stimer_creat("shooter power off",k_stimer_period_infinite,0,0,power_mgr_shooter_off_timeout_cb);
  g_game_attacked_17mm_timer = stimer_creat("attacked 17mm timerout",k_stimer_period_infinite,0,0,game_state_attacked_17mm_timeout_cb);
  g_game_attacked_42mm_timer = stimer_creat("attacked 42mm timerout",k_stimer_period_infinite,0,0,game_state_attacked_42mm_timeout_cb);
  g_game_kick_out_timer = stimer_creat("kick out timerout",k_stimer_period_infinite,0,0,game_state_kick_out_timeout_cb);
  event_subscriber_init(&g_game_event_subscriber,0);
  event_subscribe(&g_game_event_subscriber,0x24,0x55,0x10,game_state_update_handle);
  event_subscribe(&g_game_event_subscriber,0x1200,0x26,0x10,speed_mon_data_forward_handle);
  event_subscribe(&g_game_event_subscriber,0x1000,0x1a,0x10,armor_hit_forward_handle);
  event_subscribe(&g_game_event_subscriber,0x1600,0x19,8,rfid_push_forward_handle);
  event_subscribe(&g_game_event_subscriber,0x38,0x13,8,lurk_state_set_handle);
  event_subscribe(&g_game_event_subscriber,0x23,0x15a,2,robot_cfg_tab_update_handle);
  event_subscribe(&g_game_event_subscriber,0x21,0x15,2,login_status_update_handle);
  event_subscribe(&g_game_event_subscriber,0x85,0x11,2,app_update_mode_enter_handle);
  event_subscribe(&g_game_event_subscriber,2,0x15,0x10,game_control_robot_handle);
  event_subscribe(&g_game_event_subscriber,0x1204,0x1d,0x10,speed_mon_angle_info_handle);
  event_subscribe(&g_game_event_subscriber,0x37,0x15,2,ntp_server_set_handle);
  event_subscribe(&g_game_event_subscriber,0x1418,0xa1,2,ui_lang_dynamic_str_load_handle);
  event_subscribe(&g_game_event_subscriber,0xffff,0x11,1,server_heartbeat_update_handle);
  event_subscriber_init(&g_game_uwb_event_subscriber,1);
  event_subscribe(&g_game_uwb_event_subscriber,0x1700,0x25,0,0);
  round_half_f = k_common_round_half_f;
  do {
    event_msg_process(&g_game_event_subscriber);
    call_rv = RobotState_ModuleIsOnLine(0x20);
    if (call_rv == 0) {
      call_rv = WIFI_GetCurConnSsidType();
      if ((((call_rv != 0) && (call_rv = WIFI_GetSetupSsidType(), call_rv != 0)) ||
          (call_rv = get_systemtime_ms(1), (uint)(call_rv - g_game_server_heartbeat_time) < k_server_heartbeat_timeout_ms)) &&
         ((call_rv = RobotState_GetWorkMode(), call_rv != 2 &&
          (call_rv = get_systemtime_ms(1), k_cfg_query_elapsed_threshold < (uint)(call_rv - g_game_app_info_time))))) {
        g_game_app_info_time = call_rv;
        if (wifi_connect_test == '\0') {
          gettimeofday((timeval *)&g_wifi_login_begin_sec,(__timezone_ptr_t)0x0);
        }
        wifi_get_mac(mac_buf_short);
        tx_word0 = CONCAT22(tx_pair_hi,tx_pair_lo);
        packed_tmp = sysparam_get_appver();
        tx_word4 = packed_tmp << 0x18 | packed_tmp >> 0x18 | packed_tmp >> 8 & 0xff00 | (packed_tmp & 0xff00) << 8;
        protocol_sendcfg_receiver(event_req_buf,0x80,0,0);
        protocol_sendcfg_attr(event_req_buf,1,0,0,0);
        protocol_sendcfg_version(event_req_buf,1);
        protocol_send(event_req_buf,0x20,&tx_word0,8);
      }
      GameState_SetServerLightEffect(0);
    }
    else {
      call_rv = RobotCfgTab_GetValid();
      if (call_rv == 0) {
        call_rv = get_systemtime_ms(1);
        if (k_cfg_query_elapsed_threshold < (uint)(call_rv - g_game_robot_cfg_query_time)) {
          tx_word0 = 0;
          tx_word4 = 0;
          tx_word8 = 0;
          g_game_robot_cfg_query_time = call_rv;
          errno_byte = get_ext_speed_mon_en();
          tx_word0 = CONCAT13(errno_byte,tx_word0._1_3_);
          protocol_sendcfg_receiver(event_req_buf,0x80,0,0);
          protocol_sendcfg_attr(event_req_buf,2,k_cfg_query_interval_ms,1,0);
          protocol_sendcfg_version(event_req_buf,1);
          protocol_send(event_req_buf,0x22,&tx_word0,0xc);
          if (g_wifi_cfg_ready == '\0') {
            gettimeofday((timeval *)&g_wifi_get_table_begin_sec,(__timezone_ptr_t)0x0);
          }
        }
      }
      else {
        call_rv = get_systemtime_ms(1);
        if (k_telemetry_elapsed_threshold < (uint)(call_rv - g_game_telemetry_time)) {
          g_game_telemetry_time = call_rv;
          call_rv = GameState_GetCurHP();
          tele_hp = (ushort)((uint)call_rv >> 8) & 0xff | (ushort)(call_rv << 8);
          float_word = power_mgr_get_voltage(0);
          tele_voltage_ch0 = HOST_ENDIAN_FLOAT(float_word);
          float_word = power_mgr_get_current(0);
          tele_current_ch0 = HOST_ENDIAN_FLOAT(float_word);
          float_word = power_mgr_get_power(0);
          tele_power_ch0 = HOST_ENDIAN_FLOAT(float_word);
          float_word = power_mgr_get_powerbuffer(0);
          tele_power_buffer_ch0 = HOST_ENDIAN_FLOAT(float_word);
          float_word = power_mgr_get_voltage(1);
          tele_voltage_ch1 = HOST_ENDIAN_FLOAT(float_word);
          float_word = power_mgr_get_voltage(2);
          tele_voltage_ch2 = HOST_ENDIAN_FLOAT(float_word);
          float_word = power_mgr_get_power(1);
          tele_power_ch1 = HOST_ENDIAN_FLOAT(float_word);
          float_word = power_mgr_get_power(2);
          tele_power_ch2 = HOST_ENDIAN_FLOAT(float_word);
          tele_rssi = WIFI_GetCurRssi();
          event_msg_get_last(&g_game_uwb_event_subscriber,0x1700,event_req_buf,0);
          memcpy(uwb_pose_payload,event_payload_src,0x14);
          call_rv = RobotState_ModuleIsOnLine(0xc);
          if (call_rv == 0) {
            tele_pose_x_raw = g_game_chassis_pose_x;
            float_word = HOST_ENDIAN_FLOAT();
            float_word = __addsf3(float_word,round_half_f);
            packed_tmp = __fixsfsi(float_word);
            tele_pose_word_c8 = tele_pose_word_c8 & 0xffffff00 | (packed_tmp & 0xffff) >> 8;
            tele_pose_word_c4 = tele_pose_word_c4 & 0xffffff | packed_tmp << 0x18;
            byte3_mask = 0xffffff00;
            float_word = HOST_ENDIAN_FLOAT(g_game_chassis_pose_y);
            float_word = __addsf3(float_word,k_common_round_half_f);
            packed_tmp = __fixsfsi(float_word);
            tele_pose_word_cc = tele_pose_word_cc & byte3_mask | (packed_tmp & 0xffff) >> 8;
            tele_pose_word_c8 = tele_pose_word_c8 & 0xffffff | packed_tmp << 0x18;
            float_word = g_game_chassis_pose_theta;
          }
          else {
            tele_pose_x_raw = g_game_robot2_pose_x;
            float_word = HOST_ENDIAN_FLOAT();
            float_word = __addsf3(float_word,k_common_round_half_f);
            packed_tmp = __fixsfsi(float_word);
            tele_pose_word_c8 = tele_pose_word_c8 & 0xffffff00 | (packed_tmp & 0xffff) >> 8;
            tele_pose_word_c4 = tele_pose_word_c4 & 0xffffff | packed_tmp << 0x18;
            byte3_mask = 0xffffff00;
            float_word = HOST_ENDIAN_FLOAT(g_game_robot2_pose_y);
            float_word = __addsf3(float_word,k_common_round_half_f);
            packed_tmp = __fixsfsi(float_word);
            tele_pose_word_cc = tele_pose_word_cc & byte3_mask | (packed_tmp & 0xffff) >> 8;
            tele_pose_word_c8 = tele_pose_word_c8 & 0xffffff | packed_tmp << 0x18;
            float_word = g_game_robot2_pose_theta;
          }
          float_word = HOST_ENDIAN_FLOAT(float_word);
          float_word = __addsf3(float_word,k_common_round_half_f);
          packed_tmp = __fixsfsi(float_word);
          pose_x_lowbyte = (uint)(short)(ushort)(byte)(tele_pose_word_c4 >> 0x18);
          tele_pose_word_c4 = tele_pose_word_c4 & 0xffffff | tele_pose_word_c8 << 0x18;
          swap_tmp = tele_pose_word_cc << 0x18;
          tele_pose_word_cc = tele_pose_word_cc & 0xffffff00 | (int)(short)(ushort)(byte)(tele_pose_word_c8 >> 0x18);
          tele_pose_word_c8 = pose_x_lowbyte | swap_tmp |
                     ((packed_tmp & 0xffff) >> 8 |
                     ((int)(((packed_tmp & 0xffff) << 8 | pose_x_lowbyte) << 8) >> 0x10 & 0xffU) << 8) << 8;
          errno_byte = module_state_errno_get(0x11);
          tele_pose_word_c4._1_3_ = CONCAT12(errno_byte,tele_pose_word_c4._2_2_);
          errno_byte = module_state_errno_get(0xe);
          tele_pose_word_c4 = CONCAT31(CONCAT21(tele_pose_word_c4._0_2_,errno_byte),0xff);
          tele_moderr_0x0f = module_state_errno_get(0xf);
          tele_moderr_0x00 = module_state_errno_get(0);
          tele_moderr_0xff = 0xff;
          tele_moderr_0x0b = module_state_errno_get(0xb);
          tele_moderr_0x0c = module_state_errno_get(0xc);
          tele_moderr_0x0d = module_state_errno_get(0xd);
          tele_moderr_0x10 = module_state_errno_get(0x10);
          tele_moderr_0x01 = module_state_errno_get(1);
          tele_moderr_0x02 = module_state_errno_get(2);
          tele_moderr_0x03 = module_state_errno_get(3);
          tele_moderr_0x04 = module_state_errno_get(4);
          tele_moderr_0x05 = module_state_errno_get(5);
          tele_moderr_0x06 = module_state_errno_get(6);
          tele_moderr_0x07 = module_state_errno_get(7);
          tele_moderr_0x08 = module_state_errno_get(8);
          tele_moderr_0x09 = module_state_errno_get(9);
          tele_moderr_0x0a = module_state_errno_get(10);
          tele_moderr_0x12 = module_state_errno_get(0x12);
          tele_moderr_slot66 = module_state_errno_get(0x13);
          tele_moderr_slot67 = module_state_errno_get(0x14);
          tele_moderr_slot68 = module_state_errno_get(0x15);
          tele_moderr_slot66 = module_state_errno_get(0x16);
          tele_moderr_slot67 = module_state_errno_get(0x17);
          tele_moderr_slot68 = module_state_errno_get(0x18);
          tele_moderr_slot66 = module_state_errno_get(0x19);
          tele_moderr_0x1a = module_state_errno_get(0x1a);
          tele_moderr_0x1b = module_state_errno_get(0x1b);
          tele_moderr_0x1c = module_state_errno_get(0x1c);
          tele_moderr_0x1d = module_state_errno_get(0x1d);
          tele_moderr_0x1e = module_state_errno_get(0x1e);
          tele_moderr_0x1f = module_state_errno_get(0x1f);
          tele_moderr_pad1 = 0xff;
          tele_moderr_pad2 = 0xff;
          tele_moderr_pad3 = 0xff;
          power_mgr_get_switch_state_current(&switch_state_buf0);
          tele_switch_state0 = switch_state_buf0;
          tele_switch_state1 = switch_state_buf1;
          tele_switch_state2 = switch_state_buf2;
          ntp_us64 = ntp_timestamp_us();
          packed_tmp = (uint)((ulonglong)ntp_us64 >> 0x20);
          swap_tmp = (uint)ntp_us64;
          tele_ntp_sec_be = swap_tmp << 0x18 | swap_tmp >> 0x18 | (swap_tmp & 0xff0000) >> 8 | (swap_tmp & 0xff00) << 8
          ;
          tele_ntp_usec_be = packed_tmp << 0x18 | packed_tmp >> 0x18 | (packed_tmp & 0xff0000) >> 8 | (packed_tmp & 0xff00) << 8
          ;
          protocol_send_server(1,0,0,0,1,&tele_hp,k_game_telemetry_packet_size);
        }
      }
      if (g_game_ntp_configured == '\0') {
        call_rv = get_systemtime_ms(1);
        if (k_cfg_query_elapsed_threshold < (uint)(call_rv - g_game_ntp_query_time)) {
          g_game_ntp_query_time = call_rv;
          protocol_sendcfg_receiver(event_req_buf,0x80,0,0);
          protocol_sendcfg_attr(event_req_buf,2,k_cfg_query_interval_ms,0,0);
          protocol_sendcfg_version(event_req_buf,1);
          protocol_send(event_req_buf,0x36,&tx_word0,1);
        }
      }
      if (g_game_ui_lang_loaded == '\0') {
        call_rv = get_systemtime_ms(1);
        if (k_lang_query_elapsed_threshold < (uint)(call_rv - g_game_lang_query_time)) {
          g_game_lang_query_time = call_rv;
          protocol_sendcfg_receiver(event_req_buf,0x80,0,0);
          protocol_sendcfg_attr(event_req_buf,2,k_cfg_query_interval_ms,0,0);
          protocol_sendcfg_version(event_req_buf,1);
          protocol_send(event_req_buf,0x1417,&tx_word0,1);
        }
      }
    }
    sleepms(1);
  } while( true );
}


