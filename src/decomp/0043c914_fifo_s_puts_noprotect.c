/* 0043c914 fifo_s_puts_noprotect */

size_t fifo_s_puts_noprotect(int_u *param_1,void *param_2,size_t param_3)

{
  size_t __n;
  void *__dest;
  size_t __n_00;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x11a);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == (void *)0x0) {
    __n = 0xffffffff;
  }
  else {
    __n = param_1[2];
    if (__n != 0) {
      if ((uint)param_1[1] < (uint)param_1[5]) {
        param_1[5] = *param_1;
      }
      if ((int)__n < (int)param_3) {
        param_3 = __n;
      }
      __n = param_3;
      __dest = (void *)param_1[5];
      __n_00 = (param_1[1] - (int)__dest) + 1;
      if ((int)__n_00 < (int)__n) {
        memcpy(__dest,param_2,__n_00);
        memcpy((void *)*param_1,(void *)((int)param_2 + __n_00),__n - __n_00);
        param_1[5] = *param_1 + (__n - __n_00);
      }
      else {
        memcpy(__dest,param_2,__n);
        param_1[5] = param_1[5] + __n;
      }
      param_1[2] = param_1[2] - __n;
      param_1[3] = param_1[3] + __n;
    }
  }
  return __n;
}


