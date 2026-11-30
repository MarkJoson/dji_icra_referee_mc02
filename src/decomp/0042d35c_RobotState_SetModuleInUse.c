/* 0042d35c RobotState_SetModuleInUse */

void RobotState_SetModuleInUse
               (undefined1 module_count,undefined4 unused,undefined4 inuse_mask_hi,undefined4 inuse_mask_lo)

{
  g_robot_state_module_inuse_cnt = module_count;
  g_robot_state_module_inuse_mask_lo = inuse_mask_lo;
  g_robot_state_module_inuse_mask_hi = inuse_mask_hi;
  return;
}


