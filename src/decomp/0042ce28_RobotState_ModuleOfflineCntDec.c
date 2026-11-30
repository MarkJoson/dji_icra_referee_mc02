/* 0042ce28 RobotState_ModuleOfflineCntDec */

void RobotState_ModuleOfflineCntDec(code *offline_cb)

{
  /* wave 2: offline_cb is invoked when a counter drops to zero; p_cnt_entry scans the table. */
  ushort cnt;
  int module_idx;
  ushort *p_cnt_entry;
  
  p_cnt_entry = &g_robot_state_module_offline_cnt_tab;
  module_idx = 0;
  do {
    cnt = *p_cnt_entry;
    if (cnt < 2) {
      if (cnt != 0) {
        *p_cnt_entry = 0;
        RobotState_ModuleOnlineDec(module_idx);
        if (offline_cb != (code *)0x0) {
          (*offline_cb)(module_idx);
        }
      }
    }
    else {
      *p_cnt_entry = cnt - 1;
    }
    module_idx = module_idx + 1;
    p_cnt_entry = p_cnt_entry + 1;
  } while (module_idx != 0x21);
  return;
}


