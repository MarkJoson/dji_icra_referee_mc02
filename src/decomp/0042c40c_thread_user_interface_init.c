/* 0042c40c thread_user_interface_init */

undefined4 thread_user_interface_init(void)

{
  dbgv("pcreate",(unsigned)(user_interface_thread)), pthread_create((pthread_t *)&g_ui_thread,(pthread_attr_t *)0x0,user_interface_thread,(void *)0x0);
  return 0;
}


