/* 00441fc0 fix_system */

undefined4 fix_system(char *param_1)

{
  int iVar1;
  
  if (DAT_01893758 == '\0') {
    iVar1 = pthread_mutex_init((pthread_mutex_t *)&DAT_01893740,(pthread_mutexattr_t *)0x0);
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    DAT_01893758 = '\x01';
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_01893740);
  system(param_1);
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_01893740);
  return 0;
}


