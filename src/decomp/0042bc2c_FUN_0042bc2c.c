/* 0042bc2c FUN_0042bc2c */

void FUN_0042bc2c(int param_1,void *param_2,size_t param_3)

{
  unsigned char __pad16[16]; unsigned char __frame[6161];
#define local_a8 (*( ushort * )( __frame + 0 ))
  undefined1 auStack_a6 [130];
  undefined1 auStack_24 [28];
  
  local_a8 = (ushort)((uint)param_1 >> 8) | (ushort)(param_1 << 8);
  memcpy(auStack_a6,param_2,param_3);
  protocol_sendcfg_receiver(auStack_24,0xf,0,0);
  protocol_sendcfg_version(auStack_24,1);
  protocol_sendcfg_attr(auStack_24,1,0,0,0);
  protocol_send(auStack_24,0x1801,&local_a8,param_3 + 2);
  return;
}


