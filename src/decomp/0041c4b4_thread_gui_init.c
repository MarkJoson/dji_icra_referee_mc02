/* 0041c4b4 thread_gui_init */

undefined4 thread_gui_init(void)

{
  dbgv("pcreate",(unsigned)(gui_loop)), pthread_create((pthread_t *)&g_gui_thread_id,(pthread_attr_t *)0x0,gui_loop,(void *)0x0);
  return 0;
}


