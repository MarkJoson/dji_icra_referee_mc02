/* 0042d3c8 RobotState_ModuleGetInUse */

void RobotState_ModuleGetInUse(undefined1 *out)

{
  undefined1 module_count;
  undefined4 inuse_mask_lo;
  
  inuse_mask_lo = g_robot_state_module_inuse_mask_lo;
  *(undefined4 *)(out + 8) = g_robot_state_module_inuse_mask_hi;
  module_count = g_robot_state_module_inuse_cnt;
  *(undefined4 *)(out + 0xc) = inuse_mask_lo;
  *out = module_count;
  return;
}


