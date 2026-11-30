/* 004260b4 module_mon_shooter_detect_cb (was FUN_004260b4) */
void module_mon_shooter_detect_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_004260b4");
void module_mon_shooter_detect_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: shooter_idx selects the shooter; hurt_evt_pkt is the 8-byte power-style hurt event. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int detect_or_mode;
  byte shooter_idx;
  undefined1 detect_out;
  unsigned char __pad16[16]; unsigned char __frame[51];
#define hit_report_byte (*( undefined1 * )( __frame + 0 ))
#define hit_value_bits (*( undefined4 * )( __frame + 1 ))
#define hurt_evt_pkt (*( byte (*)[4] )( __frame + 31 ))
#define hurt_percent_bits (*( undefined4 * )( __frame + 35 ))

  shooter_idx = *(byte *)(event_msg + 9) & 0x1f;
  if (shooter_idx < 3) {
    hit_report_byte = *(undefined1 *)(event_msg + 0xf);
    hit_value_bits = HOST_ENDIAN_FLOAT(*(undefined4 *)(event_msg + 0x10));
    detect_or_mode = Shooter_DetectShoot(shooter_idx,&detect_out);
    if ((detect_or_mode != 0) && (detect_or_mode = RobotState_GetWorkMode(), detect_or_mode != 2)) {
      hurt_evt_pkt[0] = shooter_idx;
      hurt_percent_bits = Shooter_GetHurtPercent(shooter_idx);
      event_publish(&g_shooter_hit_event_publisher,hurt_evt_pkt,8);
    }
  }
  return;
}


