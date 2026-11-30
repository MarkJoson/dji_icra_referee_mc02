/* 00440468 protocol_fifo_puts_noprotect */

void protocol_fifo_puts_noprotect(undefined4 data,undefined4 len,int fifo)

{
  fifo_s_puts_noprotect(fifo + 8,data,len);
  return;
}


