/* 0043e378 pro_cmd_get_handler */

undefined4 pro_cmd_get_handler(short param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  while( true ) {
    if (*(short_u *)((int)&DAT_01892ff0 + iVar2) == 0) {
      return 0;
    }
    iVar1 = iVar1 + 1;
    if (*(short_u *)((int)&DAT_01892ff0 + iVar2) == param_1) break;
    iVar2 = iVar1 * 8;
    if (iVar1 == 0x48) {
      return 0;
    }
  }
  return *(undefined4 *)((int)&DAT_01892ff4 + iVar2);
}


