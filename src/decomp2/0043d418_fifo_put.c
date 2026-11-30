/* 0043d418 fifo_put */

undefined4 fifo_put(undefined4 *param_1,void *param_2)

{
  undefined4 uVar1;
  pthread_mutex_t *__mutex;
  
  if (param_1 == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x321);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x322);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  __mutex = (pthread_mutex_t *)(param_1 + 7);
  if (param_1[2] == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    pthread_mutex_lock(__mutex);
    if (param_1[2] == 0) {
      pthread_mutex_unlock(__mutex);
      uVar1 = 0xffffffff;
    }
    else {
      if ((uint)param_1[1] < (uint)param_1[6]) {
        param_1[6] = *param_1;
      }
      memcpy((void *)param_1[6],param_2,param_1[4]);
      param_1[6] = param_1[6] + param_1[4];
      param_1[2] = param_1[2] + -1;
      param_1[3] = param_1[3] + 1;
      pthread_mutex_unlock(__mutex);
      uVar1 = 0;
    }
  }
  return uVar1;
}


