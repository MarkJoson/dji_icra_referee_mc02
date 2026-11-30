/* 0043c694 fifo_s_put */
/* Renamed: param_1 -> p_fifo, param_2 -> byte_value, uVar1 -> rc, __mutex -> mutex */

undefined4 fifo_s_put(undefined4 *p_fifo,undefined1 byte_value)

{
  undefined4 rc;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0xb0);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  mutex = (pthread_mutex_t *)(p_fifo + 6);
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
      if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
        p_fifo[5] = *p_fifo;
      }
      *(undefined1 *)p_fifo[5] = byte_value;
      p_fifo[5] = p_fifo[5] + 1;
      p_fifo[2] = p_fifo[2] + -1;
      p_fifo[3] = p_fifo[3] + 1;
      pthread_mutex_unlock(mutex);
      rc = 0;
    }
  }
  return rc;
}


