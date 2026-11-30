/* 0041a3d0 FUN_0041a3d0 */

void FUN_0041a3d0(int param_1)

{
  int iVar1;
  char *pcVar2;
  size_t sVar3;
  char *pcVar4;
  int iVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  uint uVar8;
  
  uVar8 = 0xffffffff;
  if (*(byte *)(param_1 + 4) != 0) {
    uVar8 = (int)((*(byte *)(param_1 + 4) - 1) * 0x1000000) >> 0x18;
  }
  CommonUiRefresh(param_1);
  iVar1 = UiPageGetEvent(param_1,0xc);
  if (iVar1 == 0) {
    return;
  }
  if (-1 < (int)uVar8) {
    oled_clear_ll(0);
    pcVar2 = (char *)WIFI_GetScanSsid(uVar8);
    sVar3 = strlen(pcVar2);
    if ((sVar3 & 0xffff) < 0x1f) {
      buffer_TextPrintf(1,0,0xc,0,TIPS_WIFI_CONNECTING);
      pcVar2 = (char *)WIFI_GetScanSsid(uVar8);
      sVar3 = strlen(pcVar2);
      uVar6 = WIFI_GetScanSsid(uVar8);
      buffer_TextPrintf(1,0x80 - ((int)(sVar3 * 0x6000000) >> 0x18) >> 1,0x18,0,"%s",uVar6);
      uVar6 = WIFI_GetScanSsid(uVar8);
      iVar1 = 10;
      WIFI_ConnToCostomerSsid(uVar6);
      RobotState_SetArea(7);
      do {
        pcVar2 = (char *)WIFI_GetCurSsid();
        pcVar4 = (char *)WIFI_GetScanSsid(uVar8);
        iVar5 = strcmp(pcVar2,pcVar4);
        if (iVar5 == 0) break;
        buffer_TextPrintf(1,0,0x28,0,TIPS_WIFI_CONNECT_LAST,iVar1);
        iVar1 = iVar1 + -1;
        sleepms(1000);
      } while (iVar1 != 0);
      pcVar2 = (char *)WIFI_GetCurSsid();
      pcVar4 = (char *)WIFI_GetScanSsid(uVar8);
      iVar1 = strcmp(pcVar2,pcVar4);
      if (iVar1 == 0) {
        puVar7 = TIPS_WIFI_CONNECT_SUCCESS;
      }
      else {
        puVar7 = TIPS_WIFI_CONNECT_TIMEOUT;
      }
    }
    else {
      puVar7 = TIPS_WIFI_SSID_ILLEGAL;
    }
    UiTips(param_1,puVar7,1000,1);
  }
  UiPageCleanEvent(param_1,4);
  iVar1 = UiPageGetEvent(param_1,8);
  if (iVar1 != 0) {
    uVar6 = WIFI_GetScanSsid(uVar8 & 0xff);
    sysparam_set_remember_ssid(uVar6);
    iVar1 = sysparam_save();
    if (iVar1 == 0) {
      UiTips(param_1,TIPS_WIFI_REMEMBER_SSID_SUCCESS,1000,1);
    }
    UiPageCleanEvent(param_1,8);
  }
  iVar1 = sysparam_get_fun_en(0);
  if (iVar1 != 0) {
    sysparam_set_fun_en(0,0);
    sysparam_save();
  }
                    /* WARNING: Could not recover jumptable at 0x0041a63c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(param_1 + 0x1a4))(param_1);
  return;
}


