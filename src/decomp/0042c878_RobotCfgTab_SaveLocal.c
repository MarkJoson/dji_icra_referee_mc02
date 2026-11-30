/* 0042c878 RobotCfgTab_SaveLocal */

void RobotCfgTab_SaveLocal(void)

{
  undefined4 uVar1;
  
  append_crc16(workCfgTab,0x145);
  uVar1 = sysparam_get_robottype();
  uVar1 = FUN_0042c440(uVar1);
  param_write(0,uVar1,workCfgTab,0x145);
  return;
}


