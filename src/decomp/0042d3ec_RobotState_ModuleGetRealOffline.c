/* 0042d3ec RobotState_ModuleGetRealOffline */

void RobotState_ModuleGetRealOffline(char *out)

{
  uint bit_result;
  int bit_index;
  uint offline_mask_hi;
  uint offline_mask_lo;
  
  offline_mask_hi = g_robot_state_module_inuse_mask_hi & ~g_robot_state_module_online_mask_hi;
  offline_mask_lo = g_robot_state_module_inuse_mask_lo & ~g_robot_state_module_online_mask_lo;
  *(uint *)(out + 8) = offline_mask_hi;
  *(uint *)(out + 0xc) = offline_mask_lo;
  *out = '\0';
  bit_index = 0;
  do {
    __lshrdi3(offline_mask_hi,offline_mask_lo,bit_index);
    if ((bit_result & 1) != 0) {
      *out = *out + '\x01';
    }
    bit_index = bit_index + 1;
  } while (bit_index != 0x40);
  return;
}


