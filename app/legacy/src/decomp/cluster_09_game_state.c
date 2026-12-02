/* Cluster: game_state
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00412de8_FUN_00412de8 BYTES=250 SHA256=8f0392ab66c84762fae0a4871a9f6789150992c8cfa8bbbf21b3c0bd7c95b316 ===== */
/* 00412de8 game_state_attacked_42mm_timeout_cb (was FUN_00412de8) */
void game_state_attacked_42mm_timeout_cb(void) __asm__("FUN_00412de8");
void game_state_attacked_42mm_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x200000);
  return;
}



/* ===== UNIT END 00412de8_FUN_00412de8 ===== */
/* ===== UNIT BEGIN 00412df0_FUN_00412df0 BYTES=250 SHA256=3d2d66a62d9354981e41113052fef15cb620e52e4683a650dc53daa17c392966 ===== */
/* 00412df0 game_state_attacked_17mm_timeout_cb (was FUN_00412df0) */
void game_state_attacked_17mm_timeout_cb(void) __asm__("FUN_00412df0");
void game_state_attacked_17mm_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x100000);
  return;
}



/* ===== UNIT END 00412df0_FUN_00412df0 ===== */
/* ===== UNIT BEGIN 00412df8_FUN_00412df8 BYTES=241 SHA256=276adbeba492269ac325d827e1f821d93ddc166424cbea8b0a366a00f08bb23f ===== */
/* 00412df8 game_state_find_robot_timeout_cb (was FUN_00412df8) */
void game_state_find_robot_timeout_cb(void) __asm__("FUN_00412df8");
void game_state_find_robot_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x400000);
  return;
}



/* ===== UNIT END 00412df8_FUN_00412df8 ===== */
/* ===== UNIT BEGIN 00412e24_FUN_00412e24 BYTES=4079 SHA256=782c9e589816e6cc044d3698ef6eb3536848eac3196cb9917da20ff12a914ea5 ===== */
/* 00412e24 game_control_robot_handle (was FUN_00412e24) */
/* file-local game-control constants */
#define k_ms_per_sec 1000 /* milliseconds per second for request timeouts */
#define k_timeout_infinite 0xffff /* request parameter meaning "no timeout" */
#define k_light_bit_find_robot 0x400000 /* find-robot light-effect bit */
#define k_light_bit_revive 0x1000000 /* revive-progress light-effect bit */
#define k_light_bit_kick_out 0x2000000 /* kick-out light-effect bit */

void game_control_robot_handle(undefined4 event_id,int payload) __asm__("FUN_00412e24");
void game_control_robot_handle(undefined4 event_id,int payload)

{
  undefined1 power_limit_byte0;
  undefined1 power_limit_byte1;
  ushort request_word;
  ushort param_word;
  int power_cfg;
  undefined4 channel;
  uint fun_mask;
  undefined4 power_state;
  uint param_value;
  
  request_word = *(ushort *)(payload + 0xf);
  *(char *)(payload + 0xf) = (char)request_word;
  param_word = *(ushort *)(payload + 0x11);
  param_value = (uint)(param_word >> 8) | (param_word & 0xff) << 8;
  *(char *)(payload + 0x10) = (char)(request_word >> 8);
  *(char *)(payload + 0x11) = (char)param_word;
  *(char *)(payload + 0x12) = (char)(param_word >> 8);
  switch(request_word >> 8 | request_word << 8) {
  case 1:
    if (param_value * k_ms_per_sec == 0) {
      GameState_ClearLightEffectBits(k_light_bit_find_robot);
      return;
    }
    GameState_SetLightEffectBits(k_light_bit_find_robot);
    stimer_set_period_ms(g_game_find_robot_timer,param_value * k_ms_per_sec);
    channel = g_game_find_robot_timer;
    goto LAB_00412f40;
  case 2:
    channel = 0;
    if (param_value != 0) {
      channel = 0;
      power_state = 1;
      if (param_value != k_timeout_infinite) {
        power_mgr_config(0,1);
        stimer_set_period_ms(g_game_chassis_power_off_timer,param_value);
        channel = g_game_chassis_power_off_timer;
        goto LAB_00412f40;
      }
      goto LAB_00412f64;
    }
    break;
  case 3:
    if (param_value != 0) {
      channel = 1;
      power_state = 1;
      if (param_value == k_timeout_infinite) goto LAB_00412f64;
      power_mgr_config(1,1);
      stimer_set_period_ms(g_game_gimbal_power_off_timer,param_value);
      channel = g_game_gimbal_power_off_timer;
      goto LAB_00412f40;
    }
    channel = 1;
    break;
  case 4:
    channel = 2;
    if (param_value != 0) {
      channel = 2;
      power_state = 1;
      if (param_value == k_timeout_infinite) goto LAB_00412f64;
      power_mgr_config(2,1);
      stimer_set_period_ms(g_game_shooter_power_off_timer,param_value);
      channel = g_game_shooter_power_off_timer;
      goto LAB_00412f40;
    }
    break;
  case 5:
    GameState_SetLightEffectBits(k_light_bit_revive);
    light_manager_set_revive_progress(*(undefined2 *)(payload + 0x11));
    return;
  case 6:
    enter_kick_out_mode();
    GameState_SetLightEffectBits(k_light_bit_kick_out);
    if (param_value == k_timeout_infinite) {
      return;
    }
    stimer_set_period_ms(g_game_kick_out_timer,param_value * k_ms_per_sec);
    channel = g_game_kick_out_timer;
LAB_00412f40:
    stimer_reset(channel);
    return;
  case 7:
    if (param_value == 0) {
      power_cfg = RobotCfgTab_GetPowerLimit();
      power_limit_byte0 = *(undefined1 *)(power_cfg + 2);
      power_limit_byte1 = *(undefined1 *)(power_cfg + 3);
    }
    else {
      power_cfg = RobotCfgTab_GetPowerLimit();
      power_limit_byte0 = *(undefined1 *)(power_cfg + 4);
      power_limit_byte1 = *(undefined1 *)(power_cfg + 5);
    }
    channel = __floatsisf((int)CONCAT11(power_limit_byte0,power_limit_byte1));
    PowerSetL2PowerBuffer(channel);
    return;
  case 8:
    fun_mask = sysparam_get_fun_mask();
    if (param_value == 0) {
      if ((fun_mask & 8) == 0) goto LAB_004130dc;
    }
    else if ((fun_mask & 8) != 0) goto LAB_004130dc;
    sysparam_set_fun_mask(fun_mask ^ 8);
    sysparam_save();
LAB_004130dc:
    RobotCfgTab_SetValid(0);
    return;
  default:
    return;
  }
  power_state = 2;
LAB_00412f64:
  power_mgr_config(channel,power_state);
  return;
}



/* ===== UNIT END 00412e24_FUN_00412e24 ===== */
/* ===== UNIT BEGIN 00413188_FUN_00413188 BYTES=261 SHA256=35e21fbba6b87ca2489068b047e7799eecac85aaea58903a40b685ed24fef4f2 ===== */
/* 00413188 game_state_kick_out_timeout_cb (was FUN_00413188) */
void game_state_kick_out_timeout_cb(void) __asm__("FUN_00413188");
void game_state_kick_out_timeout_cb(void)

{
  leave_kick_out_mode();
  GameState_ClearLightEffectBits(0x2000000);
  return;
}



/* ===== UNIT END 00413188_FUN_00413188 ===== */
/* ===== UNIT BEGIN 0041328c_FUN_0041328c BYTES=2395 SHA256=47a904b40d7fde74d998f03b03cb886c66a8911be505a3a3415986412f83197e ===== */
/* 0041328c robot_cfg_tab_commit (was FUN_0041328c) */
/* WARNING: Removing unreachable block (ram,0x00413454) */
/* WARNING: Removing unreachable block (ram,0x00413404) */
/* WARNING: Removing unreachable block (ram,0x004133b4) */
/* WARNING: Removing unreachable block (ram,0x00413364) */
/* WARNING: Removing unreachable block (ram,0x00413314) */
/* WARNING: Removing unreachable block (ram,0x004132e0) */
/* WARNING: Removing unreachable block (ram,0x0041333c) */
/* WARNING: Removing unreachable block (ram,0x0041338c) */
/* WARNING: Removing unreachable block (ram,0x004133dc) */
/* WARNING: Removing unreachable block (ram,0x0041342c) */
/* WARNING: Removing unreachable block (ram,0x0041347c) */

void robot_cfg_tab_commit(int cfg_msg) __asm__("FUN_0041328c");
void robot_cfg_tab_commit(int cfg_msg)

{
  undefined4 call_rv;
  char timing_report [516]; /* formatted WiFi timing diagnostics */
  
  armor_reset_cfg();
  call_rv = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(call_rv);
  g_wifi_cfg_ready = 1;
  gettimeofday((timeval *)&g_wifi_get_table_end_sec,(__timezone_ptr_t)0x0);
  sprintf(timing_report,
          " country_code_begin:%5ld.%4ld \r\n country_code_end:%5ld.%4ld \r\n connect_wifi_begin:%5ld.%4ld \r\n connect_wifi_end:%5ld.%4ld \r\n udhcp_begin:%5ld.%4ld \r\n udhcp_end:%5ld.%4ld \r\n ssid_type_check:%5ld.%4ld \r\n login_begin:%5ld.%4ld \r\n login_end:%5ld.%4ld \r\n get_table_begin:%5ld.%4ld \r\n get_table_end:%5ld.%4ld\r\n"
          ,g_wifi_country_code_begin_sec,g_wifi_country_code_begin_usec / 100,g_wifi_country_code_end_sec,g_wifi_country_code_end_usec / 100,g_wifi_connect_begin_sec,
          g_wifi_connect_begin_usec / 100,g_wifi_connect_end_sec,g_wifi_connect_end_usec / 100,g_wifi_udhcp_begin_sec,g_wifi_udhcp_begin_usec / 100,
          g_wifi_udhcp_end_sec,g_wifi_udhcp_end_usec / 100,g_wifi_ssid_check_sec,g_wifi_ssid_check_usec / 100,g_wifi_login_begin_sec,
          g_wifi_login_begin_usec / 100,g_wifi_login_end_sec,g_wifi_login_end_usec / 100,g_wifi_get_table_begin_sec,g_wifi_get_table_begin_usec / 100,
          g_wifi_get_table_end_sec,g_wifi_get_table_end_usec / 100);
  debug_log(4,timing_report);
  RobotCfgTab_Save(*(undefined1 *)(cfg_msg + 4),cfg_msg + 0x13);
  g_sysparam_factory_pending = 2;
  param_write(0,0xd,&factory_param,4);
  call_rv = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(call_rv);
  return;
}



/* ===== UNIT END 0041328c_FUN_0041328c ===== */
/* ===== UNIT BEGIN 004134e8_FUN_004134e8 BYTES=490 SHA256=7f2c48be9c468fb24e17b3b5dc959d28c994be3ad03d2fb91fcfe43ad7d7d9c8 ===== */
/* 004134e8 robot_cfg_tab_update_handle (was FUN_004134e8) */
/* event_id: unused; payload: 0x23 robot-config data; update_rv: update result */

void robot_cfg_tab_update_handle(undefined4 event_id,int payload) __asm__("FUN_004134e8");
void robot_cfg_tab_update_handle(undefined4 event_id,int payload)

