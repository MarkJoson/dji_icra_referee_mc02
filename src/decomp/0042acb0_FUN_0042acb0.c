/* 0042acb0 server_test_stats_record_cb (was FUN_0042acb0) */
void server_test_stats_record_cb(undefined4 unused,int pkt) __asm__("FUN_0042acb0");
void server_test_stats_record_cb(undefined4 unused,int pkt)

{
  undefined **p_next;
  undefined4 *record;
  undefined4 *p_next_record;
  undefined **p_node;
  byte module_type;
  short now_short;
  char *alloc_err_msg;
  undefined **p_cur_node;
  
  /* p_node walks the per-module list (node fields: next, prev, payload) and
     each received sample becomes a 16-byte record linked after p_next_record. */
  if (((*(byte *)(pkt + 0x2a) == 0) && (*(char *)(pkt + 0x28) == '\0')) &&
     (*(char *)(pkt + 0x29) == '\0')) {
    return;
  }
  p_cur_node = *(undefined ***)p_link_test_module_list;
  p_node = (undefined **)p_link_test_module_list;
  while (p_next = p_cur_node, p_node != &p_link_test_module_list) {
    if (((((uint)p_node[4] >> 0x10 & 0x1f) == (uint)*(byte *)(pkt + 0x2a)) &&
        (*(char *)(p_node + 4) == *(char *)(pkt + 0x28))) &&
       (p_cur_node = p_node + 2, ((uint)p_node[4] >> 0x15 & 7) == (uint)*(byte *)(pkt + 0x29)))
    goto LAB_0042adc4;
    p_cur_node = (undefined **)*p_next;
    p_node = p_next;
  }
  p_node = (undefined **)heap_malloc(0x18);
  if (p_node == (undefined **)0x0) {
    alloc_err_msg = "@@ malloc fail 1\r\n";
  }
  else {
    memset(p_node,0,0x18);
    module_type = *(byte *)(pkt + 0x2a) & 0x1f;
    *(byte *)((int)p_node + 0x11) = *(byte *)((int)p_node + 0x11) & 0xe0 | module_type;
    *(undefined1 *)(p_node + 4) = *(undefined1 *)(pkt + 0x28);
    p_cur_node = p_node + 2;
    *(byte *)((int)p_node + 0x11) = module_type | *(char *)(pkt + 0x29) << 5;
    p_node[2] = (undefined *)p_cur_node;
    p_node[3] = (undefined *)p_cur_node;
    *(undefined ***)(p_link_test_module_list + 4) = p_node;
    *p_node = p_link_test_module_list;
    p_node[1] = (undefined *)&p_link_test_module_list;
    p_link_test_module_list = (undefined *)p_node;
LAB_0042adc4:
    record = (undefined4 *)heap_malloc(0x10);
    if (record != (undefined4 *)0x0) {
      memset(record,0,0x10);
      *(short_u *)(record + 2) = (short)*(undefined4 *)(pkt + 0xf);
      get_systemtime_64ms(1);
      *(short_u *)((int)record + 10) = now_short - (short)*(undefined4 *)(pkt + 0x19);
      *(ushort *)(record + 3) =
           ((ushort)(byte)((uint)*(undefined4 *)(pkt + 0x21) >> 0x18) |
           (ushort)((uint)*(undefined4 *)(pkt + 0x21) >> 8) & 0xff00) -
           ((ushort)(byte)((uint)*(undefined4 *)(pkt + 0x1d) >> 0x18) |
           (ushort)((uint)*(undefined4 *)(pkt + 0x1d) >> 8) & 0xff00);
      p_next_record = (undefined4 *)p_cur_node[1];
      p_cur_node[1] = (undefined *)record;
      *record = p_cur_node;
      record[1] = p_next_record;
      *p_next_record = record;
      p_node[5] = p_node[5] + 1;
      return;
    }
    alloc_err_msg = "@@ malloc fail 2\r\n";
  }
  debug_log(4,alloc_err_msg);
                    /* WARNING: Subroutine does not return */
  exit(0);
}


