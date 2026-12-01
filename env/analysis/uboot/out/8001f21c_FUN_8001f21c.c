/* 8001f21c FUN_8001f21c */

void FUN_8001f21c(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  
  iVar2 = 0xb0;
  iVar4 = DAT_8002abb4 + -0x4400;
  do {
    FUN_8001f1a4(iVar2,0);
    FUN_8001f1a4(0x10,0);
    FUN_8001f1a4(2,0);
    iVar3 = 0;
    puVar5 = (undefined1 *)(iVar4 + iVar2);
    puVar1 = puVar5;
    do {
      FUN_8001f1a4(*puVar1,1);
      iVar3 = iVar3 + 8;
      puVar1 = puVar5 + iVar3;
    } while (iVar3 != 0x400);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 0xb8);
  return;
}


