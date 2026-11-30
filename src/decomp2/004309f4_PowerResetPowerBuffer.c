/* 004309f4 PowerResetPowerBuffer */

void PowerResetPowerBuffer(void)

{
  undefined1 auStack_28 [24];
  undefined1 local_10 [8];
  
  DAT_01897e6c = __floatsisf((int)DAT_01897e6a);
  local_10[0] = 0;
  protocol_sendcfg_receiver(auStack_28,0xf,0,0);
  protocol_sendcfg_attr(auStack_28,2,500,1,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_send(auStack_28,0x1806,local_10,1);
  return;
}


