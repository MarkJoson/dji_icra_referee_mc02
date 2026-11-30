/* 0043a604 sw_sha256_final */

void sw_sha256_final(uint *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar2 = param_1[1];
  uVar3 = uVar2 + *param_1;
  param_1[1] = uVar2 + 1;
  uVar4 = -uVar2 - 9 & 0x3f;
  *param_1 = uVar3;
  *(undefined1 *)((int)param_1 + uVar2 + 8) = 0x80;
  memset((void *)((int)param_1 + uVar2 + 9),0,uVar4 + 4);
  iVar5 = uVar4 + param_1[1];
  *(char *)((int)param_1 + iVar5 + 0xc) = (char)((uVar3 & 0x1fffffff) >> 0x15);
  *(char *)((int)param_1 + iVar5 + 0xd) = (char)((uVar3 & 0x1fffffff) >> 0xd);
  *(char *)((int)param_1 + iVar5 + 0xe) = (char)((uVar3 & 0x1fffffff) >> 5);
  param_1[1] = iVar5 + 8U;
  *(char *)((int)param_1 + iVar5 + 0xf) = (char)uVar3 * '\b';
  FUN_0043a1e0(param_1,param_1 + 2,iVar5 + 8U >> 6);
  iVar5 = 0;
  do {
    iVar1 = 3;
    do {
      *(char *)(param_2 + iVar5 + iVar1) = (char)param_1[0x22];
      iVar1 = iVar1 + -1;
      param_1[0x22] = param_1[0x22] >> 8;
    } while (iVar1 != -1);
    iVar5 = iVar5 + 4;
    param_1 = param_1 + 1;
  } while (iVar5 != 0x20);
  return;
}


