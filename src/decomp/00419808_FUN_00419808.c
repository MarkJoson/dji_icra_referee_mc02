/* 00419808 FUN_00419808 */

void FUN_00419808(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  CommonUiRefresh();
  iVar2 = UiPageGetEvent(param_1,4);
  if (iVar2 != 0) {
    uVar1 = *(undefined1 *)(param_1 + 4);
    UiTips(param_1,TIPS_REBOOT,1,0);
    sysparam_set_robotid(uVar1);
    sysparam_save();
    WIFI_ConnToSsidType(0);
    UiPageCleanEvent(param_1,4);
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}


