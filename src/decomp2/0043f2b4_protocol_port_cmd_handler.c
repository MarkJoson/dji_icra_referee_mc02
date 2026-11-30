/* 0043f2b4 protocol_port_cmd_handler */

undefined4 protocol_port_cmd_handler(undefined4 param_1)

{
  protocol_print_pack_info(4,param_1);
  pro_cmd_handler(param_1);
  return 0;
}


