/* 00443fb0 debug_log_binary */

undefined4 debug_log_binary(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 auStack_28 [28];
  
  if ((param_1 == 0) || (param_2 == 0)) {
    uVar1 = 0xffffffff;
  }
  else {
    protocol_sendcfg_receiver(auStack_28,0x83,0,0);
    protocol_send_v0(auStack_28,0x2d,param_1,param_2);
    uVar1 = 0;
  }
  return uVar1;
}


