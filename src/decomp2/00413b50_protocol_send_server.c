/* 00413b50 protocol_send_server */

void protocol_send_server
               (undefined1 param_1,undefined2 param_2,undefined1 param_3,undefined1 param_4,
               undefined2 param_5,undefined4 param_6,undefined4 param_7)

{
  int iVar1;
  undefined1 auStack_30 [24];
  
  iVar1 = RobotState_ModuleIsOnLine(0x20);
  if (iVar1 != 0) {
    iVar1 = RobotCfgTab_GetValid();
    if (iVar1 != 0) {
      protocol_sendcfg_receiver(auStack_30,0x80,0,0);
      protocol_sendcfg_attr(auStack_30,param_1,param_2,param_3,param_4);
      protocol_sendcfg_version(auStack_30,1);
      protocol_send(auStack_30,param_5,param_6,param_7);
    }
  }
  return;
}


