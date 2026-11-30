/* 00418468 FUN_00418468 */

void FUN_00418468(int param_1)

{
  int iVar1;
  
  iVar1 = UiPageGetEvent(param_1,0x10);
  if (iVar1 != 0) {
    for (iVar1 = 0; iVar1 < (int)(uint)*(byte *)(param_1 + 5); iVar1 = iVar1 + 1) {
      snprintf(*(char **)(param_1 + iVar1 * 4 + 0x14),0x20,"%d",iVar1);
    }
    UiPageCleanEvent(param_1,0x10);
  }
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    CommonUiRefresh(param_1);
    return;
  }
  **(char **)(param_1 + 0x10) = *(char *)(param_1 + 4) + -1;
  UiPageCleanEvent(param_1,4);
  CommonDynamicShortPressEsc(param_1);
  return;
}


