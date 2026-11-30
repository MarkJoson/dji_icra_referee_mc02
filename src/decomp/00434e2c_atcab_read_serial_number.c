/* 00434e2c atcab_read_serial_number */

int atcab_read_serial_number(void *param_1)

{
  int iVar1;
  undefined1 auStack_30 [8];
  undefined1 auStack_28 [24];
  
  iVar1 = 0xe2;
  if (param_1 != (void *)0x0) {
    iVar1 = FUN_00434d24(0,0,0,0,auStack_30,0x20);
    if (iVar1 == 0) {
      memcpy(param_1,auStack_30,4);
      memcpy((void *)((int)param_1 + 4),auStack_28,5);
    }
  }
  return iVar1;
}


