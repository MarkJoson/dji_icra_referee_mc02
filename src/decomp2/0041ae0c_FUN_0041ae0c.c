/* 0041ae0c FUN_0041ae0c */

void FUN_0041ae0c(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined1 *puVar3;
  
  CommonUiRefresh();
  iVar2 = UiPageGetEvent(param_1,0xc);
  if (iVar2 == 0) {
    return;
  }
  if (*(byte *)(param_1 + 4) != 0) {
    Power_SetThreshold((int)(short)(&DAT_00446a38)[*(byte *)(param_1 + 4) - 1]);
    puVar3 = (undefined1 *)RobotCfgTab_GetPowerLimit();
    uVar1 = (&DAT_00446a38)[*(byte *)(param_1 + 4) - 1];
    *puVar3 = (char)((ushort)uVar1 >> 8);
    puVar3[1] = (char)uVar1;
    UiTips(param_1,TIPS_SETTING_MAX_POWER_SUCCESS,1000,1);
  }
  UiPageCleanEvent(param_1,0xc);
  return;
}


