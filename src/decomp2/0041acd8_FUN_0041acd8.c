/* 0041acd8 FUN_0041acd8 */

void FUN_0041acd8(int param_1)

{
  int iVar1;
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,0xc);
  if (iVar1 == 0) {
    return;
  }
  if (*(byte *)(param_1 + 4) != 0) {
    Shooter_SetSpeedThreshold(1,(&DAT_00446a18)[*(byte *)(param_1 + 4) - 1]);
    UiTips(param_1,TIPS_SETTING_MAX_SPEED_SUCCESS,1000,1);
  }
  UiPageCleanEvent(param_1,0xc);
  return;
}


