/* 0043d828 fifo_is_empty */
/* Renamed: param_1 -> p_fifo */

bool fifo_is_empty(int p_fifo)

{
  if (p_fifo != 0) {
    return *(int_u *)(p_fifo + 0xc) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x3c5);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


