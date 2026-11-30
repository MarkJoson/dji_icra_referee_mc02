/* 0043e2f4 pro_cmd_unreg */

undefined4 pro_cmd_unreg(short param_1)

{
  int iVar1;
  short_u *psVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar3 = 0;
  do {
    iVar1 = iVar1 + 1;
    if (*(short_u *)((int)&DAT_01892ff0 + iVar3) == param_1) {
      *(short_u *)((int)&DAT_01892ff0 + iVar3) = 0;
      for (psVar2 = &DAT_01892ff0 + iVar1 * 4; psVar2 != (short_u *)&malloc_faild_count;
          psVar2 = psVar2 + 4) {
        if (*psVar2 != 0) {
          psVar2[-4] = *psVar2;
          *(undefined4 *)(psVar2 + -2) = *(undefined4 *)(psVar2 + 2);
        }
      }
      return 0;
    }
    iVar3 = iVar1 * 8;
  } while (iVar1 != 0x48);
  return 0xffffffff;
}


