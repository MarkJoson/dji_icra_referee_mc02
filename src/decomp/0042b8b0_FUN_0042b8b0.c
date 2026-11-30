/* 0042b8b0 ui_shoot_data_store_cb (was FUN_0042b8b0) */
void ui_shoot_data_store_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b8b0");
void ui_shoot_data_store_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: shooter_idx selects the angle table entry. */
  uint shooter_idx;
  
  shooter_idx = *(byte *)(event_msg + 9) & 0x1f;
  if (shooter_idx < 3) {
    (&g_angle_info_angle0_tab)[shooter_idx * 3] = *(undefined4 *)(event_msg + 0xf);
  }
  *(undefined4 *)(&g_angle_info_angle1_tab + shooter_idx * 0xc) = *(undefined4 *)(event_msg + 0x13);
  *(undefined4 *)(&g_angle_info_angle2_tab + shooter_idx * 0xc) = *(undefined4 *)(event_msg + 0xf);
  return;
}


