/* 004302cc mon_power_mgr_switch_current_update */

void mon_power_mgr_switch_current_update(void)

{
  undefined1 auStack_28 [24];
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  
  local_10 = 0;
  local_f = 0;
  local_e = 0;
  protocol_sendcfg_receiver(auStack_28,0xf,0,0);
  protocol_sendcfg_attr(auStack_28,2,500,1,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_send(auStack_28,0x1802,&local_10,3);
  return;
}


