/* 8001f734 FUN_8001f734 */

void FUN_8001f734(void)

{
  undefined *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  char cVar6;
  
  FUN_8001f308(0);
  puVar1 = PTR_DAT_8002ae68;
  uVar3 = 0;
  uVar5 = 0;
  do {
    for (iVar2 = 0; iVar2 != 0x80; iVar2 = iVar2 + 1) {
      cVar6 = puVar1[iVar2 * 8 + uVar5];
      uVar4 = 0;
      do {
        FUN_8001f38c((int)(char)iVar2,uVar4 + uVar3 & 0xff,cVar6 < '\0');
        uVar4 = uVar4 + 1 & 0xff;
        cVar6 = cVar6 << 1;
      } while (uVar4 != 8);
    }
    uVar3 = uVar3 + 8 & 0xff;
    uVar5 = uVar3 >> 3;
  } while (uVar3 != 0x40);
  FUN_8001f21c();
  return;
}


