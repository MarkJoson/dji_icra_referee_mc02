/* 0043d754 fifo_pre_read */

undefined4 fifo_pre_read(int_u *param_1,char param_2,void *param_3)

{
  undefined4 uVar1;
  void *__src;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x3a3);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_3 == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x3a4);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((int)param_2 < param_1[3]) {
    for (__src = (void *)(param_1[5] + param_1[4] * (int)param_2); (void *)param_1[1] < __src;
        __src = (void *)((int)__src + *param_1 + (-1 - param_1[1]))) {
    }
    memcpy(param_3,__src,param_1[4]);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}


