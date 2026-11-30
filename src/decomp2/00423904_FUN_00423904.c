/* 00423904 FUN_00423904 */

void FUN_00423904(undefined1 param_1,uint param_2)

{
  undefined1 auStack_28 [24];
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  uint local_d;
  
  local_10 = 0xfe;
  local_e = 1;
  local_d = (param_2 & 0xff0000) >> 8 | (param_2 >> 0x18) << 0x10 | (param_2 >> 8) << 0x18;
  local_f = param_1;
  protocol_sendcfg_receiver(auStack_28,5,0,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_sendcfg_attr(auStack_28,1,0,0,0);
  protocol_send(auStack_28,0x1154,&local_10,7);
  return;
}


