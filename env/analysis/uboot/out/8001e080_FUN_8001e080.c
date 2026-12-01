/* 8001e080 FUN_8001e080 */

int FUN_8001e080(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)(DAT_8002abb4 + -0x4380);
  uVar2 = param_1 + iVar1;
  if ((uVar2 < *(uint *)(DAT_8002abb4 + -0x4378)) || (*(uint *)(DAT_8002abb4 + -0x437c) < uVar2)) {
    FUN_8001730c(DAT_8002abb4 + -0x6a70,param_1,*(int *)(DAT_8002abb4 + -0x437c) - iVar1);
    iVar1 = -1;
  }
  else {
    *(uint *)(DAT_8002abb4 + -0x4380) = uVar2;
  }
  return iVar1;
}


