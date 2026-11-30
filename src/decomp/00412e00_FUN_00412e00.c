/* 00412e00 power_mgr_shooter_off_timeout_cb (was FUN_00412e00) */
void power_mgr_shooter_off_timeout_cb(void) __asm__("FUN_00412e00");
void power_mgr_shooter_off_timeout_cb(void)

{
  power_mgr_config(2,2);
  return;
}


