/* 0043f0e4 protocol_user_rcv_data */
/* Renamed: param_1 -> p_fifo, param_2 -> len, param_3 -> route_key, param_4 -> route_tag, iVar1 -> cmp, local_res8 -> route_key_lo, local_resc -> route_key_hi, puVar2 -> recv */

int protocol_user_rcv_data(undefined4 p_fifo,int len,uint route_key,undefined4 route_tag)

{
  int cmp;
  undefined4 *recv;
  uint route_key_lo;
  undefined4 route_key_hi;
  
  recv = (undefined4 *)(&g_protocol_user_recv_tab)[(route_key >> 0x18) * 2];
  route_key_lo = route_key;
  route_key_hi = route_tag;
  while( true ) {
    if (recv == &g_protocol_user_recv_tab + (route_key >> 0x18) * 2) {
      return 0x17;
    }
    cmp = memcmp((void *)((int)recv + 0x41),&route_key_lo,7);
    if (cmp == 0) break;
    if ((*(int_u *)((int)recv + 0x42) == 0) && (*(short_u *)((int)recv + 0x46) == 0)) {
      memcpy((void *)((int)recv + 0x41),&route_key_lo,7);
      break;
    }
    recv = (undefined4 *)*recv;
  }
  cmp = protocol_fifo_puts_noprotect(p_fifo,len,recv);
  return (uint)(len != cmp) << 1;
}


