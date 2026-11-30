/* 0043c54c fifo_s_init */
/* Renamed: param_1 -> p_fifo, param_2 -> buf, param_3 -> size */

undefined4 fifo_s_init(int_u *p_fifo,int buf,int size)

{
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x8f);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (buf == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x90);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (size != 0) {
    *p_fifo = buf;
    p_fifo[4] = buf;
    p_fifo[5] = buf;
    p_fifo[1] = buf + size + -1;
    p_fifo[2] = size;
    p_fifo[3] = 0;
    pthread_mutex_init((pthread_mutex_t *)(p_fifo + 6),(pthread_mutexattr_t *)0x0);
    return 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x91);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


