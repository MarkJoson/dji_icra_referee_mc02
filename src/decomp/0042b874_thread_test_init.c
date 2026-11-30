/* 0042b874 thread_test_init */

undefined4 thread_test_init(void)

{
  dbgv("pcreate",(unsigned)(test_thread)), pthread_create((pthread_t *)&g_link_test_thread,(pthread_attr_t *)0x0,test_thread,(void *)0x0);
  return 0;
}


