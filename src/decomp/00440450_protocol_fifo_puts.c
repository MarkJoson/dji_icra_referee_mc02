/* 00440450 protocol_fifo_puts */

void protocol_fifo_puts(undefined4 param_1,undefined4 param_2,int param_3)

{
  fifo_s_puts(param_3 + 8,param_1,param_2);
  return;
}


