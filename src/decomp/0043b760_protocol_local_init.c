/* 0043b760 protocol_local_init */
/* Renamed: param_1 -> robot_type, param_2 -> robot_id, param_3 -> module_type, param_4 -> module_attr_hi, param_5 -> module_attr_lo */

undefined4
protocol_local_init(undefined1 robot_type,undefined1 robot_id,undefined1 module_type,char module_attr_hi,
                   byte module_attr_lo)

{
  g_protocol_local_robot_type = robot_type;
  g_protocol_local_robot_id = robot_id;
  g_protocol_local_module_info._0_1_ = module_type;
  g_protocol_local_module_info._1_1_ = module_attr_hi << 5 | module_attr_lo & 0x1f;
  return 0;
}


