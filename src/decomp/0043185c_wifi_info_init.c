/* 0043185c wifi_info_init */

void wifi_info_init(void)

{
  FUN_00431280(rm_game_ssid_ext,rm_game_ssid,0xc);
  FUN_00431280(rm_ready_ssid_ext,"UP0UHDG\\0DUHD",0xd);
  FUN_00431280(rm_game_ssid_passwd_ext,&rm_game_ssid_passwd,8);
  FUN_00431280(rm_game_unofficial_ssid_ext,"JdphbDS",7);
  FUN_00431280(rm_ready_unofficial_ssid_ext,&rm_ready_unofficial_ssid,8);
  return;
}


