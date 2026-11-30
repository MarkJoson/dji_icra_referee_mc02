/* 0044171c event_subscriber_init */

undefined4 event_subscriber_init(undefined4 *param_1,undefined4 param_2)

{
  pthread_mutex_t *__mutex;
  undefined4 uVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = param_2;
  param_1[3] = 0;
  __mutex = (pthread_mutex_t *)heap_malloc(0x18);
  param_1[4] = &__mutex->__data;
  if (__mutex == (pthread_mutex_t *)0x0) {
    uVar1 = 0xffffffff;
  }
  else {
    pthread_mutex_init(__mutex,(pthread_mutexattr_t *)0x0);
    uVar1 = 0;
  }
  return uVar1;
}


