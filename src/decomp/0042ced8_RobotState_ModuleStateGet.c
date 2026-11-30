/* 0042ced8 RobotState_ModuleStateGet */

undefined1 RobotState_ModuleStateGet(uint module_idx)

{
  /* wave 2: module_idx indexes the module state table. */
  return (&g_robot_state_module_state_tab)[module_idx & 0xff];
}


