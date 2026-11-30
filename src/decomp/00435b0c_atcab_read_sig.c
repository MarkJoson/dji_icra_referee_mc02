/* 00435b0c atcab_read_sig */

int atcab_read_sig(uint param_1,void *param_2)

{
  int iVar1;
  undefined1 auStack_38 [36];
  
  param_1 = param_1 & 0xff;
  if (param_2 == (void *)0x0) {
    iVar1 = 0xe1;
  }
  else {
    iVar1 = 0xe1;
    if (param_1 - 8 < 8) {
      iVar1 = FUN_00434d24(2,param_1,0,0,auStack_38,0x20);
      if (iVar1 == 0) {
        memcpy(param_2,auStack_38,0x20);
        iVar1 = FUN_00434d24(2,param_1,1,0,auStack_38,0x20);
        if (iVar1 == 0) {
          memcpy((void *)((int)param_2 + 0x20),auStack_38,0x20);
        }
      }
    }
  }
  return iVar1;
}


