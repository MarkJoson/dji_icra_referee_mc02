/* 00440450 protocol_fifo_puts */

void protocol_fifo_puts(undefined4 data,undefined4 len,int fifo)

{
  fifo_s_puts(fifo + 8,data,len);
  return;
}


