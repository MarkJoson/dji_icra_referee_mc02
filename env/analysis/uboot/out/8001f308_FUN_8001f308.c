/* 8001f308 FUN_8001f308 */

void FUN_8001f308(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_8002abb4 + -0x4350;
  iVar3 = DAT_8002abb4 + -0x4348;
  iVar2 = 0;
  do {
    do {
      if (param_1 == 1) {
        *(undefined1 *)(iVar1 + iVar2) = 0xff;
      }
      else if (param_1 == 0) {
        *(undefined1 *)(iVar1 + iVar2) = 0;
      }
      else if (param_1 == 2) {
        *(byte *)(iVar1 + iVar2) = ~*(byte *)(iVar1 + iVar2);
      }
      iVar2 = iVar2 + 8;
    } while (iVar2 != 0x400);
    iVar1 = iVar1 + 1;
    iVar2 = 0;
  } while (iVar1 != iVar3);
  return;
}


