/* 0043f858 protocol_port_get_send_object_from_dynamic */
/* Renamed: param_1 -> route_key, param_2 -> send_obj_out, param_3 -> route_info_out, iVar1 -> now_ms, piVar2 -> next_link, piVar3 -> entry, piVar4 -> next_entry, local_res0 -> key16 */
#define k_protocol_send_obj_size 0x68

undefined4 protocol_port_get_send_object_from_dynamic(undefined4 route_key,int_u *send_obj_out,void *route_info_out)

{
  int now_ms;
  int_u *next_link;
  int_u *entry;
  int_u *next_entry;
  ushort key16;
  
  pthread_mutex_lock((pthread_mutex_t *)protocol_router_mutex);
  entry = dynamic_route_table;
  next_entry = (int_u *)*dynamic_route_table;
  do {
    if ((int_u **)entry == &dynamic_route_table) {
      pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
      return 0x20;
    }
    now_ms = protocol_port_get_time();
    if ((uint)(now_ms - entry[5]) < 0x7d1) {
      key16._0_1_ = (char)((uint)route_key >> 0x18);
      if ((*(char *)(entry + 2) == key16._0_1_) &&
         (key16 = (ushort)((uint)route_key >> 0x10),
         (*(ushort *)(entry + 2) & 0x1f) == (key16 & 0x1f))) {
        if (send_obj_out != (int_u *)0x0) {
          *send_obj_out = p_protocol_send_obj_tab + (uint)*(byte *)((int)entry + 10) * k_protocol_send_obj_size;
        }
        if (route_info_out != (void *)0x0) {
          memcpy(route_info_out,(void *)((int)entry + 10),7);
        }
        pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
        return 0;
      }
    }
    else {
      next_link = (int_u *)entry[1];
      now_ms = *entry;
      *(int_u **)(now_ms + 4) = next_link;
      *next_link = now_ms;
      protocol_port_free(entry);
    }
    entry = next_entry;
    next_entry = (int_u *)*next_entry;
  } while( true );
}


