/* 0042c40c thread_user_interface_init */

undefined4 thread_user_interface_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_0042be5c)), pthread_create((pthread_t *)&DAT_00491d2c,(pthread_attr_t *)0x0,FUN_0042be5c,(void *)0x0);
  return 0;
}


