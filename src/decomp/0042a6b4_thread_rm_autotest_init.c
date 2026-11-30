/* 0042a6b4 thread_rm_autotest_init */

undefined4 thread_rm_autotest_init(void)

{
  dbgv("pcreate",(unsigned)(rm_autotest_thread)), pthread_create((pthread_t *)&g_autotest_thread_id,(pthread_attr_t *)0x0,rm_autotest_thread,(void *)0x0);
  return 0;
}


