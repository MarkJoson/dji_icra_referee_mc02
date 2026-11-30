/* 0043d254 fifo_init */

undefined4 fifo_init(int_u *param_1,int param_2,char param_3,int param_4)

{
  int iVar1;
  
  iVar1 = (int)param_3;
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x300);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x301);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (iVar1 == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x302);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_4 != 0) {
    *param_1 = param_2;
    param_1[5] = param_2;
    param_1[6] = param_2;
    param_1[2] = param_4;
    param_1[3] = 0;
    param_1[4] = iVar1;
    param_1[1] = param_2 + iVar1 * param_4 + -1;
    pthread_mutex_init((pthread_mutex_t *)(param_1 + 7),(pthread_mutexattr_t *)0x0);
    return 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x303);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


