/* 0043b8e4 protocol_sendcfg_ack_callback */

undefined4 protocol_sendcfg_ack_callback(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x14) = param_2;
  return 0;
}


