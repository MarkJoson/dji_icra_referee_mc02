/* 00417efc FUN_00417efc */

void FUN_00417efc(int param_1)

{
  int iVar1;
  undefined4 *local_18 [3];
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 != 0) {
    if (*(char *)(param_1 + 4) == '\x01') {
      UiPageDynamicInit(local_18,4,0);
      if (local_18[0] == (undefined4 *)0x0) {
        return;
      }
      local_18[0][0x65] = FUN_004165dc;
      *local_18[0] = LINE_NAME_WIFI_INFO;
      *(undefined1 *)(local_18[0] + 1) = 1;
      *(undefined1 *)((int)local_18[0] + 5) = 4;
      CommonUiRefresh();
    }
    UiPageCleanEvent(param_1,4);
  }
  return;
}


