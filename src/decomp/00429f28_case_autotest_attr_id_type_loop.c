/* 00429f28 case_autotest_attr_id_type_loop */

void case_autotest_attr_id_type_loop(void)

{
  g_autotest_attr_robot_id._0_1_ = sysparam_get_robotid();
  g_autotest_attr_robot_type = sysparam_get_robottype();
  return;
}


