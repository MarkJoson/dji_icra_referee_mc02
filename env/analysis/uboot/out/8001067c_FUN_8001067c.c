/* 8001067c FUN_8001067c */

void FUN_8001067c(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  iVar1 = DAT_8002abb4;
  uVar6 = *(undefined4 *)(param_1 + 8);
  FUN_80017250(DAT_8002abb4 + -0x7a50);
  iVar7 = DAT_8002abbc;
  FUN_8001729c(DAT_8002abbc + 0x6b38,0xe,DAT_8002abbc + 0x6c9c);
  FUN_8001729c(DAT_8002abbc + 0x6ca8,0x20,param_1 + 0x20);
  FUN_8001729c(iVar7 + 0x6b38,0xe,DAT_8002abbc + 0x6cb0);
  FUN_8001efd8(uVar6,&local_48);
  FUN_8001729c(DAT_8002abbc + 0x6cbc,local_34,local_38,local_3c,local_40,local_44,local_48);
  FUN_8001729c(iVar7 + 0x6b38,0xe,DAT_8002abbc + 0x6ce0);
  iVar2 = DAT_8002abb4;
  if (*(char *)(param_1 + 0x1d) == '\x05') {
    iVar3 = DAT_8002abbc + 0x6c68;
  }
  else {
    iVar3 = DAT_8002abbc + 0x6c70;
  }
  FUN_8001729c(DAT_8002abb4 + -0x67c4,iVar3);
  FUN_8001729c(iVar7 + 0x6b38,0xe,DAT_8002abbc + 0x6cf0);
  if (*(char *)(param_1 + 0x1c) == '\x05') {
    iVar3 = DAT_8002abbc + 0x6c78;
  }
  else {
    iVar3 = DAT_8002abbc + 0x6c70;
  }
  if (*(char *)(param_1 + 0x1e) == '\x02') {
    iVar4 = DAT_8002abbc + 0x6c80;
  }
  else if (*(char *)(param_1 + 0x1e) == '\x04') {
    iVar4 = DAT_8002abbc + 0x6c88;
  }
  else {
    iVar4 = DAT_8002abbc + 0x6c70;
  }
  FUN_8001729c(DAT_8002abbc + 0x6d00,iVar3,iVar4);
  FUN_8001729c(iVar7 + 0x6b38,0xe,DAT_8002abbc + 0x6d08);
  if (*(char *)(param_1 + 0x1f) == '\x03') {
    iVar3 = DAT_8002abbc + 0x6c94;
  }
  else {
    iVar3 = DAT_8002abbc + 0x6c70;
  }
  FUN_8001729c(iVar2 + -0x67c4,iVar3);
  FUN_8001729c(iVar7 + 0x6b38,0xe,DAT_8002abbc + 0x6d18);
  iVar2 = DAT_8002abb4;
  FUN_800223a0(*(undefined4 *)(param_1 + 0xc),DAT_8002abb4 + -0x6848);
  iVar3 = DAT_8002abbc;
  FUN_8001729c(DAT_8002abbc + 0x6bb0,*(undefined4 *)(param_1 + 0xc));
  FUN_8001729c(iVar7 + 0x6b38,0xe,DAT_8002abbc + 0x6d24);
  iVar4 = DAT_8002abbc;
  FUN_8001729c(DAT_8002abbc + 0x6bf4,*(undefined4 *)(param_1 + 0x10));
  FUN_8001729c(iVar7 + 0x6b38,0xe,DAT_8002abbc + 0x6d34);
  FUN_8001729c(iVar4 + 0x6bf4,*(undefined4 *)(param_1 + 0x14));
  piVar5 = (int *)(param_1 + 0x40);
  if (*(char *)(param_1 + 0x1e) == '\x04') {
    FUN_8001729c(DAT_8002abbc + 0x6d44,0xe,DAT_8002abbc + 0x6d50);
    iVar7 = DAT_8002abbc + 0x6d5c;
    for (; iVar4 = *piVar5, iVar4 != 0; piVar5 = piVar5 + 1) {
      FUN_80017250(iVar7);
      FUN_800223a0(iVar4,iVar2 + -0x6848);
      FUN_8001729c(iVar3 + 0x6bb0,iVar4);
    }
  }
  FUN_80017250(iVar1 + -0x7a50);
  return;
}


