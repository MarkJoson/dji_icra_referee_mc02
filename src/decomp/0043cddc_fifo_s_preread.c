/* 0043cddc fifo_s_preread */
/* Renamed: param_1 -> p_fifo, param_2 -> offset, iVar1 -> byte_value, pcVar2 -> pos */

int fifo_s_preread(int_u *p_fifo,int offset)

{
  int byte_value;
  char *pos;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x1e2);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  byte_value = 0;
  if (offset <= p_fifo[3]) {
    pos = (char *)(p_fifo[4] + offset);
    if ((char *)p_fifo[1] < pos) {
      pos = pos + *p_fifo + (-1 - p_fifo[1]);
    }
    byte_value = (int)*pos;
  }
  return byte_value;
}


