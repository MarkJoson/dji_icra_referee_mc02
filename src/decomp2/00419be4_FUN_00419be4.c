/* 00419be4 FUN_00419be4 */

void FUN_00419be4(int param_1)

{
  int iVar1;
  char *param0;
  uint uVar2;
  int param2;
  uint uVar3;
  
  param2 = 0;
  uVar3 = 0;
  iVar1 = 0;
  do {
    uVar2 = *(uint *)((int)&DAT_0048af60 + iVar1);
    if (uVar2 != 0) {
      param0 = *(char **)(param_1 + (uVar3 + 4) * 4 + 4);
      if (uVar2 == 0xffffffff) {
        sprintf(param0,"Module%d: Firmware Damaged",param2);
      }
      else {
        sprintf(param0,"Module%d: %d.%d.%d.%d",param2,uVar2 >> 0x18,uVar2 >> 0x10 & 0xff,
                uVar2 >> 8 & 0xff,uVar2 & 0xff);
      }
      uVar3 = uVar3 + 1 & 0xffff;
    }
    param2 = param2 + 1;
    iVar1 = param2 * 4;
  } while (param2 != 0x10);
  *(char *)(param_1 + 5) = (char)uVar3;
  CommonUiRefresh(param_1);
  if (uVar3 == 0) {
    UiTips(param_1,TIPS_MODULE_NOT_FOUND,5000,1);
                    /* WARNING: Could not recover jumptable at 0x00419cfc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x1a4))(param_1);
    return;
  }
  return;
}


