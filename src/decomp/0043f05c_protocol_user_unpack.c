/* 0043f05c protocol_user_unpack */
/* Renamed: param_1 -> port, puVar1 -> node, puVar2 -> tab, puVar3 -> next_node */

undefined4 protocol_user_unpack(int port)

{
  extern int rm_quiet; extern void dbgv(const char*,unsigned); static int seen; int dbg_n=0;
  undefined4 *node;
  undefined4 *tab;
  undefined4 *next_node;
  
  if (port == 0) {
    tab = &g_protocol_user_recv_tab;
    do {
      node = (undefined4 *)*tab;
      next_node = *(undefined4 **)*tab;
      if(!rm_quiet && !seen){ dbgv("upk_head",(unsigned)(uintptr_t)tab); dbgv("upk_h0",(unsigned)(uintptr_t)*tab); dbgv("upk_h1",(unsigned)(uintptr_t)tab[1]); }
      if(!rm_quiet && !seen && node != tab && ++dbg_n<20) dbgv("upk_n",(unsigned)(uintptr_t)node);
      while (node != tab) {
        protocol_extract();
        node = next_node;
        next_node = (undefined4 *)*next_node;
      }
      tab = tab + 2;
    } while (tab != (undefined4 *)((unsigned char *)&g_protocol_user_recv_tab + 0x40));
  }
  else {
    protocol_extract();
  }
  return 0;
}


