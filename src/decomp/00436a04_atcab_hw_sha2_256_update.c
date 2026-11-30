/* 00436a04 atcab_hw_sha2_256_update */

int atcab_hw_sha2_256_update(int_u *param_1,void *param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint __n;
  
  uVar1 = 0x40 - param_1[1];
  __n = param_3;
  if (uVar1 < param_3) {
    __n = uVar1;
  }
  memcpy((void *)((int)param_1 + param_1[1] + 8),param_2,__n);
  if (param_3 + param_1[1] < 0x40) {
    param_1[1] = param_3 + param_1[1];
LAB_00436af4:
    iVar2 = 0;
  }
  else {
    iVar2 = atcab_sha_update(param_1 + 2);
    if (iVar2 == 0) {
      uVar1 = 0;
      do {
        if (uVar1 == param_3 - __n >> 6) {
          iVar2 = (uVar1 + 1) * 0x40;
          uVar1 = param_3 - __n & 0x3f;
          *param_1 = *param_1 + iVar2;
          param_1[1] = uVar1;
          memcpy(param_1 + 2,(void *)((int)param_2 + iVar2 + -0x40 + __n),uVar1);
          goto LAB_00436af4;
        }
        iVar2 = atcab_sha_update((int)param_2 + uVar1 * 0x40 + __n);
        uVar1 = uVar1 + 1;
      } while (iVar2 == 0);
    }
  }
  return iVar2;
}


