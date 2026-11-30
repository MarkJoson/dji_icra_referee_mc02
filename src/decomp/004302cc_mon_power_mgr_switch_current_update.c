/* 004302cc mon_power_mgr_switch_current_update */

void mon_power_mgr_switch_current_update(void)

{
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[6162];
#define local_10 (*( undefined1 * )( __frame + 0 ))
#define local_f (*( undefined1 * )( __frame + 1 ))
#define local_e (*( undefined1 * )( __frame + 2 ))

  local_10 = 0;
  local_f = 0;
  local_e = 0;
  protocol_sendcfg_receiver(auStack_28,0xf,0,0);
  protocol_sendcfg_attr(auStack_28,2,500,1,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_send(auStack_28,0x1802,&local_10,3);
  return;
}


