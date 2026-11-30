/* 0043d898 fifo_used */
/* Renamed: param_1 -> p_fifo */

undefined4 fifo_used(int p_fifo)

{
  if (p_fifo != 0) {
    return *(undefined4 *)(p_fifo + 0xc);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,1000);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


