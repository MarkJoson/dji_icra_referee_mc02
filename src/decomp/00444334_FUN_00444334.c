/* 00444334 FUN_00444334 (added from Ghidra) */

bool FUN_00444334(void)

{
  bool bVar1;
  short sVar3;
  int iVar2;
  undefined8 uVar4;
  
  sVar3 = __fixdfsi();
  uVar4 = __floatsidf((int)sVar3);
  iVar2 = __eqdf2((int)((ulonglong)uVar4 >> 0x20),(int)uVar4);
  if (iVar2 == 0) {
    sVar3 = __fixdfsi();
    uVar4 = __floatsidf((int)sVar3);
    iVar2 = __eqdf2((int)((ulonglong)uVar4 >> 0x20),(int)uVar4);
    bVar1 = iVar2 == 0;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}


