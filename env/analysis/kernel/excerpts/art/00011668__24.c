/* 00011668 _24 */

void _24(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = 0;
  do {
    *(undefined4 *)((int)&DAT_00013744 + iVar1 * 0x27) = 0xffffffff;
    puVar2 = (undefined4 *)((int)&DAT_00013700 + iVar1);
    iVar1 = iVar1 + 4;
    *puVar2 = 0;
  } while (iVar1 != 0x20);
  return;
}


