/* 00427efc server_if_init */

undefined4 server_if_init(void)

{
  undefined4 uVar1;
  
  DAT_004916cc = DAT_00489888;
  DAT_004916d0 = stimer_creat("server_if",0x5dc,0,0,FUN_00427e90);
  if (DAT_004916d0 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    stimer_stop(DAT_004916d0);
    uVar1 = 0;
  }
  return uVar1;
}


