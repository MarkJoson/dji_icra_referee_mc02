/* 0043d66c fifo_get_noprotect */
/* Renamed: param_1 -> p_fifo, param_2 -> p_item_out, uVar1 -> rc */

undefined4 fifo_get_noprotect(undefined4 *p_fifo,void *p_item_out)

{
  undefined4 rc;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x37c);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item_out == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x37d);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  rc = 0xffffffff;
  if (p_fifo[3] != 0) {
    if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
      p_fifo[5] = *p_fifo;
    }
    memcpy(p_item_out,(void *)p_fifo[5],p_fifo[4]);
    p_fifo[5] = p_fifo[5] + p_fifo[4];
    p_fifo[2] = p_fifo[2] + 1;
    p_fifo[3] = p_fifo[3] + -1;
    rc = 0;
  }
  return rc;
}


