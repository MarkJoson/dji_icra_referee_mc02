/* 0043d66c fifo_get_noprotect */

undefined4 fifo_get_noprotect(undefined4 *param_1,void *param_2)

{
  undefined4 uVar1;
  
  if (param_1 == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x37c);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x37d);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar1 = 0xffffffff;
  if (param_1[3] != 0) {
    if ((uint)param_1[1] < (uint)param_1[5]) {
      param_1[5] = *param_1;
    }
    memcpy(param_2,(void *)param_1[5],param_1[4]);
    param_1[5] = param_1[5] + param_1[4];
    param_1[2] = param_1[2] + 1;
    param_1[3] = param_1[3] + -1;
    uVar1 = 0;
  }
  return uVar1;
}