{
  int update_rv;
  
  RobotCfgTab_SetValid(1);
  update_rv = RobotCfgTab_Update(payload + 0xf);
  if (update_rv == 0) {
    robot_cfg_tab_commit(payload);
    return;
  }
  return;
}



/* ===== UNIT END 004134e8_FUN_004134e8 ===== */
/* ===== UNIT BEGIN 0041360c_FUN_0041360c BYTES=6086 SHA256=96284c31273fa8e47a1cd04b32e29120b557bf806eb076119ca29b50e236a0a1 ===== */
/* 0041360c game_state_update_handle (was FUN_0041360c) */
void game_state_update_handle(undefined4 event_id,int payload) __asm__("FUN_0041360c");
void game_state_update_handle(undefined4 event_id,int payload)

{
  ushort speed_limit_raw;
  uint field_word;
  int call_rv;
  undefined4 float_arg;
  undefined4 threshold_f;
  uint scratch_u32;
  char game_progress;
  int heat_entry_offset;
  int heat_index;
  undefined4 *p_heat_last;
  undefined4 *p_heat_threshold_last;
  undefined1 sendcfg_req_buf [24]; /* sendcfg packet scratch */
  unsigned char __pad16[16]; unsigned char __frame[4626];
#define shoot_heat_be (*( undefined4 * )( __frame + 0 ))
#define shoot_threshold_be (*( undefined4 * )( __frame + 4 ))
#define shoot_speed_be (*( undefined4 * )( __frame + 8 ))
#define speed_limits_raw (*( ushort (*)[6] )( __frame + 12 ))

  speed_limits_raw[0] = *(ushort *)(payload + 0x4d) >> 8 | *(ushort *)(payload + 0x4d) << 8;
  speed_limits_raw[1] = *(ushort *)(payload + 0x4f) >> 8 | *(ushort *)(payload + 0x4f) << 8;
  speed_limits_raw[2] = *(ushort *)(payload + 0x51) >> 8 | *(ushort *)(payload + 0x51) << 8;
  scratch_u32 = (uint)(*(ushort *)(payload + 0x4b) >> 8) | (*(ushort *)(payload + 0x4b) & 0xff) << 8;
  field_word = Power_GetThreshold();
  if (field_word != scratch_u32) {
    Power_SetThreshold((int)(short)scratch_u32);
  }
  game_progress = *(char *)(payload + 0xf);
  if (game_progress == '\x05') {
    call_rv = GameState_GetProgress();
    if (call_rv != 5) {
      PowerResetPowerBuffer();
    }
    game_progress = *(char *)(payload + 0xf);
  }
  if ((game_progress == '\x06') && (call_rv = GameState_GetProgress(), call_rv != 6)) {
    protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
    protocol_sendcfg_attr(sendcfg_req_buf,2,500,1,0);
    protocol_sendcfg_version(sendcfg_req_buf,1);
    protocol_send(sendcfg_req_buf,0x100a,0,0);
  }
  GameState_SetProgress(*(undefined1 *)(payload + 0xf));
  GameState_SetRemainTime(*(ushort *)(payload + 0x10) >> 8 | *(ushort *)(payload + 0x10) << 8);
  field_word = *(uint *)(payload + 0x12);
  GameState_SetUtcTime
            (field_word << 0x18 | field_word >> 0x18 | (field_word & 0xff0000) >> 8 | (field_word & 0xff00) << 8);
  GameState_SetLevel(*(undefined1 *)(payload + 0x1e));
  field_word = *(uint *)(payload + 0x1a);
  GameState_SetMaxHP(field_word << 0x18 | field_word >> 0x18 | (field_word & 0xff0000) >> 8 | (field_word & 0xff00) << 8
                    );
  field_word = *(uint *)(payload + 0x1f);
  GameState_SetServerLightEffect
            (field_word << 0x18 | field_word >> 0x18 | (field_word & 0xff0000) >> 8 | (field_word & 0xff00) << 8);
  heat_entry_offset = 0;
  call_rv = 0;
  do {
    heat_entry_offset = payload + heat_entry_offset;
    float_arg = HOST_ENDIAN_FLOAT(*(undefined4 *)(heat_entry_offset + 0x23));
    GameState_SetShootHeat(call_rv,float_arg);
    float_arg = HOST_ENDIAN_FLOAT(*(undefined4 *)(heat_entry_offset + 0x2f));
    GameState_SetShootHeatThreshold(call_rv,float_arg);
    float_arg = HOST_ENDIAN_FLOAT(*(undefined4 *)(heat_entry_offset + 0x3b));
    heat_index = call_rv + 1;
    GameState_SetShootHeatCD(call_rv,float_arg);
    heat_entry_offset = heat_index * 4;
    call_rv = heat_index;
  } while (heat_index != 3);
  GameState_SetAliveState(*(ushort *)(payload + 0x47) >> 8 | *(ushort *)(payload + 0x47) << 8);
  p_heat_threshold_last = &g_game_shoot_heat_threshold_last;
  p_heat_last = &g_game_shoot_heat_last;
  field_word = 0;
  GameState_SetBaseInvertedShield
            (*(ushort *)(payload + 0x49) >> 8 | *(ushort *)(payload + 0x49) << 8);
  do {
    float_arg = Shooter_GetSpeedThreshold(field_word);
    speed_limit_raw = speed_limits_raw[field_word];
    threshold_f = __floatsisf(speed_limit_raw);
    call_rv = __nesf2(float_arg,threshold_f);
    if (call_rv != 0) {
      float_arg = __floatunsisf(speed_limit_raw);
      Shooter_SetSpeedThreshold(field_word,float_arg);
    }
    threshold_f = *p_heat_last;
    float_arg = GameState_GetShootHeat(field_word);
    call_rv = __nesf2(threshold_f,float_arg);
    if (call_rv == 0) {
      threshold_f = *p_heat_threshold_last;
      float_arg = GameState_GetShootHeatThreshold(field_word);
      call_rv = __nesf2(threshold_f,float_arg);
      if (call_rv != 0) goto LAB_00413990;
    }
    else {
LAB_00413990:
      float_arg = GameState_GetShootHeat(field_word);
      shoot_heat_be = HOST_ENDIAN_FLOAT(float_arg);
      float_arg = GameState_GetShootHeatThreshold(field_word);
      shoot_threshold_be = HOST_ENDIAN_FLOAT(float_arg);
      float_arg = Shooter_GetSpeedThreshold(field_word);
      shoot_speed_be = HOST_ENDIAN_FLOAT(float_arg);
      if ((field_word & 0xff) == 1) {
        float_arg = 1;
        scratch_u32 = 1;
LAB_00413a28:
        protocol_sendcfg_receiver(sendcfg_req_buf,3,float_arg,scratch_u32);
      }
      else if ((field_word & 0xfd) == 0) {
        float_arg = 0;
        scratch_u32 = field_word;
        goto LAB_00413a28;
      }
      protocol_send_v0(sendcfg_req_buf,0x1202,&shoot_heat_be,0xc);
      float_arg = GameState_GetShootHeat(field_word);
      *p_heat_last = float_arg;
      float_arg = GameState_GetShootHeatThreshold(field_word);
      *p_heat_threshold_last = float_arg;
    }
    field_word = field_word + 1;
    p_heat_threshold_last = p_heat_threshold_last + 1;
    p_heat_last = p_heat_last + 1;
    if (field_word == 3) {
      field_word = *(uint *)(payload + 0x16);
      if ((((field_word & 0xff) == 0 && field_word >> 0x18 == 0) && (field_word >> 8 & 0xff00) == 0) &&
          (field_word & 0xff00) == 0) {
        call_rv = GameState_GetCurHP();
        if (call_rv < 1) {
          return;
        }
        enterDeadState();
        field_word = 0;
      }
      else {
        call_rv = GameState_GetCurHP();
        if (call_rv == 0) {
          enterLiveState();
        }
        field_word = *(uint *)(payload + 0x16);
        field_word = field_word << 0x18 | field_word >> 0x18 | field_word >> 8 & 0xff00 | (field_word & 0xff00) << 8;
      }
      GameState_SetCurHP(field_word);
      return;
    }
  } while( true );
}



/* ===== UNIT END 0041360c_FUN_0041360c ===== */
/* ===== UNIT BEGIN 00413c08_FUN_00413c08 BYTES=17243 SHA256=316b6110ea6fc8419ecda952edaf5ee99cbf77d1eb5bf1131172c05266284a26 ===== */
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
            float_word = HOST_ENDIAN_FLOAT(tele_pose_x_raw);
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
            float_word = HOST_ENDIAN_FLOAT(tele_pose_x_raw);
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



/* ===== UNIT END 00413c08_FUN_00413c08 ===== */
/* ===== UNIT BEGIN 00421ce0_FUN_00421ce0 BYTES=167 SHA256=38f4e888f447fef8c9a867b8235e7c89ba1d5ec76287785fba9fc522b56e47b0 ===== */
/* 00421ce0 hp_calc_ignore_rfid_cb (was FUN_00421ce0) */
void hp_calc_ignore_rfid_cb(void) __asm__("FUN_00421ce0");
void hp_calc_ignore_rfid_cb(void)

{
  return;
}



/* ===== UNIT END 00421ce0_FUN_00421ce0 ===== */
/* ===== UNIT BEGIN 00421ce8_FUN_00421ce8 BYTES=888 SHA256=389ebaab8e6e780ad1ba98b79840ebd11da4471e989dfd65413c9bd9d07da277 ===== */
/* 00421ce8 hp_calc_shooter_hurt_cb (was FUN_00421ce8) */
/* event_id: unused; payload: hurt percent; cur_hp/damage: HP arithmetic */

void hp_calc_shooter_hurt_cb(undefined4 event_id,int payload) __asm__("FUN_00421ce8");
void hp_calc_shooter_hurt_cb(undefined4 event_id,int payload)

{
  int cur_hp;
  undefined4 scaled_damage;
  int damage;
  undefined4 hurt_fraction;
  
  cur_hp = GameState_GetCurHP();
  if (cur_hp < 1) {
    return;
  }
  hurt_fraction = *(undefined4 *)(payload + 4);
  scaled_damage = GameState_GetMaxHP();
  scaled_damage = __floatsisf(scaled_damage);
  scaled_damage = __mulsf3(hurt_fraction,scaled_damage);
  scaled_damage = __divsf3(scaled_damage,k_common_percent_scale_100);
  scaled_damage = __addsf3(scaled_damage,k_common_round_half_f);
  damage = __fixsfsi(scaled_damage);
  GameState_SetCurHP(cur_hp - damage & ~(cur_hp - damage) >> 0x1f);
  return;
}



/* ===== UNIT END 00421ce8_FUN_00421ce8 ===== */
/* ===== UNIT BEGIN 00421d90_FUN_00421d90 BYTES=878 SHA256=a3ea1b772afd1948db0202bdd9d83cab1edf3819a637fb15bd1c75c25bff795a ===== */
/* 00421d90 hp_calc_power_hurt_cb (was FUN_00421d90) */
/* event_id: unused; payload: hurt percent; cur_hp/damage: HP arithmetic */

void hp_calc_power_hurt_cb(undefined4 event_id,undefined4 *payload) __asm__("FUN_00421d90");
void hp_calc_power_hurt_cb(undefined4 event_id,undefined4 *payload)

