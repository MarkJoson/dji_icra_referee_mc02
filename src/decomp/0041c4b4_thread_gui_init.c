/* 0041c4b4 thread_gui_init */

undefined4 thread_gui_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_0041bd50)), pthread_create((pthread_t *)&DAT_0048b354,(pthread_attr_t *)0x0,FUN_0041bd50,(void *)0x0);
  return 0;
}


