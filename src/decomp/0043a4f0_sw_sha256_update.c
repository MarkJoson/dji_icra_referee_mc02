/* 0043a4f0 sw_sha256_update */

void sw_sha256_update(int_u *param_1,void *param_2,uint param_3)

{
  uint uVar1;
  uint __n;
  int iVar2;
  
  uVar1 = 0x40 - param_1[1];
  __n = param_3;
  if (uVar1 < param_3) {
    __n = uVar1;
  }
  memcpy((void *)((int)param_1 + param_1[1] + 8),param_2,__n);
  if (param_3 + param_1[1] < 0x40) {
    param_1[1] = param_3 + param_1[1];
    return;
  }
  uVar1 = param_3 - __n >> 6;
  FUN_0043a1e0(param_1,param_1 + 2,1);
  FUN_0043a1e0(param_1,(int)param_2 + __n,uVar1);
  iVar2 = (uVar1 + 1) * 0x40;
  uVar1 = param_3 - __n & 0x3f;
  *param_1 = *param_1 + iVar2;
  param_1[1] = uVar1;
  memcpy(param_1 + 2,(void *)((int)param_2 + iVar2 + -0x40 + __n),uVar1);
  return;
}


