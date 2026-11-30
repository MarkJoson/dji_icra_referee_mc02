/* 004263c0 mon_module_offline_cb (was FUN_004263c0) */
void mon_module_offline_cb(uint module_idx) __asm__("FUN_004263c0");
void mon_module_offline_cb(uint module_idx)

{
  /* wave 2: module_idx selects the offline action; light_channel is passed to light_manager_offline. */
  undefined4 light_channel;
  
  module_idx = module_idx & 0xff;
  if (module_idx < 0x21) {
    module_state_errno_fault_del(module_idx);
    module_state_errno_set(module_idx,0xff);
    if (module_idx == 0xf) {
      camera_offline_process();
      return;
    }
    if (module_idx < 0x10) {
      if (module_idx == 0) {
        light_manager_offline(0);
        light_channel = 1;
        goto LAB_00426488;
      }
      light_channel = 2;
      if (module_idx == 0xe) goto LAB_00426488;
    }
    else {
      if (module_idx == 0x11) {
        power_mgr_init();
        return;
      }
      if (module_idx == 0x20) {
        RobotState_SetWorkMode(1);
        return;
      }
    }
    light_channel = 3;
    if ((module_idx - 1 < 10) || (light_channel = 4, module_idx - 0xb < 3)) {
LAB_00426488:
      light_manager_offline(light_channel);
      return;
    }
  }
  return;
}


