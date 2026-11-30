/* 0042cd20 RobotState_ModuleIsOnLine */

uint RobotState_ModuleIsOnLine(undefined1 module_idx)

{
  /* wave 2: module_idx is tested in the 64-bit online mask. */
  uint online_bit;
  
  __lshrdi3(g_robot_state_module_online_mask_hi,g_robot_state_module_online_mask_lo,module_idx);
  return online_bit & 1;
}


