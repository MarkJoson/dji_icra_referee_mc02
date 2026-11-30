/* 004192a0 FUN_004192a0 */

void FUN_004192a0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = UiPageGetEvent(param_1,0x10);
  if (iVar1 != 0) {
    UiPageCleanEvent(param_1,0x10);
    UiPageCleanEvent(param_1,4);
  }
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) goto LAB_0041937c;
  UiTips(param_1,*(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4),1000,1);
  switch(*(char *)(param_1 + 4) + -1) {
  case '\0':
    uVar2 = 1;
    break;
  case '\x01':
    uVar2 = 2;
    break;
  case '\x02':
    uVar2 = 3;
    break;
  case '\x03':
    uVar2 = 4;
    break;
  case '\x04':
    uVar2 = 5;
    break;
  default:
    goto switchD_0041933c_default;
  }
  prepare_work_mode(uVar2);
switchD_0041933c_default:
  UiPageCleanEvent(param_1,4);
LAB_0041937c:
  CommonUiRefresh(param_1);
  return;
}


