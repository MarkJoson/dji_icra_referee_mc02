/* 00426960 prepare_work_mode */

void prepare_work_mode(void)

{
  /* wave 2: work_area is the module count then the area/SSID level used for setup. */
  int scratch_ret;
  undefined4 work_area;
  
  RobotState_SetArea();
  scratch_ret = RobotState_GetArea();
  if (((((scratch_ret != 1) && (scratch_ret = RobotState_GetArea(), scratch_ret != 2)) &&
       (scratch_ret = RobotState_GetArea(), scratch_ret != 3)) &&
      ((scratch_ret = RobotState_GetArea(), scratch_ret != 4 && (scratch_ret = RobotState_GetArea(), scratch_ret != 5)))) &&
     ((scratch_ret = RobotState_GetArea(), scratch_ret != 6 && (scratch_ret = RobotState_GetArea(), scratch_ret != 7))))
  goto LAB_00426bb4;
  scratch_ret = sysparam_get_fun_en(1);
  if ((scratch_ret != 1) || (scratch_ret = sysparam_get_fun_en(0), scratch_ret != 0)) {
    sysparam_set_fun_en(1,1);
    sysparam_set_fun_en(0,0);
    sysparam_save();
  }
  scratch_ret = RobotState_GetArea();
  if (scratch_ret == 1) {
    UI_EnterGameArea();
    sysparam_set_remember_ssid("uNkNoWn1297nxiFwp2Lk");
    sysparam_save();
    work_area = RobotCfgTab_GetModuleNum();
    RobotState_ModuleInUseUpdate(work_area);
    scratch_ret = WIFI_GetSetupSsidType();
    work_area = 1;
    if (scratch_ret != 1) goto LAB_00426b1c;
    goto LAB_00426b9c;
  }
  scratch_ret = RobotState_GetArea();
  if (scratch_ret == 2) {
    scratch_ret = WIFI_GetSetupSsidType();
joined_r0x00426aec:
    work_area = 2;
    if (scratch_ret != 2) {
LAB_00426b1c:
      WIFI_ConnToSsidType(work_area);
    }
  }
  else {
    scratch_ret = RobotState_GetArea();
    if (scratch_ret == 3) {
      scratch_ret = WIFI_GetSetupSsidType();
      goto joined_r0x00426aec;
    }
    scratch_ret = RobotState_GetArea();
    if (scratch_ret == 4) {
      scratch_ret = WIFI_GetSetupSsidType();
      work_area = 3;
      if (scratch_ret == 3) goto LAB_00426b9c;
      goto LAB_00426b1c;
    }
    scratch_ret = RobotState_GetArea();
    if ((scratch_ret == 5) || (scratch_ret = RobotState_GetArea(), scratch_ret == 6)) {
      scratch_ret = WIFI_GetSetupSsidType();
      work_area = 4;
      if (scratch_ret != 4) goto LAB_00426b1c;
    }
    else {
      scratch_ret = RobotState_GetArea();
      if ((scratch_ret == 7) && (scratch_ret = WIFI_GetSetupSsidType(), scratch_ret != 5)) {
        work_area = sysparam_get_remember_ssid();
        WIFI_ConnToCostomerSsid(work_area);
      }
    }
  }
LAB_00426b9c:
  scratch_ret = sysparam_get_fun_en(1);
  if (scratch_ret != 0) {
    camera_update_channel();
  }
LAB_00426bb4:
  scratch_ret = RobotState_GetArea();
  if (scratch_ret == 8) {
    WIFI_ConnToSsidType(0);
    scratch_ret = sysparam_get_fun_en(1);
    if (scratch_ret != 0) {
      camera_update_channel();
      return;
    }
  }
  return;
}


