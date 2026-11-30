/* 00430c30 Shooter_DetectShoot */

uint Shooter_DetectShoot(uint param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  
  uVar7 = param_1 & 0xff;
  iVar1 = uVar7 * 0x24;
  uVar2 = __floatsisf((int)*(short_u *)(&DAT_00492248 + iVar1));
  uVar2 = __addsf3(uVar2,uVar2);
  iVar3 = __gtsf2(*(undefined4 *)(param_2 + 2),0);
  if (iVar3 < 1) {
    return 0;
  }
  uVar8 = *(undefined4 *)(&DAT_00492250 + iVar1);
  if ((param_1 & 1) == 0) {
    uVar4 = __addsf3(*(undefined4 *)(&DAT_0049224c + iVar1),DAT_004472d0);
    *(undefined4 *)(&DAT_0049224c + iVar1) = uVar4;
    iVar3 = __gtsf2(uVar8,0);
    if (iVar3 < 1) goto LAB_00430ce0;
    uVar4 = *(undefined4 *)(param_2 + 2);
    iVar3 = __gtsf2(uVar4,uVar8);
    if (iVar3 < 1) goto LAB_00430ce0;
    uVar8 = __subsf3(uVar4,uVar8);
    *(undefined4 *)(param_2 + 2) = uVar8;
    uVar4 = __floatsisf((&DAT_00492258)[iVar1]);
    iVar3 = __gesf2(uVar8,uVar4);
    if (-1 < iVar3) {
LAB_00430df4:
      uVar5 = (&DAT_00492259)[iVar1];
      goto LAB_00430e50;
    }
    uVar4 = __floatsisf((&DAT_00492256)[iVar1]);
    iVar3 = __gesf2(uVar8,uVar4);
    if (-1 < iVar3) goto LAB_00430e20;
LAB_00430e2c:
    uVar4 = __floatsisf((&DAT_00492254)[iVar1]);
    iVar3 = __gtsf2(uVar8,uVar4);
    if (0 < iVar3) {
      uVar5 = (&DAT_00492255)[iVar1];
      goto LAB_00430e50;
    }
LAB_00430e5c:
    uVar6 = 1;
  }
  else {
    uVar4 = __addsf3(*(undefined4 *)(&DAT_0049224c + iVar1),DAT_00449868);
    *(undefined4 *)(&DAT_0049224c + iVar1) = uVar4;
    iVar3 = __gtsf2(uVar8,0);
    if (0 < iVar3) {
      uVar4 = *(undefined4 *)(param_2 + 2);
      iVar3 = __gtsf2(uVar4,uVar8);
      if (0 < iVar3) {
        uVar8 = __subsf3(uVar4,uVar8);
        *(undefined4 *)(param_2 + 2) = uVar8;
        uVar8 = __mulsf3(uVar8,DAT_00449868);
        uVar8 = __divsf3(uVar8,*(undefined4 *)(&DAT_00492250 + iVar1));
        *(undefined4 *)(param_2 + 2) = uVar8;
        uVar4 = __floatsisf((&DAT_00492258)[iVar1]);
        iVar3 = __gtsf2(uVar8,uVar4);
        if (0 < iVar3) goto LAB_00430df4;
        uVar4 = __floatsisf((&DAT_00492256)[iVar1]);
        iVar3 = __gtsf2(uVar8,uVar4);
        if (iVar3 < 1) goto LAB_00430e2c;
LAB_00430e20:
        uVar5 = (&DAT_00492257)[iVar1];
LAB_00430e50:
        uVar8 = __floatunsisf(uVar5);
        *(undefined4 *)(&DAT_00492240 + iVar1) = uVar8;
        goto LAB_00430e5c;
      }
    }
LAB_00430ce0:
    uVar6 = 0;
  }
  iVar3 = __gtsf2(uVar2,0);
  iVar1 = uVar7 * 0x24;
  if (0 < iVar3) {
    uVar8 = *(undefined4 *)(&DAT_0049224c + iVar1);
    iVar3 = __gtsf2(uVar8,uVar2);
    if (0 < iVar3) {
      uVar6 = uVar6 | 2;
      uVar4 = __floatsisf((int)*(short_u *)(&DAT_00492248 + iVar1));
      uVar8 = __subsf3(uVar8,uVar4);
      uVar8 = __divsf3(uVar8,DAT_0044afe4);
      *(undefined4 *)(&DAT_00492240 + iVar1) = uVar8;
      *(undefined4 *)(&DAT_0049224c + iVar1) = uVar2;
    }
  }
  iVar1 = uVar7 * 0x24;
  if (*(short_u *)(&DAT_0049225a + iVar1) < 1) {
    return uVar6;
  }
  uVar8 = *(undefined4 *)(param_2 + 6);
  uVar2 = __floatsisf();
  iVar3 = __gtsf2(uVar8,uVar2);
  if (iVar3 < 1) {
    return uVar6;
  }
  uVar2 = __subsf3(uVar8,uVar2);
  *(undefined4 *)(param_2 + 6) = uVar2;
  uVar8 = __floatsisf((&DAT_00492260)[iVar1]);
  iVar3 = __gesf2(uVar2,uVar8);
  if (iVar3 < 0) {
    uVar8 = __floatsisf((&DAT_0049225e)[iVar1]);
    iVar3 = __gesf2(uVar2,uVar8);
    if (iVar3 < 0) {
      uVar8 = __floatsisf((&DAT_0049225c)[iVar1]);
      iVar3 = __gtsf2(uVar2,uVar8);
      if (iVar3 < 1) goto LAB_00430fac;
      uVar5 = (&DAT_0049225d)[iVar1];
    }
    else {
      uVar5 = (&DAT_0049225f)[iVar1];
    }
  }
  else {
    uVar5 = (&DAT_00492261)[iVar1];
  }
  uVar2 = __floatunsisf(uVar5);
  uVar2 = __addsf3(*(undefined4 *)(&DAT_00492240 + iVar1),uVar2);
  *(undefined4 *)(&DAT_00492240 + iVar1) = uVar2;
LAB_00430fac:
  return uVar6 | 4;
}


