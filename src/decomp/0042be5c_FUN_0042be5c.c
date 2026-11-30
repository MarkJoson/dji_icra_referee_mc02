/* 0042be5c user_interface_thread (was FUN_0042be5c) */
void user_interface_thread(void) __asm__("FUN_0042be5c");
void user_interface_thread(void)

{
  /* wave 2: info_pkt is the 0x201 status packet; aux_pkt is reused for power/pose/warning messages. */
  /* wave 2: stack buffers and split packet fields renamed. */
  bool poll_toggle;
  bool send_power_flag;
  uint heat_mask_hi;
  undefined4 float_val;
  int int_val;
  undefined2 fix_val16;
  undefined4 threshold_f;
  ushort report_tick;
  ushort offline_tick;
  ushort power_tick;
  undefined8 vital_mask;
  unsigned char __pad16[16]; unsigned char __frame[5904];
#define info_pkt (*( undefined1 * )( __frame + 0 ))
#define info_level (*( undefined1 * )( __frame + 1 ))
#define info_hp_cur_be (*( ushort * )( __frame + 2 ))
#define info_hp_max_be (*( ushort * )( __frame + 4 ))
#define info_heat_cd0_be (*( ushort * )( __frame + 6 ))
#define info_heat_thr0_be (*( undefined4 * )( __frame + 8 ))
#define info_heat_cd2_be (*( ushort * )( __frame + 12 ))
#define info_speed_thr1_hi (*( undefined1 * )( __frame + 23 ))
#define aux_pkt (*( undefined4 * )( __frame + 40 ))
#define aux_pkt_w1 (*( undefined4 * )( __frame + 44 ))
#define aux_pkt_w2 (*( undefined4 * )( __frame + 48 ))
#define aux_pkt_w3 (*( undefined4 * )( __frame + 52 ))
#define heat_mask_lo (*( uint * )( __frame + 56 ))

  undefined1 pkt_heat_thr2_lo;
  undefined1 pkt_heat_thr2_hi;
  ushort pkt_speed2_be;
  undefined1 pkt_heat_cd1_lo;
  undefined1 pkt_heat_cd1_hi;
  ushort pkt_heat_thr1_be;
  undefined1 pkt_speed1_lo;

  ushort pkt_power_thr_be;
  byte pkt_power_flags;

  event_subscriber_init(&g_ui_event_subscriber,0);
  event_subscribe(&g_ui_event_subscriber,0x1200,0x26,2,ui_shoot_data_report_cb);
  event_subscribe(&g_ui_event_subscriber,0x1000,0x1a,6,ui_event_notify_cb);
  event_subscribe(&g_ui_event_subscriber,0x28,0x93,0x10,ui_time_sync_cb);
  event_subscribe(&g_ui_event_subscriber,0x2a,0x93,0x10,ui_time_sync_cb);
  event_subscribe(&g_ui_event_subscriber,0x1800,0x93,0x10,ui_cmd_0x1800_cb);
  event_subscribe(&g_ui_event_subscriber,0x1204,0x1d,2,ui_shoot_data_store_cb);
  event_subscriber_init(&g_ui_info_subscriber,1);
  power_tick = 0;
  event_subscribe(&g_ui_info_subscriber,0x1700,0x25,0,0);
  offline_tick = 0;
  report_tick = 0;
  send_power_flag = false;
  poll_toggle = false;
  event_subscribe(&g_ui_info_subscriber,0x1204,0x1d,0,0);
  do {
    event_msg_process(&g_ui_event_subscriber);
    poll_toggle = !poll_toggle;
    if (!poll_toggle) {
      float_val = GameState_GetShootHeat(0);
      int_val = __fixunssfsi(float_val);
      info_heat_thr0_be = CONCAT22(info_heat_thr0_be._0_2_,(ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8));
      float_val = GameState_GetShootHeat(2);
      int_val = __fixunssfsi(float_val);
      info_heat_cd2_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeat(1);
      fix_val16 = __fixunssfsi(float_val);
      pkt_heat_thr2_lo = (undefined1)fix_val16;
      pkt_heat_thr2_hi = (undefined1)((ushort)fix_val16 >> 8);
      ui_send_msg_0x1801(0x202,&info_pkt,0x10);
    }
    if (send_power_flag) {
      aux_pkt = 0;
      aux_pkt_w1 = 0;
      aux_pkt_w2 = 0;
      aux_pkt_w3 = 0;
      int_val = event_msg_get_last(&g_ui_info_subscriber,0x1700,&info_pkt,0);
      if (int_val == 0) {
        aux_pkt = CONCAT31(CONCAT12(pkt_heat_thr2_hi,pkt_speed2_be),pkt_heat_cd1_lo);
        aux_pkt_w1 = CONCAT31(CONCAT12(pkt_heat_cd1_hi,pkt_heat_thr1_be),pkt_speed1_lo);
        aux_pkt_w2 = CONCAT31(CONCAT12(info_speed_thr1_hi,pkt_power_thr_be),pkt_power_flags);
      }
      int_val = RobotState_ModuleIsOnLine(0xc);
      if (int_val == 0) {
        aux_pkt_w3 = g_angle_info_angle0_tab;
      }
      else {
        aux_pkt_w3 = g_angle_info_angle0_alt;
      }
      send_power_flag = false;
      ui_send_msg_0x1801(0x203,&aux_pkt,0x10);
    }
    else {
      send_power_flag = true;
    }
    report_tick = report_tick + 1;
    if (9 < report_tick) {
      power_mgr_get_switch_state_current(&aux_pkt);
      report_tick = 0;
      info_pkt = sysparam_get_robotid();
      info_level = GameState_GetLevel();
      int_val = GameState_GetCurHP();
      info_hp_cur_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      int_val = GameState_GetMaxHP();
      info_hp_max_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatCD(0);
      int_val = __fixunssfsi(float_val);
      info_heat_cd0_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatThreshold(0);
      int_val = __fixunssfsi(float_val);
      info_heat_thr0_be._0_2_ = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = Shooter_GetSpeedThreshold(0);
      int_val = __fixunssfsi(float_val);
      info_heat_thr0_be = CONCAT22(info_heat_thr0_be._0_2_,(ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8));
      float_val = GameState_GetShootHeatCD(2);
      int_val = __fixunssfsi(float_val);
      info_heat_cd2_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatThreshold(2);
      fix_val16 = __fixunssfsi(float_val);
      pkt_heat_thr2_lo = (undefined1)fix_val16;
      pkt_heat_thr2_hi = (undefined1)((ushort)fix_val16 >> 8);
      float_val = Shooter_GetSpeedThreshold(2);
      int_val = __fixunssfsi(float_val);
      pkt_speed2_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatCD(1);
      fix_val16 = __fixunssfsi(float_val);
      pkt_heat_cd1_lo = (undefined1)fix_val16;
      pkt_heat_cd1_hi = (undefined1)((ushort)fix_val16 >> 8);
      float_val = GameState_GetShootHeatThreshold(1);
      int_val = __fixunssfsi(float_val);
      pkt_heat_thr1_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = Shooter_GetSpeedThreshold(1);
      fix_val16 = __fixunssfsi(float_val);
      pkt_speed1_lo = (undefined1)fix_val16;
      info_speed_thr1_hi = (undefined1)((ushort)fix_val16 >> 8);
      int_val = Power_GetThreshold();
      pkt_power_thr_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      pkt_power_flags = pkt_power_flags & 0xf8 | aux_pkt._1_1_ != '\x01' | (aux_pkt._0_1_ != '\x01') << 1 |
                  (aux_pkt._2_1_ != '\x01') << 2;
      ui_send_msg_0x1801(0x201,&info_pkt,0x1b);
    }
    offline_tick = offline_tick + 1;
    if (99 < offline_tick) {
      RobotState_ModuleGetRealOffline(&info_pkt);
      heat_mask_hi = CONCAT31(CONCAT21(info_heat_cd2_be,pkt_heat_thr2_lo),pkt_heat_thr2_hi);
      heat_mask_lo = info_heat_thr0_be;
      vital_mask = RobotCfgTab_GetVitalModuleMask();
      offline_tick = 0;
      if (((uint)((ulonglong)vital_mask >> 0x20) & heat_mask_lo) != 0 || ((uint)vital_mask & heat_mask_hi) != 0) {
        aux_pkt = CONCAT13(0x10,aux_pkt._1_3_);
        ui_send_msg_0x1801(0x206,&aux_pkt,1);
        offline_tick = 0;
      }
    }
    power_tick = power_tick + 1;
    if (9 < power_tick) {
      int_val = Power_GetThreshold();
      if (0 < int_val) {
        float_val = Power_GetPower();
        threshold_f = Power_GetThreshold();
        threshold_f = __floatsisf(threshold_f);
        int_val = __gtsf2(float_val,threshold_f);
        power_tick = 0;
        if (int_val < 1) goto LAB_0042c3fc;
        float_val = Power_GetPowerBuffer();
        int_val = __lesf2(float_val,0);
        if (int_val < 1) {
          info_pkt = 0x40;
          ui_send_msg_0x1801(0x206,&info_pkt,1);
        }
      }
      power_tick = 0;
    }
LAB_0042c3fc:
    sleepms(10);
  } while( true );
}


