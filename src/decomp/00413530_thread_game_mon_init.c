/* 00413530 thread_game_mon_init */

undefined4 thread_game_mon_init(void)

{
  dbgv("pcreate",(unsigned)(game_mon_loop)), pthread_create((pthread_t *)&g_game_mon_thread_id,(pthread_attr_t *)0x0,game_mon_loop,(void *)0x0);
  return 0;
}


