extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043f9a0 protocol_port_get_send_object */
/* Renamed: param_1 -> route_key, param_2 -> send_obj_out, param_3 -> route_info_out, param_4 -> allow_dynamic, iVar1 -> rc */
#define k_protocol_route_entry_size 0x18
#define k_protocol_send_obj_size 0x68

undefined4 protocol_port_get_send_object(undefined4 route_key,int_u *send_obj_out,void *route_info_out,char allow_dynamic)

{
  int rc;
  
  if (((allow_dynamic == '\0') || (rc = protocol_port_get_send_object_from_dynamic(), rc != 0)) &&
     (rc = protocol_port_get_send_object_from_static(route_key,send_obj_out,route_info_out), rc != 0)) {
    if (send_obj_out != (int_u *)0x0) {
      if (!rm_quiet) dbgv("gso_idx",g_protocol_route_cnt); if (!rm_quiet) dbgv("gso_obj",*(byte *)(p_protocol_route_tab + g_protocol_route_cnt * k_protocol_route_entry_size + -0xe));
      *send_obj_out = p_protocol_send_obj_tab + (uint)*(byte *)(p_protocol_route_tab + g_protocol_route_cnt * k_protocol_route_entry_size + -0xe) * k_protocol_send_obj_size;
    }
    if (route_info_out != (void *)0x0) {
      memcpy(route_info_out,(void *)(p_protocol_route_tab + g_protocol_route_cnt * k_protocol_route_entry_size + -0xe),7);
    }
  }
  return 0;
}


