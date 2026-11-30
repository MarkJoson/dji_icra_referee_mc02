/* 0043c798 fifo_s_puts */

size_t fifo_s_puts(int_u *param_1,void *param_2,size_t param_3)

{
  void *__dest;
  size_t sVar1;
  size_t __n;
  pthread_mutex_t *__mutex;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0xdd);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == (void *)0x0) {
    __n = 0xffffffff;
  }
  else {
    __mutex = (pthread_mutex_t *)(param_1 + 6);
    __n = 0;
    if (param_1[2] != 0) {
      pthread_mutex_lock(__mutex);
      sVar1 = param_1[2];
      if (sVar1 == 0) {
        pthread_mutex_unlock(__mutex);
        __n = sVar1;
      }
      else {
        if ((uint)param_1[1] < (uint)param_1[5]) {
          param_1[5] = *param_1;
        }
        __n = param_3;
        if ((int)sVar1 < (int)param_3) {
          __n = sVar1;
        }
        __dest = (void *)param_1[5];
        sVar1 = (param_1[1] - (int)__dest) + 1;
        if ((int)sVar1 < (int)__n) {
          memcpy(__dest,param_2,sVar1);
          memcpy((void *)*param_1,(void *)((int)param_2 + sVar1),__n - sVar1);
          param_1[5] = *param_1 + (__n - sVar1);
        }
        else {
          memcpy(__dest,param_2,__n);
          param_1[5] = param_1[5] + __n;
        }
        param_1[2] = param_1[2] - __n;
        param_1[3] = param_1[3] + __n;
        pthread_mutex_unlock(__mutex);
      }
    }
  }
  return __n;
}


