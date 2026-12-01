/* 004067ec FUN_004067ec */

undefined4 FUN_004067ec(void)

{
  undefined *puVar1;
  int iVar2;
  pthread_t __th;
  
  puVar1 = PTR_DAT_00406830;
  if (*(pthread_t *)PTR_DAT_00406830 != 0) {
    iVar2 = pthread_cancel(*(pthread_t *)PTR_DAT_00406830);
    if (iVar2 != 0) {
      puts(PTR_s_pthread_cancel_soft_timer_failed_00406838);
      return 0xffffffff;
    }
    __th = *(pthread_t *)puVar1;
    if (__th != 0) {
      iVar2 = pthread_join(__th,(void **)0x0);
      if (iVar2 == 0) {
        *(undefined4 *)puVar1 = 0;
        return 0;
      }
      puts(PTR_s_pthread_join_soft_timer_failed_00406834);
      return 0xffffffff;
    }
  }
  return 0;
}


