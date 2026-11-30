/* 004264a8 mon_power_mgr_data_cb (was FUN_004264a8) */
void mon_power_mgr_data_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_004264a8");
void mon_power_mgr_data_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: hurt_pkt carries the float power hurt percent event. */
  int update_ret;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define hurt_pkt (*( undefined4 (*)[3] )( __frame + 0 ))
  power_mgr_data_update(event_msg + 0xf);
  update_ret = power_mgr_calc_update();
  if ((update_ret != 0) && (update_ret = RobotState_GetWorkMode(), update_ret != 2)) {
    hurt_pkt[0] = Power_GetHurtPercent();
    update_ret = __gtsf2(hurt_pkt[0],0);
    if (0 < update_ret) {
      event_publish(&g_power_hurt_event_publisher,hurt_pkt,4);
    }
  }
  return;
}


