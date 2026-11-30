/* 0042cec0 RobotState_ModuleStateUpdate */

void RobotState_ModuleStateUpdate(uint module_idx,undefined1 state)

{
  /* wave 2: module_idx/state update the module state table. */
  (&g_robot_state_module_state_tab)[module_idx & 0xff] = state;
  return;
}


