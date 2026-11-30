/* 0042d3a4 RobotState_IgnoreOfflineModule */

void RobotState_IgnoreOfflineModule(void)

{
  g_robot_state_module_inuse_cnt = g_robot_state_module_online_cnt;
  g_robot_state_module_inuse_mask_lo = g_robot_state_module_online_mask_lo;
  g_robot_state_module_inuse_mask_hi = g_robot_state_module_online_mask_hi;
  return;
}


