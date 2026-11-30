/* 0043d418 fifo_put */
/* Renamed: param_1 -> p_fifo, param_2 -> p_item, uVar1 -> rc, __mutex -> mutex */

undefined4 fifo_put(undefined4 *p_fifo,void *p_item)

{
  undefined4 rc;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x321);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x322);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  mutex = (pthread_mutex_t *)(p_fifo + 7);
  if (p_fifo[2] == 0) {
    rc = 0xffffffff;
  }
  else {
    pthread_mutex_lock(mutex);
    if (p_fifo[2] == 0) {
      pthread_mutex_unlock(mutex);
      rc = 0xffffffff;
    }
    else {
      if ((uint)p_fifo[1] < (uint)p_fifo[6]) {
        p_fifo[6] = *p_fifo;
      }
      memcpy((void *)p_fifo[6],p_item,p_fifo[4]);
      p_fifo[6] = p_fifo[6] + p_fifo[4];
      p_fifo[2] = p_fifo[2] + -1;
      p_fifo[3] = p_fifo[3] + 1;
      pthread_mutex_unlock(mutex);
      rc = 0;
    }
  }
  return rc;
}


