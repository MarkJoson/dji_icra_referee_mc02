/* 0043d1c8 fifo_destory */
/* Renamed: param_1 -> p_fifo */

void fifo_destory(int_u *p_fifo)

{
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x2e5);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*p_fifo == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x2e6);
  }
  if ((void *)*p_fifo != (void *)0x0) {
    free((void *)*p_fifo);
    free(p_fifo);
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


