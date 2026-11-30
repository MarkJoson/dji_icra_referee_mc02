/* 00425ad8 thread_light_manager_init */

undefined4 thread_light_manager_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_00423d50)), pthread_create((pthread_t *)&DAT_004913b8,(pthread_attr_t *)0x0,FUN_00423d50,(void *)0x0);
  return 0;
}


