extern void dbgv(const char*,unsigned);
/* 0043c15c protocol_flush_list */
/* Renamed: param_1 -> port, cVar1 -> retry, uVar2 -> pkt_type, uVar3 -> pack_len, bVar4 -> free_node, piVar5 -> next_link, piVar8 -> node, piVar9 -> next_node ... */

#define CB_K(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)

undefined4 protocol_flush_list(int_u *port)

{
  char retry;
  undefined1 pkt_type;
  undefined2 pack_len;
  bool free_node;
  int_u *next_link;
  uint i;
  int work_i32;
  int_u *node;
  int_u *next_node;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define route_info (*( undefined1 (*)[20] )( __frame + 0 )) /* was local_38 */
  if (*(char *)((int)port + 0x17) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(port + 7));
    node = (int_u *)port[3];
    next_node = (int_u *)((int_u *)port[3])[1];
    while (node != port + 2) {
      if (*(char *)(node + 4) == -1) {
        if (CB_K(node[8])) {
          dbgv("flush8",(unsigned)node);
          dbgv("flushcb8",(unsigned)node[8]);
          (*(code *)node[8])(node,1);
        }
        next_link = (int_u *)node[1];
        work_i32 = *node;
        *(int_u **)(work_i32 + 4) = next_link;
        *next_link = work_i32;
LAB_0043c270:
        protocol_port_free(node);
        *(char *)((int)port + 0x17) = *(char *)((int)port + 0x17) + -1;
      }
      else {
        work_i32 = protocol_port_get_time();
        if ((uint)*(ushort *)((int)node + 0x1a) < (uint)(work_i32 - node[7])) {
          if (*(char *)(node + 4) == '\0') {
            if (CB_K(node[8])) {
          dbgv("flush8",(unsigned)node);
          dbgv("flushcb8",(unsigned)node[8]);
              (*(code *)node[8])(node,0);
            }
            *(int_u *)node[1] = *node;
            *(int_u *)(*node + 4) = node[1];
            goto LAB_0043c270;
          }
          *(char *)(node + 4) = *(char *)(node + 4) + -1;
          *(char *)((int)node + 0x11) = *(char *)((int)node + 0x11) + '\x01';
          if (CB_K(node[9])) {
          dbgv("flush9",(unsigned)node);
          dbgv("flushcb9",(unsigned)node[9]);
            (*(code *)node[9])(node);
          }
          protocol_link_test_resend_flush_hook(node);
          work_i32 = node[2];
          pack_len = *(undefined2 *)(node + 3);
          pkt_type = *(undefined1 *)((int)node + 0x12);
          for (i = 0; i < 7; i = i + 1) {
            route_info[i] = *(undefined1 *)((int)node + i + 0x13);
          }
          protocol_port_transmit(port + 4,work_i32,pack_len,pkt_type);
          work_i32 = protocol_port_get_time();
          node[7] = work_i32;
        }
      }
      node = next_node;
      next_node = (int_u *)next_node[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(port + 7));
  }
  if (*(char *)((int)port + 0x16) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(port + 7));
    node = (int_u *)port[1];
    next_node = (int_u *)((int_u *)port[1])[1];
    while (node != port) {
      retry = *(char *)(node + 4);
      if (retry != '\0') {
        *(char *)(node + 4) = retry + -1;
        if ((retry == '\x01') && (*(short_u *)((int)node + 0x1a) == 0)) {
          if (CB_K(node[8])) {
          dbgv("flush8",(unsigned)node);
          dbgv("flushcb8",(unsigned)node[8]);
            (*(code *)node[8])(node,1);
          }
          free_node = true;
          *(int_u *)node[1] = *node;
          *(int_u *)(*node + 4) = node[1];
        }
        else {
          free_node = false;
          *(int_u *)node[1] = *node;
          *(int_u *)(*node + 4) = node[1];
          work_i32 = port[2];
          *(int_u **)(work_i32 + 4) = node;
          *node = work_i32;
          node[1] = (int)(port + 2);
          port[2] = (int)node;
          *(char *)((int)port + 0x17) = *(char *)((int)port + 0x17) + '\x01';
          work_i32 = protocol_port_get_time();
          node[7] = work_i32;
        }
        if (CB_K(node[9])) {
          dbgv("flush9",(unsigned)node);
          dbgv("flushcb9",(unsigned)node[9]);
          (*(code *)node[9])(node);
        }
        *(char *)((int)port + 0x16) = *(char *)((int)port + 0x16) + -1;
        work_i32 = node[2];
        pack_len = *(undefined2 *)(node + 3);
        pkt_type = *(undefined1 *)((int)node + 0x12);
        for (i = 0; i < 7; i = i + 1) {
          route_info[i] = *(undefined1 *)((int)node + i + 0x13);
        }
        protocol_port_transmit(port + 4,work_i32,pack_len,pkt_type);
        if (free_node) {
          protocol_port_free(node);
        }
      }
      node = next_node;
      next_node = (int_u *)next_node[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(port + 7));
  }
  return 0;
}