{
  int cur_hp;
  undefined4 scaled_damage;
  int damage;
  undefined4 hurt_fraction;
  
  cur_hp = GameState_GetCurHP();
  hurt_fraction = *payload;
  if (cur_hp < 1) {
    return;
  }
  scaled_damage = GameState_GetMaxHP();
  scaled_damage = __floatsisf(scaled_damage);
  hurt_fraction = __mulsf3(hurt_fraction,scaled_damage);
  hurt_fraction = __divsf3(hurt_fraction,k_common_percent_scale_100);
  hurt_fraction = __addsf3(hurt_fraction,k_common_round_half_f);
  damage = __fixsfsi(hurt_fraction);
  GameState_SetCurHP(cur_hp - damage & ~(cur_hp - damage) >> 0x1f);
  return;
}



/* ===== UNIT END 00421d90_FUN_00421d90 ===== */
/* ===== UNIT BEGIN 00421e38_FUN_00421e38 BYTES=1244 SHA256=38c73ee9b77928112135eca9ce4e874a4059f8410b9df6d011703e35b912cf9b ===== */
/* 00421e38 hp_calc_apply_damage_cb (was FUN_00421e38) */
/* event_id: unused; payload: armor hit; health_cfg: per-armor damage table */

void hp_calc_apply_damage_cb(undefined4 event_id,int payload) __asm__("FUN_00421e38");
void hp_calc_apply_damage_cb(undefined4 event_id,int payload)

{
  int cur_hp;
  int health_cfg;
  uint damage_low;
  uint damage_high;
  byte armor_type;
  
  cur_hp = GameState_GetCurHP();
  if (cur_hp < 1) {
    return;
  }
  armor_type = *(byte *)(payload + 0x17) & 3;
  if (armor_type == 2) {
    health_cfg = RobotCfgTab_GetHealthCalc();
    damage_low = (uint)*(byte *)(health_cfg + 7);
    damage_high = (uint)*(byte *)(health_cfg + 6) << 8;
  }
  else if (armor_type == 3) {
    health_cfg = RobotCfgTab_GetHealthCalc();
    damage_low = (uint)*(byte *)(health_cfg + 9);
    damage_high = (uint)*(byte *)(health_cfg + 8) << 8;
  }
  else {
    damage_low = 0;
    if (armor_type != 1) goto LAB_00421ec8;
    health_cfg = RobotCfgTab_GetHealthCalc();
    damage_low = (uint)*(byte *)(health_cfg + 5);
    damage_high = (uint)*(byte *)(health_cfg + 4) << 8;
  }
  damage_low = damage_low | damage_high;
LAB_00421ec8:
  GameState_SetCurHP(cur_hp - damage_low & (int)~(cur_hp - damage_low) >> 0x1f);
  return;
}



/* ===== UNIT END 00421e38_FUN_00421e38 ===== */
/* ===== UNIT BEGIN 00421f00_FUN_00421f00 BYTES=3069 SHA256=7115711d3bc7e2bca37ef2c337322c79a92438bdaf9380fe2ad9b60001682a10 ===== */
/* 00421f00 hp_calc_thread_main (was FUN_00421f00) */
/* file-local HP-thread constants */
#define k_hp_dead_grace_ms 2000 /* delay before a mode-3 robot is forced dead */
#define k_hp_thread_sleep_ms 0x14 /* HP thread loop period (20 ms) */

void hp_calc_thread_main(void) __asm__("FUN_00421f00");
void hp_calc_thread_main(void)

{
  int tmp_int;
  int last_work_mode;
  int last_hp;
  int dead_enter_ms;
  
  event_subscriber_init(&g_hp_calc_event_subscriber,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x1600,0x19,1,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x1000,0x1a,6,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x20000001,4,2,0);
  event_subscribe(&g_hp_calc_event_subscriber,0x20000002,8,2,0);
  event_unsubscribe(&g_hp_calc_event_subscriber,0x1600);
  event_unsubscribe(&g_hp_calc_event_subscriber,0x1000);
  last_hp = 0;
  event_unsubscribe(&g_hp_calc_event_subscriber,0x20000001);
  dead_enter_ms = 0;
  last_work_mode = 0;
  event_unsubscribe(&g_hp_calc_event_subscriber,0x20000002);
  do {
    tmp_int = RobotState_GetWorkMode();
    if (last_work_mode == tmp_int) {
      if (last_work_mode == 3) {
LAB_004220ec:
        tmp_int = get_systemtime_ms(1);
        if (k_hp_dead_grace_ms < (uint)(tmp_int - dead_enter_ms)) {
          tmp_int = GameState_GetCurHP();
          if (0 < tmp_int) {
            enterDeadState();
            GameState_SetCurHP(0);
            power_mgr_config(0,1);
            power_mgr_config(1,1);
            power_mgr_config(2,1);
          }
        }
      }
    }
    else {
      last_work_mode = tmp_int;
      if (tmp_int == 1) {
        event_subscriber_init(&g_hp_calc_event_subscriber,0);
        event_subscribe(&g_hp_calc_event_subscriber,0x1600,0x19,0,hp_calc_ignore_rfid_cb);
        event_subscribe(&g_hp_calc_event_subscriber,0x1000,0x1a,0,hp_calc_apply_damage_cb);
        event_subscribe(&g_hp_calc_event_subscriber,0x20000001,4,0,hp_calc_power_hurt_cb);
        event_subscribe(&g_hp_calc_event_subscriber,0x20000002,8,0,hp_calc_shooter_hurt_cb);
        enterLiveState();
      }
      else {
        event_unsubscribe(&g_hp_calc_event_subscriber,0x1600);
        event_unsubscribe(&g_hp_calc_event_subscriber,0x1000);
        event_unsubscribe(&g_hp_calc_event_subscriber,0x20000001);
        event_unsubscribe(&g_hp_calc_event_subscriber,0x20000002);
        if (tmp_int == 3) {
          dead_enter_ms = get_systemtime_ms(1);
          last_work_mode = 3;
          goto LAB_004220ec;
        }
      }
    }
    event_msg_process(&g_hp_calc_event_subscriber);
    tmp_int = GameState_GetCurHP();
    if (tmp_int == 0) {
      if (((last_hp != 0) && (last_hp = RobotState_GetWorkMode(), last_hp != 0)) &&
         (last_hp = RobotCfgTab_GetValid(), last_hp == 0)) {
        enterDeadState();
      }
    }
    else if (((last_hp == 0) && (last_hp = RobotState_GetWorkMode(), last_hp != 0)) &&
            (last_hp = RobotCfgTab_GetValid(), last_hp == 0)) {
      enterLiveState();
    }
    last_hp = GameState_GetCurHP();
    sleepms(k_hp_thread_sleep_ms);
  } while( true );
}



/* ===== UNIT END 00421f00_FUN_00421f00 ===== */
/* ===== UNIT BEGIN 0042c440_FUN_0042c440 BYTES=1028 SHA256=c914c4168ba657a9ac862651628706978b46f0a8a53785c0fac0bbf4fa9b0e35 ===== */
/* 0042c440 robot_cfg_type_to_param_id (was FUN_0042c440) */
undefined4 robot_cfg_type_to_param_id(uint robot_type) __asm__("FUN_0042c440");
undefined4 robot_cfg_type_to_param_id(uint robot_type)

{
  /* wave 2: robot_type is mapped to type_id which yields the persisted param_id. */
  undefined4 param_id;
  uint type_id;
  
  param_id = 5;
  if (robot_type != 5) {
    if (robot_type < 6) {
      if (robot_type == 2) {
        return 3;
      }
      type_id = 1;
      if (robot_type < 3) {
        param_id = 2;
      }
      else {
        if (robot_type == 3) {
          return 4;
        }
        param_id = 6;
        type_id = 4;
      }
    }
    else {
      if (robot_type == 0x42) {
        return 9;
      }
      type_id = 0x41;
      if (robot_type < 0x43) {
        param_id = 8;
      }
      else {
        if (robot_type == 0x43) {
          return 10;
        }
        param_id = 7;
        type_id = 0x80;
      }
    }
    if (robot_type != type_id) {
      return 0;
    }
  }
  return param_id;
}



/* ===== UNIT END 0042c440_FUN_0042c440 ===== */
/* ===== UNIT BEGIN 0042c4dc_FUN_0042c4dc BYTES=1481 SHA256=07269bdaa6884673a368a19998bc7f28944df53de79e3769edd6cb9043b5cc2c ===== */
/* 0042c4dc robot_cfg_update_vital_mask (was FUN_0042c4dc) */
void robot_cfg_update_vital_mask(void) __asm__("FUN_0042c4dc");
void robot_cfg_update_vital_mask(void)

{
  g_robot_cfg_vital_mask_hi = -(uint)((workCfgTab[5] & 3) != 0) & 0x7fe;
  if ((workCfgTab[5] & 0x10) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x2800;
  }
  if ((workCfgTab[5] & 0x20) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x1000;
  }
  if ((workCfgTab[5] & 0x80) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x4000;
  }
  if ((workCfgTab[5] & 0x40) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x8000;
  }
  if ((workCfgTab[5] & 8) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x20000;
  }
  if ((workCfgTab[5] & 4) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 1;
  }
  if ((workCfgTab[6] & 1) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x10000;
  }
  if ((workCfgTab[6] & 4) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x40000;
  }
  if ((workCfgTab[6] & 0x40) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x3f80000;
  }
  if ((workCfgTab[7] & 4) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x1c000000;
  }
  if ((workCfgTab[7] & 0x20) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0xe0000000;
  }
  g_robot_cfg_vital_mask_lo = 0;
  return;
}



/* ===== UNIT END 0042c4dc_FUN_0042c4dc ===== */
/* ===== UNIT BEGIN 0042c5c0_FUN_0042c5c0 BYTES=1967 SHA256=b88e590ce592429378ef3f17caf7ce9c9ae91d538305eeb3907105035c809252 ===== */
/* 0042c5c0 robot_cfg_load_default (was FUN_0042c5c0) */
#define k_work_cfg_len 0x145
void robot_cfg_load_default(uint robot_type) __asm__("FUN_0042c5c0");
void robot_cfg_load_default(uint robot_type)

{
  /* wave 2: robot_type selects the default template copied by cfg_dst; entry_idx walks shooter entries. */
  void *cfg_dst;
  undefined4 endian_tmp;
  undefined *__src;
  int entry_idx;
  int next_idx;
  
  if (robot_type == 5) {
    __src = &k_workcfg_default_type_5;
  }
  else if (robot_type < 6) {
    if (robot_type == 2) {
      __src = &k_workcfg_default_type_2;
    }
    else if (robot_type < 3) {
      if (robot_type != 1) {
        return;
      }
      __src = &k_workcfg_default_type_1;
    }
    else if (robot_type == 3) {
      __src = &k_workcfg_default_type_3;
    }
    else {
      if (robot_type != 4) {
        return;
      }
      __src = &k_workcfg_default_type_4;
    }
  }
  else if (robot_type == 0x42) {
    __src = &k_workcfg_default_type_0x42;
  }
  else if (robot_type < 0x43) {
    if (robot_type != 0x41) {
      return;
    }
    __src = &k_workcfg_default_type_0x41;
  }
  else if (robot_type == 0x43) {
    __src = &k_workcfg_default_type_0x43;
  }
  else {
    if (robot_type != 0x80) {
      return;
    }
    __src = &k_workcfg_default_type_0x80;
  }
  cfg_dst = memcpy(workCfgTab,__src,k_work_cfg_len);
  entry_idx = 0;
  do {
    next_idx = entry_idx + 1;
    endian_tmp = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcb));
    *(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcb) = endian_tmp;
    endian_tmp = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcf));
    *(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcf) = endian_tmp;
    endian_tmp = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xd3));
    *(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xd3) = endian_tmp;
    entry_idx = next_idx;
  } while (next_idx != 10);
  return;
}



