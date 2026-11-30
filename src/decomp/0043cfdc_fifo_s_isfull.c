/* 0043cfdc fifo_s_isfull */

bool fifo_s_isfull(int param_1)

{
  if (param_1 != 0) {
    return *(int_u *)(param_1 + 8) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x253);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


