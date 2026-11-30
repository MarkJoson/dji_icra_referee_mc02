/* 0043d540 fifo_get */
/* Renamed: param_1 -> p_fifo, param_2 -> p_item_out, uVar1 -> rc, __mutex -> mutex */

undefined4 fifo_get(undefined4 *p_fifo,void *p_item_out)

{
  undefined4 rc;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x34e);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item_out == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x34f);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  mutex = (pthread_mutex_t *)(p_fifo + 7);
  if (p_fifo[3] == 0) {
    rc = 0xffffffff;
  }
  else {
    pthread_mutex_lock(mutex);
    if (p_fifo[3] == 0) {
      pthread_mutex_unlock(mutex);
      rc = 0xffffffff;
    }
    else {
      if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
        p_fifo[5] = *p_fifo;
      }
      memcpy(p_item_out,(void *)p_fifo[5],p_fifo[4]);
      p_fifo[5] = p_fifo[5] + p_fifo[4];
      p_fifo[2] = p_fifo[2] + 1;
      p_fifo[3] = p_fifo[3] + -1;
      pthread_mutex_unlock(mutex);
      rc = 0;
    }
  }
  return rc;
}


