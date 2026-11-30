/* 0041328c robot_cfg_tab_commit (was FUN_0041328c) */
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

void robot_cfg_tab_commit(int cfg_msg) __asm__("FUN_0041328c");
void robot_cfg_tab_commit(int cfg_msg)

{
  undefined4 call_rv;
  char timing_report [516]; /* formatted WiFi timing diagnostics */
  
  armor_reset_cfg();
  call_rv = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(call_rv);
  g_wifi_cfg_ready = 1;
  gettimeofday((timeval *)&g_wifi_get_table_end_sec,(__timezone_ptr_t)0x0);
  sprintf(timing_report,
          " country_code_begin:%5ld.%4ld \r\n country_code_end:%5ld.%4ld \r\n connect_wifi_begin:%5ld.%4ld \r\n connect_wifi_end:%5ld.%4ld \r\n udhcp_begin:%5ld.%4ld \r\n udhcp_end:%5ld.%4ld \r\n ssid_type_check:%5ld.%4ld \r\n login_begin:%5ld.%4ld \r\n login_end:%5ld.%4ld \r\n get_table_begin:%5ld.%4ld \r\n get_table_end:%5ld.%4ld\r\n"
          ,g_wifi_country_code_begin_sec,g_wifi_country_code_begin_usec / 100,g_wifi_country_code_end_sec,g_wifi_country_code_end_usec / 100,g_wifi_connect_begin_sec,
          g_wifi_connect_begin_usec / 100,g_wifi_connect_end_sec,g_wifi_connect_end_usec / 100,g_wifi_udhcp_begin_sec,g_wifi_udhcp_begin_usec / 100,
          g_wifi_udhcp_end_sec,g_wifi_udhcp_end_usec / 100,g_wifi_ssid_check_sec,g_wifi_ssid_check_usec / 100,g_wifi_login_begin_sec,
          g_wifi_login_begin_usec / 100,g_wifi_login_end_sec,g_wifi_login_end_usec / 100,g_wifi_get_table_begin_sec,g_wifi_get_table_begin_usec / 100,
          g_wifi_get_table_end_sec,g_wifi_get_table_end_usec / 100);
  debug_log(4,timing_report);
  RobotCfgTab_Save(*(undefined1 *)(cfg_msg + 4),cfg_msg + 0x13);
  g_sysparam_factory_pending = 2;
  param_write(0,0xd,&factory_param,4);
  call_rv = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(call_rv);
  return;
}


