/* 0043f46c protocol_user_send_data */
/* Renamed: param_1 -> route_key, param_2 -> cmd_id, param_3 -> data, param_4 -> data_len, auStack_28 -> sendcfg */

void protocol_user_send_data(uint route_key,undefined2 cmd_id,undefined4 data,undefined4 data_len)

{
  undefined1 sendcfg [24];
  
  protocol_sendcfg_receiver(sendcfg,route_key >> 0x18,route_key >> 0x15 & 7,route_key >> 0x10 & 0x1f);
  protocol_send(sendcfg,cmd_id,data,data_len);
  return;
}


