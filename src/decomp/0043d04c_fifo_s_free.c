/* 0043d04c fifo_s_free */

undefined4 fifo_s_free(int param_1)

{
  if (param_1 != 0) {
    return *(undefined4 *)(param_1 + 8);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x277);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


