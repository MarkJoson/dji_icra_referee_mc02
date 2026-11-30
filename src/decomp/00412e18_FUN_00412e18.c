/* 00412e18 power_mgr_chassis_off_timeout_cb (was FUN_00412e18) */
void power_mgr_chassis_off_timeout_cb(void) __asm__("FUN_00412e18");
void power_mgr_chassis_off_timeout_cb(void)

{
  power_mgr_config(0,2);
  return;
}


