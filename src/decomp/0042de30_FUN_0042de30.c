/* 0042de30 FUN_0042de30 */

void FUN_0042de30(uint param_1)

{
  int iVar1;
  uint uVar2;
  undefined1 local_res0;
  undefined1 auStack_28 [28];
  
  uVar2 = param_1 >> 0x10 & 0x1f;
  iVar1 = RobotCfgTab_GetArmorCfg();
  if (uVar2 < 0xb) {
    local_res0 = (undefined1)(param_1 >> 0x18);
    protocol_sendcfg_receiver(auStack_28,local_res0,param_1 >> 0x15 & 7,uVar2);
    protocol_sendcfg_version(auStack_28,1);
    protocol_sendcfg_attr(auStack_28,2,500,1,0);
    protocol_send(auStack_28,0x1017,iVar1 + uVar2 * 0xc,0xc);
  }
  return;
}


