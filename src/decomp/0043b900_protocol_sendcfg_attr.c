/* 0043b900 protocol_sendcfg_attr */

undefined4
protocol_sendcfg_attr(int param_1,undefined1 param_2,undefined2 param_3,byte param_4,byte param_5)

{
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0x18 | (param_4 & 3) << 5 | param_5 & 7;
  *(undefined1 *)(param_1 + 8) = param_2;
  *(undefined2 *)(param_1 + 6) = param_3;
  return 0;
}


