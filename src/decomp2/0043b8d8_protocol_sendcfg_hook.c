/* 0043b8d8 protocol_sendcfg_hook */

undefined4 protocol_sendcfg_hook(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x10) = param_2;
  return 0;
}


