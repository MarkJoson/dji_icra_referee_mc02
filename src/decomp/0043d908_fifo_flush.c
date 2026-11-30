/* 0043d908 fifo_flush */
/* Renamed: param_1 -> p_fifo, iVar1 -> base */

undefined4 fifo_flush(int_u *p_fifo)

{
  int base;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x40a);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 7));
  base = *p_fifo;
  if (p_fifo[4] == 0) {
    trap(0x1c00);
  }
  p_fifo[3] = 0;
  p_fifo[5] = base;
  p_fifo[6] = base;
  p_fifo[2] = (p_fifo[1] - base) / p_fifo[4];
  pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 7));
  return 0;
}


