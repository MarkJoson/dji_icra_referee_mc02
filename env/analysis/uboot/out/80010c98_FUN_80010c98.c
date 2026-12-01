/* 80010c98 FUN_80010c98 */

undefined4 FUN_80010c98(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  char cVar1;
  bool bVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  undefined4 local_30;
  int *local_2c [2];
  
  local_30 = 0x1000000;
  pcVar3 = (char *)FUN_800134dc(DAT_8002abbc + 0x6de4);
  if (pcVar3 == (char *)0x0) {
    bVar2 = false;
  }
  else {
    bVar2 = *pcVar3 == 'y';
  }
  if (param_3 < 2) {
    iVar4 = *(int *)PTR_DAT_8002abfc;
  }
  else {
    iVar4 = FUN_80022c74(*(undefined4 *)(param_4 + 4),0,0x10);
  }
  FUN_8001729c(DAT_8002abbc + 0x6df0,iVar4);
  FUN_80022660(local_2c,iVar4,4);
  if (local_2c[0] == (int *)0x2000000) {
LAB_80010da4:
    FUN_80010114(iVar4);
    FUN_80022610(DAT_8002abe0,0,0x40);
    iVar7 = DAT_8002abe0;
    *(undefined4 *)(DAT_8002abe0 + 4) = 0;
    *(undefined4 *)(iVar7 + 0x18) = 0;
    *(undefined4 *)(iVar7 + 0x14) = *(undefined4 *)(iVar4 + 0x78);
    *(undefined4 *)(iVar7 + 0xc) = *(undefined4 *)(iVar4 + 0x84);
    *(undefined4 *)(iVar7 + 0x10) = *(undefined4 *)(iVar4 + 0x74);
    *(undefined1 *)(iVar7 + 0x1c) = 5;
    *(undefined1 *)(iVar7 + 0x1d) = 5;
    *(undefined1 *)(iVar7 + 0x1e) = 2;
    *(undefined1 *)(iVar7 + 0x1f) = 3;
    iVar7 = 1;
  }
  else {
    if (local_2c[0] != (int *)0x27051956) {
      if (local_2c[0] != (int *)0x1000000) {
        iVar4 = DAT_8002abbc + 0x6d84;
        goto LAB_80010fc0;
      }
      goto LAB_80010da4;
    }
    FUN_8001067c(iVar4);
    FUN_80022660(DAT_8002abe0,iVar4,0x40);
    iVar7 = 0;
  }
  iVar5 = FUN_80010598(iVar7);
  if (iVar5 == 0) {
    if (iVar7 == 0) {
      piVar6 = (int *)(iVar4 + 0x40);
    }
    else {
      piVar6 = (int *)(iVar4 + 0x200);
    }
    local_2c[0] = piVar6;
    FUN_8001729c(DAT_8002abbc + 0x6b38,0xe,DAT_8002abbc + 0x6dbc);
    iVar4 = DAT_8002abe0;
    if ((iVar7 == 0) && (bVar2)) {
      iVar7 = FUN_80022320(piVar6,*(undefined4 *)(DAT_8002abe0 + 0xc));
      if (iVar7 != *(int *)(iVar4 + 0x18)) {
        FUN_80017250(DAT_8002abbc + 0x6c4c);
        iVar4 = DAT_8002abbc + 0x6dc8;
        goto LAB_80010fc0;
      }
      iVar7 = DAT_8002abbc + 0x6c54;
    }
    else {
      iVar7 = DAT_8002abbc + 0x6c5c;
    }
    FUN_80017250(iVar7);
    FUN_80017250(DAT_8002abb4 + -0x7a50);
    iVar7 = *(int *)(iVar4 + 0xc);
    if (*(char *)(iVar4 + 0x1d) == '\x05') {
      cVar1 = *(char *)(DAT_8002abe0 + 0x1e);
      if (cVar1 != '\x02') {
        if (cVar1 != '\x04') {
          iVar4 = DAT_8002abbc + 0x6e2c;
          goto LAB_80010fc0;
        }
        iVar7 = *local_2c[0];
        piVar6 = local_2c[0];
        local_2c[0] = local_2c[0] + 2;
        while (piVar6 = piVar6 + 1, *piVar6 != 0) {
          local_2c[0] = local_2c[0] + 1;
        }
      }
      if (*(char *)(iVar4 + 0x1f) == '\x03') {
        if (cVar1 == '\x02') {
          iVar5 = DAT_8002abbc + 0x6c80;
        }
        else if (cVar1 == '\x04') {
          iVar5 = DAT_8002abbc + 0x6c88;
        }
        else {
          iVar5 = DAT_8002abbc + 0x6c70;
        }
        FUN_8001729c(DAT_8002abbc + 0x6e48,iVar5);
        iVar4 = FUN_800227d0(local_2c[0],iVar7,*(undefined4 *)(iVar4 + 0x10),&local_30);
        if (iVar4 == 0) {
          FUN_80017250(DAT_8002abbc + 0x6c54);
          FUN_800103cc();
          FUN_8001e7d4(param_1,param_2,param_3,param_4);
          return 1;
        }
        FUN_80017250(DAT_8002abbc + 0x6e60);
        iVar7 = DAT_8002abbc + 0x6e68;
      }
      else {
        iVar7 = DAT_8002abbc + 0x6e7c;
        iVar4 = DAT_8002abbc + 0x6c70;
      }
      FUN_8001730c(iVar7,iVar4);
      return 1;
    }
    iVar4 = DAT_8002abbc + 0x6e10;
  }
  else {
    iVar4 = DAT_8002abbc + 0x6da0;
  }
LAB_80010fc0:
  FUN_8001730c(iVar4);
  return 1;
}


