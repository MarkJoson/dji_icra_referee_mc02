/* 0041a09c FUN_0041a09c */

void FUN_0041a09c(int param_1)

{
  int iVar1;
  char *pcVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  char *param0;
  undefined4 *local_28 [3];
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    return;
  }
  switch(*(char *)(param_1 + 4) + -1) {
  case '\0':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,0x18,0,TIPS_WIFI_SCANNING);
    WIFI_StartScanSsid();
    iVar1 = WIFI_GetScanStatus();
    if (iVar1 == 2) {
      UiPageDynamicInit(local_28,0x10,0);
      if (local_28[0] == (undefined4 *)0x0) {
        return;
      }
      local_28[0][0x65] = FUN_0041a3d0;
      iVar1 = 0;
      oled_clear(0);
      do {
        pcVar2 = (char *)WIFI_GetScanSsid(iVar1);
        if (*pcVar2 == '\0') break;
        param0 = (char *)local_28[0][iVar1 + 5];
        pcVar2 = (char *)WIFI_GetScanSsid(iVar1);
        iVar1 = iVar1 + 1;
        snprintf(param0,0x15,"%d: %s",iVar1,pcVar2);
      } while (iVar1 != 0x10);
      *local_28[0] = LINE_NAME_WIFI_SCAN;
      *(char *)((int)local_28[0] + 5) = (char)iVar1;
      *(undefined1 *)(local_28[0] + 1) = 1;
      goto LAB_0041a2ac;
    }
    puVar3 = TIPS_WIFI_SCAN_TIMEOUT;
    uVar4 = 0;
    goto LAB_0041a33c;
  case '\x01':
    sysparam_set_remember_ssid("uNkNoWn1297nxiFwp2Lk");
    WIFI_ConnToSsidType(0);
    iVar1 = sysparam_save();
    if (iVar1 != 0) goto switchD_0041a108_default;
    puVar3 = TIPS_WIFI_FORGET_SUCCESS;
    goto LAB_0041a334;
  case '\x02':
    UiPageDynamicInit(local_28,4,0);
    if (local_28[0] == (undefined4 *)0x0) {
      return;
    }
    local_28[0][0x65] = FUN_004165dc;
    *local_28[0] = LINE_NAME_WIFI_INFO;
    *(undefined1 *)(local_28[0] + 1) = 1;
    *(undefined1 *)((int)local_28[0] + 5) = 4;
    FUN_004165dc();
LAB_0041a2ac:
    CommonUiRefresh(local_28[0]);
    goto switchD_0041a108_default;
  case '\x03':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,0x18,0,MAIN_PAGE_WIFI_CONNECTING);
    WIFI_ConnToSsidType(1);
    pcVar2 = (char *)WIFI_GetCurSsid();
    if (*pcVar2 != '\0') {
      puVar3 = rm_game_ssid_ext;
LAB_0041a30c:
      iVar1 = strcmp(pcVar2,puVar3);
      if (iVar1 != 0) {
        puVar3 = TIPS_WIFI_CONNECT_TIMEOUT;
        goto LAB_0041a334;
      }
    }
    break;
  case '\x04':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,0x18,0,MAIN_PAGE_WIFI_CONNECTING);
    WIFI_ConnToSsidType(2);
    pcVar2 = (char *)WIFI_GetCurSsid();
    if (*pcVar2 != '\0') {
      puVar3 = rm_ready_ssid_ext;
      goto LAB_0041a30c;
    }
    break;
  default:
    goto switchD_0041a108_default;
  }
  puVar3 = TIPS_WIFI_CONNECT_SUCCESS;
LAB_0041a334:
  uVar4 = 1;
LAB_0041a33c:
  UiTips(param_1,puVar3,1000,uVar4);
switchD_0041a108_default:
  UiPageCleanEvent(param_1,4);
  return;
}


