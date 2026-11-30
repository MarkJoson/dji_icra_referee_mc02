/* 0043d254 fifo_init */
/* Renamed: param_1 -> p_fifo, param_2 -> buf, param_3 -> item_size, param_4 -> capacity, iVar1 -> item_size_i */

undefined4 fifo_init(int_u *p_fifo,int buf,char item_size,int capacity)

{
  int item_size_i;
  
  item_size_i = (int)item_size;
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x300);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (buf == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x301);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (item_size_i == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x302);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (capacity != 0) {
    *p_fifo = buf;
    p_fifo[5] = buf;
    p_fifo[6] = buf;
    p_fifo[2] = capacity;
    p_fifo[3] = 0;
    p_fifo[4] = item_size_i;
    p_fifo[1] = buf + item_size_i * capacity + -1;
    pthread_mutex_init((pthread_mutex_t *)(p_fifo + 7),(pthread_mutexattr_t *)0x0);
    return 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x303);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


