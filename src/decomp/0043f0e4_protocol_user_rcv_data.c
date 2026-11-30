/* 0043f0e4 protocol_user_rcv_data */

int protocol_user_rcv_data(undefined4 param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  uint local_res8;
  undefined4 local_resc;
  
  puVar2 = (undefined4 *)(&DAT_01893578)[(param_3 >> 0x18) * 2];
  local_res8 = param_3;
  local_resc = param_4;
  while( true ) {
    if (puVar2 == &DAT_01893578 + (param_3 >> 0x18) * 2) {
      return 0x17;
    }
    iVar1 = memcmp((void *)((int)puVar2 + 0x41),&local_res8,7);
    if (iVar1 == 0) break;
    if ((*(int_u *)((int)puVar2 + 0x42) == 0) && (*(short_u *)((int)puVar2 + 0x46) == 0)) {
      memcpy((void *)((int)puVar2 + 0x41),&local_res8,7);
      break;
    }
    puVar2 = (undefined4 *)*puVar2;
  }
  iVar1 = protocol_fifo_puts_noprotect(param_1,param_2,puVar2);
  return (uint)(param_2 != iVar1) << 1;
}


