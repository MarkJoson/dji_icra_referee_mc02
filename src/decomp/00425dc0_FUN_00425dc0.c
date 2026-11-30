/* 00425dc0 module_mon_set_mark_timestamp_cb (was FUN_00425dc0) */
void module_mon_set_mark_timestamp_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425dc0");
void module_mon_set_mark_timestamp_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the payload at +0xf. */
  sysparam_set_mark_timestamp(event_msg + 0xf);
  sysparam_save();
  return;
}


