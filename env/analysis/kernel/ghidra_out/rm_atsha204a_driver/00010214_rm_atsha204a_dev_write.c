/* 00010214 rm_atsha204a_dev_write */

undefined4 rm_atsha204a_dev_write(undefined4 param_1,undefined1 *param_2,uint param_3)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  
  FUN_00010010();
  FUN_0001011c(200);
  puVar2 = param_2 + (param_3 & 0xff);
  if (DAT_00010ab4 == 0) {
    do {
      if (((uint)puVar2 & 0xff) == ((uint)param_2 & 0xff)) {
        FUN_000100d0();
        return 0;
      }
      FUN_0001011c(*param_2);
      param_2 = param_2 + 1;
    } while (DAT_00010ab4 == 0);
    uVar1 = 0xfffffffe;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}


