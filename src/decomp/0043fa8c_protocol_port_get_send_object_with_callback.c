extern void dbgv(const char*,unsigned);
/* 0043fa8c protocol_port_get_send_object_with_callback */
/* Renamed: param_1 -> route_key, param_2 -> route_key_hi, param_3 -> cmd_id, param_4 -> send_obj_out, param_5 -> route_info_out, local_res0 -> key_lo, local_res4 -> key_hi, uStack_26 -> cmd_id_be ... */

undefined4
protocol_port_get_send_object_with_callback
          (uint route_key,undefined4 route_key_hi,undefined2 cmd_id,undefined4 send_obj_out,undefined4 route_info_out)

{
  uint key_lo;
  undefined4 key_hi;
  undefined2 cmd_id_be;
  undefined1 *pre_cb_stack_arg;
  unsigned char __pad16[16]; unsigned char __frame[24];
#define pre_route_arg (*( undefined4 * )( __frame + 0 )) /* was local_20 */
#define route_flags (*( undefined1 (*)[8] )( __frame + 8 )) /* was local_18 */

  route_flags[0] = 1;
  key_lo = route_key;
  key_hi = route_key_hi;
  if (p_protocol_pre_route_cb != (code *)0x0) {
    dbgv("pre_cb",(unsigned)p_protocol_pre_route_cb); dbgv("pre_res0",key_lo);
    pre_route_arg = CONCAT22(cmd_id,pre_route_arg._2_2_);
    (*p_protocol_pre_route_cb)(cmd_id_be,&key_lo,pre_route_arg,route_flags);
    pre_cb_stack_arg = (undefined1 *)register0x00000074;
  }
  protocol_port_get_send_object(key_lo,send_obj_out,route_info_out,route_flags[0]);
  if (p_protocol_post_route_cb != (code *)0x0) {
    dbgv("post_cb",(unsigned)p_protocol_post_route_cb); dbgv("post_res0",key_lo);
    (*p_protocol_post_route_cb)(key_lo >> 0x10,CONCAT22(cmd_id,(short)pre_cb_stack_arg),route_info_out);
  }
  return 0;
}


