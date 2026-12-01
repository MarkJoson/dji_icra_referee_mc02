/* 8001122c FUN_8001122c */

undefined4 FUN_8001122c(uint param_1,uint param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  if ((param_1 <= param_2) &&
     (puVar4 = (uint *)(DAT_8002ac0c + 0x20), *(int *)(DAT_8002ac0c + 8) != 0xffffff)) {
    uVar3 = (*(uint *)(DAT_8002ac0c + 0x20) + *(int *)(DAT_8002ac0c + 0xc)) - 1;
    iVar6 = *(ushort *)(DAT_8002ac0c + 0x1a) - 1;
    iVar7 = (int)(short)iVar6;
    iVar8 = -1;
    iVar9 = -1;
    for (iVar1 = 0; iVar1 < (int)(uint)*(ushort *)(DAT_8002ac0c + 0x1a); iVar1 = iVar1 + 1) {
      if (iVar1 == iVar7) {
        uVar5 = uVar3;
      }
      else {
        uVar5 = puVar4[1] - 1;
      }
      if ((param_1 <= uVar5) && (*puVar4 <= param_2)) {
        if (param_1 == *puVar4) {
          iVar9 = iVar1;
        }
        if (param_2 == uVar5) {
          iVar8 = iVar1;
        }
      }
      puVar4 = puVar4 + 1;
    }
    if (iVar9 == -1) {
      if ((*(uint *)(DAT_8002ac0c + 0x20) <= param_1) && (param_1 < uVar3)) {
        iVar8 = DAT_8002abbc + 0x70d8;
        goto LAB_80011410;
      }
      if (iVar8 != -1) {
        iVar8 = DAT_8002abbc + 0x7100;
        goto LAB_80011410;
      }
    }
    else {
      if ((iVar8 == -1) && (iVar8 = iVar7, param_2 <= uVar3)) {
        iVar8 = DAT_8002abbc + 0x7090;
        goto LAB_80011410;
      }
      if (iVar8 < iVar9) {
        iVar8 = DAT_8002abbc + 0x70b4;
        goto LAB_80011410;
      }
      if (iVar8 - iVar9 != -1) {
        if (iVar8 != iVar6) {
          uVar3 = *(int *)(DAT_8002ac0c + (iVar8 + 9) * 4) - 1;
        }
        FUN_8001729c(DAT_8002abbc + 0x7140,*(undefined4 *)(DAT_8002ac0c + (iVar9 + 8) * 4),uVar3,1);
        uVar2 = FUN_8001fed8(DAT_8002ac0c,iVar9,iVar8);
        FUN_8001729c(DAT_8002abbc + 0x7174,(iVar8 - iVar9) + 1);
        return uVar2;
      }
    }
  }
  iVar8 = DAT_8002abbc + 0x718c;
LAB_80011410:
  FUN_8001730c(iVar8);
  return 1;
}


