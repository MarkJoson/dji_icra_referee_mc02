/* 00425ad8 thread_light_manager_init */

undefined4 thread_light_manager_init(void)

{
  dbgv("pcreate",(unsigned)(light_manager_thread_main)), pthread_create((pthread_t *)&g_light_manager_thread_id,(pthread_attr_t *)0x0,light_manager_thread_main,(void *)0x0);
  return 0;
}


