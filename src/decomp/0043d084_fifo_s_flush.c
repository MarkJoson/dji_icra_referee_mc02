/* 0043d084 fifo_s_flush */

void fifo_s_flush(int_u *param_1)

{
  int iVar1;
  
  if (param_1 != (int_u *)0x0) {
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 6));
    iVar1 = *param_1;
    param_1[2] = (param_1[1] - iVar1) + 1;
    param_1[3] = 0;
    param_1[4] = iVar1;
    param_1[5] = iVar1;
    pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 6));
    return;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x288);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


