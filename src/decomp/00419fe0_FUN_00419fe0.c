/* 00419fe0 FUN_00419fe0 */

void FUN_00419fe0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    return;
  }
  if (*(char *)(param_1 + 4) == '\x01') {
    uVar2 = 0;
  }
  else {
    if (*(char *)(param_1 + 4) != '\x02') goto LAB_0041a03c;
    uVar2 = 1;
  }
  sysparam_set_fun_en(2,uVar2);
LAB_0041a03c:
  UiTips(param_1,TIPS_SETUP_SUCCESS,2,0);
  sleep(2);
  UiPageCleanEvent(param_1,4);
  sysparam_save();
  uVar2 = sysparam_get_fun_en(2);
  language_update(uVar2);
  return;
}


