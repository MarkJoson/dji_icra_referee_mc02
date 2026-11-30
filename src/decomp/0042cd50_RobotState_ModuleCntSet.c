/* 0042cd50 RobotState_ModuleCntSet */

void RobotState_ModuleCntSet(uint module_idx,undefined2 offline_cnt)

{
  /* wave 2: module_idx/offline_cnt update the offline counter table. */
  (&g_robot_state_module_offline_cnt_tab)[module_idx & 0xff] = offline_cnt;
  return;
}


