/* 80020178 FUN_80020178 */

/* WARNING: Removing unreachable block (ram,0x80020540) */
/* WARNING: Removing unreachable block (ram,0x80020518) */
/* WARNING: Removing unreachable block (ram,0x80020504) */
/* WARNING: Removing unreachable block (ram,0x8002052c) */
/* WARNING: Removing unreachable block (ram,0x80020554) */

void FUN_80020178(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  int *in_k0;
  undefined1 auStack_50 [24];
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28 [3];
  
  iVar10 = *in_k0;
  iVar3 = FUN_80020168();
  iVar1 = DAT_8002abb4;
  if (iVar3 != 0) {
    FUN_800173a4(DAT_8002abb4 + -0x67e4);
  }
  FUN_8001729c(iVar1 + -0x67c8,DAT_8002abb4 + -0x67c0,DAT_8002abb4 + -0x67b8);
  FUN_800200f0(auStack_50);
  FUN_8001729c(iVar1 + -0x67c8,DAT_8002abb4 + -0x67a8,auStack_50);
  FUN_80021f30(auStack_50);
  FUN_8001729c(iVar1 + -0x67c8,DAT_8002abb4 + -0x67a0,auStack_50);
  iVar1 = DAT_8002abb4;
  FUN_8001729c(DAT_8002abb4 + -0x6798,DAT_8002abb4 + -0x6790);
  iVar3 = DAT_8002abb4;
  FUN_800223a0(*(undefined4 *)(iVar10 + 0x1c),DAT_8002abb4 + -0x7b54);
  iVar4 = FUN_8002138c();
  if (iVar4 == 2) {
    iVar4 = DAT_8002abb4 + -0x6778;
  }
  else if (iVar4 == 4) {
    iVar4 = DAT_8002abb4 + -0x6788;
  }
  else {
    if (iVar4 != 1) goto LAB_8002030c;
    iVar4 = DAT_8002abb4 + -0x6780;
  }
  FUN_80017250(iVar4);
LAB_8002030c:
  uVar5 = FUN_800213b8();
  FUN_8001729c(DAT_8002abb4 + -0x6770,uVar5);
  uVar5 = FUN_800213d4();
  uVar6 = FUN_800213f8();
  uVar7 = FUN_80021408();
  uVar8 = FUN_80021418();
  FUN_8001729c(DAT_8002abb4 + -0x6768,uVar5,uVar6,uVar7,uVar8);
  FUN_8001729c(iVar1 + -0x6798,DAT_8002abb4 + -0x6758);
  piVar2 = DAT_8002ac0c;
  iVar1 = DAT_8002abb4;
  if (DAT_8002ac0c[3] != 0) {
    FUN_800223a0(DAT_8002ac0c[3],iVar3 + -0x7b54);
    if (*piVar2 != 0) {
      FUN_8001729c(DAT_8002abb4 + -0x6750);
    }
    if (piVar2[1] != 0) {
      FUN_8001729c(DAT_8002abb4 + -0x6750);
    }
    FUN_80017250(iVar1 + -0x7a50);
  }
  uVar9 = (uint)*(byte *)(iVar10 + 0xd);
  FUN_8001729c(DAT_8002abb4 + -0x674c,DAT_8002abb4 + -0x6728,*(undefined1 *)(iVar10 + 8),
               *(undefined1 *)(iVar10 + 9),*(undefined1 *)(iVar10 + 10),
               *(undefined1 *)(iVar10 + 0xb),*(undefined1 *)(iVar10 + 0xc),uVar9);
  iVar3 = iVar1 + -0x7a50;
  if (*(int *)(DAT_8002abb4 + -0x3f50) != 0) {
    iVar3 = DAT_8002abb4 + -0x6720;
  }
  FUN_80017250(iVar3);
  FUN_8001729c(DAT_8002abb4 + -0x6714,DAT_8002abb4 + -0x66f8);
  FUN_80020760(&local_2c,&local_30,local_28,&local_34,&local_38);
  local_2c = local_2c / 1000000;
  local_30 = local_30 / 1000000;
  local_28[0] = local_28[0] / 1000000;
  local_34 = local_34 / 1000000;
  local_38 = local_38 / 1000000;
  FUN_8001729c(DAT_8002abb4 + -0x66f0,DAT_8002abb4 + -0x6848,local_2c,local_30,local_28[0],local_34,
               local_38,uVar9);
  FUN_80017250(iVar1 + -0x7a50);
  return;
}


