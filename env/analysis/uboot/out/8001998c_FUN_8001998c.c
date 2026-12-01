/* 8001998c FUN_8001998c */

void FUN_8001998c(byte *param_1,undefined1 param_2)

{
  int iVar1;
  
  iVar1 = DAT_8002abb4 + -0x4904;
  for (; *param_1 != 0; param_1 = param_1 + 1) {
    *(undefined1 *)((uint)*param_1 + iVar1) = param_2;
  }
  return;
}


