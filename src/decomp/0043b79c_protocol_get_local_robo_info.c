/* 0043b79c protocol_get_local_robo_info */
/* Renamed: param_1 -> info_out, uVar1 -> robot_id */

undefined4 protocol_get_local_robo_info(undefined1 *info_out)

{
  undefined1 robot_id;
  
  robot_id = g_protocol_local_robot_id;
  *info_out = g_protocol_local_robot_type;
  info_out[1] = robot_id;
  return 0;
}


