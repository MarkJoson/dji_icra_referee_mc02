/* 00429ec0 case_autotest_set_robotid_type (was FUN_00429ec0) */
void case_autotest_set_robotid_type(undefined1 *payload,char *status_out,undefined2 *reply_len) __asm__("FUN_00429ec0");
void case_autotest_set_robotid_type(undefined1 *payload,char *status_out,undefined2 *reply_len)

{
  undefined1 robot_type;
  int save_ret;
  
  robot_type = payload[1];
  sysparam_set_robotid(*payload);
  sysparam_set_robottype(robot_type);
  camera_update_channel();
  save_ret = sysparam_save();
  *reply_len = 1;
  *status_out = -(save_ret != 0);
  return;
}


