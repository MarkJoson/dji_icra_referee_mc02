/* 00426610 mon_module_online_handler (was FUN_00426610) */
void mon_module_online_handler(uint module_idx,int event_msg) __asm__("FUN_00426610");
void mon_module_online_handler(uint module_idx,int event_msg)

{
  /* wave 2: module_idx selects the online action; light_channel is passed to light_manager_online. */
  undefined4 light_channel;
  
  module_mon_send_robot_info(*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
               *(byte *)(event_msg + 9) & 0x1f);
  if (module_idx == 0xf) {
    camera_online_process();
    return;
  }
  if (module_idx < 0x10) {
    if (module_idx == 0) {
      light_manager_online(0);
      light_channel = 1;
      goto LAB_004266f4;
    }
    light_channel = 2;
    if (module_idx == 0xe) goto LAB_004266f4;
  }
  else {
    if (module_idx == 0x11) {
      mon_power_mgr_switch_current_update();
      light_channel = RobotCfgTab_GetPowerLimit();
      power_mgr_calc_init(light_channel);
      return;
    }
    if (module_idx < 0x11) {
      module_mon_send_kick_out_state(1);
      return;
    }
    if (module_idx == 0x20) {
      return;
    }
  }
  light_channel = 3;
  if ((9 < module_idx - 1) && (light_channel = 4, 2 < module_idx - 0xb)) {
    return;
  }
LAB_004266f4:
  light_manager_online(light_channel);
  return;
}


