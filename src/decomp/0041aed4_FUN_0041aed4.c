/* 0041aed4 FUN_0041aed4 */

void FUN_0041aed4(int param_1)

{
  int iVar1;
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,0xc);
  if (iVar1 == 0) {
    return;
  }
  if (*(byte *)(param_1 + 4) != 0) {
    GameState_SetCurHP((&DAT_00446a48)[*(byte *)(param_1 + 4) - 1]);
    GameState_SetMaxHP((&DAT_00446a48)[*(byte *)(param_1 + 4) - 1]);
    UiTips(param_1,TIPS_SETTING_MAX_HP_SUCCESS,1000,1);
  }
  UiPageCleanEvent(param_1,0xc);
  return;
}


