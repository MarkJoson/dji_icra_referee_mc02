/* 0043d084 fifo_s_flush */
/* Renamed: param_1 -> p_fifo, iVar1 -> base */

void fifo_s_flush(int_u *p_fifo)

{
  int base;
  
  if (p_fifo != (int_u *)0x0) {
    pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 6));
    base = *p_fifo;
    p_fifo[2] = (p_fifo[1] - base) + 1;
    p_fifo[3] = 0;
    p_fifo[4] = base;
    p_fifo[5] = base;
    pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 6));
    return;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x288);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


