/* 0044437c FUN_0044437c (added from Ghidra) */

bool FUN_0044437c(void)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 uVar4;
  
  uVar2 = __fixdfsi();
  uVar4 = __floatsidf(uVar2);
  iVar3 = __eqdf2((int)((ulonglong)uVar4 >> 0x20),(int)uVar4);
  if (iVar3 == 0) {
    uVar2 = __fixdfsi();
    uVar4 = __floatsidf(uVar2);
    iVar3 = __eqdf2((int)((ulonglong)uVar4 >> 0x20),(int)uVar4);
    bVar1 = iVar3 == 0;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}


