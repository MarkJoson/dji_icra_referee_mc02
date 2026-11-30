/* 0043d754 fifo_pre_read */
/* Renamed: param_1 -> p_fifo, param_2 -> index, param_3 -> p_item_out, uVar1 -> rc, __src -> p_src */

undefined4 fifo_pre_read(int_u *p_fifo,char index,void *p_item_out)

{
  undefined4 rc;
  void *p_src;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x3a3);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item_out == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x3a4);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((int)index < p_fifo[3]) {
    for (p_src = (void *)(p_fifo[5] + p_fifo[4] * (int)index); (void *)p_fifo[1] < p_src;
        p_src = (void *)((int)p_src + *p_fifo + (-1 - p_fifo[1]))) {
    }
    memcpy(p_item_out,p_src,p_fifo[4]);
    rc = 0;
  }
  else {
    rc = 0xffffffff;
  }
  return rc;
}


