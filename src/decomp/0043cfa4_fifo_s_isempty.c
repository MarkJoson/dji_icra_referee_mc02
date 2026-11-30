/* 0043cfa4 fifo_s_isempty */

bool fifo_s_isempty(int param_1)

{
  if (param_1 != 0) {
    return *(int_u *)(param_1 + 0xc) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x240);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


