/* 004309f4 PowerResetPowerBuffer */

void PowerResetPowerBuffer(void)

{
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( undefined1 (*)[8] )( __frame + 0 ))
  DAT_01897e6c = __floatsisf((int)DAT_01897e6a);
  local_10[0] = 0;
  protocol_sendcfg_receiver(auStack_28,0xf,0,0);
  protocol_sendcfg_attr(auStack_28,2,500,1,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_send(auStack_28,0x1806,local_10,1);
  return;
}


