/* 0043c914 fifo_s_puts_noprotect */
/* Renamed: param_1 -> p_fifo, param_2 -> p_src, param_3 -> len, __n -> n, __dest -> p_dst, __n_00 -> wrap_len */

size_t fifo_s_puts_noprotect(int_u *p_fifo,void *p_src,size_t len)

{
  size_t n;
  void *p_dst;
  size_t wrap_len;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x11a);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_src == (void *)0x0) {
    n = 0xffffffff;
  }
  else {
    n = p_fifo[2];
    if (n != 0) {
      if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
        p_fifo[5] = *p_fifo;
      }
      if ((int)n < (int)len) {
        len = n;
      }
      n = len;
      p_dst = (void *)p_fifo[5];
      wrap_len = (p_fifo[1] - (int)p_dst) + 1;
      if ((int)wrap_len < (int)n) {
        memcpy(p_dst,p_src,wrap_len);
        memcpy((void *)*p_fifo,(void *)((int)p_src + wrap_len),n - wrap_len);
        p_fifo[5] = *p_fifo + (n - wrap_len);
      }
      else {
        memcpy(p_dst,p_src,n);
        p_fifo[5] = p_fifo[5] + n;
      }
      p_fifo[2] = p_fifo[2] - n;
      p_fifo[3] = p_fifo[3] + n;
    }
  }
  return n;
}


