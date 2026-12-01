/* 800136b0 FUN_800136b0 */

undefined4 FUN_800136b0(int param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  char cVar6;
  code *pcVar7;
  uint uVar8;
  undefined1 auStack_30 [20];
  
  if ((param_3 < 3) || (param_3 == 4)) {
LAB_80013784:
    pcVar7 = (code *)PTR_FUN_8002abec;
LAB_80013874:
    (*pcVar7)(param_1);
    uVar2 = 1;
  }
  else {
    uVar2 = FUN_80011ee8(*param_4,4);
    uVar3 = FUN_80013620(param_4[2],uVar2);
    if (param_3 == 3) {
      FUN_800232a8(auStack_30,DAT_8002abbc + 0x7c28,uVar3);
      uVar2 = param_4[1];
    }
    else {
      if ((param_3 != 5) || (iVar4 = FUN_80022544(param_4[3]), iVar4 != 1)) goto LAB_80013784;
      uVar5 = FUN_80013620(param_4[4],uVar2);
      cVar1 = *(char *)param_4[3];
      if (cVar1 == '+') {
        uVar8 = uVar5 + uVar3;
      }
      else if (cVar1 < ',') {
        if (cVar1 == '&') {
          uVar8 = uVar5 & uVar3;
        }
        else if (cVar1 == '*') {
          uVar8 = uVar5 * uVar3;
        }
        else {
          if (cVar1 != '%') goto LAB_8001386c;
          uVar8 = uVar3 % uVar5;
          if (uVar5 == 0) {
            trap(7);
          }
        }
      }
      else if (cVar1 == '/') {
        uVar8 = uVar3 / uVar5;
        if (uVar5 == 0) {
          trap(7);
        }
      }
      else {
        if (cVar1 < '0') {
          uVar8 = uVar3 - uVar5;
          cVar6 = '-';
        }
        else {
          uVar8 = uVar5 ^ uVar3;
          if (cVar1 == '^') goto LAB_8001388c;
          uVar8 = uVar5 | uVar3;
          cVar6 = '|';
        }
        if (cVar1 != cVar6) {
LAB_8001386c:
          param_1 = DAT_8002abbc + 0x7c2c;
          pcVar7 = (code *)PTR_FUN_8002abf8;
          goto LAB_80013874;
        }
      }
LAB_8001388c:
      FUN_800232a8(auStack_30,DAT_8002abbc + 0x7c28,uVar8);
      uVar2 = param_4[1];
    }
    FUN_80013484(uVar2,auStack_30);
    uVar2 = 0;
  }
  return uVar2;
}


