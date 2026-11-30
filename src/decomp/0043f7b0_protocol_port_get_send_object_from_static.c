extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043f7b0 protocol_port_get_send_object_from_static */
/* Renamed: param_1 -> route_key, param_2 -> send_obj_out, param_3 -> route_info_out, uVar1 -> rc, uVar2 -> idx */
#define k_protocol_route_entry_size 0x18
#define k_protocol_send_obj_size 0x68

undefined4 protocol_port_get_send_object_from_static(uint route_key,int_u *send_obj_out,void *route_info_out)

{
  undefined4 rc;
  uint idx;
  
  idx = (uint)(byte)(&g_protocol_route_index_map)[route_key >> 0x18];
  if (!rm_quiet) dbgv("stat_key",route_key >> 0x18); if (!rm_quiet) dbgv("stat_idx",idx);
  rc = 0x20;
  if (idx != 0xff) {
    if (send_obj_out != (int_u *)0x0) {
      if (!rm_quiet) dbgv("stat_ob",*(byte *)(p_protocol_route_tab + idx * k_protocol_route_entry_size + 10));
      *send_obj_out = p_protocol_send_obj_tab + (uint)*(byte *)(p_protocol_route_tab + idx * k_protocol_route_entry_size + 10) * k_protocol_send_obj_size;
      if (!rm_quiet) dbgv("stat_res",(unsigned)*send_obj_out);
    }
    if (route_info_out != (void *)0x0) {
      memcpy(route_info_out,(void *)(p_protocol_route_tab + idx * k_protocol_route_entry_size + 10),7);
    }
    rc = 0;
  }
  return rc;
}


