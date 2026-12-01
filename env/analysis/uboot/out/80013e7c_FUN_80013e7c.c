/* 80013e7c FUN_80013e7c */

void FUN_80013e7c(undefined4 param_1,int param_2)

{
  int iVar1;
  int in_k0;
  
  if (param_2 < 1) {
    iVar1 = DAT_8002abb4 + -0x7b54;
  }
  else {
    iVar1 = DAT_8002abbc + 0x7e64;
  }
  FUN_8001729c(DAT_8002abbc + 0x7e6c,iVar1,param_1);
  FUN_8001e5dc(50000);
  *(undefined4 *)(in_k0 + 8) = param_1;
  FUN_80021b50();
  FUN_8001e5dc(50000);
  do {
    iVar1 = FUN_800171a4();
  } while (iVar1 != 0xd);
  return;
}


