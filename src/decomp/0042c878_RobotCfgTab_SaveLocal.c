/* 0042c878 RobotCfgTab_SaveLocal */
#define k_work_cfg_len 0x145

void RobotCfgTab_SaveLocal(void)

{
  /* wave 2: param_id is derived from the robot type. */
  undefined4 param_id;
  
  append_crc16(workCfgTab,k_work_cfg_len);
  param_id = sysparam_get_robottype();
  param_id = robot_cfg_type_to_param_id(param_id);
  param_write(0,param_id,workCfgTab,k_work_cfg_len);
  return;
}


