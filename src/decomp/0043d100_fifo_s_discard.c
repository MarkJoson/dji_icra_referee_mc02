/* 0043d100 fifo_s_discard */

int fifo_s_discard(int_u *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x296);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  pthread_mutex_lock((pthread_mutex_t *)(param_1 + 6));
  iVar2 = param_1[3];
  if (iVar2 < param_2) {
    param_2 = iVar2;
  }
  uVar1 = param_1[4] + param_2;
  if ((uint)param_1[1] < uVar1) {
    uVar1 = *param_1 + (uVar1 - param_1[1]) + -1;
  }
  param_1[4] = uVar1;
  param_1[3] = iVar2 - param_2;
  param_1[2] = param_1[2] + param_2;
  pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 6));
  return param_2;
}


