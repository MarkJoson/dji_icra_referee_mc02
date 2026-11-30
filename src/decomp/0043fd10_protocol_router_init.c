extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043fd10 protocol_router_init */
/* Renamed: param_1 -> route_tab, param_2 -> route_cnt, param_3 -> send_obj_tab, iVar1 -> route_tab_base, uVar2 -> idx */
#define k_protocol_route_entry_size 0x18

void protocol_router_init(int route_tab,uint route_cnt,int send_obj_tab)

{
  int route_tab_base;
  uint idx;
  
  p_protocol_router_dynamic_table = &dynamic_route_table;
  dynamic_route_table = &dynamic_route_table;
  pthread_mutex_init((pthread_mutex_t *)protocol_router_mutex,(pthread_mutexattr_t *)0x0);
  if (route_tab != 0) {
    p_protocol_route_tab = route_tab;
  }
  if (send_obj_tab != 0) {
    p_protocol_send_obj_tab = send_obj_tab;
  }
  g_protocol_route_cnt = route_cnt;
  memset(&g_protocol_route_index_map,0xff,0xff);
  route_tab_base = p_protocol_route_tab;
  for (idx = 0; idx < route_cnt; idx = idx + 1 & 0xff) {
    if (!rm_quiet) dbgv("rt_idx",idx); if (!rm_quiet) dbgv("rt_mod",*(byte *)(route_tab_base + idx * k_protocol_route_entry_size + 8));
    if (!rm_quiet) dbgv("rt_obj",*(byte *)(route_tab_base + idx * k_protocol_route_entry_size + 10));
    (&g_protocol_route_index_map)[*(byte *)(route_tab_base + idx * k_protocol_route_entry_size + 8)] = (char)idx;
  }
  if (!rm_quiet) dbgv("objbase",(unsigned)p_protocol_send_obj_tab); if (!rm_quiet) dbgv("tblbase",(unsigned)p_protocol_route_tab);
  return;
}


