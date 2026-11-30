/* 0043c600 fifo_s_create */

void * fifo_s_create(size_t param_1)

{
  void *__ptr;
  void *pvVar1;
  
  if (param_1 == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x4e);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  __ptr = malloc(0x30);
  if (__ptr == (void *)0x0) {
    __ptr = (void *)0x0;
  }
  else {
    pvVar1 = malloc(param_1);
    if (pvVar1 == (void *)0x0) {
      free(__ptr);
      __ptr = (void *)0x0;
    }
    else {
      fifo_s_init(__ptr,pvVar1,param_1);
    }
  }
  return __ptr;
}


