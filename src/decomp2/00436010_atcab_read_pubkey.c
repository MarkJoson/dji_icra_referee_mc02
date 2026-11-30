/* 00436010 atcab_read_pubkey */

int atcab_read_pubkey(uint param_1,void *param_2)

{
  int iVar1;
  undefined1 auStack_38 [4];
  undefined1 auStack_34 [4];
  undefined1 auStack_30 [28];
  
  param_1 = param_1 & 0xffff;
  if (param_2 == (void *)0x0) {
    iVar1 = 0xe2;
  }
  else {
    iVar1 = 0xe2;
    if (param_1 - 8 < 8) {
      iVar1 = FUN_00434d24(2,param_1,0,0,auStack_38,0x20);
      if (iVar1 == 0) {
        memcpy(param_2,auStack_34,0x1c);
        iVar1 = FUN_00434d24(2,param_1,1,0,auStack_38,0x20);
        if (iVar1 == 0) {
          memcpy((void *)((int)param_2 + 0x1c),auStack_38,4);
          memcpy((void *)((int)param_2 + 0x20),auStack_30,0x18);
          iVar1 = FUN_00434d24(2,param_1,2,0,auStack_38,0x20);
          if (iVar1 == 0) {
            memcpy((void *)((int)param_2 + 0x38),auStack_38,8);
          }
        }
      }
    }
  }
  return iVar1;
}


