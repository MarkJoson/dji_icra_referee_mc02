/* 0043abac protocol_debug_process */
/* Renamed: puVar1 -> now_ms, puVar2 -> resend_node, puVar3 -> prev, puVar4 -> tail, ppuVar5 -> resend, ppuVar6 -> node, ppuVar7 -> next_node, ppuVar8 -> next_resend ... */

void protocol_debug_process(void)

{
  undefined *now_ms;
  undefined4 *resend_node;
  undefined *prev;
  undefined4 *tail;
  undefined **resend;
  undefined **node;
  undefined **next_node;
  undefined **next_resend;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[275];
#define sendcfg_flags (*( undefined1 * )( __frame + 0 )) /* was local_38 */
#define sendcfg_field (*( undefined4 * )( __frame + 1 )) /* was local_37 */

  undefined *sendcfg_time;
  undefined *sendcfg_robot;
  
  now_ms = (undefined *)protocol_port_get_time();
  node = (undefined **)p_protocol_link_test_list;
  next_node = *(undefined ***)p_protocol_link_test_list;
  while (node != &p_protocol_link_test_list) {
    if (((node[9] < node[4]) && (node[5] < now_ms + -(int)node[8])) &&
       (node[0xf] < (undefined *)0x32)) {
      resend_node = (undefined4 *)protocol_port_zalloc(0x10);
      prev = node[9];
      resend_node[3] = now_ms;
      resend_node[2] = prev;
      tail = (undefined4 *)node[0x13];
      node[0x13] = (undefined *)resend_node;
      resend_node[1] = tail;
      *resend_node = node + 0x12;
      *tail = resend_node;
      sendcfg_flags = 0;
      sendcfg_field = resend_node[2];
      sendcfg_robot = node[2];
      sendcfg_time = now_ms;
      protocol_sendcfg_receiver
                (sendcfg_buf,*(undefined1 *)(node + 3),(uint)node[3] >> 0x15 & 7,
                 (uint)node[3] >> 0x10 & 0x1f);
      protocol_sendcfg_version(sendcfg_buf,1);
      protocol_sendcfg_attr(sendcfg_buf,*(undefined1 *)(node + 7),500,1,0);
      protocol_send(sendcfg_buf,0x103,&sendcfg_flags,node[6] + 0xe);
      node[8] = now_ms;
      node[9] = node[9] + 1;
      node[0xf] = node[0xf] + 1;
    }
    pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
    resend = (undefined **)node[0x12];
    next_resend = *(undefined ***)node[0x12];
    while (resend != node + 0x12) {
      if (2000 < (uint)((int)now_ms - (int)resend[3])) {
        resend_node = (undefined4 *)resend[1];
        prev = *resend;
        *(undefined4 **)(prev + 4) = resend_node;
        *resend_node = prev;
        protocol_port_free();
        node[0xc] = node[0xc] + 1;
        node[0xf] = node[0xf] + -1;
      }
      resend = next_resend;
      next_resend = (undefined **)*next_resend;
    }
    pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
    node = next_node;
    next_node = (undefined **)*next_node;
  }
  return;
}


