/* 0040679c FUN_0040679c */

undefined4 FUN_0040679c(void)

{
  undefined4 uVar1;
  int iVar2;
  pthread_attr_t pStack_30;
  
  pthread_attr_init(&pStack_30);
  pthread_attr_setstacksize(&pStack_30,DAT_004067dc);
  pthread_attr_setdetachstate(&pStack_30,0);
  if ((*(int *)PTR_DAT_004067e0 == 0) &&
     (iVar2 = pthread_create((pthread_t *)PTR_DAT_004067e0,&pStack_30,
                             (__start_routine *)PTR_LAB_00406750_1_004067e4,(void *)0x0), iVar2 != 0
     )) {
    puts(PTR_s_create_soft_timer_failed_004067e8);
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


