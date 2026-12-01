/* 8001cba0 FUN_8001cba0 */

undefined4 FUN_8001cba0(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar3 = DAT_8002abb4;
  uVar5 = *(uint *)(*(int *)(DAT_8002abb4 + -0x5c98) + 4) & 0xfffffffc;
  iVar4 = ((uVar5 - param_1) + 0xfef >> 0xc) - 1;
  uVar1 = 0;
  if (0xfff < iVar4 * 0x1000) {
    iVar2 = FUN_8001e080(0);
    uVar1 = 0;
    if (iVar2 == *(int *)(iVar3 + -0x5c98) + uVar5) {
      iVar2 = FUN_8001e080(iVar4 * -0x1000);
      if (iVar2 == -1) {
        iVar4 = FUN_8001e080(0);
        iVar3 = *(int *)(iVar3 + -0x5c98);
        uVar5 = iVar4 - iVar3;
        if ((int)uVar5 < 0x10) {
          uVar1 = 0;
        }
        else {
          *(int *)(DAT_8002abb4 + -0x43c0) = iVar4 - *(int *)(DAT_8002abb4 + -0x5ef0);
          *(uint *)(iVar3 + 4) = uVar5 | 1;
          uVar1 = 0;
        }
      }
      else {
        *(uint *)(*(int *)(iVar3 + -0x5c98) + 4) = uVar5 + iVar4 * -0x1000 | 1;
        *(int *)(DAT_8002abb4 + -0x43c0) = *(int *)(DAT_8002abb4 + -0x43c0) + iVar4 * -0x1000;
        uVar1 = 1;
      }
    }
  }
  return uVar1;
}


