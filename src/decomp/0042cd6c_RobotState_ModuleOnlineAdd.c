/* 0042cd6c RobotState_ModuleOnlineAdd */

void RobotState_ModuleOnlineAdd(undefined1 module_idx)

{
  /* wave 2: shifted_mask = 1 << module_idx sets the online bit. */
  undefined8 shifted_mask;
  
  shifted_mask = __ashldi3(0,1,module_idx);
  g_robot_state_module_online_mask_hi = g_robot_state_module_online_mask_hi | (uint)((ulonglong)shifted_mask >> 0x20);
  g_robot_state_module_online_mask_lo = g_robot_state_module_online_mask_lo | (uint)shifted_mask;
  g_robot_state_module_online_cnt = g_robot_state_module_online_cnt + '\x01';
  return;
}


