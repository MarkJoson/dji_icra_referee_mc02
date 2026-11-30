/* 0041af94 FUN_0041af94 */

void FUN_0041af94(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    return;
  }
  uVar2 = *(byte *)(param_1 + 4) - 1 & 0xff;
  uVar3 = 0;
  if (uVar2 < 0xc) {
    uVar3 = (uint)*(byte *)((int)&PTR_DAT_004469e4 + uVar2);
  }
  UiTips(param_1,TIPS_REBOOT,1,0);
  if (2 < uVar3 - 1) {
    uVar2 = sysparam_get_fun_mask();
    sysparam_set_fun_mask(uVar2 & 0xfffffff7);
  }
  sysparam_set_robottype(uVar3);
  sysparam_save();
  WIFI_ConnToSsidType(0);
  UiPageCleanEvent(param_1,4);
                    /* WARNING: Subroutine does not return */
  if (getenv("RM_STAY") == (char *)0x0) exit(0);
}


