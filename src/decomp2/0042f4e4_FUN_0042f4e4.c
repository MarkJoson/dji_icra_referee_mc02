/* 0042f4e4 FUN_0042f4e4 */

undefined4 FUN_0042f4e4(void)

{
  undefined4 uVar1;
  undefined1 auStack_20 [28];
  
  DAT_004921ed = FUN_0042f320();
  protocol_sendcfg_receiver(auStack_20,6,0,0);
  if (DAT_0048a034 == 0) {
    protocol_send_v0(auStack_20,0x1300,&DAT_004921ed,1);
    DAT_004921e0 = get_systemtime_ms(1);
    uVar1 = 0;
  }
  else if (DAT_0048a034 == 1) {
    protocol_sendcfg_attr(auStack_20,2,500,1,2);
    protocol_sendcfg_version(auStack_20,1);
    protocol_send(auStack_20,0x1304,&DAT_004921ed,1);
    DAT_004921e0 = get_systemtime_ms(1);
    uVar1 = 1;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}


