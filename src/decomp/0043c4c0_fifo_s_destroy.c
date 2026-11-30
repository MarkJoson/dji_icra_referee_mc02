/* 0043c4c0 fifo_s_destroy */
/* Renamed: param_1 -> p_fifo */

void fifo_s_destroy(int_u *p_fifo)

{
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x74);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*p_fifo == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x75);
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


