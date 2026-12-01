/* 00010364 rm_atsha204a_dev_read */

uint rm_atsha204a_dev_read(undefined4 param_1,byte *param_2,uint param_3)

{
  byte bVar1;
  uint uVar2;
  
  param_3 = param_3 & 0xff;
  FUN_00010010();
  FUN_0001011c(0xc9);
  if (DAT_00010ab4 == 0) {
    bVar1 = FUN_000102b0();
    *param_2 = bVar1;
    FUN_00010070(0);
    uVar2 = (uint)*param_2;
    if ((uVar2 < 4) || (param_3 < uVar2)) {
      FUN_000100d0();
      param_3 = 0xfffffffd;
    }
    else {
      uVar2 = uVar2 - 1 & 0xff;
      while( true ) {
        param_2 = param_2 + 1;
        bVar1 = FUN_000102b0();
        uVar2 = uVar2 - 1 & 0xff;
        *param_2 = bVar1;
        if (uVar2 == 0) break;
        FUN_00010070(0);
      }
      FUN_00010070(1);
      FUN_000100d0();
    }
  }
  else {
    param_3 = 0xffffffff;
  }
  return param_3;
}


