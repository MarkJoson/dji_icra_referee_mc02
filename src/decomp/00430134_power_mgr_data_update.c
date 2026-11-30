/* 00430134 power_mgr_data_update */

void power_mgr_data_update(uint param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  
  if (param_1 != 0) {
    uVar1 = param_1 & 3;
    uVar2 = param_1 + 3 & 3;
    uVar3 = HOST_ENDIAN_FLOAT((*(int_u *)(param_1 - uVar1) << uVar1 * 8 |
                              param_1 & 0xffffffffU >> (4 - uVar1) * 8) & -1 << (uVar2 + 1) * 8 |
                              *(uint *)((param_1 + 3) - uVar2) >> (3 - uVar2) * 8);
    uVar4 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 4));
    uVar5 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 8));
    uVar6 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0xc));
    uVar7 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x10));
    uVar8 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x14));
    uVar9 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x18));
    uVar10 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x1c));
    uVar11 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x20));
    uVar12 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x24));
    uVar13 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x28));
    DAT_0049223c = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_1 + 0x2c));
    DAT_00492210 = uVar3;
    DAT_00492214 = uVar4;
    DAT_00492218 = uVar5;
    DAT_0049221c = uVar6;
    DAT_00492220 = uVar7;
    DAT_00492224 = uVar8;
    DAT_00492228 = uVar9;
    DAT_0049222c = uVar10;
    DAT_00492230 = uVar11;
    DAT_00492234 = uVar12;
    DAT_00492238 = uVar13;
  }
  return;
}


