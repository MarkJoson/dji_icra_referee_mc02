/* 00430fec Shooter_HeatCD */

undefined4 Shooter_HeatCD(uint param_1,char param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  
  param_1 = param_1 & 0xff;
  iVar4 = param_1 * 0x24;
  if (0 < *(short_u *)(&DAT_00492248 + iVar4)) {
    uVar5 = *(undefined4 *)(&DAT_0049224c + iVar4);
    uVar1 = __floatsisf();
    iVar2 = __gtsf2(uVar5,uVar1);
    if (0 < iVar2) {
      uVar5 = __subsf3(uVar5,uVar1);
      uVar1 = 2;
      uVar5 = __mulsf3(uVar5,DAT_0044afe0);
      uVar5 = __divsf3(uVar5,DAT_0044afe4);
      *(undefined4 *)(&DAT_00492240 + iVar4) = uVar5;
      goto LAB_0043109c;
    }
  }
  uVar1 = 0;
LAB_0043109c:
  iVar4 = param_1 * 0x24;
  if (param_2 == '\0') {
    uVar5 = __floatunsisf(*(undefined2 *)(&DAT_00492246 + iVar4));
  }
  else {
    uVar5 = __floatunsisf(*(undefined2 *)(&DAT_00492246 + iVar4));
    uVar5 = __addsf3(uVar5,uVar5);
  }
  uVar3 = __floatsisf((&DAT_00492244)[iVar4]);
  uVar5 = __divsf3(uVar5,uVar3);
  uVar5 = __subsf3(*(undefined4 *)(&DAT_0049224c + iVar4),uVar5);
  *(undefined4 *)(&DAT_0049224c + iVar4) = uVar5;
  iVar4 = __ltsf2(*(undefined4 *)(&DAT_0049224c + param_1 * 0x24),0);
  if (iVar4 < 0) {
    *(undefined4 *)(&DAT_0049224c + param_1 * 0x24) = 0;
  }
  return uVar1;
}


