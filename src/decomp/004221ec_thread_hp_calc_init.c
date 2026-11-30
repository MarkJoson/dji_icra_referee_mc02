/* 004221ec thread_hp_calc_init */

undefined4 thread_hp_calc_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_00421f00)), pthread_create((pthread_t *)&DAT_00491370,(pthread_attr_t *)0x0,FUN_00421f00,(void *)0x0);
  return 0;
}