/* ===== UNIT END 0042c5c0_FUN_0042c5c0 ===== */
/* ===== UNIT BEGIN 0042c744_RobotCfgTab_Load BYTES=590 SHA256=9c9fe7ecec58efc84d16ab4239717763cbf2943a58779722d3f3cfa25410b7f7 ===== */
/* 0042c744 RobotCfgTab_Load */
#define k_work_cfg_len 0x145

void RobotCfgTab_Load(undefined1 robot_type)

{
  /* wave 2: param_id comes from robot_type; read_len checks the stored config size. */
  undefined4 param_id;
  int read_len;
  
  param_id = robot_cfg_type_to_param_id(robot_type);
  read_len = param_read(0,param_id,workCfgTab);
  if ((read_len != k_work_cfg_len) || (read_len = verify_crc16(workCfgTab,k_work_cfg_len), read_len == 0)) {
    robot_cfg_load_default(robot_type);
    puts("@@ kamin RobotCfgTab_LoadDefault.\r");
  }
  robot_cfg_update_vital_mask();
  return;
}



/* ===== UNIT END 0042c744_RobotCfgTab_Load ===== */
/* ===== UNIT BEGIN 0042c7b8_RobotCfgTab_Save BYTES=1001 SHA256=af711796a4597f1c262e5ca708aaf138764fdd9a8c6687d021e457492cd18524 ===== */
/* 0042c7b8 RobotCfgTab_Save */
#define k_work_cfg_len 0x145

int RobotCfgTab_Save(undefined1 robot_type,void *cfg_data)

