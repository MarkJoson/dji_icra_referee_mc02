/* 8001743c FUN_8001743c */

undefined4 FUN_8001743c(void)

{
  undefined4 uVar1;
  int iVar2;
  int in_k0;
  
  uVar1 = 0;
  if ((*(int *)(DAT_8002abb4 + -0x4d6c) == 0) && (uVar1 = 0, *(int *)(in_k0 + 0xc) != 0)) {
    iVar2 = FUN_800171d4();
    uVar1 = 0;
    if (iVar2 != 0) {
      iVar2 = FUN_800171a4();
      if (iVar2 == 3) {
        *(undefined4 *)(DAT_8002abb4 + -0x4d70) = 1;
        uVar1 = 1;
      }
      else {
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}


