/* 0043ca54 fifo_s_get */
/* Renamed: param_1 -> p_fifo, iVar1 -> byte_value */

int fifo_s_get(undefined4 *p_fifo)

{
  int byte_value;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x14b);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  byte_value = 0;
  if (p_fifo[3] != 0) {
    pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 6));
    if (p_fifo[3] != 0) {
      if ((uint)p_fifo[1] < (uint)p_fifo[4]) {
        p_fifo[4] = *p_fifo;
      }
      byte_value = (int)*(char *)p_fifo[4];
      p_fifo[4] = (char *)p_fifo[4] + 1;
      p_fifo[3] = p_fifo[3] + -1;
      p_fifo[2] = p_fifo[2] + 1;
    }
    pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 6));
  }
  return byte_value;
}


