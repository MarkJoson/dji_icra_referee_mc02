/* 0043c600 fifo_s_create */
/* Renamed: param_1 -> size, __ptr -> p_fifo, pvVar1 -> buf */

void * fifo_s_create(size_t size)

{
  void *p_fifo;
  void *buf;
  
  if (size == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x4e);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  p_fifo = malloc(0x30);
  if (p_fifo == (void *)0x0) {
    p_fifo = (void *)0x0;
  }
  else {
    buf = malloc(size);
    if (buf == (void *)0x0) {
      free(p_fifo);
      p_fifo = (void *)0x0;
    }
    else {
      fifo_s_init(p_fifo,buf,size);
    }
  }
  return p_fifo;
}