{
  /* wave 2: cfg_data is saved under param_id; save_ret is returned to the caller. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined4 param_id;
  int cmp_ret;
  int save_ret;
  char *__s;
  undefined1 readback_buf [332];
  
  if (cfg_data == (void *)0x0) {
    save_ret = -1;
  }
  else {
    memset(readback_buf,0,k_work_cfg_len);
    append_crc16(cfg_data,k_work_cfg_len);
    param_id = robot_cfg_type_to_param_id(robot_type);
    param_read(0,param_id,readback_buf);
    cmp_ret = memcmp(readback_buf,cfg_data,k_work_cfg_len);
    save_ret = 0;
    if (cmp_ret != 0) {
      save_ret = param_write(0,param_id,cfg_data,k_work_cfg_len);
      if (save_ret < 0) {
        __s = "@@ kamin RobotCfgTab_Save fail.\r";
      }
      else {
        __s = "@@ kamin RobotCfgTab_Save success.\r";
      }
      puts(__s);
    }
  }
  return save_ret;
}



/* ===== UNIT END 0042c7b8_RobotCfgTab_Save ===== */
/* ===== UNIT BEGIN 0042c878_RobotCfgTab_SaveLocal BYTES=386 SHA256=dfeeef74942ad4890011157f472da7ae4959599c0fcdbebb89166b18d6471eb7 ===== */
/* 0042c878 RobotCfgTab_SaveLocal */
#define k_work_cfg_len 0x145

void RobotCfgTab_SaveLocal(void)

{
  /* wave 2: param_id is derived from the robot type. */
  undefined4 param_id;
  
  append_crc16(workCfgTab,k_work_cfg_len);
  param_id = sysparam_get_robottype();
  param_id = robot_cfg_type_to_param_id(param_id);
  param_write(0,param_id,workCfgTab,k_work_cfg_len);
  return;
}



/* ===== UNIT END 0042c878_RobotCfgTab_SaveLocal ===== */
/* ===== UNIT BEGIN 0042c8c4_RobotCfgTab_Update BYTES=3631 SHA256=b4f3f370b65151f3456339bfd4bef9365071ba86ed7969320f7eea9765a715c7 ===== */
/* 0042c8c4 RobotCfgTab_Update */
#define k_work_cfg_magic 0x783a084f

undefined4 RobotCfgTab_Update(void *cfg_pkt)

{
  /* wave 2: cfg_pkt is validated (magic 0x783a084f) and byte-swapped into workCfgTab. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 swap_tmp_a;
  undefined1 swap_tmp_b;
  ushort u16_tmp_a;
  ushort u16_tmp_b;
  undefined4 float_bits;
  int entry_idx;
  int next_idx;
  ushort *p_heat_entry;
  unsigned char __pad16[16]; unsigned char __frame[65296];
#define cfg_magic_word (*( uint * )( __frame + 0 ))
#define cfg_body (*( char (*)[8] )( __frame + 4 ))
#define cfg_u16_08 (*( ushort * )( __frame + 12 ))
#define cfg_u16_0a (*( ushort * )( __frame + 14 ))
#define cfg_u16_0c (*( ushort * )( __frame + 16 ))
#define cfg_u16_0e (*( ushort * )( __frame + 18 ))
#define cfg_u16_10 (*( ushort * )( __frame + 20 ))
#define cfg_u16_12 (*( ushort * )( __frame + 22 ))
#define cfg_u16_14 (*( ushort * )( __frame + 24 ))
#define cfg_u16_16 (*( ushort * )( __frame + 26 ))
#define cfg_u16_18 (*( ushort * )( __frame + 28 ))
#define cfg_heat_tab (*( ushort (*)[25] )( __frame + 46 ))
#define cfg_module_tab (*( undefined1 (*)[57] )( __frame + 96 ))
#define cfg_tail_tab (*( undefined1 (*)[3] )( __frame + 153 ))

  ushort cfg_misc_tab [90];
  
  if (cfg_pkt != (void *)0x0) {
    memcpy(&cfg_magic_word,cfg_pkt,0x147);
    if (((cfg_magic_word << 0x18 | cfg_magic_word >> 0x18 | cfg_magic_word >> 8 & 0xff00 |
         (cfg_magic_word & 0xff00) << 8) == k_work_cfg_magic) && (cfg_body[0] == '\x02')) {
      cfg_u16_08 = cfg_u16_08 >> 8 | cfg_u16_08 << 8;
      cfg_u16_0a = cfg_u16_0a >> 8 | cfg_u16_0a << 8;
      cfg_u16_0c = cfg_u16_0c >> 8 | cfg_u16_0c << 8;
      cfg_u16_0e = cfg_u16_0e >> 8 | cfg_u16_0e << 8;
      cfg_u16_10 = cfg_u16_10 >> 8 | cfg_u16_10 << 8;
      cfg_u16_12 = cfg_u16_12 >> 8 | cfg_u16_12 << 8;
      cfg_u16_14 = cfg_u16_14 >> 8 | cfg_u16_14 << 8;
      cfg_u16_16 = cfg_u16_16 >> 8 | cfg_u16_16 << 8;
      cfg_u16_18 = cfg_u16_18 >> 8 | cfg_u16_18 << 8;
      entry_idx = 0;
      p_heat_entry = cfg_heat_tab;
      do {
        float_bits = HOST_ENDIAN_FLOAT(*(undefined4 *)(cfg_heat_tab + entry_idx * 9 + -2));
        next_idx = entry_idx * 0x13;
        *(undefined4 *)(cfg_heat_tab + entry_idx * 9 + -2) = float_bits;
        *p_heat_entry = *p_heat_entry >> 8 | *p_heat_entry << 8;
        swap_tmp_a = cfg_module_tab[next_idx + 1];
        cfg_module_tab[next_idx + 1] = cfg_module_tab[next_idx];
        swap_tmp_b = cfg_module_tab[next_idx + 2];
        cfg_module_tab[next_idx] = swap_tmp_a;
        cfg_module_tab[next_idx + 2] = cfg_module_tab[next_idx + 3];
        cfg_module_tab[next_idx + 3] = swap_tmp_b;
        swap_tmp_a = cfg_module_tab[next_idx + 0x12];
        cfg_module_tab[next_idx + 0x12] = cfg_module_tab[next_idx + 0x11];
        cfg_module_tab[next_idx + 0x11] = swap_tmp_a;
        next_idx = entry_idx + 1;
        float_bits = HOST_ENDIAN_FLOAT(*(undefined4 *)(cfg_tail_tab + entry_idx * 0x12));
        *(undefined4 *)(cfg_tail_tab + entry_idx * 0x12) = float_bits;
        u16_tmp_a = cfg_misc_tab[entry_idx * 9];
        u16_tmp_b = cfg_misc_tab[entry_idx * 9 + 1];
        cfg_misc_tab[entry_idx * 9] = u16_tmp_a & 0xff00 | u16_tmp_b >> 8;
        cfg_misc_tab[entry_idx * 9 + 1] = u16_tmp_b & 0xff | u16_tmp_a << 8;
        entry_idx = next_idx;
        p_heat_entry = p_heat_entry + 9;
      } while (next_idx != 3);
      memcpy(workCfgTab,cfg_body,0x145);
      robot_cfg_update_vital_mask();
      memcpy(cfg_pkt,&cfg_magic_word,0x149);
      return 0;
    }
    g_robot_cfg_valid = 0;
  }
  return 0xffffffff;
}



/* ===== UNIT END 0042c8c4_RobotCfgTab_Update ===== */
/* ===== UNIT BEGIN 0042cc18_RobotCfgTab_GetValid BYTES=112 SHA256=beca4240a26281eb35fe81defef09da56e22a9d0373c9d2d830407c12a6556ba ===== */
/* 0042cc18 RobotCfgTab_GetValid */

bool RobotCfgTab_GetValid(void)

{
  return g_robot_cfg_valid != '\0';
}



/* ===== UNIT END 0042cc18_RobotCfgTab_GetValid ===== */
/* ===== UNIT BEGIN 0042cc28_RobotCfgTab_SetValid BYTES=196 SHA256=c2b7740e1c270e69396b16f5b39683392581ba66d9114216b1c9436cb76b3f0b ===== */
/* 0042cc28 RobotCfgTab_SetValid */

void RobotCfgTab_SetValid(undefined1 valid_flag)

{
  /* wave 2: valid_flag is stored in g_robot_cfg_valid. */
  g_robot_cfg_valid = valid_flag;
  return;
}



/* ===== UNIT END 0042cc28_RobotCfgTab_SetValid ===== */
/* ===== UNIT BEGIN 0042cc34_RobotCfgTab_GetColor BYTES=106 SHA256=69ce9a3ffbd572afb8b5bc9557da6778beefe81298fa78344f0b4515adcb69c7 ===== */
/* 0042cc34 RobotCfgTab_GetColor */

undefined1 RobotCfgTab_GetColor(void)

{
  return workCfgTab[1];
}



/* ===== UNIT END 0042cc34_RobotCfgTab_GetColor ===== */
/* ===== UNIT BEGIN 0042cc44_RobotCfgTab_GetModuleNum BYTES=110 SHA256=60ccbf98824152078b83a58f144b790b1f388c948c0f6a06b6cbc9f8eb1c246f ===== */
/* 0042cc44 RobotCfgTab_GetModuleNum */

undefined4 RobotCfgTab_GetModuleNum(void)

{
  return 0x1897d22;
}



/* ===== UNIT END 0042cc44_RobotCfgTab_GetModuleNum ===== */
/* ===== UNIT BEGIN 0042cc50_RobotCfgTab_GetPowerLimit BYTES=112 SHA256=3badd2ed30e2fd5bf1bba9ed174cf714d86325b623621891329f6d2f74e62400 ===== */
/* 0042cc50 RobotCfgTab_GetPowerLimit */

undefined4 RobotCfgTab_GetPowerLimit(void)

{
  return 0x1897d32;
}



/* ===== UNIT END 0042cc50_RobotCfgTab_GetPowerLimit ===== */
/* ===== UNIT BEGIN 0042cc5c_RobotCfgTab_GetHeatLimit BYTES=211 SHA256=8d6d31aa9227ba4611ec524d9bd9a85267bc175e5cd146fd304ddb52ed555aa9 ===== */
/* 0042cc5c RobotCfgTab_GetHeatLimit */

int RobotCfgTab_GetHeatLimit(uint shooter_idx)

{
  /* wave 2: shooter_idx selects the shooter heat limit entry. */
  return (shooter_idx & 0xff) * 0x13 + 0x1897d7c;
}



/* ===== UNIT END 0042cc5c_RobotCfgTab_GetHeatLimit ===== */
/* ===== UNIT BEGIN 0042cc80_RobotCfgTab_GetSpeedLimit BYTES=214 SHA256=22a6eb42601ae12ed3410fa6df50ef7e6c5435f156aadf8bb63d3d7cd2b93c48 ===== */
/* 0042cc80 RobotCfgTab_GetSpeedLimit */

int RobotCfgTab_GetSpeedLimit(uint shooter_idx)

{
  /* wave 2: shooter_idx selects the shooter speed limit entry. */
  return (shooter_idx & 0xff) * 0x12 + 0x1897d46;
}



/* ===== UNIT END 0042cc80_RobotCfgTab_GetSpeedLimit ===== */
/* ===== UNIT BEGIN 0042cca4_RobotCfgTab_GetFreqLimit BYTES=216 SHA256=5d3fa9b023b8475d02b70f7ed00079ed9b95c221781fadb64cbcf26a86f18ae9 ===== */
/* 0042cca4 RobotCfgTab_GetFreqLimit */

int RobotCfgTab_GetFreqLimit(uint shooter_idx)

{
  /* wave 2: shooter_idx selects the shooter frequency limit entry. */
  return (shooter_idx & 0xff) * 0x12 + 0x1897db5;
}



/* ===== UNIT END 0042cca4_RobotCfgTab_GetFreqLimit ===== */
/* ===== UNIT BEGIN 0042ccc8_RobotCfgTab_GetHealthCalc BYTES=112 SHA256=3743175a754a582f38cef45f1b940f42d4f8b3f344e94fa115e1859416640996 ===== */
/* 0042ccc8 RobotCfgTab_GetHealthCalc */

undefined4 RobotCfgTab_GetHealthCalc(void)

{
  return 0x1897d28;
}



/* ===== UNIT END 0042ccc8_RobotCfgTab_GetHealthCalc ===== */
/* ===== UNIT BEGIN 0042ccd4_RobotCfgTab_GetArmorCfg BYTES=108 SHA256=47f27fca9d5a5d54470ea04459035640b6a67e3945126b0d83886c5ff87582ea ===== */
/* 0042ccd4 RobotCfgTab_GetArmorCfg */

undefined4 RobotCfgTab_GetArmorCfg(void)

{
  return 0x1897deb;
}



/* ===== UNIT END 0042ccd4_RobotCfgTab_GetArmorCfg ===== */
/* ===== UNIT BEGIN 0042cce0_RobotCfgTab_GetVitalModuleMask BYTES=174 SHA256=90123ff35520e00d6ad7857ccfa60766ebc001aac9e4302789ad0c01b019fbe1 ===== */
/* 0042cce0 RobotCfgTab_GetVitalModuleMask */

undefined8 RobotCfgTab_GetVitalModuleMask(void)

{
  return CONCAT44(g_robot_cfg_vital_mask_hi,g_robot_cfg_vital_mask_lo);
}



/* ===== UNIT END 0042cce0_RobotCfgTab_GetVitalModuleMask ===== */
/* ===== UNIT BEGIN 0042ccf4_RobotCfgTab_Print BYTES=80 SHA256=a2655fae13ad08f1a84a27ff2068bb5b03a61cc3cae6f0eddfc338728e88713d ===== */
/* 0042ccf4 RobotCfgTab_Print */

void RobotCfgTab_Print(void)

{
  return;
}



/* ===== UNIT END 0042ccf4_RobotCfgTab_Print ===== */
/* ===== UNIT BEGIN 0042cd00_RobotState_ModuleOfflineCntGet BYTES=244 SHA256=1548ad604373007d916afb621aafb911f8ce0c662946abc02b241389c5f1d669 ===== */
/* 0042cd00 RobotState_ModuleOfflineCntGet */

undefined2 RobotState_ModuleOfflineCntGet(uint module_idx)

{
  /* wave 2: module_idx indexes the offline counter table. */
  return (&g_robot_state_module_offline_cnt_tab)[module_idx & 0xff];
}



/* ===== UNIT END 0042cd00_RobotState_ModuleOfflineCntGet ===== */
/* ===== UNIT BEGIN 0042cd20_RobotState_ModuleIsOnLine BYTES=311 SHA256=6655f70116666061a6591358f218ccf745560b03724e1792c9ea89d57a8c19e8 ===== */
/* 0042cd20 RobotState_ModuleIsOnLine */

uint RobotState_ModuleIsOnLine(undefined1 module_idx)

{
  /* wave 2: module_idx is tested in the 64-bit online mask. */
  uint online_bit;
  
  __lshrdi3(g_robot_state_module_online_mask_hi,g_robot_state_module_online_mask_lo,module_idx);
  return online_bit & 1;
}



/* ===== UNIT END 0042cd20_RobotState_ModuleIsOnLine ===== */
/* ===== UNIT BEGIN 0042cd50_RobotState_ModuleCntSet BYTES=275 SHA256=301e63b32fb6bf58bb4b17cb452a4debb54f4dd0ea997c0e7f483aa872093c18 ===== */
/* 0042cd50 RobotState_ModuleCntSet */

void RobotState_ModuleCntSet(uint module_idx,undefined2 offline_cnt)

{
  /* wave 2: module_idx/offline_cnt update the offline counter table. */
  (&g_robot_state_module_offline_cnt_tab)[module_idx & 0xff] = offline_cnt;
  return;
}



/* ===== UNIT END 0042cd50_RobotState_ModuleCntSet ===== */
/* ===== UNIT BEGIN 0042cd6c_RobotState_ModuleOnlineAdd BYTES=552 SHA256=371307725141c2ac345ced75a7f3b26f61dec041892aea11200115ee720466b5 ===== */
/* 0042cd6c RobotState_ModuleOnlineAdd */

void RobotState_ModuleOnlineAdd(undefined1 module_idx)

{
  /* wave 2: shifted_mask = 1 << module_idx sets the online bit. */
  undefined8 shifted_mask;
  
  shifted_mask = __ashldi3(0,1,module_idx);
  g_robot_state_module_online_mask_hi = g_robot_state_module_online_mask_hi | (uint)((ulonglong)shifted_mask >> 0x20);
  g_robot_state_module_online_mask_lo = g_robot_state_module_online_mask_lo | (uint)shifted_mask;
  g_robot_state_module_online_cnt = g_robot_state_module_online_cnt + '\x01';
  return;
}



/* ===== UNIT END 0042cd6c_RobotState_ModuleOnlineAdd ===== */
/* ===== UNIT BEGIN 0042cdc8_RobotState_ModuleOnlineDec BYTES=552 SHA256=6477801dcd8aaa126c70049412b3f67722042af18cfbeb195b5372a07302ef59 ===== */
/* 0042cdc8 RobotState_ModuleOnlineDec */

void RobotState_ModuleOnlineDec(undefined1 module_idx)

{
  /* wave 2: shifted_mask = 1 << module_idx clears the online bit. */
  undefined8 shifted_mask;
  
  shifted_mask = __ashldi3(0,1,module_idx);
  g_robot_state_module_online_mask_hi = g_robot_state_module_online_mask_hi & ~(uint)((ulonglong)shifted_mask >> 0x20);
  g_robot_state_module_online_mask_lo = g_robot_state_module_online_mask_lo & ~(uint)shifted_mask;
  g_robot_state_module_online_cnt = g_robot_state_module_online_cnt + -1;
  return;
}



/* ===== UNIT END 0042cdc8_RobotState_ModuleOnlineDec ===== */
/* ===== UNIT BEGIN 0042ce28_RobotState_ModuleOfflineCntDec BYTES=741 SHA256=0f84095fd51e5e597fa0e39ee795f56ff482a47acf3aa7d7547d8c59b262299a ===== */
/* 0042ce28 RobotState_ModuleOfflineCntDec */

void RobotState_ModuleOfflineCntDec(code *offline_cb)

{
  /* wave 2: offline_cb is invoked when a counter drops to zero; p_cnt_entry scans the table. */
  ushort cnt;
  int module_idx;
  ushort *p_cnt_entry;
  
  p_cnt_entry = &g_robot_state_module_offline_cnt_tab;
  module_idx = 0;
  do {
    cnt = *p_cnt_entry;
    if (cnt < 2) {
      if (cnt != 0) {
        *p_cnt_entry = 0;
        RobotState_ModuleOnlineDec(module_idx);
        if (offline_cb != (code *)0x0) {
          (*offline_cb)(module_idx);
        }
      }
    }
    else {
      *p_cnt_entry = cnt - 1;
    }
    module_idx = module_idx + 1;
    p_cnt_entry = p_cnt_entry + 1;
  } while (module_idx != 0x21);
  return;
}



/* ===== UNIT END 0042ce28_RobotState_ModuleOfflineCntDec ===== */
/* ===== UNIT BEGIN 0042cec0_RobotState_ModuleStateUpdate BYTES=258 SHA256=b6795afcdda63c26aeaaf1f827f547b0cabdecb62db50823a20e8925e34eb10a ===== */
/* 0042cec0 RobotState_ModuleStateUpdate */

void RobotState_ModuleStateUpdate(uint module_idx,undefined1 state)

{
  /* wave 2: module_idx/state update the module state table. */
  (&g_robot_state_module_state_tab)[module_idx & 0xff] = state;
  return;
}



/* ===== UNIT END 0042cec0_RobotState_ModuleStateUpdate ===== */
/* ===== UNIT BEGIN 0042ced8_RobotState_ModuleStateGet BYTES=225 SHA256=bac435f2404a8a32b3dcf83d02de747a4e7b670fac0e98316a7ac3d02553b633 ===== */
/* 0042ced8 RobotState_ModuleStateGet */

undefined1 RobotState_ModuleStateGet(uint module_idx)

{
  /* wave 2: module_idx indexes the module state table. */
  return (&g_robot_state_module_state_tab)[module_idx & 0xff];
}



/* ===== UNIT END 0042ced8_RobotState_ModuleStateGet ===== */
/* ===== UNIT BEGIN 0042cef4_RobotState_ModuleInUseUpdate BYTES=5724 SHA256=78e717fb39675354770c5b66d311e2e13cefad76a88b8116c4c72f28692cf534 ===== */
/* 0042cef4 RobotState_ModuleInUseUpdate */

void RobotState_ModuleInUseUpdate(byte *cfg_bytes)

{
  /* wave 2: The config bytes pack module counts in nibble/bit fields; counts are clamped and summed, then expanded into the 64-bit in-use mask. */
  byte cfg_byte1;
  byte cfg_byte5;
  byte cfg_byte2;
  bool loop_cond;
  byte bits6_or_idx;
  byte cnt_pair_b2;
  byte cnt_b1_nibble_min1;
  uint shift_idx;
  char cnt_sum_char;
  uint cnt_sum_or_mask_lo;
  uint mask_hi;
  uint mask_lo;
  byte cnt_b1_nibble;
  uint cnt_b2_bits6;
  char cnt_b2_bits4_min1;
  uint cnt_b2_bits4;
  char cnt_b2_bits2_min1;
  uint cnt_b2_bits2;
  char cnt_b1_bits4_min1;
  uint cnt_b1_bits4;
  uint cnt_b5_bits3;
  uint cnt_b4_bits3;
  byte has_b4_bit1;
  undefined8 shift_result;
  
  cfg_byte1 = cfg_bytes[1];
  cnt_sum_or_mask_lo = (uint)(*cfg_bytes >> 4) + (*cfg_bytes & 0xf);
  cnt_sum_char = (char)cnt_sum_or_mask_lo;
  cfg_byte5 = cfg_bytes[5];
  cnt_pair_b2 = (cfg_bytes[2] & 3) + (cfg_byte1 >> 6);
  has_b4_bit1 = cfg_bytes[4] >> 1 & 1;
  cfg_byte2 = cfg_bytes[2];
  cnt_b4_bits3 = cfg_bytes[4] >> 3 & 7;
  cnt_b1_nibble = cfg_bytes[1] & 0xf;
  cnt_b5_bits3 = cfg_bytes[5] >> 3 & 3;
  cnt_b1_bits4 = cfg_byte1 >> 4 & 3;
  cnt_b1_bits4_min1 = (char)cnt_b1_bits4;
  cnt_b2_bits2 = cfg_byte2 >> 2 & 3;
  cnt_b2_bits2_min1 = (char)cnt_b2_bits2;
  cnt_b2_bits4 = cfg_byte2 >> 4 & 3;
  cnt_b2_bits4_min1 = (char)cnt_b2_bits4;
  bits6_or_idx = cfg_byte2 >> 6;
  cnt_b2_bits6 = (uint)bits6_or_idx;
  cnt_b1_nibble_min1 = cnt_b1_nibble;
  if ((cfg_bytes[1] & 0xf) != 0) {
    cnt_b1_nibble_min1 = 1;
  }
  if ((cfg_byte1 >> 4 & 3) != 0) {
    cnt_b1_bits4_min1 = '\x01';
  }
  if ((cfg_byte2 >> 2 & 3) != 0) {
    cnt_b2_bits2_min1 = '\x01';
  }
  if ((cfg_byte2 >> 4 & 3) != 0) {
    cnt_b2_bits4_min1 = '\x01';
  }
  if (cnt_b2_bits6 != 0) {
    bits6_or_idx = 1;
  }
  if (10 < cnt_sum_or_mask_lo) {
    cnt_sum_char = '\n';
  }
  if (3 < cnt_pair_b2) {
    cnt_pair_b2 = 3;
  }
  g_robot_state_module_inuse_cnt = (char)cnt_b4_bits3 + has_b4_bit1 + (char)(cfg_byte5 & 3) + (char)cnt_b5_bits3 + cnt_b1_nibble_min1 + cnt_b1_bits4_min1 + cnt_b2_bits2_min1
                 + cnt_b2_bits4_min1 + bits6_or_idx + cnt_sum_char + cnt_pair_b2;
  if (g_robot_state_work_mode == '\x02') {
    g_robot_state_module_inuse_cnt = g_robot_state_module_inuse_cnt + '\x01';
  }
  mask_hi = 0;
  mask_lo = 0;
  for (shift_idx = 0; shift_idx < cnt_sum_or_mask_lo; shift_idx = shift_idx + 1 & 0xff) {
    shift_result = __ashldi3(0,1,shift_idx + 1);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (bits6_or_idx = 0; bits6_or_idx < cnt_b1_nibble; bits6_or_idx = bits6_or_idx + 1) {
    shift_result = __ashldi3(0,1,bits6_or_idx);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < cnt_b1_bits4; cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x11);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  bits6_or_idx = 0;
  while (loop_cond = bits6_or_idx < has_b4_bit1, bits6_or_idx = bits6_or_idx + 1, loop_cond) {
    mask_lo = mask_lo | 0x40000;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < cnt_b4_bits3; cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x13);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < (cfg_byte5 & 3); cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x1a);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < cnt_b5_bits3; cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x1d);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  if ((cfg_byte1 & 0xc0) == 0x40) {
    cnt_sum_or_mask_lo = mask_lo | 0x800;
  }
  else {
    cnt_sum_or_mask_lo = mask_lo | 0x2800;
    g_robot_state_module_inuse_mask_lo = mask_lo;
    if ((cfg_byte1 & 0xc0) != 0x80) goto LAB_0042d25c;
  }
  g_robot_state_module_inuse_mask_lo = cnt_sum_or_mask_lo;
LAB_0042d25c:
  if ((cfg_byte2 & 3) == 1) {
    g_robot_state_module_inuse_mask_lo = g_robot_state_module_inuse_mask_lo | 0x1000;
  }
  cnt_sum_or_mask_lo = g_robot_state_module_inuse_mask_lo;
  g_robot_state_module_inuse_mask_hi = mask_hi;
  for (cnt_b1_bits4 = 0; cnt_b1_bits4 < cnt_b2_bits2; cnt_b1_bits4 = cnt_b1_bits4 + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_b1_bits4 + 0xf);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    cnt_sum_or_mask_lo = (uint)shift_result | cnt_sum_or_mask_lo;
  }
  for (cnt_b2_bits2 = 0; cnt_b2_bits2 < cnt_b2_bits4; cnt_b2_bits2 = cnt_b2_bits2 + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_b2_bits2 + 0xe);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    cnt_sum_or_mask_lo = (uint)shift_result | cnt_sum_or_mask_lo;
  }
  for (cnt_b2_bits4 = 0; cnt_b2_bits4 < cnt_b2_bits6; cnt_b2_bits4 = cnt_b2_bits4 + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_b2_bits4 + 0x10);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    cnt_sum_or_mask_lo = (uint)shift_result | cnt_sum_or_mask_lo;
  }
  g_robot_state_module_inuse_mask_hi = mask_hi;
  g_robot_state_module_inuse_mask_lo = cnt_sum_or_mask_lo;
  return;
}



