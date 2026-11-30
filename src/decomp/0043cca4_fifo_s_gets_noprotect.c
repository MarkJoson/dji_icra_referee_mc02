/* 0043cca4 fifo_s_gets_noprotect */

size_t fifo_s_gets_noprotect(int_u *param_1,void *param_2,size_t param_3)

{
  size_t __n;
  void *pvVar1;
  size_t __n_00;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x1b0);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == (void *)0x0) {
    __n = 0xffffffff;
  }
  else {
    __n = param_1[3];
    if (__n != 0) {
      if ((uint)param_1[1] < (uint)param_1[4]) {
        param_1[4] = *param_1;
      }
      if ((int)__n < (int)param_3) {
        param_3 = __n;
      }
      __n = param_3;
      pvVar1 = (void *)param_1[4];
      __n_00 = (param_1[1] - (int)pvVar1) + 1;
      if ((int)__n_00 < (int)__n) {
        pvVar1 = memcpy(param_2,pvVar1,__n_00);
        memcpy((void *)((int)pvVar1 + __n_00),(void *)*param_1,__n - __n_00);
        param_1[4] = *param_1 + (__n - __n_00);
      }
      else {
        memcpy(param_2,pvVar1,__n);
        param_1[4] = param_1[4] + __n;
      }
      param_1[2] = param_1[2] + __n;
      param_1[3] = param_1[3] - __n;
    }
  }
  return __n;
}


