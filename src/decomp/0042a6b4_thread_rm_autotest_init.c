/* 0042a6b4 thread_rm_autotest_init */

undefined4 thread_rm_autotest_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_0042a4e0)), pthread_create((pthread_t *)&DAT_004918c8,(pthread_attr_t *)0x0,FUN_0042a4e0,(void *)0x0);
  return 0;
}


