/* 0043b7bc protocol_get_local_module_info */
/* Renamed: param_1 -> module_out, bVar1 -> attr_bits */

undefined4 protocol_get_local_module_info(undefined1 *module_out)

{
  byte attr_bits;
  
  *module_out = g_protocol_local_module_info._0_1_;
  attr_bits = (byte)g_protocol_local_module_info & 0xe0;
  module_out[1] = module_out[1] & 0x1f | attr_bits;
  module_out[1] = attr_bits | (byte)g_protocol_local_module_info & 0x1f;
  return 0;
}


