/* 800199c0 FUN_800199c0 */

void FUN_800199c0(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = FUN_800134dc(DAT_8002abb4 + -0x6de4);
  iVar1 = DAT_8002abb4;
  if (iVar2 == 0) {
    iVar2 = DAT_8002abb4 + -0x6de0;
  }
  *(int *)(DAT_8002abb4 + -0x4804) = iVar2;
  FUN_80022610(DAT_8002abb4 + -0x4904,0,0x100);
  FUN_8001998c(DAT_8002abb4 + -0x6ddc,3);
  FUN_8001998c(DAT_8002abb4 + -0x6dd4,1);
  FUN_8001998c(*(undefined4 *)(iVar1 + -0x4804),2);
  return;
}


