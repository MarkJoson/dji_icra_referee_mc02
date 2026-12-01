/* 8001dffc FUN_8001dffc */

undefined4 FUN_8001dffc(void)

{
  int iVar1;
  undefined4 uVar2;
  int in_k0;
  
  iVar1 = FUN_800134dc(DAT_8002abbc + 0x7988);
  if (iVar1 == 0) {
    *(undefined4 *)(in_k0 + 8) = 0x1c200;
  }
  else {
    uVar2 = FUN_80022c74(iVar1,0,10);
    *(undefined4 *)(in_k0 + 8) = uVar2;
  }
  return 0;
}


