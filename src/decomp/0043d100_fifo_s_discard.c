/* 0043d100 fifo_s_discard */
/* Renamed: param_1 -> p_fifo, param_2 -> count, uVar1 -> read_pos, iVar2 -> used */

int fifo_s_discard(int_u *p_fifo,int count)

{
  uint read_pos;
  int used;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x296);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 6));
  used = p_fifo[3];
  if (used < count) {
    count = used;
  }
  read_pos = p_fifo[4] + count;
  if ((uint)p_fifo[1] < read_pos) {
    read_pos = *p_fifo + (read_pos - p_fifo[1]) + -1;
  }
  p_fifo[4] = read_pos;
  p_fifo[3] = used - count;
  p_fifo[2] = p_fifo[2] + count;
  pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 6));
  return count;
}


