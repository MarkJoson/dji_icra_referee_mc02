/* 0042692c thread_module_mon_init */

undefined4 thread_module_mon_init(void)

{
  dbgv("pcreate",(unsigned)(module_mon_thread)), pthread_create((pthread_t *)&g_module_mon_thread_id,(pthread_attr_t *)0x0,module_mon_thread,(void *)0x0);
  return 0;
}


