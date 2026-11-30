/* 00425db8 module_mon_update_vtm_tab_cb (was FUN_00425db8) */
void module_mon_update_vtm_tab_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425db8");
void module_mon_update_vtm_tab_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the payload at +0xf. */
  robot_vtm_tab_update(event_msg + 0xf);
  return;
}


