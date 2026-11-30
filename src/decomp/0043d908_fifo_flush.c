/* 0043d908 fifo_flush */

undefined4 fifo_flush(int_u *param_1)

{
  int iVar1;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x40a);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  pthread_mutex_lock((pthread_mutex_t *)(param_1 + 7));
  iVar1 = *param_1;
  if (param_1[4] == 0) {
    trap(0x1c00);
  }
  param_1[3] = 0;
  param_1[5] = iVar1;
  param_1[6] = iVar1;
  param_1[2] = (param_1[1] - iVar1) / param_1[4];
  pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 7));
  return 0;
}


