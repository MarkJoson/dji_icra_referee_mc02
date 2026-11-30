extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 00427188 FUN_00427188 */

void module_mon_thread(void) __asm__("FUN_00427188");
void module_mon_thread(void)

{
  /* wave 2: pkt_buf/report_pkt are reusable protocol buffers; loop counters drive the periodic handlers. */
  /* wave 2: stack buffers and split packet fields renamed. */
  ushort remain_time_saved;
  unsigned m_slot=0,m_ra0=0;
  undefined4 scratch_u32;
  undefined4 scratch_u32_b;
  uint shooter_idx;
  short_u *p_health_cfg;
  int scratch_i;
  undefined4 freq_limit;
  undefined1 alive_state;
  uint recv_attr;
  int next_idx_or_max;
  ushort countdown_tick;
  short module_loop_cnt;
  short armor_loop_cnt;
  short camera_loop_cnt;
  short power_loop_cnt;
  unsigned char __pad16[16]; unsigned char __frame[8465];
  { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv)); m_slot=spv+932; m_ra0=*(volatile unsigned*)m_slot; if (!rm_quiet) dbgv("mon_ra0",m_ra0); }
#define pkt_buf (*( undefined1 * )( __frame + 0 ))
#define hurt_heat_cd_byte (*( undefined1 * )( __frame + 1 ))
#define hurt_percent_bits (*( undefined4 * )( __frame + 4 ))
#define report_pkt (*( undefined1 * )( __frame + 256 ))
#define speed_threshold_bits (*( uint * )( __frame + 264 ))
#define hp_raw (*( int_u * )( __frame + 288 ))

  ushort report_remain_be;
  uint report_heat_word;
  char hp_percent_byte;

  undefined1 time_snap [8];

  armon_mon_init();
  event_publisher_init(&g_power_hurt_event_publisher,0x20000001,4);
  event_publisher_init(&g_shooter_hit_event_publisher,0x20000002,8);
  event_subscriber_init(&g_module_mon_event_subscriber,0);
  event_subscribe(&g_module_mon_event_subscriber,0x1500,0x12,0x40,mon_module_state_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x80,0x29,0x10,mon_version_info_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1000,0x1a,0x10,module_mon_get_robot_type_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1600,0x19,8,mon_game_status_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1700,0x25,3,mon_game_start_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1200,0x26,0x10,module_mon_shooter_detect_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x24,0x55,0x10,mon_module_state_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1805,0x41,0x40,mon_power_mgr_data_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1803,0x14,8,mon_power_mgr_switch_current_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1303,0x12,8,mon_camera_country_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1301,0x14,8,mon_camera_get_channel_2018_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1305,0x12,8,mon_camera_get_channel_2019_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1807,0x22,0x40,armor_acq_id);
  event_subscribe(&g_module_mon_event_subscriber,0x1010,0x1d,0x40,armor_get_cpuid_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x20000003,4,1,ir_cmd_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1401,0x17,2,module_mon_set_wifi_mac_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1404,0x17,2,module_mon_get_wifi_mac_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1406,0x15,2,module_mon_set_country_code_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1407,0x15,2,module_mon_get_country_code_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x140e,0x21,2,module_mon_get_rootfs_version_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x2f,0x111,0x20,mon_forward_cmd_0x2f_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1018,0x1d,0x10,armor_get_cfg_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1019,0x12,0x10,armor_req_cfg_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x32,0x12,8,module_mon_get_mark_timestamp_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x31,0x26,8,module_mon_set_mark_timestamp_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1419,0x50,2,module_mon_update_vtm_tab_cb);
  debug_log_severit_set(4);
  scratch_u32 = sysparam_get_robottype();
  scratch_u32_b = sysparam_get_robotid();
  shooter_idx = sysparam_get_appver();
  debug_log_init(scratch_u32,scratch_u32_b,1,0,0,0x10001,
                 shooter_idx << 0x18 | shooter_idx >> 0x18 | shooter_idx >> 8 & 0xff00 | (shooter_idx & 0xff00) << 8);
  RobotState_SetWorkMode(0);
  scratch_u32 = sysparam_get_robottype();
  RobotCfgTab_Load(scratch_u32);
  scratch_u32 = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(scratch_u32);
  p_health_cfg = (short_u *)RobotCfgTab_GetHealthCalc();
  GameState_SetCurHP((int)*p_health_cfg);
  scratch_i = RobotCfgTab_GetHealthCalc();
  GameState_SetMaxHP((int)*(short_u *)(scratch_i + 2));
  GameState_SetLevel(1);
  module_mon_send_robot_info(0xff,7,0x1f);
  scratch_u32 = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(scratch_u32);
  scratch_i = 0;
  do {
    scratch_u32 = RobotCfgTab_GetHeatLimit(scratch_i);
    scratch_u32_b = RobotCfgTab_GetSpeedLimit(scratch_i);
    freq_limit = RobotCfgTab_GetFreqLimit(scratch_i);
    Shooter_CalcInit(scratch_i,scratch_u32,scratch_u32_b,freq_limit);
    scratch_u32 = Shooter_GetHeatThreshold(scratch_i);
    scratch_u32 = __floatsisf(scratch_u32);
    next_idx_or_max = scratch_i + 1;
    GameState_SetShootHeatThreshold(scratch_i,scratch_u32);
    scratch_i = next_idx_or_max;
  } while (next_idx_or_max != 3);
  power_loop_cnt = 2;
  camera_loop_cnt = 5;
  armor_loop_cnt = 5;
  module_loop_cnt = 10;
  countdown_tick = 100;
  get_systemtime(1,time_snap);
  do {
    event_msg_process(&g_module_mon_event_subscriber);
    if (countdown_tick < 2) {
      if (countdown_tick == 1) {
        scratch_i = sysparam_get_fun_en(0);
        if (scratch_i == 0) {
          scratch_i = RobotState_GetArea();
          if ((scratch_i != 0) || (scratch_i = RobotState_GetWorkMode(), scratch_i != 0)) goto LAB_00427728;
          prepare_work_mode(7);
        }
        else {
          enter_offline_mode();
        }
      }
      countdown_tick = 0;
    }
    else {
      countdown_tick = countdown_tick - 1;
    }
LAB_00427728:
    scratch_u32 = Shooter_GetHeat(0);
    scratch_u32_b = Shooter_GetHeat(1);
    scratch_u32 = __addsf3(scratch_u32,scratch_u32_b);
    scratch_u32_b = Shooter_GetHeat(2);
    scratch_u32 = __addsf3(scratch_u32,scratch_u32_b);
    scratch_i = __gtsf2(scratch_u32,0);
    shooter_idx = 0;
    if (0 < scratch_i) {
      do {
        scratch_u32 = Shooter_GetHeat(shooter_idx);
        scratch_i = __gtsf2(scratch_u32,0);
        if (0 < scratch_i) {
          scratch_i = GameState_GetMaxHP();
          if (scratch_i < 1) {
LAB_00427868:
            scratch_u32 = 0;
          }
          else {
            hp_raw = GameState_GetCurHP(shooter_idx);
            scratch_i = GameState_GetMaxHP();
            if (scratch_i == 0) {
              trap(0x1c00);
            }
            if ((0x13 < ((hp_raw * 100) / scratch_i & 0xffU)) ||
               (scratch_i = sysparam_get_robottype(shooter_idx), scratch_i != 1)) goto LAB_00427868;
            scratch_u32 = 1;
          }
          scratch_i = Shooter_HeatCD(shooter_idx,scratch_u32);
          if ((scratch_i != 0) && (hp_raw = scratch_i, scratch_i = RobotState_GetWorkMode(), scratch_i == 1)) {
            hurt_heat_cd_byte = (undefined1)hp_raw;
            pkt_buf = (undefined1)shooter_idx;
            hurt_percent_bits = Shooter_GetHurtPercent(shooter_idx);
            event_publish(&g_shooter_hit_event_publisher,&pkt_buf,8);
          }
          scratch_u32 = Shooter_GetHeat(shooter_idx);
          RobotState_SetShootHeat(shooter_idx,scratch_u32);
          scratch_i = RobotState_GetWorkMode();
          if (scratch_i == 1) {
            scratch_u32 = Shooter_GetHeat(shooter_idx);
            GameState_SetShootHeat(shooter_idx,scratch_u32);
            scratch_u32 = GameState_GetShootHeat(shooter_idx);
            scratch_u32 = HOST_ENDIAN_FLOAT(scratch_u32);
            report_pkt = (undefined1)((uint)scratch_u32 >> 0x18);
            report_remain_be = (ushort)((uint)scratch_u32 >> 8);
            report_heat_word._0_1_ = (undefined1)scratch_u32;
            scratch_u32 = GameState_GetShootHeatThreshold(shooter_idx);
            scratch_u32 = HOST_ENDIAN_FLOAT(scratch_u32);
            report_heat_word._1_3_ = (undefined3)((uint)scratch_u32 >> 8);
            hp_percent_byte = (char)scratch_u32;
            scratch_u32 = Shooter_GetSpeedThreshold(shooter_idx);
            speed_threshold_bits = HOST_ENDIAN_FLOAT(scratch_u32);
            if ((shooter_idx & 0xff) == 1) {
              scratch_u32 = 1;
              recv_attr = 1;
LAB_00427934:
              protocol_sendcfg_receiver(&pkt_buf,3,scratch_u32,recv_attr);
            }
            else if ((shooter_idx & 0xfd) == 0) {
              scratch_u32 = 0;
              recv_attr = shooter_idx;
              goto LAB_00427934;
            }
            protocol_send_v0(&pkt_buf,0x1202,&report_pkt,0xc);
          }
        }
        shooter_idx = shooter_idx + 1;
      } while (shooter_idx != 3);
    }
    scratch_i = sysparam_get_robottype();
    if (scratch_i == 0x80) {
      report_pkt = GameState_GetProgress();
      scratch_i = GameState_GetMaxHP();
      if (scratch_i < 1) {
        hp_percent_byte = 'd';
      }
      else {
        scratch_i = GameState_GetCurHP();
        next_idx_or_max = GameState_GetMaxHP();
        if (next_idx_or_max == 0) {
          trap(0x1c00);
        }
        hp_percent_byte = (char)((scratch_i * 100) / next_idx_or_max);
      }
      if ((hp_percent_byte == '\0') && (scratch_i = GameState_GetCurHP(), 0 < scratch_i)) {
        hp_percent_byte = '\x01';
      }
      scratch_i = GameState_GetRemainTime();
      remain_time_saved = report_remain_be;
      report_remain_be = (ushort)((uint)scratch_i >> 8) | (ushort)(scratch_i << 8);
      shooter_idx = CONCAT31(CONCAT12(report_pkt,remain_time_saved),report_heat_word._0_1_) & 0xff0000ff;
      report_pkt = (undefined1)(shooter_idx >> 0x18);
      report_heat_word._0_1_ = (undefined1)shooter_idx;
      shooter_idx = GameState_GetUtcTime();
      report_heat_word = shooter_idx << 0x18 | shooter_idx >> 0x18 | shooter_idx >> 8 & 0xff00 | (shooter_idx & 0xff00) << 8;
      alive_state = GameState_GetAliveState();
      speed_threshold_bits = CONCAT13(alive_state,speed_threshold_bits._1_3_) & 0x1ffffff;
      protocol_sendcfg_receiver(&pkt_buf,0x93,0,0);
      protocol_send_v0(&pkt_buf,0x2001,&report_pkt,0xb);
    }
    if (armor_loop_cnt == 0) {
      armor_loop_cnt = 5;
      armor_loop_handler();
    }
    else {
      armor_loop_cnt = armor_loop_cnt + -1;
    }
    if (camera_loop_cnt == 0) {
      camera_loop_cnt = 5;
      camera_loop_handle();
    }
    else {
      camera_loop_cnt = camera_loop_cnt + -1;
    }
    if (power_loop_cnt == 0) {
      power_loop_cnt = 2;
      power_mgr_loop();
    }
    else {
      power_loop_cnt = power_loop_cnt + -1;
    }
    if (module_loop_cnt == 0) {
      module_loop_cnt = 10;
      module_state_errno_self_loop();
    }
    else {
      module_loop_cnt = module_loop_cnt + -1;
    }
    if ((g_robot_cfg_send_pending._0_1_ != '\0') && (scratch_i = RobotCfgTab_GetValid(), scratch_i != 0)) {
      memset(&pkt_buf,0,0x100);
      protocol_sendcfg_receiver(&report_pkt,0xff,7,0x1f);
      protocol_sendcfg_version(&report_pkt,1);
      protocol_sendcfg_attr(&report_pkt,1,0,0,0);
      protocol_send(&report_pkt,0x2f,&pkt_buf,0x100);
      g_robot_cfg_send_pending._0_1_ = '\0';
    }
    RobotState_ModuleOfflineCntDec(mon_module_offline_cb);
    sleepms_until(1,time_snap,100);
  } while( true );
}


