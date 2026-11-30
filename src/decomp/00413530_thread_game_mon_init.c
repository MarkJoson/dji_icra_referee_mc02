/* 00413530 thread_game_mon_init */

undefined4 thread_game_mon_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_00413c08)), pthread_create((pthread_t *)&DAT_0048aeb8,(pthread_attr_t *)0x0,FUN_00413c08,(void *)0x0);
  return 0;
}


