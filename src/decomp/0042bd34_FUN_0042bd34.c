/* 0042bd34 ui_shoot_data_report_cb (was FUN_0042bd34) */
#define k_ui_cmd_shoot_report 0x207
#define k_ui_cmd_warning 0x206
#define k_ui_warn_speed_exceeded 0x20
#define k_ui_warn_heat_exceeded 0x30
void ui_shoot_data_report_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042bd34");
void ui_shoot_data_report_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: shoot_evt_* form the cmd 0x207 shot report; warn_pkt carries cmd 0x206 warnings. */
  undefined4 float_val;
  undefined4 threshold_val;
  int cmp_ret;
  byte shooter_idx;
  char report_flag;
  unsigned char __pad16[16]; unsigned char __frame[535];
#define shoot_evt_idx (*( undefined1 * )( __frame + 0 ))
#define shoot_evt_flag (*( char * )( __frame + 1 ))
#define shoot_evt_speed (*( undefined1 * )( __frame + 2 ))
#define shoot_evt_heat (*( undefined4 * )( __frame + 3 ))
#define warn_pkt (*( undefined1 (*)[8] )( __frame + 8 ))

  shooter_idx = *(byte *)(event_msg + 9) & 0x1f;
  if ((*(byte *)(event_msg + 9) & 0x1f) == 0) {
    report_flag = '\x01';
  }
  else {
    report_flag = (shooter_idx == 1) + '\x02';
  }
  shoot_evt_idx = *(undefined1 *)(event_msg + 0xf);
  float_val = HOST_ENDIAN_FLOAT(*(undefined4 *)(event_msg + 0x14));
  shoot_evt_speed = __fixunssfsi(float_val);
  shoot_evt_heat = *(undefined4 *)(event_msg + 0x10);
  shoot_evt_flag = report_flag;
  ui_send_msg_0x1801(k_ui_cmd_shoot_report,&shoot_evt_idx,7);
  float_val = HOST_ENDIAN_FLOAT(*(undefined4 *)(event_msg + 0x10));
  threshold_val = Shooter_GetSpeedThreshold(shooter_idx);
  cmp_ret = __gtsf2(float_val,threshold_val);
  if (0 < cmp_ret) {
    warn_pkt[0] = k_ui_warn_speed_exceeded;
    ui_send_msg_0x1801(k_ui_cmd_warning,warn_pkt,1);
  }
  float_val = GameState_GetShootHeat(shooter_idx);
  threshold_val = GameState_GetShootHeatThreshold(shooter_idx);
  threshold_val = __addsf3(threshold_val,threshold_val);
  cmp_ret = __gtsf2(float_val,threshold_val);
  if (0 < cmp_ret) {
    warn_pkt[0] = k_ui_warn_heat_exceeded;
    ui_send_msg_0x1801(k_ui_cmd_warning,warn_pkt,1);
  }
  return;
}


