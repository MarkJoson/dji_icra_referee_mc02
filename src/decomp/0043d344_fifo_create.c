/* 0043d344 fifo_create */

void * fifo_create(char param_1,int param_2)

{
  void *__ptr;
  void *pvVar1;
  int iVar2;
  
  iVar2 = (int)param_1;
  if (iVar2 == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,700);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x2bd);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  __ptr = malloc(0x34);
  if (__ptr == (void *)0x0) {
    __ptr = (void *)0x0;
  }
  else {
    pvVar1 = malloc(iVar2 * param_2);
    if (pvVar1 == (void *)0x0) {
      free(__ptr);
      __ptr = (void *)0x0;
    }
    else {
      fifo_init(__ptr,pvVar1,iVar2,param_2);
    }
  }
  return __ptr;
}


