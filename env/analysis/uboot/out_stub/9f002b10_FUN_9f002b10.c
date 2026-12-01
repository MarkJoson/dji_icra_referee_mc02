/* 9f002b10 FUN_9f002b10 */

undefined8 FUN_9f002b10(uint param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  if (param_3 == 0) {
    uVar2 = LZCOUNT(param_4);
    if (param_4 <= param_1) {
      if (param_4 == 0) {
        param_4 = 1 / 0;
        trap(7);
      }
      uVar2 = LZCOUNT(param_4);
      if (uVar2 == 0) {
        param_1 = param_1 - param_4;
        uVar6 = 1;
      }
      else {
        param_4 = param_4 << (uVar2 & 0x1f);
        uVar6 = param_1 >> (0x20 - uVar2 & 0x1f);
        uVar7 = param_4 >> 0x10;
        uVar3 = uVar6 / uVar7;
        if (uVar7 == 0) {
          trap(7);
        }
        uVar4 = param_2 >> (0x20 - uVar2 & 0x1f) | param_1 << (uVar2 & 0x1f);
        param_2 = param_2 << (uVar2 & 0x1f);
        if (uVar7 == 0) {
          trap(7);
        }
        uVar6 = uVar4 >> 0x10 | uVar6 % uVar7 << 0x10;
        uVar2 = uVar3 * (param_4 & 0xffff);
        uVar8 = uVar3;
        if (uVar6 < uVar2) {
          uVar6 = uVar6 + param_4;
          uVar8 = uVar3 - 1;
          if ((param_4 <= uVar6) && (uVar6 < uVar2)) {
            uVar8 = uVar3 - 2;
            uVar6 = uVar6 + param_4;
          }
        }
        uVar3 = (uVar6 - uVar2) / uVar7;
        if (uVar7 == 0) {
          trap(7);
        }
        if (uVar7 == 0) {
          trap(7);
        }
        uVar9 = uVar3 * (param_4 & 0xffff);
        param_1 = (uVar6 - uVar2) % uVar7 << 0x10 | uVar4 & 0xffff;
        uVar6 = uVar3;
        if (param_1 < uVar9) {
          param_1 = param_1 + param_4;
          uVar6 = uVar3 - 1;
          if ((param_4 <= param_1) && (param_1 < uVar9)) {
            uVar6 = uVar3 - 2;
            param_1 = param_1 + param_4;
          }
        }
        param_1 = param_1 - uVar9;
        uVar6 = uVar6 | uVar8 << 0x10;
      }
      uVar2 = param_4 >> 0x10;
      uVar7 = param_1 / uVar2;
      if (uVar2 == 0) {
        trap(7);
      }
      if (uVar2 == 0) {
        trap(7);
      }
      uVar8 = param_1 % uVar2 << 0x10 | param_2 >> 0x10;
      uVar3 = uVar7 * (param_4 & 0xffff);
      uVar4 = uVar7;
      if (uVar8 < uVar3) {
        uVar8 = uVar8 + param_4;
        uVar4 = uVar7 - 1;
        if ((param_4 <= uVar8) && (uVar8 < uVar3)) {
          uVar4 = uVar7 - 2;
          uVar8 = uVar8 + param_4;
        }
      }
      uVar9 = (uVar8 - uVar3) / uVar2;
      if (uVar2 == 0) {
        trap(7);
      }
      if (uVar2 == 0) {
        trap(7);
      }
      uVar3 = (uVar8 - uVar3) % uVar2 << 0x10 | param_2 & 0xffff;
      uVar2 = uVar9 * (param_4 & 0xffff);
      uVar7 = uVar9;
      if (uVar3 < uVar2) {
        uVar3 = uVar3 + param_4;
        uVar7 = uVar9 - 1;
        if ((param_4 <= uVar3) && (uVar3 < uVar2)) {
          uVar7 = uVar9 - 2;
        }
      }
      uVar7 = uVar7 | uVar4 << 0x10;
      goto LAB_9f002f48;
    }
    if (uVar2 != 0) {
      param_4 = param_4 << (uVar2 & 0x1f);
      param_1 = param_2 >> (-uVar2 & 0x1f) | param_1 << (uVar2 & 0x1f);
      param_2 = param_2 << (uVar2 & 0x1f);
    }
    uVar2 = param_4 >> 0x10;
    uVar7 = param_1 / uVar2;
    if (uVar2 == 0) {
      trap(7);
    }
    if (uVar2 == 0) {
      trap(7);
    }
    uVar4 = param_1 % uVar2 << 0x10 | param_2 >> 0x10;
    uVar6 = uVar7 * (param_4 & 0xffff);
    uVar3 = uVar7;
    if (uVar4 < uVar6) {
      uVar4 = uVar4 + param_4;
      uVar3 = uVar7 - 1;
      if ((param_4 <= uVar4) && (uVar4 < uVar6)) {
        uVar3 = uVar7 - 2;
        uVar4 = uVar4 + param_4;
      }
    }
    uVar8 = (uVar4 - uVar6) / uVar2;
    if (uVar2 == 0) {
      trap(7);
    }
    if (uVar2 == 0) {
      trap(7);
    }
    uVar6 = (uVar4 - uVar6) % uVar2 << 0x10 | param_2 & 0xffff;
    uVar2 = uVar8 * (param_4 & 0xffff);
    uVar7 = uVar8;
    if (uVar6 < uVar2) {
      uVar6 = uVar6 + param_4;
      uVar7 = uVar8 - 1;
      if ((param_4 <= uVar6) && (uVar6 < uVar2)) {
        uVar7 = uVar8 - 2;
      }
    }
    uVar7 = uVar7 | uVar3 << 0x10;
  }
  else {
    uVar2 = LZCOUNT(param_3);
    if (param_1 < param_3) {
      uVar6 = 0;
      uVar7 = 0;
      goto LAB_9f002f48;
    }
    if (uVar2 == 0) {
      if (param_3 < param_1) {
        uVar6 = 0;
        uVar7 = 1;
        goto LAB_9f002f48;
      }
      uVar7 = param_2 < param_4 ^ 1;
    }
    else {
      uVar3 = 0x20 - uVar2;
      uVar6 = param_4 >> (uVar3 & 0x1f) | param_3 << (uVar2 & 0x1f);
      uVar4 = param_1 >> (uVar3 & 0x1f);
      uVar7 = uVar6 >> 0x10;
      uVar8 = uVar4 / uVar7;
      if (uVar7 == 0) {
        trap(7);
      }
      uVar3 = param_2 >> (uVar3 & 0x1f) | param_1 << (uVar2 & 0x1f);
      if (uVar7 == 0) {
        trap(7);
      }
      uVar5 = uVar4 % uVar7 << 0x10 | uVar3 >> 0x10;
      uVar4 = uVar8 * (uVar6 & 0xffff);
      uVar9 = uVar8;
      if (uVar5 < uVar4) {
        uVar5 = uVar5 + uVar6;
        uVar9 = uVar8 - 1;
        if ((uVar6 <= uVar5) && (uVar5 < uVar4)) {
          uVar9 = uVar8 - 2;
          uVar5 = uVar5 + uVar6;
        }
      }
      uVar8 = (uVar5 - uVar4) / uVar7;
      if (uVar7 == 0) {
        trap(7);
      }
      if (uVar7 == 0) {
        trap(7);
      }
      uVar4 = (uVar5 - uVar4) % uVar7 << 0x10 | uVar3 & 0xffff;
      uVar3 = uVar8 * (uVar6 & 0xffff);
      uVar7 = uVar8;
      if (uVar4 < uVar3) {
        uVar4 = uVar4 + uVar6;
        uVar7 = uVar8 - 1;
        if ((uVar6 <= uVar4) && (uVar4 < uVar3)) {
          uVar7 = uVar8 - 2;
          uVar4 = uVar4 + uVar6;
        }
      }
      uVar7 = uVar7 | uVar9 << 0x10;
      lVar1 = (ulonglong)uVar7 * (ulonglong)(param_4 << (uVar2 & 0x1f));
      uVar8 = (uint)((ulonglong)lVar1 >> 0x20);
      if ((uVar8 <= uVar4 - uVar3) &&
         ((uVar6 = 0, uVar8 != uVar4 - uVar3 || ((uint)lVar1 <= param_2 << (uVar2 & 0x1f)))))
      goto LAB_9f002f48;
      uVar7 = uVar7 - 1;
    }
  }
  uVar6 = 0;
LAB_9f002f48:
  return CONCAT44(uVar7,uVar6);
}


