/* 004196f8 FUN_004196f8 */

void FUN_004196f8(int param_1)

{
  char cVar1;
  int iVar2;
  
  CommonUiRefresh();
  iVar2 = UiPageGetEvent(param_1,4);
  if (iVar2 != 0) {
    cVar1 = *(char *)(param_1 + 4);
    UiTips(param_1,TIPS_REBOOT,1,0);
    sysparam_set_robotid(cVar1 + -0x38);
    sysparam_save();
    WIFI_ConnToSsidType(0);
    UiPageCleanEvent(param_1,4);
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}


