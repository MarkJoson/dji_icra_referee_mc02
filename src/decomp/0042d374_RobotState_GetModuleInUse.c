/* 0042d374 RobotState_GetModuleInUse */

uint RobotState_GetModuleInUse(undefined4 bit_index)

{
  uint shift_result;
  
  __ashldi3(0,1,bit_index);
  return shift_result & (byte)g_robot_state_module_inuse_mask_lo;
}


