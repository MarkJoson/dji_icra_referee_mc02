/* 00436b24 atcab_hw_sha2_256_finish */

void atcab_hw_sha2_256_finish(uint *param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar1 = param_1[1];
  uVar2 = uVar1 + *param_1;
  param_1[1] = uVar1 + 1;
  uVar3 = -uVar1 - 9 & 0x3f;
  *param_1 = uVar2;
  *(undefined1 *)((int)param_1 + uVar1 + 8) = 0x80;
  memset((void *)((int)param_1 + uVar1 + 9),0,uVar3 + 4);
  iVar4 = uVar3 + param_1[1];
  *(char *)((int)param_1 + iVar4 + 0xc) = (char)((uVar2 & 0x1fffffff) >> 0x15);
  *(char *)((int)param_1 + iVar4 + 0xd) = (char)((uVar2 & 0x1fffffff) >> 0xd);
  *(char *)((int)param_1 + iVar4 + 0xe) = (char)((uVar2 & 0x1fffffff) >> 5);
  param_1[1] = iVar4 + 8;
  *(char *)((int)param_1 + iVar4 + 0xf) = (char)uVar2 * '\b';
  iVar4 = atcab_sha_base(1,0x40,param_1 + 2,param_2);
  if ((iVar4 == 0) && (0x40 < param_1[1])) {
    atcab_sha_base(1,0x40,param_1 + 0x12,param_2);
    return;
  }
  return;
}


