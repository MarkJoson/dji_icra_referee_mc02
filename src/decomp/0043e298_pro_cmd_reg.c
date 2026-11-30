/* 0043e298 pro_cmd_reg */

undefined4 pro_cmd_reg(short param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  while ((*(short_u *)((int)&DAT_01892ff0 + iVar2) != param_1 &&
         (*(short_u *)((int)&DAT_01892ff0 + iVar2) != 0))) {
    iVar1 = iVar1 + 1;
    iVar2 = iVar1 * 8;
    if (iVar1 == 0x48) {
      return 0xffffffff;
    }
  }
  *(short_u *)((int)&DAT_01892ff0 + iVar2) = param_1;
  *(undefined4 *)((int)&DAT_01892ff4 + iVar2) = param_2;
  return 0;
}