/* ===== UNIT END 0042cef4_RobotState_ModuleInUseUpdate ===== */
/* ===== UNIT BEGIN 0042d35c_RobotState_SetModuleInUse BYTES=356 SHA256=0933d4b696caf64b0d0e6343647b968b8df8b876d90045b179c7f0c907fee889 ===== */
/* 0042d35c RobotState_SetModuleInUse */

void RobotState_SetModuleInUse
               (undefined1 module_count,undefined4 unused,undefined4 inuse_mask_hi,undefined4 inuse_mask_lo)

{
  g_robot_state_module_inuse_cnt = module_count;
  g_robot_state_module_inuse_mask_lo = inuse_mask_lo;
  g_robot_state_module_inuse_mask_hi = inuse_mask_hi;
  return;
}



/* ===== UNIT END 0042d35c_RobotState_SetModuleInUse ===== */
/* ===== UNIT BEGIN 0042d374_RobotState_GetModuleInUse BYTES=220 SHA256=2a6f24aebe8e0c04f012d8a22b3ef6e8f5b1272651670bd01970fefcd76a27f2 ===== */
/* 0042d374 RobotState_GetModuleInUse */

uint RobotState_GetModuleInUse(undefined4 bit_index)

{
  uint shift_result;
  
  __ashldi3(0,1,bit_index);
  return shift_result & (byte)g_robot_state_module_inuse_mask_lo;
}



/* ===== UNIT END 0042d374_RobotState_GetModuleInUse ===== */
/* ===== UNIT BEGIN 0042d3a4_RobotState_IgnoreOfflineModule BYTES=326 SHA256=1f78f701c4c1a08b5ece85e4d4639a2c438511dc8c3773ab8f8035e36738456d ===== */
/* 0042d3a4 RobotState_IgnoreOfflineModule */

void RobotState_IgnoreOfflineModule(void)

{
  g_robot_state_module_inuse_cnt = g_robot_state_module_online_cnt;
  g_robot_state_module_inuse_mask_lo = g_robot_state_module_online_mask_lo;
  g_robot_state_module_inuse_mask_hi = g_robot_state_module_online_mask_hi;
  return;
}



/* ===== UNIT END 0042d3a4_RobotState_IgnoreOfflineModule ===== */
/* ===== UNIT BEGIN 0042d3c8_RobotState_ModuleGetInUse BYTES=402 SHA256=665c7b0a7703ffea67b15b44c3bd31b4995843a6ca4af6063395de0213114e05 ===== */
/* 0042d3c8 RobotState_ModuleGetInUse */

void RobotState_ModuleGetInUse(undefined1 *out)

{
  undefined1 module_count;
  undefined4 inuse_mask_lo;
  
  inuse_mask_lo = g_robot_state_module_inuse_mask_lo;
  *(undefined4 *)(out + 8) = g_robot_state_module_inuse_mask_hi;
  module_count = g_robot_state_module_inuse_cnt;
  *(undefined4 *)(out + 0xc) = inuse_mask_lo;
  *out = module_count;
  return;
}



/* ===== UNIT END 0042d3c8_RobotState_ModuleGetInUse ===== */
/* ===== UNIT BEGIN 0042d3ec_RobotState_ModuleGetRealOffline BYTES=698 SHA256=5174f9a6c46c29ddf27aea1f18da7ec6dc676382fa3798be3bd48d35af0cdf7a ===== */
/* 0042d3ec RobotState_ModuleGetRealOffline */

void RobotState_ModuleGetRealOffline(char *out)

{
  uint bit_result;
  int bit_index;
  uint offline_mask_hi;
  uint offline_mask_lo;
  
  offline_mask_hi = g_robot_state_module_inuse_mask_hi & ~g_robot_state_module_online_mask_hi;
  offline_mask_lo = g_robot_state_module_inuse_mask_lo & ~g_robot_state_module_online_mask_lo;
  *(uint *)(out + 8) = offline_mask_hi;
  *(uint *)(out + 0xc) = offline_mask_lo;
  *out = '\0';
  bit_index = 0;
  do {
    __lshrdi3(offline_mask_hi,offline_mask_lo,bit_index);
    if ((bit_result & 1) != 0) {
      *out = *out + '\x01';
    }
    bit_index = bit_index + 1;
  } while (bit_index != 0x40);
  return;
}



/* ===== UNIT END 0042d3ec_RobotState_ModuleGetRealOffline ===== */
/* ===== UNIT BEGIN 0042d4a0_RobotState_ModuleRealOnlinePrint BYTES=939 SHA256=d8cf21296ab29a46748654e6c177410222d5fe8ed293765b49577be5242be5b8 ===== */
/* 0042d4a0 RobotState_ModuleRealOnlinePrint */

void RobotState_ModuleRealOnlinePrint(void)

