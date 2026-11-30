/* 00444020 FUN_00444020 */

undefined4 FUN_00444020(int param_1)

{
  size_t sVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  uint uVar11;
  
  if (*(char **)(param_1 + 8) == (char *)0x0) {
    return 0;
  }
  sVar1 = strlen(*(char **)(param_1 + 8));
  if (0x1e < sVar1) {
    return 0;
  }
  uVar11 = (uint)*(byte *)(param_1 + 0xc);
  if (uVar11 == 0xff) {
    return 0;
  }
  uVar8 = *(undefined4 *)(param_1 + 0x14);
  uVar7 = *(undefined4 *)(param_1 + 0x10);
  uVar6 = *(undefined4 *)(param_1 + 0x1c);
  uVar5 = *(undefined4 *)(param_1 + 0x18);
  iVar2 = __gtdf2(uVar7,uVar8,uVar5,uVar6);
  if (0 < iVar2) {
    return 0;
  }
  switch(uVar11) {
  case 0:
  case 10:
    uVar9 = DAT_00474a58;
    uVar10 = DAT_00474a5c;
    break;
  case 1:
    uVar9 = DAT_00474a60;
    uVar10 = DAT_00474a64;
    break;
  case 2:
    uVar9 = DAT_00474a68;
    uVar10 = DAT_00474a6c;
    break;
  case 3:
    uVar9 = DAT_00474a70;
    uVar10 = DAT_00474a74;
    break;
  case 4:
    uVar3 = DAT_00474a80;
    uVar4 = DAT_00474a84;
    uVar9 = DAT_00474a78;
    uVar10 = DAT_00474a7c;
    goto LAB_004441bc;
  case 5:
    uVar3 = DAT_00474a90;
    uVar4 = DAT_00474a94;
    uVar9 = DAT_00474a88;
    uVar10 = DAT_00474a8c;
    goto LAB_004441bc;
  case 6:
  case 8:
    uVar3 = DAT_00474a50;
    uVar4 = DAT_00474a54;
    uVar9 = DAT_00474a48;
    uVar10 = DAT_00474a4c;
    goto LAB_004441bc;
  case 7:
  case 9:
    uVar3 = DAT_00474a40;
    uVar4 = DAT_00474a44;
    uVar9 = DAT_00474a38;
    uVar10 = DAT_00474a3c;
    goto LAB_004441bc;
  default:
    uVar9 = 0;
    uVar10 = 0;
  }
  uVar3 = 0;
  uVar4 = 0;
LAB_004441bc:
  iVar2 = __ltdf2(uVar7,uVar8,uVar3,uVar4);
  if (((iVar2 < 0) || (iVar2 = __gtdf2(uVar5,uVar6,uVar9,uVar10), 0 < iVar2)) || (10 < uVar11)) {
    return 0;
  }
                    /* WARNING: Could not emulate address calculation at 0x004441fc */
                    /* WARNING: Treating indirect jump as call */
  uVar5 = (*(code *)(&PTR_LAB_0047499c)[uVar11])();
  return uVar5;
}


