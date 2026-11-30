/* 0042692c thread_module_mon_init */

undefined4 thread_module_mon_init(void)

{
  dbgv("pcreate",(unsigned)(FUN_00427188)), pthread_create((pthread_t *)&DAT_00491688,(pthread_attr_t *)0x0,FUN_00427188,(void *)0x0);
  return 0;
}


