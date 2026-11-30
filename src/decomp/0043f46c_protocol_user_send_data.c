/* 0043f46c protocol_user_send_data */

void protocol_user_send_data(uint param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 auStack_28 [24];
  
  protocol_sendcfg_receiver(auStack_28,param_1 >> 0x18,param_1 >> 0x15 & 7,param_1 >> 0x10 & 0x1f);
  protocol_send(auStack_28,param_2,param_3,param_4);
  return;
}


