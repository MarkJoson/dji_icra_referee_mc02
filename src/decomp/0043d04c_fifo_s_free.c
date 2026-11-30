/* 0043d04c fifo_s_free */
/* Renamed: param_1 -> p_fifo */

undefined4 fifo_s_free(int p_fifo)

{
  if (p_fifo != 0) {
    return *(undefined4 *)(p_fifo + 8);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x277);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


