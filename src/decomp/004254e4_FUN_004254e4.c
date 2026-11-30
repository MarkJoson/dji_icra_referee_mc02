/* 004254e4 FUN_004254e4 */

void FUN_004254e4(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  
  iVar2 = GameState_GetMaxHP();
  uVar7 = 100;
  if (0 < iVar2) {
    iVar2 = GameState_GetCurHP();
    iVar3 = GameState_GetMaxHP();
    if (iVar3 == 0) {
      trap(0x1c00);
    }
    uVar7 = (iVar2 * 100) / iVar3 & 0xff;
    if (uVar7 == 0) {
      iVar2 = GameState_GetCurHP();
      uVar7 = (uint)(0 < iVar2);
    }
  }
  uVar1 = DAT_004893d4;
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
  }
  else {
    if (DAT_0049162c < 0x15) goto LAB_00425834;
    if ((uVar7 <= DAT_00491398) || (DAT_004893d4 != 0xffffffff)) {
      if ((uVar7 < DAT_00491398) && (DAT_004893d4 == 0xffffffff)) {
        FUN_00425384(LIGHT_GREEN,uVar7,0x1e);
        DAT_00491398 = uVar7;
        uVar4 = get_systemtime_ms(1);
        uVar4 = __floatunsisf(uVar4);
        uVar5 = __floatunsisf(DAT_00491398);
        uVar5 = __divsf3(uVar5,DAT_00449868);
        uVar5 = __mulsf3(uVar5,DAT_004498d8);
        uVar5 = __mulsf3(uVar5,DAT_004498d8);
        uVar4 = __addsf3(uVar4,uVar5);
        DAT_004893d4 = __fixunssfsi(uVar4);
      }
      else if ((((uVar7 <= DAT_00491398) || (uVar6 = get_systemtime_ms(1), uVar1 <= uVar6)) &&
               (uVar1 = DAT_004893d4, uVar7 < DAT_00491398)) &&
              (uVar6 = get_systemtime_ms(1), uVar6 < uVar1)) {
        FUN_00425384(LIGHT_GREEN,uVar7,0x1e);
        DAT_00491398 = uVar7;
        uVar4 = get_systemtime_ms(1);
        uVar4 = __floatunsisf(uVar4);
        uVar5 = __floatunsisf(DAT_00491398);
        uVar5 = __divsf3(uVar5,DAT_00449868);
        uVar5 = __mulsf3(uVar5,DAT_004498d8);
        uVar5 = __mulsf3(uVar5,DAT_004498d8);
        uVar4 = __addsf3(uVar4,uVar5);
        DAT_004893d4 = __fixunssfsi(uVar4);
        FUN_004250b4(DAT_004913c4,uVar7);
      }
    }
    else {
      FUN_00425384(LIGHT_GREEN,uVar7,0x1e);
      DAT_00491398 = uVar7;
      uVar4 = get_systemtime_ms(1);
      uVar4 = __floatunsisf(uVar4);
      uVar5 = __floatunsisf(DAT_00491398);
      uVar5 = __divsf3(uVar5,DAT_00449868);
      uVar5 = __mulsf3(uVar5,DAT_004498d8);
      uVar5 = __mulsf3(uVar5,DAT_004498d8);
      uVar4 = __addsf3(uVar4,uVar5);
      DAT_004893d4 = __fixunssfsi(uVar4);
    }
    uVar1 = DAT_004893d4;
    iVar2 = get_systemtime_ms(1);
    if (uVar1 < iVar2 - 100U) {
      FUN_004250b4(DAT_004913c4,uVar7);
      DAT_004893d4 = 0xffffffff;
      goto LAB_00425834;
    }
    if ((DAT_00491398 != uVar7) || (DAT_004893d4 != 0xffffffff)) {
      DAT_00491394 = 0;
      goto LAB_00425834;
    }
    DAT_00491394 = DAT_00491394 + 1;
    if (DAT_00491394 < 10) goto LAB_00425834;
  }
  FUN_004250b4(DAT_004913c4,uVar7);
LAB_00425834:
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


