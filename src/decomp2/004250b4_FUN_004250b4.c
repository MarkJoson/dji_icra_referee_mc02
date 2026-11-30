/* 004250b4 FUN_004250b4 */

void FUN_004250b4(uint param_1,undefined1 param_2)

{
  undefined1 auStack_28 [24];
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  uint local_c;
  
  local_10 = 0xfe;
  local_f = 1;
  local_e = 1;
  local_c = (param_1 & 0xff0000) >> 8 | (param_1 >> 0x18) << 0x10 | (param_1 >> 8) << 0x18;
  local_d = param_2;
  protocol_sendcfg_receiver(auStack_28,5,0,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_sendcfg_attr(auStack_28,1,0,0,0);
  protocol_send(auStack_28,0x1156,&local_10,8);
  return;
}


