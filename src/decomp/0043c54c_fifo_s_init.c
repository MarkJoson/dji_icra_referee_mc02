/* 0043c54c fifo_s_init */

undefined4 fifo_s_init(int_u *param_1,int param_2,int param_3)

{
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x8f);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x90);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_3 != 0) {
    *param_1 = param_2;
    param_1[4] = param_2;
    param_1[5] = param_2;
    param_1[1] = param_2 + param_3 + -1;
    param_1[2] = param_3;
    param_1[3] = 0;
    pthread_mutex_init((pthread_mutex_t *)(param_1 + 6),(pthread_mutexattr_t *)0x0);
    return 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x91);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


