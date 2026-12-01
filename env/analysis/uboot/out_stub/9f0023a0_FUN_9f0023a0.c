/* 9f0023a0 FUN_9f0023a0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_9f0023a0(uint *param_1,uint *param_2,uint *param_3,uint *param_4,uint *param_5)

{
  longlong lVar1;
  int iVar2;
  uint uVar3;
  uint extraout_v1;
  uint extraout_v1_00;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint unaff_s5;
  uint uVar7;
  undefined8 uVar8;
  
  iVar2 = FUN_9f002360();
  if (iVar2 == 1) {
    uVar7 = 40000000;
  }
  else {
    uVar7 = 25000000;
  }
  if ((int)(_DAT_b81161c4 << 1) < 0) {
    uVar5 = (_DAT_b81161c4 & 0x7fff) >> 0xd;
    uVar6 = _DAT_b81161c0 & 0x3ffff;
    uVar4 = (_DAT_b81161c0 & 0x7ffffff) >> 0x12;
    uVar3 = _DAT_b81161c0 >> 0x1b;
    iVar2 = 0x40000;
  }
  else {
    uVar6 = (_DAT_b8050048 & 0xfff) >> 6;
    if ((int)_DAT_b8050048 < 0) {
      uVar6 = _DAT_b8050000 & 0x3f;
    }
    uVar4 = (_DAT_b8050000 & 0xfff) >> 6;
    uVar3 = (_DAT_b8050000 & 0x1ffff) >> 0xc;
    uVar5 = (_DAT_b8050000 & 0x3fffff) >> 0x13;
    iVar2 = 0x40;
  }
  if (uVar3 == 0) {
    uVar3 = 1;
  }
  lVar1 = (ulonglong)uVar4 * (ulonglong)uVar7;
  if (uVar6 != 0) {
    lVar1 = (ulonglong)(iVar2 * uVar4 + uVar6) * (ulonglong)uVar7;
    uVar3 = uVar3 * iVar2;
  }
  uVar8 = FUN_9f002ac0(0,uVar3,uVar5);
  FUN_9f002b10((int)((ulonglong)lVar1 >> 0x20),(int)lVar1,(int)((ulonglong)uVar8 >> 0x20),(int)uVar8
              );
  if ((int)(_DAT_b8116244 << 1) < 0) {
    uVar5 = (_DAT_b8116244 & 0x7fff) >> 0xd;
    uVar6 = _DAT_b8116240 & 0x3ffff;
    uVar4 = (_DAT_b8116240 & 0x7ffffff) >> 0x12;
    uVar3 = _DAT_b8116240 >> 0x1b;
    iVar2 = 0x40000;
  }
  else {
    uVar6 = (_DAT_b8050044 & 0xfffff) >> 10;
    if ((int)_DAT_b8050044 < 0) {
      uVar6 = _DAT_b8050004 & 0x3ff;
    }
    uVar4 = (_DAT_b8050004 & 0xffff) >> 10;
    uVar3 = (_DAT_b8050004 & 0x1fffff) >> 0x10;
    uVar5 = (_DAT_b8050004 & 0x3ffffff) >> 0x17;
    iVar2 = 0x400;
  }
  if (uVar3 == 0) {
    uVar3 = 1;
  }
  lVar1 = (ulonglong)uVar4 * (ulonglong)uVar7;
  if (uVar6 != 0) {
    lVar1 = (ulonglong)(iVar2 * uVar4 + uVar6) * (ulonglong)uVar7;
    uVar3 = uVar3 * iVar2;
  }
  uVar8 = FUN_9f002ac0(0,uVar3,uVar5);
  FUN_9f002b10((int)((ulonglong)lVar1 >> 0x20),(int)lVar1,(int)((ulonglong)uVar8 >> 0x20),(int)uVar8
              );
  uVar6 = uVar7;
  if ((_DAT_b8050008 & 4) == 0) {
    uVar4 = ((_DAT_b8050008 & 0x3ff) >> 5) + 1;
    if ((int)(_DAT_b8050008 << 0xb) < 0) {
      uVar6 = extraout_v1 / uVar4;
      if (uVar4 == 0) {
        trap(7);
      }
    }
    else {
      uVar6 = extraout_v1_00 / uVar4;
      if (uVar4 == 0) {
        trap(7);
      }
    }
  }
  uVar4 = uVar7;
  if ((_DAT_b8050008 & 8) == 0) {
    uVar3 = ((_DAT_b8050008 & 0x7fff) >> 10) + 1;
    if ((int)(_DAT_b8050008 << 10) < 0) {
      uVar4 = extraout_v1_00 / uVar3;
      if (uVar3 == 0) {
        trap(7);
      }
    }
    else {
      uVar4 = extraout_v1 / uVar3;
      if (uVar3 == 0) {
        trap(7);
      }
    }
  }
  uVar3 = uVar7;
  if ((_DAT_b8050008 & 0x10) == 0) {
    uVar5 = ((_DAT_b8050008 & 0xfffff) >> 0xf) + 1;
    if ((int)(_DAT_b8050008 << 7) < 0) {
      uVar3 = extraout_v1_00 / uVar5;
      if (uVar5 == 0) {
        trap(7);
      }
    }
    else {
      uVar3 = extraout_v1 / uVar5;
      if (uVar5 == 0) {
        trap(7);
      }
    }
  }
  if (param_4 != (uint *)0x0) {
    iVar2 = (_DAT_bf000004 & 0x3f) + 1;
    unaff_s5 = uVar3 / (uint)(iVar2 * 2);
    if (iVar2 == 0) {
      trap(7);
    }
    _DAT_bf000000 = _DAT_bf000000 & 0xfffffffe;
  }
  if (param_1 != (uint *)0x0) {
    *param_1 = uVar6;
  }
  if (param_2 != (uint *)0x0) {
    *param_2 = uVar4;
  }
  if (param_3 != (uint *)0x0) {
    *param_3 = uVar3;
  }
  if (param_4 != (uint *)0x0) {
    *param_4 = unaff_s5;
  }
  if (param_5 != (uint *)0x0) {
    *param_5 = uVar7;
  }
  return;
}


