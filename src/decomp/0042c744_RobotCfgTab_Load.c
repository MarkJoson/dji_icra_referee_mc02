/* 0042c744 RobotCfgTab_Load */
#define k_work_cfg_len 0x145

void RobotCfgTab_Load(undefined1 robot_type)

{
  /* wave 2: param_id comes from robot_type; read_len checks the stored config size. */
  undefined4 param_id;
  int read_len;
  
  param_id = robot_cfg_type_to_param_id(robot_type);
  read_len = param_read(0,param_id,workCfgTab);
  if ((read_len != k_work_cfg_len) || (read_len = verify_crc16(workCfgTab,k_work_cfg_len), read_len == 0)) {
    robot_cfg_load_default(robot_type);
    puts("@@ kamin RobotCfgTab_LoadDefault.\r");
  }
  robot_cfg_update_vital_mask();
  return;
}


