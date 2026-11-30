/* 00418de4 FUN_00418de4 */

void FUN_00418de4(int param_1)

{
  char cVar2;
  char *param2;
  int param3;
  undefined4 uVar1;
  int iVar3;
  uint uVar4;
  char *param0;
  undefined1 uStack_31;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define local_30 (*( undefined4 * )( __frame + 0 ))
#define local_2c (*( undefined4 * )( __frame + 4 ))
#define local_28 (*( undefined4 * )( __frame + 8 ))
#define local_24 (*( undefined4 * )( __frame + 12 ))

  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  iVar3 = 0;
  uVar4 = 0;
  do {
    cVar2 = module_state_errno_get(iVar3);
    if ((byte)(cVar2 - 1U) < 0xfe) {
      param0 = *(char **)(param_1 + (uVar4 + 4) * 4 + 4);
      param2 = (char *)GetModuleNameStr(iVar3);
      param3 = module_state_errno_get(iVar3);
      sprintf(param0,"%s: %d",param2,param3);
      *(char *)((int)&local_30 + uVar4) = (char)iVar3;
      uVar4 = uVar4 + 1 & 0xffff;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 0x21);
  *(char *)(param_1 + 5) = (char)uVar4;
  UiPageSetEvent(param_1,1);
  CommonUiRefresh(param_1);
  if (uVar4 == 0) {
    UiTips(param_1,TIPS_NOT_EXCEPT_MODULE,5000,1);
    (**(code **)(param_1 + 0x1a4))(param_1);
  }
  iVar3 = UiPageGetEvent(param_1,4);
  if (iVar3 == 0) {
    return;
  }
  uVar1 = module_state_errno_get((&uStack_31)[*(byte *)(param_1 + 4)]);
  uVar1 = module_status_code_str_get(uVar1);
  UiTips(param_1,uVar1,10000,1);
  UiPageCleanEvent(param_1,4);
  return;
}


