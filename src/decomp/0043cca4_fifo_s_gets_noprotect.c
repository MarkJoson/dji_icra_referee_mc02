/* 0043cca4 fifo_s_gets_noprotect */
/* Renamed: param_1 -> p_fifo, param_2 -> p_dst, param_3 -> len, __n -> n, pvVar1 -> p_src, __n_00 -> wrap_len */

size_t fifo_s_gets_noprotect(int_u *p_fifo,void *p_dst,size_t len)

{
  size_t n;
  void *p_src;
  size_t wrap_len;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x1b0);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_dst == (void *)0x0) {
    n = 0xffffffff;
  }
  else {
    n = p_fifo[3];
    if (n != 0) {
      if ((uint)p_fifo[1] < (uint)p_fifo[4]) {
        p_fifo[4] = *p_fifo;
      }
      if ((int)n < (int)len) {
        len = n;
      }
      n = len;
      p_src = (void *)p_fifo[4];
      wrap_len = (p_fifo[1] - (int)p_src) + 1;
      if ((int)wrap_len < (int)n) {
        p_src = memcpy(p_dst,p_src,wrap_len);
        memcpy((void *)((int)p_src + wrap_len),(void *)*p_fifo,n - wrap_len);
        p_fifo[4] = *p_fifo + (n - wrap_len);
      }
      else {
        memcpy(p_dst,p_src,n);
        p_fifo[4] = p_fifo[4] + n;
      }
      p_fifo[2] = p_fifo[2] + n;
      p_fifo[3] = p_fifo[3] - n;
    }
  }
  return n;
}


