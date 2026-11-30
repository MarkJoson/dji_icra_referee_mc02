/* 0042d3c8 RobotState_ModuleGetInUse */

void RobotState_ModuleGetInUse(undefined1 *param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  uVar2 = DAT_00491e34;
  *(undefined4 *)(param_1 + 8) = DAT_00491e30;
  uVar1 = DAT_00491e28;
  *(undefined4 *)(param_1 + 0xc) = uVar2;
  *param_1 = uVar1;
  return;
}


