extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043ee68 protocol_user_init */
/* Renamed: __s -> recv, uVar1 -> scratch, iVar2 -> head_link, uVar3 -> robot_id, puVar4 -> port, __src -> port_desc, piVar5 -> recv_head, __s_00 -> port_obj ... */
#define k_protocol_port_obj_size 0x68
#define k_protocol_recv_obj_size 0x5c

undefined4 protocol_user_init(void)

{
  int_u *recv;
  undefined4 scratch;
  int head_link;
  undefined4 robot_id;
  undefined4 *port;
  char *port_desc;
  int_u *recv_head;
  undefined4 *port_obj;
  int i;
  
  port_desc = k_periph_uart1_name;
  port = &g_protocol_user_port0_resend_list;
  recv_head = &g_protocol_user_recv_tab;
  do {
    port_obj = port + -2;
    memset(port_obj,0,k_protocol_port_obj_size);
    *(char *)(port + 4) = (char)*(undefined4 *)(port_desc + -0x12);
    port[2] = *(undefined4 *)(port_desc + -0xe);
    strcpy((char *)(port + 0xb),port_desc);
    pthread_mutex_init((pthread_mutex_t *)(port + 5),(pthread_mutexattr_t *)0x0);
    port[-2] = port_obj;
    port[-1] = port_obj;
    *port = port;
    port[1] = port;
    *recv_head = (int)recv_head;
    recv_head[1] = (int)recv_head;
    for (i = 0; i < (int)(uint)*(ushort *)(port_desc + -2); i = i + 1) {
      recv = (int_u *)heap_malloc(k_protocol_recv_obj_size);
      scratch = heap_malloc(*(undefined4 *)(port_desc + -6));
      memset(recv,0,k_protocol_recv_obj_size);
      *(char *)((int)recv + 0x41) = (char)*(undefined4 *)(port_desc + -0x12);
      strncpy((char *)((int)recv + 0x49),port_desc,0x10);
      fifo_s_init(recv + 2,scratch,*(undefined4 *)(port_desc + -6));
      head_link = *recv_head;
      *(int_u **)(head_link + 4) = recv;
      *recv = head_link;
      recv[1] = (int)recv_head;
      *recv_head = (int)recv;
    }
    port_desc = port_desc + 0x44;
    port = port + 0x1a;
    recv_head = recv_head + 2;
  } while (port_desc != (char *)((int)&usb_state + 2));
  if (!rm_quiet) dbgv("pu@router",(unsigned)p_protocol_pre_route_cb);
  protocol_router_init(&k_protocol_router_table,0x10,&g_protocol_user_port_tab);
  if (!rm_quiet) dbgv("pu@router+",(unsigned)p_protocol_pre_route_cb);
  scratch = sysparam_get_robottype();
  robot_id = sysparam_get_robotid();
  protocol_local_init(scratch,robot_id,1,0,0);
  if (!rm_quiet) dbgv("pu@enc",(unsigned)p_protocol_pre_route_cb);
  protocol_encrypt_init();
  if (!rm_quiet) dbgv("pu@enc+",(unsigned)p_protocol_pre_route_cb);
  return 0;
}


