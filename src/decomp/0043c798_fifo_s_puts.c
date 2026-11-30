/* 0043c798 fifo_s_puts */
/* Renamed: param_1 -> p_fifo, param_2 -> p_src, param_3 -> len, __dest -> p_dst, sVar1 -> avail, __n -> n, __mutex -> mutex */

size_t fifo_s_puts(int_u *p_fifo,void *p_src,size_t len)

{
  void *p_dst;
  size_t avail;
  size_t n;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0xdd);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_src == (void *)0x0) {
    n = 0xffffffff;
  }
  else {
    mutex = (pthread_mutex_t *)(p_fifo + 6);
    n = 0;
    if (p_fifo[2] != 0) {
      pthread_mutex_lock(mutex);
      avail = p_fifo[2];
      if (avail == 0) {
        pthread_mutex_unlock(mutex);
        n = avail;
      }
      else {
        if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
          p_fifo[5] = *p_fifo;
        }
        n = len;
        if ((int)avail < (int)len) {
          n = avail;
        }
        p_dst = (void *)p_fifo[5];
        avail = (p_fifo[1] - (int)p_dst) + 1;
        if ((int)avail < (int)n) {
          memcpy(p_dst,p_src,avail);
          memcpy((void *)*p_fifo,(void *)((int)p_src + avail),n - avail);
          p_fifo[5] = *p_fifo + (n - avail);
        }
        else {
          memcpy(p_dst,p_src,n);
          p_fifo[5] = p_fifo[5] + n;
        }
        p_fifo[2] = p_fifo[2] - n;
        p_fifo[3] = p_fifo[3] + n;
        pthread_mutex_unlock(mutex);
      }
    }
  }
  return n;
}


