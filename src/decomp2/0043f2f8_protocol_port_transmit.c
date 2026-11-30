/* 0043f2f8 protocol_port_transmit */

undefined4
protocol_port_transmit(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4)

{
  undefined1 auStack_30 [16];
  char local_20;
  byte local_1f;
  
  protocol_get_pack_robo_reciver(param_2,0,&local_20);
  if (local_20 == -0x7f) {
    protocol_get_pack_desc(param_2,auStack_30);
    com_svrsock_write_rmtool(param_2,param_3);
  }
  if ((local_20 == -1) || ((local_1f & 0x1f) == 0x1f)) {
    protocol_broadcast(param_4,param_2,param_3);
  }
  else if ((local_20 == -0x80) && (DAT_01893234 == '\x01')) {
    com_usb_write(param_2,param_3);
  }
  else if ((code *)*param_1 != (code *)0x0) {
    (*(code *)*param_1)(param_2,param_3);
  }
  return 0;
}


