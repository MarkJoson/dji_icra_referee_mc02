/* 0042b874 thread_test_init */

undefined4 thread_test_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_0042b274)), pthread_create((pthread_t *)&DAT_00491cd8,(pthread_attr_t *)0x0,FUN_0042b274,(void *)0x0);
  return 0;
}


