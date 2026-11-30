extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043fd10 protocol_router_init */

void protocol_router_init(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  
  DAT_0048a7dc = &dynamic_route_table;
  dynamic_route_table = &dynamic_route_table;
  pthread_mutex_init((pthread_mutex_t *)protocol_router_mutex,(pthread_mutexattr_t *)0x0);
  if (param_1 != 0) {
    DAT_018935f8 = param_1;
  }
  if (param_3 != 0) {
    DAT_018935f4 = param_3;
  }
  DAT_018935f0 = param_2;
  memset(&DAT_01893608,0xff,0xff);
  iVar1 = DAT_018935f8;
  for (uVar2 = 0; uVar2 < param_2; uVar2 = uVar2 + 1 & 0xff) {
    if (!rm_quiet) dbgv("rt_idx",uVar2); if (!rm_quiet) dbgv("rt_mod",*(byte *)(iVar1 + uVar2 * 0x18 + 8));
    if (!rm_quiet) dbgv("rt_obj",*(byte *)(iVar1 + uVar2 * 0x18 + 10));
    (&DAT_01893608)[*(byte *)(iVar1 + uVar2 * 0x18 + 8)] = (char)uVar2;
  }
  if (!rm_quiet) dbgv("objbase",(unsigned)DAT_018935f4); if (!rm_quiet) dbgv("tblbase",(unsigned)DAT_018935f8);
  return;
}


