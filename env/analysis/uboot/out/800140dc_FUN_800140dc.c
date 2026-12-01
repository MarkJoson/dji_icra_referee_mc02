/* 800140dc FUN_800140dc */

void FUN_800140dc(char param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = DAT_8002abb4;
  *(undefined1 *)(DAT_8002abb4 + -0x4d90) = 1;
  *(undefined1 *)(iVar1 + -0x4d8f) = 0x23;
  *(char *)(iVar1 + -0x4d8e) = param_1 + ' ';
  *(undefined1 *)(iVar1 + -0x4d8d) = 0x59;
  *(undefined1 *)(iVar1 + -0x4d8c) = 0;
  cVar2 = FUN_80014054(DAT_8002abb4 + -0x4d8f);
  *(char *)(iVar1 + -0x4d8c) = cVar2 + ' ';
  *(undefined1 *)(iVar1 + -0x4d8b) = *DAT_8002acc0;
  *(undefined1 *)(iVar1 + -0x4d8a) = 0;
  FUN_8001407c(iVar1 + -0x4d90);
  return;
}


