/* 0043b8cc protocol_sendcfg_callback */

undefined4 protocol_sendcfg_callback(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0xc) = param_2;
  return 0;
}


