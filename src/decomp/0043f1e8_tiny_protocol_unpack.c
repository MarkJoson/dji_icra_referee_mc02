/* 0043f1e8 tiny_protocol_unpack */
/* Renamed: param_1 -> route_key, param_2 -> route_tag, iVar1 -> cmp, local_res0 -> route_key_lo, local_res4 -> route_key_hi, puVar2 -> recv */

undefined4 tiny_protocol_unpack(uint route_key,undefined4 route_tag)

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
  tiny_protocol_extract(recv);
  return 0;
}


