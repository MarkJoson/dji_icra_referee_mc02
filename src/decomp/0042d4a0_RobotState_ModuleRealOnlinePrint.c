/* 0042d4a0 RobotState_ModuleRealOnlinePrint */

void RobotState_ModuleRealOnlinePrint(void)

{
  uint inuse_bit;
  uint offline_bit;
  char *fmt;
  int module_idx;
  undefined **p_name;
  undefined1 offline_mask [8];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define offline_lo (*( undefined4 * )( __frame + 0 ))
#define offline_hi (*( undefined4 * )( __frame + 4 ))

  p_name = &p_comm_module_name_table;
  module_idx = 0;
  RobotState_ModuleGetRealOffline(offline_mask);
  do {
    __lshrdi3(g_robot_state_module_inuse_mask_hi,g_robot_state_module_inuse_mask_lo,module_idx);
    if ((inuse_bit & 1) != 0) {
      __lshrdi3(offline_lo,offline_hi,module_idx);
      fmt = "%-12s Offline !\r\n";
      if ((offline_bit & 1) == 0) {
        fmt = "%-12s Online\r\n";
      }
      printf(fmt,*p_name);
    }
    module_idx = module_idx + 1;
    p_name = p_name + 1;
  } while (module_idx != 0x21);
  puts("\r");
  return;
}


