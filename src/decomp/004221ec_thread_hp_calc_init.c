/* 004221ec thread_hp_calc_init */

undefined4 thread_hp_calc_init(void)

{
  dbgv("pcreate",(unsigned)(hp_calc_thread_main)), pthread_create((pthread_t *)&g_hp_calc_thread_id,(pthread_attr_t *)0x0,hp_calc_thread_main,(void *)0x0);
  return 0;
}