{
  uint inuse_bit;
  uint offline_bit;
  char *fmt;
  int module_idx;
  undefined **p_name;
  undefined1 offline_mask [8];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define offline_lo (*( undefined4 * )( __frame + 0 ))
#define offline_hi (*( undefined4 * )( __frame + 4 ))

  p_name = &p_comm_module_name_table;
  module_idx = 0;
  RobotState_ModuleGetRealOffline(offline_mask);
  do {
    __lshrdi3(g_robot_state_module_inuse_mask_hi,g_robot_state_module_inuse_mask_lo,module_idx);
    if ((inuse_bit & 1) != 0) {
      __lshrdi3(offline_lo,offline_hi,module_idx);
      fmt = "%-12s Offline !\r\n";
      if ((offline_bit & 1) == 0) {
        fmt = "%-12s Online\r\n";
      }
      printf(fmt,*p_name);
    }
    module_idx = module_idx + 1;
    p_name = p_name + 1;
  } while (module_idx != 0x21);
  puts("\r");
  return;
}



/* ===== UNIT END 0042d4a0_RobotState_ModuleRealOnlinePrint ===== */
/* ===== UNIT BEGIN 0042d56c_RobotState_SetWorkMode BYTES=258 SHA256=3c6f9eeb4d8e408539a47828f5e068982ead14919f822525450efb76d1df5dea ===== */
/* 0042d56c RobotState_SetWorkMode */

void RobotState_SetWorkMode(int work_mode)

{
  if ((work_mode == 1) && (g_robot_state_work_mode == '\x02')) {
    g_robot_state_work_mode = 3;
    return;
  }
  g_robot_state_work_mode = (char)work_mode;
  return;
}



/* ===== UNIT END 0042d56c_RobotState_SetWorkMode ===== */
/* ===== UNIT BEGIN 0042d598_RobotState_GetWorkMode BYTES=120 SHA256=4de26168ecfdc02ed5b1c457f446f2e8e2fe4f5bbe4ab9a7214825163b121ee6 ===== */
/* 0042d598 RobotState_GetWorkMode */

undefined1 RobotState_GetWorkMode(void)

{
  return g_robot_state_work_mode;
}



/* ===== UNIT END 0042d598_RobotState_GetWorkMode ===== */
/* ===== UNIT BEGIN 0042d5a8_RobotState_SetArea BYTES=122 SHA256=6fed9f8feb1767f1bdd6e3ed7e644c113743b9927148757bfeb58c2e2f307aa4 ===== */
/* 0042d5a8 RobotState_SetArea */

void RobotState_SetArea(undefined1 area)

{
  g_robot_state_area = area;
  return;
}



/* ===== UNIT END 0042d5a8_RobotState_SetArea ===== */
/* ===== UNIT BEGIN 0042d5b4_RobotState_GetArea BYTES=107 SHA256=bc829e7861c8ae1fc953b67a9dbc433b6db2e92326f79250979b4267e0a43141 ===== */
/* 0042d5b4 RobotState_GetArea */

undefined1 RobotState_GetArea(void)

{
  return g_robot_state_area;
}



/* ===== UNIT END 0042d5b4_RobotState_GetArea ===== */
/* ===== UNIT BEGIN 0042d5c4_RobotState_SetShootHeat BYTES=223 SHA256=98818a43c3ad853a731da60ce26a26e951860c806967559ccf851b99f8e8be21 ===== */
/* 0042d5c4 RobotState_SetShootHeat */

void RobotState_SetShootHeat(uint robot_index,undefined4 shoot_heat)

{
  *(undefined4 *)(&g_robot_state_shoot_heat_tab + ((robot_index & 0xff) + 10) * 4) = shoot_heat;
  return;
}



/* ===== UNIT END 0042d5c4_RobotState_SetShootHeat ===== */
/* ===== UNIT BEGIN 0042d5e4_RobotState_GetShootHeat BYTES=191 SHA256=8dc3290ec6cef688aa927b6bd8e252943450e54bf8d6c945a75e69acfdd4376c ===== */
/* 0042d5e4 RobotState_GetShootHeat */

undefined4 RobotState_GetShootHeat(uint robot_index)

{
  return *(undefined4 *)(&g_robot_state_shoot_heat_tab + ((robot_index & 0xff) + 10) * 4);
}



/* ===== UNIT END 0042d5e4_RobotState_GetShootHeat ===== */
/* ===== UNIT BEGIN 0042d608_GameState_SetLevel BYTES=124 SHA256=40d931a73da568a96f72778f554a5b67204260af0c8e4281bf84d1d5e3f57c3f ===== */
/* 0042d608 GameState_SetLevel */

void GameState_SetLevel(undefined1 level)

{
  g_game_state_level = level;
  return;
}



/* ===== UNIT END 0042d608_GameState_SetLevel ===== */
/* ===== UNIT BEGIN 0042d614_GameState_GetLevel BYTES=107 SHA256=67512d176e5a611c198ff136617bba6ee7b1a00ef76cdacf1b69593ef3725d3c ===== */
/* 0042d614 GameState_GetLevel */

undefined1 GameState_GetLevel(void)

{
  return g_game_state_level;
}



/* ===== UNIT END 0042d614_GameState_GetLevel ===== */
/* ===== UNIT BEGIN 0042d624_GameState_SetCurHP BYTES=127 SHA256=fdbb73751963ba3d5b0965327ff6c5ad76f5b72c09cabe5ff9cd5aa314d05ff4 ===== */
/* 0042d624 GameState_SetCurHP */

void GameState_SetCurHP(undefined4 cur_hp)

{
  g_game_state_cur_hp = cur_hp;
  return;
}



/* ===== UNIT END 0042d624_GameState_SetCurHP ===== */
/* ===== UNIT BEGIN 0042d630_GameState_GetCurHP BYTES=108 SHA256=1097313bf06cac5364f65c915fdaff6555363f7498013f1ca587cd7fae0c4a55 ===== */
/* 0042d630 GameState_GetCurHP */

undefined4 GameState_GetCurHP(void)

{
  return g_game_state_cur_hp;
}



/* ===== UNIT END 0042d630_GameState_GetCurHP ===== */
/* ===== UNIT BEGIN 0042d640_GameState_SetMaxHP BYTES=127 SHA256=b5de2d7428f2862984632f06cdbfc4ff6fb3849cd31cf5f7f1af280d75de0673 ===== */
/* 0042d640 GameState_SetMaxHP */

void GameState_SetMaxHP(undefined4 max_hp)

{
  g_game_state_max_hp = max_hp;
  return;
}



/* ===== UNIT END 0042d640_GameState_SetMaxHP ===== */
/* ===== UNIT BEGIN 0042d64c_GameState_GetMaxHP BYTES=108 SHA256=b187241799a7b5de2528a977c8c30e687a9a1780d27564b0840492b60137b596 ===== */
/* 0042d64c GameState_GetMaxHP */

undefined4 GameState_GetMaxHP(void)

{
  return g_game_state_max_hp;
}



/* ===== UNIT END 0042d64c_GameState_GetMaxHP ===== */
/* ===== UNIT BEGIN 0042d65c_GameState_SetLightEffectBits BYTES=185 SHA256=064ff7c1bb8d79a5574d8774dbfb0b076adc54cbf254482c6edf49717934ea2b ===== */
/* 0042d65c GameState_SetLightEffectBits */

void GameState_SetLightEffectBits(uint effect_bits)

{
  g_game_state_light_effect = effect_bits | g_game_state_light_effect;
  return;
}



/* ===== UNIT END 0042d65c_GameState_SetLightEffectBits ===== */
/* ===== UNIT BEGIN 0042d678_GameState_ClearLightEffectBits BYTES=190 SHA256=dc39e10db356178efff6bf861149b2736de0026527ed8694f51ca39e4e176518 ===== */
/* 0042d678 GameState_ClearLightEffectBits */

void GameState_ClearLightEffectBits(uint effect_bits)

{
  g_game_state_light_effect = ~effect_bits & g_game_state_light_effect;
  return;
}



/* ===== UNIT END 0042d678_GameState_ClearLightEffectBits ===== */
/* ===== UNIT BEGIN 0042d694_GameState_SetLightEffect BYTES=157 SHA256=18f89a9d8ca30b2d966ded9947e903a2d416fca25fb86ad9bc70d6b547e4bb11 ===== */
/* 0042d694 GameState_SetLightEffect */

void GameState_SetLightEffect(undefined4 light_effect)

{
  g_game_state_light_effect = light_effect;
  return;
}



/* ===== UNIT END 0042d694_GameState_SetLightEffect ===== */
/* ===== UNIT BEGIN 0042d6a0_GameState_GetLightEffect BYTES=126 SHA256=b21f0a6c53eeb5e4cd3bbddafc9266976ff5f455e8765c0c5e74f49230efee26 ===== */
/* 0042d6a0 GameState_GetLightEffect */

undefined4 GameState_GetLightEffect(void)

{
  return g_game_state_light_effect;
}



/* ===== UNIT END 0042d6a0_GameState_GetLightEffect ===== */
/* ===== UNIT BEGIN 0042d6b0_GameState_SetServerLightEffect BYTES=190 SHA256=6e337b7a0117d7d7ff3ddd92f5cf68f069574414c7b95028c9d09ffc9a6e71f8 ===== */
/* 0042d6b0 GameState_SetServerLightEffect */

void GameState_SetServerLightEffect(undefined4 server_light_effect)

{
  g_game_state_server_light_effect = server_light_effect;
  return;
}



/* ===== UNIT END 0042d6b0_GameState_SetServerLightEffect ===== */
/* ===== UNIT BEGIN 0042d6bc_GameState_GetServerLightEffect BYTES=145 SHA256=afa40986740c9fbf12baed561a6388c611e2fa20f3834195548b424639878dbc ===== */
/* 0042d6bc GameState_GetServerLightEffect */

undefined4 GameState_GetServerLightEffect(void)

{
  return g_game_state_server_light_effect;
}



/* ===== UNIT END 0042d6bc_GameState_GetServerLightEffect ===== */
/* ===== UNIT BEGIN 0042d6cc_GameState_SetShootHeat BYTES=189 SHA256=82c56f0f586552e9d0f095a6d9e0cbe9c47eba1c6fe1fb86708b56ffffd34538 ===== */
/* 0042d6cc GameState_SetShootHeat */

void GameState_SetShootHeat(uint robot_index,undefined4 shoot_heat)

{
  (&g_game_state_cur_hp)[(robot_index & 0xff) + 6] = shoot_heat;
  return;
}



/* ===== UNIT END 0042d6cc_GameState_SetShootHeat ===== */
/* ===== UNIT BEGIN 0042d6ec_GameState_GetShootHeat BYTES=157 SHA256=75b7f9d2013023a60749a0edbb2578277e5e70affc882ce9a057d5919d73bcf4 ===== */
/* 0042d6ec GameState_GetShootHeat */

undefined4 GameState_GetShootHeat(uint robot_index)

{
  return (&g_game_state_cur_hp)[(robot_index & 0xff) + 6];
}



/* ===== UNIT END 0042d6ec_GameState_GetShootHeat ===== */
/* ===== UNIT BEGIN 0042d710_GameState_SetShootHeatThreshold BYTES=227 SHA256=b8c08d2f20c1f0392a2b675ab13b1688b04bf5fb6f9187bf9b53fae524a573da ===== */
/* 0042d710 GameState_SetShootHeatThreshold */

