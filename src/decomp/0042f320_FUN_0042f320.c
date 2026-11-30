/* 0042f320 camera_get_vtm_channel (was FUN_0042f320) */
uint camera_get_vtm_channel(void) __asm__("FUN_0042f320");
uint camera_get_vtm_channel(void)

{
  uint area_id;
  uint auto_channel;
  undefined4 robot_id;
  uint area_mask;
  undefined4 area_class;
  
  if (g_camera_version != 0) {
    auto_channel = 0;
    if (g_camera_version == 1) {
      area_id = RobotState_GetArea();
      robot_id = sysparam_get_robotid();
      area_mask = 1 << (area_id & 0x1f);
      if (area_id < 8) {
        if ((area_mask & 0x81) == 0) {
          if ((area_mask & 0x48) == 0) {
            area_class = 0;
            if ((area_mask & 0x12) == 0) goto LAB_0042f4b8;
          }
          else {
            area_class = 1;
            robot_id = 0;
          }
        }
        else {
          area_class = 2;
          if (g_camera_country_code != 2) {
            if (g_camera_country_code != 1) goto LAB_0042f4b8;
            area_class = 1;
          }
        }
        auto_channel = robot_vtm_ch_get(area_class,robot_id);
      }
    }
    goto LAB_0042f4b8;
  }
  area_id = RobotState_GetArea();
  auto_channel = sysparam_get_robotid();
  if (area_id < 6) {
    if (area_id == 0) goto LAB_0042f3bc;
    if (auto_channel == 6) {
      auto_channel = 0xb;
      goto LAB_0042f4b8;
    }
    if (auto_channel == 0x10) {
      auto_channel = 0xc;
      goto LAB_0042f4b8;
    }
    if ((auto_channel - 1 & 0xff) < 5) goto LAB_0042f4b8;
    area_id = auto_channel - 5;
    if (4 < (auto_channel - 0xb & 0xff)) {
      auto_channel = 0;
      goto LAB_0042f4b8;
    }
  }
  else {
    if (area_id != 7) {
      auto_channel = 0;
      goto LAB_0042f4b8;
    }
LAB_0042f3bc:
    if (auto_channel == 6) {
      auto_channel = 0x12;
      goto LAB_0042f4b8;
    }
    if (auto_channel == 0x10) {
      auto_channel = 0xe;
      goto LAB_0042f4b8;
    }
    if ((auto_channel - 1 & 0xff) < 5) {
      area_id = auto_channel + 0xc;
    }
    else {
      if (4 < (auto_channel - 0xb & 0xff)) {
        auto_channel = 0;
        goto LAB_0042f4b8;
      }
      area_id = 0x1e - auto_channel;
    }
  }
  auto_channel = area_id & 0xff;
LAB_0042f4b8:
  area_id = (uint)g_camera_force_channel;
  if (g_camera_force_channel == 0xff) {
    area_id = auto_channel;
  }
  return area_id;
}


