/* 0043b870 protocol_sendcfg_receiver */

undefined4
protocol_sendcfg_receiver(undefined2 *param_1,undefined1 param_2,char param_3,byte param_4)

{
  *(undefined1 *)(param_1 + 4) = 1;
  *(undefined1 *)(param_1 + 1) = param_2;
  *(byte *)((int)param_1 + 3) = param_3 << 5 | param_4 & 0x1f;
  *(undefined1 *)((int)param_1 + 9) = 0;
  param_1[3] = 0;
  *param_1 = 1;
  *(undefined4 *)(param_1 + 6) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 10) = 0;
  protocol_get_local_robo_info(param_1 + 2);
  return 0;
}