void GameState_SetShootHeatThreshold(uint robot_index,undefined4 threshold)

{
  *(undefined4 *)(&g_game_state_level + ((robot_index & 0xff) + 10) * 4) = threshold;
  return;
}



/* ===== UNIT END 0042d710_GameState_SetShootHeatThreshold ===== */
/* ===== UNIT BEGIN 0042d730_GameState_GetShootHeatThreshold BYTES=197 SHA256=55d28dc5bebc6d96aef7393541047f57e7ba6ff236e114c4f3c7a261ca36f3bf ===== */
/* 0042d730 GameState_GetShootHeatThreshold */

undefined4 GameState_GetShootHeatThreshold(uint robot_index)

{
  return *(undefined4 *)(&g_game_state_level + ((robot_index & 0xff) + 10) * 4);
}



/* ===== UNIT END 0042d730_GameState_GetShootHeatThreshold ===== */
/* ===== UNIT BEGIN 0042d754_GameState_SetShootHeatCD BYTES=191 SHA256=ed8d0834cdf60568a9c80ff0c95af2cb551a98600ed907b5a217f197f8619478 ===== */
/* 0042d754 GameState_SetShootHeatCD */

void GameState_SetShootHeatCD(uint robot_index,undefined4 cooldown)

{
  (&g_game_state_cur_hp)[(robot_index & 0xff) + 0xc] = cooldown;
  return;
}



/* ===== UNIT END 0042d754_GameState_SetShootHeatCD ===== */
/* ===== UNIT BEGIN 0042d774_GameState_GetShootHeatCD BYTES=163 SHA256=e0693a60730779bbcd5c6969cb04aab703ddcb0bba44313a31dbe81a7817eaeb ===== */
/* 0042d774 GameState_GetShootHeatCD */

undefined4 GameState_GetShootHeatCD(uint robot_index)

{
  return (&g_game_state_cur_hp)[(robot_index & 0xff) + 0xc];
}



/* ===== UNIT END 0042d774_GameState_GetShootHeatCD ===== */
/* ===== UNIT BEGIN 0042d798_GameState_SetProgress BYTES=139 SHA256=4c942b9e6a9bf6a42146f85eb640ea01855f5c40a6e602a59660a9adb1f81ff7 ===== */
/* 0042d798 GameState_SetProgress */

void GameState_SetProgress(undefined1 progress)

{
  g_game_state_progress = progress;
  return;
}



/* ===== UNIT END 0042d798_GameState_SetProgress ===== */
/* ===== UNIT BEGIN 0042d7a4_GameState_GetProgress BYTES=116 SHA256=9c874b92394213fe39864b2b208e5430a3c196a9c73322c8ccf842bf9e904093 ===== */
/* 0042d7a4 GameState_GetProgress */

undefined1 GameState_GetProgress(void)

{
  return g_game_state_progress;
}



/* ===== UNIT END 0042d7a4_GameState_GetProgress ===== */
/* ===== UNIT BEGIN 0042d7b4_GameState_SetRemainTime BYTES=152 SHA256=3d3d21ad1055ab4ac3f8edfe166034d2af473af4a01318e79b1bb465e1e32036 ===== */
/* 0042d7b4 GameState_SetRemainTime */

void GameState_SetRemainTime(undefined2 remain_time)

{
  g_game_state_remain_time = remain_time;
  return;
}



/* ===== UNIT END 0042d7b4_GameState_SetRemainTime ===== */
/* ===== UNIT BEGIN 0042d7c0_GameState_GetRemainTime BYTES=123 SHA256=05af82a1550bb94db8a0e92f32824118dc9cd2ce8e8c25905c0bd198f622f604 ===== */
/* 0042d7c0 GameState_GetRemainTime */

undefined2 GameState_GetRemainTime(void)

{
  return g_game_state_remain_time;
}



/* ===== UNIT END 0042d7c0_GameState_GetRemainTime ===== */
/* ===== UNIT BEGIN 0042d7d0_GameState_SetUtcTime BYTES=137 SHA256=5c0f5fc4731291c65c26eebfcb0b0491aa120369bd43df8e002a1ad51ded724e ===== */
/* 0042d7d0 GameState_SetUtcTime */

void GameState_SetUtcTime(undefined4 utc_time)

{
  g_game_state_utc_time = utc_time;
  return;
}



/* ===== UNIT END 0042d7d0_GameState_SetUtcTime ===== */
/* ===== UNIT BEGIN 0042d7dc_GameState_GetUtcTime BYTES=114 SHA256=8635c2526b233d6e18be6107858774d253ff5031017b4e5fce0581b81662686a ===== */
/* 0042d7dc GameState_GetUtcTime */

undefined4 GameState_GetUtcTime(void)

{
  return g_game_state_utc_time;
}



/* ===== UNIT END 0042d7dc_GameState_GetUtcTime ===== */
/* ===== UNIT BEGIN 0042d7ec_GameState_SetAliveState BYTES=152 SHA256=e0c0814670124afca5839279d26372baa7b2b06696a5940d99e9b1ec5dab280c ===== */
/* 0042d7ec GameState_SetAliveState */

void GameState_SetAliveState(undefined2 alive_state)

{
  g_game_state_alive_state = alive_state;
  return;
}



/* ===== UNIT END 0042d7ec_GameState_SetAliveState ===== */
/* ===== UNIT BEGIN 0042d7f8_GameState_GetAliveState BYTES=123 SHA256=cf7e18a4189abfcb983e36a3f1649c846b18de4e421efd8e0ebbe0ad83b6abfc ===== */
/* 0042d7f8 GameState_GetAliveState */

undefined2 GameState_GetAliveState(void)

{
  return g_game_state_alive_state;
}



/* ===== UNIT END 0042d7f8_GameState_GetAliveState ===== */
/* ===== UNIT BEGIN 0042d808_GameState_SetBaseInvertedShield BYTES=179 SHA256=dcfc2fdb0827e3dfd5254a784e01cb13309cee4d09dfbff473823e5157e624f5 ===== */
/* 0042d808 GameState_SetBaseInvertedShield */

void GameState_SetBaseInvertedShield(undefined2 shield_state)

{
  g_game_state_base_inverted_shield = shield_state;
  return;
}



/* ===== UNIT END 0042d808_GameState_SetBaseInvertedShield ===== */
/* ===== UNIT BEGIN 0042d814_GameState_GetBaseInvertedShield BYTES=148 SHA256=c9b7ff14eff019a0eb433dfaae6447a9407357009457bff297c06a5f89904255 ===== */
/* 0042d814 GameState_GetBaseInvertedShield */

undefined2 GameState_GetBaseInvertedShield(void)

{
  return g_game_state_base_inverted_shield;
}



/* ===== UNIT END 0042d814_GameState_GetBaseInvertedShield ===== */
/* ===== UNIT BEGIN 0042dc68_RobotState_Show BYTES=86 SHA256=f2265d967ddd300d718ff81ac9786fc9857d807349979500373620b4f9769422 ===== */
/* 0042dc68 RobotState_Show */

undefined4 RobotState_Show(void)

{
  return 0xe;
}



/* ===== UNIT END 0042dc68_RobotState_Show ===== */
/* ===== UNIT BEGIN 0042dc70_robot_vtm_tab_update BYTES=781 SHA256=41960bbe11980882781f26c44350dcdb3de311e7c674bfdfc4bed12f5757144f ===== */
/* 0042dc70 robot_vtm_tab_update */
#define k_robot_vtm_tab_magic 0x5f23a123
#define k_robot_vtm_flash_size 0x44
#define k_robot_vtm_tab_size 0x3f

void robot_vtm_tab_update(undefined *vtm_table)

{
  int cmp_ret;
  
  if (vtm_table == (undefined *)0x0) {
    vtm_table = &k_robot_vtm_default_table;
  }
  cmp_ret = memcmp(vtm_table,&g_robot_vtm_tab,k_robot_vtm_tab_size);
  if ((cmp_ret == 0) && (g_robot_vtm_tab_magic == k_robot_vtm_tab_magic)) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_robot_vtm_tab_mutex);
  memcpy(&g_robot_vtm_tab,vtm_table,k_robot_vtm_tab_size);
  g_robot_vtm_tab_magic = k_robot_vtm_tab_magic;
  param_write(0,0xc,&g_robot_vtm_tab,k_robot_vtm_flash_size);
  pthread_mutex_unlock((pthread_mutex_t *)&g_robot_vtm_tab_mutex);
  return;
}



/* ===== UNIT END 0042dc70_robot_vtm_tab_update ===== */
/* ===== UNIT BEGIN 0042dd34_robot_vtm_tab_init BYTES=477 SHA256=d9dfd777cf625f92295021fb64777faa855144be41739358f1458adcd5a5f35a ===== */
/* 0042dd34 robot_vtm_tab_init */
#define k_robot_vtm_tab_magic 0x5f23a123

void robot_vtm_tab_init(void)

{
  int read_ret;
  
  read_ret = param_read(0,0xc,&g_robot_vtm_tab);
  if (read_ret < 0) {
    robot_vtm_tab_update(&k_robot_vtm_default_table);
  }
  if (g_robot_vtm_tab_magic != k_robot_vtm_tab_magic) {
    robot_vtm_tab_update(&k_robot_vtm_default_table);
  }
  pthread_mutex_init((pthread_mutex_t *)&g_robot_vtm_tab_mutex,(pthread_mutexattr_t *)0x0);
  return;
}



/* ===== UNIT END 0042dd34_robot_vtm_tab_init ===== */
/* ===== UNIT BEGIN 0042dda4_robot_vtm_tab_get BYTES=104 SHA256=1a4be89b2612d404ae7ff8b64adfef3ca52eb1674ee03269efda92a2ff143a1d ===== */
/* 0042dda4 robot_vtm_tab_get */

undefined * robot_vtm_tab_get(void)

{
  return &g_robot_vtm_tab;
}



/* ===== UNIT END 0042dda4_robot_vtm_tab_get ===== */
/* ===== UNIT BEGIN 0042ddb0_robot_vtm_ch_get BYTES=491 SHA256=131f98b4a62573c9e675444d44da105af282afc3ac9f2c53f5f1b1e585960a8a ===== */
/* 0042ddb0 robot_vtm_ch_get */

undefined1 robot_vtm_ch_get(uint channel,uint index)

{
  undefined1 value;
  undefined *channel_tab;
  
  index = index & 0xff;
  if ((channel & 0xff) < 3) {
    channel_tab = (&p_robot_vtm_channel_map)[channel & 0xff];
  }
  else {
    channel_tab = &g_robot_vtm_tab_ch1;
  }
  if (index < 0xb) {
    value = channel_tab[index];
  }
  else {
    value = 0;
    if (index - 0x65 < 10) {
      return channel_tab[index - 0x5a];
    }
  }
  return value;
}



/* ===== UNIT END 0042ddb0_robot_vtm_ch_get ===== */
/* ===== UNIT BEGIN 0042de1c_robot_vtm_reset_def BYTES=136 SHA256=a94182d6689e5f0fb39676b1202fdc77d4bc454b25f0775f2e97d9bab5e34ef6 ===== */
/* 0042de1c robot_vtm_reset_def */

void robot_vtm_reset_def(void)

{
  robot_vtm_tab_update(&k_robot_vtm_default_table);
  return;
}



/* ===== UNIT END 0042de1c_robot_vtm_reset_def ===== */
