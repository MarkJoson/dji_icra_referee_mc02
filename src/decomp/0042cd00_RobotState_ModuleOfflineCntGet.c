/* 0042cd00 RobotState_ModuleOfflineCntGet */

undefined2 RobotState_ModuleOfflineCntGet(uint module_idx)

{
  /* wave 2: module_idx indexes the offline counter table. */
  return (&g_robot_state_module_offline_cnt_tab)[module_idx & 0xff];
}


