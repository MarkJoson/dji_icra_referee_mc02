/* 0044440c FUN_0044440c (added from Ghidra) */

bool FUN_0044440c(void)

{
  bool bVar1;
  undefined1 uVar3;
  int iVar2;
  undefined8 uVar4;
  
  uVar3 = __fixunsdfsi();
  uVar4 = __floatsidf(uVar3);
  iVar2 = __eqdf2((int)((ulonglong)uVar4 >> 0x20),(int)uVar4);
  if (iVar2 == 0) {
    uVar3 = __fixunsdfsi();
    uVar4 = __floatsidf(uVar3);
    iVar2 = __eqdf2((int)((ulonglong)uVar4 >> 0x20),(int)uVar4);
    bVar1 = iVar2 == 0;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}


