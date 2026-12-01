/* 80329434 FUN_80329434 */

undefined4 FUN_80329434(void)

{
  undefined4 uVar1;
  
  if (s_CMDLINE_board_DJI_RM_WIFI_v2_con_80060408[8] == '-') {
    uVar1 = 0;
    if (s_CMDLINE_board_DJI_RM_WIFI_v2_con_80060408[9] != '\0') {
      FUN_8023c788(&DAT_80356838,s_CMDLINE_board_DJI_RM_WIFI_v2_con_80060408 + 9,0x1000);
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 0;
    if (s_CMDLINE_board_DJI_RM_WIFI_v2_con_80060408[8] != '\0') {
      FUN_8023c6e4(&DAT_80356838,s_set_mode__802d6fb8 + 0x10,0x1000);
      FUN_8023c6e4(&DAT_80356838,s_CMDLINE_board_DJI_RM_WIFI_v2_con_80060408 + 8,0x1000);
      uVar1 = 1;
    }
  }
  return uVar1;
}


