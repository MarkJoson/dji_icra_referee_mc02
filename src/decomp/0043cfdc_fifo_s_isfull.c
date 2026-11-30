/* 0043cfdc fifo_s_isfull */
/* Renamed: param_1 -> p_fifo */

bool fifo_s_isfull(int p_fifo)

{
  if (p_fifo != 0) {
    return *(int_u *)(p_fifo + 8) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x253);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


