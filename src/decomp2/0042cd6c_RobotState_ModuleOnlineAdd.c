/* 0042cd6c RobotState_ModuleOnlineAdd */

void RobotState_ModuleOnlineAdd(undefined1 param_1)

{
  undefined8 uVar1;
  
  uVar1 = __ashldi3(0,1,param_1);
  DAT_00491e20 = DAT_00491e20 | (uint)((ulonglong)uVar1 >> 0x20);
  DAT_00491e24 = DAT_00491e24 | (uint)uVar1;
  DAT_00491e18 = DAT_00491e18 + '\x01';
  return;
}


