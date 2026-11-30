/* 004235ec FUN_004235ec */

void FUN_004235ec(undefined1 param_1,uint param_2,uint param_3,uint param_4)

{
  undefined1 auStack_38 [24];
  unsigned char __pad16[16]; unsigned char __frame[65302];
#define local_20 (*( undefined1 * )( __frame + 0 ))
#define local_1f (*( undefined1 * )( __frame + 1 ))
#define local_1e (*( undefined1 * )( __frame + 2 ))
#define local_1d (*( undefined1 * )( __frame + 3 ))
#define local_1c (*( undefined1 * )( __frame + 4 ))
#define local_1b (*( undefined1 * )( __frame + 5 ))
#define local_1a (*( uint * )( __frame + 6 ))
#define local_16 (*( uint * )( __frame + 10 ))
#define local_12 (*( uint * )( __frame + 14 ))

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


