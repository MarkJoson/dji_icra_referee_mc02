/* 004235ec FUN_004235ec */

void FUN_004235ec(undefined1 param_1,uint param_2,uint param_3,uint param_4)

{
  undefined1 auStack_38 [24];
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined1 local_1c;
  undefined1 local_1b;
  uint local_1a;
  uint local_16;
  uint local_12;
  
  local_20 = 0xfe;
  local_1e = 1;
  local_1d = 1;
  local_1c = 0x32;
  local_1b = 0xff;
  local_1a = param_4 << 0x18 | param_4 >> 0x18 | (param_4 & 0xff0000) >> 8 | (param_4 & 0xff00) << 8
  ;
  local_16 = (param_2 >> 0x10 & 0xff) << 8 | (param_2 >> 0x18) << 0x10 | (param_2 >> 8) << 0x18;
  local_12 = (param_3 >> 0x10 & 0xff) << 8 | (param_3 >> 0x18) << 0x10 | (param_3 >> 8) << 0x18;
  local_1f = param_1;
  protocol_sendcfg_receiver(auStack_38,5,0,0);
  protocol_sendcfg_version(auStack_38,1);
  protocol_sendcfg_attr(auStack_38,1,0,0,0);
  protocol_send(auStack_38,0x1158,&local_20,0x12);
  return;
}


