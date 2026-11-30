/* 0041ab40 FUN_0041ab40 */

void FUN_0041ab40(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,0xc);
  if (iVar1 == 0) {
    return;
  }
  if (*(byte *)(param_1 + 4) != 0) {
    Shooter_SetHeatThreshold(1,(int)(short)(&DAT_00446a04)[*(byte *)(param_1 + 4) - 1]);
    uVar2 = __floatsisf((int)(short)(&DAT_00446a04)[*(byte *)(param_1 + 4) - 1]);
    GameState_SetShootHeatThreshold(1,uVar2);
    UiTips(param_1,TIPS_SETTING_MAX_HEAT_SUCCESS,1000,1);
  }
  UiPageCleanEvent(param_1,0xc);
  return;
}


