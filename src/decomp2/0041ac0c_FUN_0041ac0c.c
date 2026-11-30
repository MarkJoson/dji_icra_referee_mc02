/* 0041ac0c FUN_0041ac0c */

void FUN_0041ac0c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,0xc);
  if (iVar1 == 0) {
    return;
  }
  if (*(byte *)(param_1 + 4) != 0) {
    Shooter_SetHeatThreshold(0,(int)(short)(&DAT_00446a0c)[*(byte *)(param_1 + 4) - 1]);
    uVar2 = __floatsisf((int)(short)(&DAT_00446a0c)[*(byte *)(param_1 + 4) - 1]);
    GameState_SetShootHeatThreshold(0,uVar2);
    UiTips(param_1,TIPS_SETTING_MAX_HEAT_SUCCESS,1000,1);
  }
  UiPageCleanEvent(param_1,0xc);
  return;
}


