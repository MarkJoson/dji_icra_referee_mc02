/* 0043b8f0 protocol_sendcfg_robot */
/* Renamed: param_1 -> cfg, param_2 -> robot_type, param_3 -> robot_id */

undefined4 protocol_sendcfg_robot(int cfg,undefined1 robot_type,undefined1 robot_id)

{
  *(undefined1 *)(cfg + 4) = robot_type;
  *(undefined1 *)(cfg + 5) = robot_id;
  return 0;
}


