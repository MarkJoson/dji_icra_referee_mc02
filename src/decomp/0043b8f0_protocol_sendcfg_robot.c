/* 0043b8f0 protocol_sendcfg_robot */

undefined4 protocol_sendcfg_robot(int param_1,undefined1 param_2,undefined1 param_3)

{
  *(undefined1 *)(param_1 + 4) = param_2;
  *(undefined1 *)(param_1 + 5) = param_3;
  return 0;
}


