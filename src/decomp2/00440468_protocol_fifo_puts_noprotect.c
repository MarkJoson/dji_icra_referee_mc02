/* 00440468 protocol_fifo_puts_noprotect */

void protocol_fifo_puts_noprotect(undefined4 param_1,undefined4 param_2,int param_3)

{
  fifo_s_puts_noprotect(param_3 + 8,param_1,param_2);
  return;
}


