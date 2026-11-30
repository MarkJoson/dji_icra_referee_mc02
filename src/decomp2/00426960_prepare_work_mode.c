/* 00426960 prepare_work_mode */

void prepare_work_mode(void)

{
  int iVar1;
  undefined4 uVar2;
  
  RobotState_SetArea();
  iVar1 = RobotState_GetArea();
  if (((((iVar1 != 1) && (iVar1 = RobotState_GetArea(), iVar1 != 2)) &&
       (iVar1 = RobotState_GetArea(), iVar1 != 3)) &&
      ((iVar1 = RobotState_GetArea(), iVar1 != 4 && (iVar1 = RobotState_GetArea(), iVar1 != 5)))) &&
     ((iVar1 = RobotState_GetArea(), iVar1 != 6 && (iVar1 = RobotState_GetArea(), iVar1 != 7))))
  goto LAB_00426bb4;
  iVar1 = sysparam_get_fun_en(1);
  if ((iVar1 != 1) || (iVar1 = sysparam_get_fun_en(0), iVar1 != 0)) {
    sysparam_set_fun_en(1,1);
    sysparam_set_fun_en(0,0);
    sysparam_save();
  }
  iVar1 = RobotState_GetArea();
  if (iVar1 == 1) {
    UI_EnterGameArea();
    sysparam_set_remember_ssid("uNkNoWn1297nxiFwp2Lk");
    sysparam_save();
    uVar2 = RobotCfgTab_GetModuleNum();
    RobotState_ModuleInUseUpdate(uVar2);
    iVar1 = WIFI_GetSetupSsidType();
    uVar2 = 1;
    if (iVar1 != 1) goto LAB_00426b1c;
    goto LAB_00426b9c;
  }
  iVar1 = RobotState_GetArea();
  if (iVar1 == 2) {
    iVar1 = WIFI_GetSetupSsidType();
joined_r0x00426aec:
    uVar2 = 2;
    if (iVar1 != 2) {
LAB_00426b1c:
      WIFI_ConnToSsidType(uVar2);
    }
  }
  else {
    iVar1 = RobotState_GetArea();
    if (iVar1 == 3) {
      iVar1 = WIFI_GetSetupSsidType();
      goto joined_r0x00426aec;
    }
    iVar1 = RobotState_GetArea();
    if (iVar1 == 4) {
      iVar1 = WIFI_GetSetupSsidType();
      uVar2 = 3;
      if (iVar1 == 3) goto LAB_00426b9c;
      goto LAB_00426b1c;
    }
    iVar1 = RobotState_GetArea();
    if ((iVar1 == 5) || (iVar1 = RobotState_GetArea(), iVar1 == 6)) {
      iVar1 = WIFI_GetSetupSsidType();
      uVar2 = 4;
      if (iVar1 != 4) goto LAB_00426b1c;
    }
    else {
      iVar1 = RobotState_GetArea();
      if ((iVar1 == 7) && (iVar1 = WIFI_GetSetupSsidType(), iVar1 != 5)) {
        uVar2 = sysparam_get_remember_ssid();
        WIFI_ConnToCostomerSsid(uVar2);
      }
    }
  }
LAB_00426b9c:
  iVar1 = sysparam_get_fun_en(1);
  if (iVar1 != 0) {
    camera_update_channel();
  }
LAB_00426bb4:
  iVar1 = RobotState_GetArea();
  if (iVar1 == 8) {
    WIFI_ConnToSsidType(0);
    iVar1 = sysparam_get_fun_en(1);
    if (iVar1 != 0) {
      camera_update_channel();
      return;
    }
  }
  return;
}


