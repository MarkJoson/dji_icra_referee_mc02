/* 00416554 FUN_00416554 */

void FUN_00416554(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = UiPageGetEvent(param_1,0x10);
  if (iVar1 != 0) {
    UiPageCleanEvent(param_1,0x10);
  }
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 != 0) {
    UiPageCleanEvent(param_1,4);
  }
  CommonUiRefresh(param_1);
  return;
}


