/* 00435ee0 atcab_write_pubkey */

int atcab_write_pubkey(uint param_1,void *param_2)

{
  int iVar1;
  undefined1 auStack_30 [4];
  undefined1 auStack_2c [4];
  undefined1 auStack_28 [24];
  
  param_1 = param_1 & 0xffff;
  if (param_2 == (void *)0x0) {
    iVar1 = 0xe2;
  }
  else {
    iVar1 = 0xe2;
    if (param_1 - 8 < 8) {
      memset(auStack_30,0,0x20);
      memcpy(auStack_2c,param_2,0x1c);
      iVar1 = FUN_00435138(2,param_1,0,0,auStack_30,0x20);
      if (iVar1 == 0) {
        memset(auStack_30,0,0x20);
        memcpy(auStack_30,(void *)((int)param_2 + 0x1c),4);
        memcpy(auStack_28,(void *)((int)param_2 + 0x20),0x18);
        iVar1 = FUN_00435138(2,param_1,1,0,auStack_30,0x20);
        if (iVar1 == 0) {
          memset(auStack_30,0,0x20);
          memcpy(auStack_30,(void *)((int)param_2 + 0x38),8);
          iVar1 = FUN_00435138(2,param_1,2,0,auStack_30,0x20);
        }
      }
    }
  }
  return iVar1;
}


