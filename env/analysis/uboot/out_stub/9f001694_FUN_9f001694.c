/* 9f001694 FUN_9f001694 */

int FUN_9f001694(void)

{
  int iVar1;
  int iVar2;
  
  DAT_a0000000 = 'w';
  iVar2 = 1;
  iVar1 = 0x800000;
  while( true ) {
    (&DAT_a0000000)[iVar1] = (char)iVar2;
    iVar2 = iVar2 + 1;
    if (DAT_a0000000 != 'w') {
      return iVar1;
    }
    if (iVar2 == 0x20) break;
    iVar1 = iVar2 * 0x800000;
  }
  return 0x10000000;
}


