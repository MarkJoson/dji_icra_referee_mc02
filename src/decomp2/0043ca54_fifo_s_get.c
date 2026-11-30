/* 0043ca54 fifo_s_get */

int fifo_s_get(undefined4 *param_1)

{
  int iVar1;
  
  if (param_1 == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x14b);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar1 = 0;
  if (param_1[3] != 0) {
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 6));
    if (param_1[3] != 0) {
      if ((uint)param_1[1] < (uint)param_1[4]) {
        param_1[4] = *param_1;
      }
      iVar1 = (int)*(char *)param_1[4];
      param_1[4] = (char *)param_1[4] + 1;
      param_1[3] = param_1[3] + -1;
      param_1[2] = param_1[2] + 1;
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 6));
  }
  return iVar1;
}


