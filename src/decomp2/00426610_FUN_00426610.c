/* 00426610 FUN_00426610 */

void FUN_00426610(uint param_1,int param_2)

{
  undefined4 uVar1;
  
  FUN_0042614c(*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
               *(byte *)(param_2 + 9) & 0x1f);
  if (param_1 == 0xf) {
    camera_online_process();
    return;
  }
  if (param_1 < 0x10) {
    if (param_1 == 0) {
      light_manager_online(0);
      uVar1 = 1;
      goto LAB_004266f4;
    }
    uVar1 = 2;
    if (param_1 == 0xe) goto LAB_004266f4;
  }
  else {
    if (param_1 == 0x11) {
      mon_power_mgr_switch_current_update();
      uVar1 = RobotCfgTab_GetPowerLimit();
      power_mgr_calc_init(uVar1);
      return;
    }
    if (param_1 < 0x11) {
      FUN_00425ca0(1);
      return;
    }
    if (param_1 == 0x20) {
      return;
    }
  }
  uVar1 = 3;
  if ((9 < param_1 - 1) && (uVar1 = 4, 2 < param_1 - 0xb)) {
    return;
  }
LAB_004266f4:
  light_manager_online(uVar1);
  return;
}


