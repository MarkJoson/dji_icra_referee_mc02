/* 0043ce5c fifo_s_prereads */
/* Renamed: param_1 -> p_fifo, param_2 -> p_dst, param_3 -> offset, param_4 -> len, iVar1 -> used, sVar2 -> n, __src -> p_src, __n -> copy_len ... */

size_t fifo_s_prereads(int_u *p_fifo,void *p_dst,int offset,size_t len)

{
  int used;
  size_t n;
  void *p_src;
  size_t copy_len;
  pthread_mutex_t *mutex;
  void *buf_end;
  size_t first_len;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x200);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (((p_dst == (void *)0x0) || (p_fifo[3] == 0)) || (p_fifo[3] <= offset)) {
    n = 0xffffffff;
  }
  else {
    mutex = (pthread_mutex_t *)(p_fifo + 6);
    pthread_mutex_lock(mutex);
    used = p_fifo[3];
    if ((used == 0) || (used <= offset)) {
      pthread_mutex_unlock(mutex);
      n = 0xffffffff;
    }
    else {
      buf_end = (void *)p_fifo[1];
      p_src = (void *)(p_fifo[4] + offset);
      if (buf_end < p_src) {
        p_src = (void *)((int)p_src + *p_fifo + (-1 - (int)buf_end));
      }
      n = used - offset;
      if ((int)len < used - offset) {
        n = len;
      }
      first_len = (int)buf_end + (1 - (int)p_src);
      copy_len = n;
      if ((int)first_len < (int)n) {
        memcpy(p_dst,p_src,first_len);
        p_src = (void *)*p_fifo;
        p_dst = (void *)((int)p_dst + first_len);
        copy_len = n - first_len;
      }
      memcpy(p_dst,p_src,copy_len);
      pthread_mutex_unlock(mutex);
    }
  }
  return n;
}


