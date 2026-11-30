/* 0043d898 fifo_used */

undefined4 fifo_used(int param_1)

{
  if (param_1 != 0) {
    return *(undefined4 *)(param_1 + 0xc);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,1000);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


