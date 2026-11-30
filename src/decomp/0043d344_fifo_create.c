/* 0043d344 fifo_create */
/* Renamed: param_1 -> item_size, param_2 -> capacity, __ptr -> p_fifo, pvVar1 -> buf, iVar2 -> item_size_i */

void * fifo_create(char item_size,int capacity)

{
  void *p_fifo;
  void *buf;
  int item_size_i;
  
  item_size_i = (int)item_size;
  if (item_size_i == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,700);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (capacity == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x2bd);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  p_fifo = malloc(0x34);
  if (p_fifo == (void *)0x0) {
    p_fifo = (void *)0x0;
  }
  else {
    buf = malloc(item_size_i * capacity);
    if (buf == (void *)0x0) {
      free(p_fifo);
      p_fifo = (void *)0x0;
    }
    else {
      fifo_init(p_fifo,buf,item_size_i,capacity);
    }
  }
  return p_fifo;
}


