/* 00425874 FUN_00425874 */

void FUN_00425874(void)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  ushort uVar7;
  
  uVar7 = DAT_00491678;
  if (DAT_0049139e != DAT_00491678) {
    DAT_004893dc = get_systemtime_ms(1);
    DAT_0049139e = DAT_00491678;
  }
  uVar6 = DAT_004893dc + 1000;
  uVar2 = get_systemtime_ms(1);
  if (uVar6 < uVar2) {
    if (DAT_0049139c == '\0') {
      DAT_0049139c = '\x02';
    }
  }
  else {
    bVar1 = DAT_0049139c != '\x03';
    DAT_0049139c = '\x01';
    if (bVar1) {
      DAT_0049139c = '\0';
    }
  }
  if (DAT_0049139c == '\x01') {
    FUN_00422af4(1);
    FUN_00423904(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
    DAT_0049139c = '\0';
  }
  else {
    uVar7 = uVar7 & 0xff;
    if (DAT_0049139c == '\x02') {
      FUN_00422af4(1);
      if (0x5f < uVar7) {
        uVar7 = 0x5f;
      }
      FUN_004250b4(LIGHT_GREEN,uVar7);
      DAT_0049139c = '\x03';
    }
  }
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
    FUN_00423904(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if (DAT_0049139c != '\x02') {
    if (DAT_004893d8 == 0xffffffff) {
      uVar3 = get_systemtime_ms(1);
      uVar7 = DAT_00491678;
      uVar3 = __floatunsisf(uVar3);
      uVar4 = __floatsisf(uVar7);
      uVar4 = __divsf3(uVar4,DAT_00449868);
      uVar4 = __mulsf3(uVar4,DAT_004498d8);
      uVar3 = __addsf3(uVar3,uVar4);
      DAT_004893d8 = __fixunssfsi(uVar3);
      FUN_00425384(LIGHT_GREEN,uVar7 & 0xff,1);
    }
    uVar2 = DAT_004893d8;
    iVar5 = get_systemtime_ms(1);
    if (uVar2 < iVar5 - 100U) {
      DAT_004893d8 = 0xffffffff;
    }
  }
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


