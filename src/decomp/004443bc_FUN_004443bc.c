/* 004443bc FUN_004443bc (added from Ghidra) */

bool FUN_004443bc(void)

{
  bool bVar1;
  int iVar2;
  undefined8 uVar3;
  
  uVar3 = __fixdfdi();
  uVar3 = __floatdidf((int)((ulonglong)uVar3 >> 0x20),(int)uVar3);
  iVar2 = __eqdf2((int)((ulonglong)uVar3 >> 0x20),(int)uVar3);
  if (iVar2 == 0) {
    uVar3 = __fixdfdi();
    uVar3 = __floatdidf((int)((ulonglong)uVar3 >> 0x20),(int)uVar3);
    iVar2 = __eqdf2((int)((ulonglong)uVar3 >> 0x20),(int)uVar3);
    bVar1 = iVar2 == 0;
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}


