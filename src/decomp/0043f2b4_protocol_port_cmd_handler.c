/* 0043f2b4 protocol_port_cmd_handler */
/* Renamed: param_1 -> pack */

undefined4 protocol_port_cmd_handler(undefined4 pack)

{
  protocol_print_pack_info(4,pack);
  pro_cmd_handler(pack);
  return 0;
}


