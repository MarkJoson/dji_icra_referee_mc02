/* 0042e270 armor_reset_cfg */

void armor_reset_cfg(void)

{
  undefined1 auStack_28 [24];
  undefined1 local_10 [12];
  
  local_10[0] = 0;
  protocol_sendcfg_receiver(auStack_28,2,7,0x1f);
  protocol_sendcfg_version(auStack_28,1);
  protocol_sendcfg_attr(auStack_28,1,0,0,0);
  protocol_send(auStack_28,0x1018,local_10,1);
  return;
}


