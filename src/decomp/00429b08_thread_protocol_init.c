/* 00429b08 thread_protocol_init */

undefined4 thread_protocol_init(void)

{
  pro_cmd_reg_init();
  protocol_user_init();
  com_uart1_init();
  com_usb_init();
  com_svrsock_init();
  com_svrsock_rmtool_init();
  com_ipc_init();
  dbgv("pcreate",(unsigned)(rcv_unpack_thread)), pthread_create((pthread_t *)&g_protocol_rcv_thread_id,(pthread_attr_t *)0x0,rcv_unpack_thread,(void *)0x0);
  dbgv("pcreate",(unsigned)(send_thread)), pthread_create((pthread_t *)&g_protocol_send_thread_id,(pthread_attr_t *)0x0,send_thread,(void *)0x0);
  return 0;
}


