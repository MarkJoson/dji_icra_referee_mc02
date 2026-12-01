/* 80011ee8 FUN_80011ee8 */

int FUN_80011ee8(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_80022544();
  if (2 < iVar1) {
    if (*(char *)(param_1 + iVar1 + -2) != '.') {
      return param_2;
    }
    uVar2 = *(byte *)(param_1 + iVar1 + -1) - 0x62 & 0xff;
    param_2 = -1;
    if (uVar2 < 0x16) {
      param_2 = (int)*(char *)(uVar2 + DAT_8002abbc + 0x4290);
    }
  }
  return param_2;
}


