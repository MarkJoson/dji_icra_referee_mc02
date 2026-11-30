/* 0041328c FUN_0041328c */

/* WARNING: Removing unreachable block (ram,0x00413454) */
/* WARNING: Removing unreachable block (ram,0x00413404) */
/* WARNING: Removing unreachable block (ram,0x004133b4) */
/* WARNING: Removing unreachable block (ram,0x00413364) */
/* WARNING: Removing unreachable block (ram,0x00413314) */
/* WARNING: Removing unreachable block (ram,0x004132e0) */
/* WARNING: Removing unreachable block (ram,0x0041333c) */
/* WARNING: Removing unreachable block (ram,0x0041338c) */
/* WARNING: Removing unreachable block (ram,0x004133dc) */
/* WARNING: Removing unreachable block (ram,0x0041342c) */
/* WARNING: Removing unreachable block (ram,0x0041347c) */

void FUN_0041328c(int param_1)

{
  undefined4 uVar1;
  char acStack_210 [516];
  
  armor_reset_cfg();
  uVar1 = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(uVar1);
  DAT_01897cc5 = 1;
  gettimeofday((timeval *)&DAT_01897d18,(__timezone_ptr_t)0x0);
  sprintf(acStack_210,
          " country_code_begin:%5ld.%4ld \r\n country_code_end:%5ld.%4ld \r\n connect_wifi_begin:%5ld.%4ld \r\n connect_wifi_end:%5ld.%4ld \r\n udhcp_begin:%5ld.%4ld \r\n udhcp_end:%5ld.%4ld \r\n ssid_type_check:%5ld.%4ld \r\n login_begin:%5ld.%4ld \r\n login_end:%5ld.%4ld \r\n get_table_begin:%5ld.%4ld \r\n get_table_end:%5ld.%4ld\r\n"
          ,DAT_01897cc8,DAT_01897ccc / 100,DAT_01897cd0,DAT_01897cd4 / 100,DAT_01897cd8,
          DAT_01897cdc / 100,DAT_01897ce0,DAT_01897ce4 / 100,DAT_01897ce8,DAT_01897cec / 100,
          DAT_01897cf0,DAT_01897cf4 / 100,DAT_01897cf8,DAT_01897cfc / 100,DAT_01897d00,
          DAT_01897d04 / 100,DAT_01897d08,DAT_01897d0c / 100,DAT_01897d10,DAT_01897d14 / 100,
          DAT_01897d18,DAT_01897d1c / 100);
  debug_log(4,acStack_210);
  RobotCfgTab_Save(*(undefined1 *)(param_1 + 4),param_1 + 0x13);
  DAT_0048a7c6 = 2;
  param_write(0,0xd,&factory_param,4);
  uVar1 = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(uVar1);
  return;
}


