/* 80010114 FUN_80010114 */

void FUN_80010114(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = DAT_8002abb4;
  FUN_80017250(DAT_8002abb4 + -0x7a50);
  iVar2 = DAT_8002abbc;
  FUN_8001729c(DAT_8002abbc + 0x6b38,0x15,DAT_8002abbc + 0x6b44);
  iVar4 = param_1 + 0x1c;
  FUN_8001729c(DAT_8002abbc + 0x6b58,0x18,param_1 + 4,0x24,iVar4);
  if (*(short *)(param_1 + 0x98) != 0) {
    FUN_8001729c(iVar2 + 0x6b38,0x15,DAT_8002abbc + 0x6b64);
    FUN_8001729c(DAT_8002abbc + 0x6b78,*(undefined2 *)(param_1 + 0x98),
                 *(undefined2 *)(param_1 + 0x9a),*(undefined2 *)(param_1 + 0x9c),iVar4);
  }
  FUN_8001729c(iVar2 + 0x6b38,0x15,DAT_8002abbc + 0x6b84);
  FUN_8001729c(DAT_8002abbc + 0x6b94,*(undefined4 *)(param_1 + 0x40));
  FUN_8001729c(iVar2 + 0x6b38,0x15,DAT_8002abbc + 0x6b9c);
  iVar4 = DAT_8002abb4;
  FUN_800223a0(*(undefined4 *)(param_1 + 0x7c),DAT_8002abb4 + -0x6848);
  iVar3 = DAT_8002abbc;
  FUN_8001729c(DAT_8002abbc + 0x6bb0,*(undefined4 *)(param_1 + 0x7c));
  FUN_8001729c(iVar2 + 0x6b38,0x15,DAT_8002abbc + 0x6bbc);
  FUN_800223a0(*(undefined4 *)(param_1 + 0x84),iVar4 + -0x6848);
  FUN_8001729c(iVar3 + 0x6bb0,*(undefined4 *)(param_1 + 0x84));
  FUN_8001729c(iVar2 + 0x6b38,0x15,DAT_8002abbc + 0x6bcc);
  FUN_800223a0(*(undefined4 *)(param_1 + 0x8c),iVar4 + -0x6848);
  FUN_8001729c(iVar3 + 0x6bb0,*(undefined4 *)(param_1 + 0x8c));
  FUN_8001729c(iVar2 + 0x6b38,0x15,DAT_8002abbc + 0x6bdc);
  iVar4 = DAT_8002abbc;
  FUN_8001729c(DAT_8002abbc + 0x6bf4,*(undefined4 *)(param_1 + 0x74));
  FUN_8001729c(iVar2 + 0x6b38,0x15,DAT_8002abbc + 0x6bfc);
  FUN_8001729c(iVar4 + 0x6bf4,*(undefined4 *)(param_1 + 0x78));
  FUN_80017250(iVar1 + -0x7a50);
  return;
}


