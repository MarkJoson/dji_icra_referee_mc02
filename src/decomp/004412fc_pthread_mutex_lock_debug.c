/* 004412fc pthread_mutex_lock_debug */

int pthread_mutex_lock_debug(pthread_mutex_t *param_1)

{
  int iVar1;
  int iVar2;
  undefined1 auStack_18 [12];
  
  get_systemtime(1,auStack_18);
  iVar1 = pthread_mutex_trylock(param_1);
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = pthread_mutex_lock(param_1);
  }
  get_timediff_us(1,auStack_18);
  return iVar2;
}


