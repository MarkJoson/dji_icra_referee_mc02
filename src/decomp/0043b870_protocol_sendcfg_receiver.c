/* 0043b870 protocol_sendcfg_receiver */
/* Renamed: param_1 -> cfg, param_2 -> robot_type, param_3 -> module_type, param_4 -> module_attr */

undefined4
protocol_sendcfg_receiver(undefined2 *cfg,undefined1 robot_type,char module_type,byte module_attr)

{
  *(undefined1 *)(cfg + 4) = 1;
  *(undefined1 *)(cfg + 1) = robot_type;
  *(byte *)((int)cfg + 3) = module_type << 5 | module_attr & 0x1f;
  *(undefined1 *)((int)cfg + 9) = 0;
  cfg[3] = 0;
  *cfg = 1;
  *(undefined4 *)(cfg + 6) = 0;
  *(undefined4 *)(cfg + 8) = 0;
  *(undefined4 *)(cfg + 10) = 0;
  protocol_get_local_robo_info(cfg + 2);
  return 0;
}


