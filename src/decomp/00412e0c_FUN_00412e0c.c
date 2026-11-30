/* 00412e0c power_mgr_gimbal_off_timeout_cb (was FUN_00412e0c) */
void power_mgr_gimbal_off_timeout_cb(void) __asm__("FUN_00412e0c");
void power_mgr_gimbal_off_timeout_cb(void)

{
  power_mgr_config(1,2);
  return;
}


