/* 80010598 FUN_80010598 */

bool FUN_80010598(int param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  
  FUN_8001729c(DAT_8002abbc + 0x6b38,0xe,DAT_8002abbc + 0x6c3c);
  iVar1 = DAT_8002abe0;
  if (param_1 == 0) {
    iVar4 = *(int *)(DAT_8002abe0 + 4);
    *(undefined4 *)(DAT_8002abe0 + 4) = 0;
    iVar2 = FUN_80022320(iVar1,0x40);
    if (iVar2 == iVar4) {
      FUN_80017250(DAT_8002abbc + 0x6c54);
    }
    else {
      FUN_80017250(DAT_8002abbc + 0x6c4c);
    }
    bVar3 = iVar2 != iVar4;
    *(int *)(iVar1 + 4) = iVar4;
  }
  else {
    FUN_80017250(DAT_8002abbc + 0x6c5c);
    bVar3 = false;
  }
  return bVar3;
}


