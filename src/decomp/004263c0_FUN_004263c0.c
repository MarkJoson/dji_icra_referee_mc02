/* 004263c0 FUN_004263c0 */

void FUN_004263c0(uint param_1)

{
  undefined4 uVar1;
  
  param_1 = param_1 & 0xff;
  if (param_1 < 0x21) {
    module_state_errno_fault_del(param_1);
    module_state_errno_set(param_1,0xff);
    if (param_1 == 0xf) {
      camera_offline_process();
      return;
    }
    if (param_1 < 0x10) {
      if (param_1 == 0) {
        light_manager_offline(0);
        uVar1 = 1;
        goto LAB_00426488;
      }
      uVar1 = 2;
      if (param_1 == 0xe) goto LAB_00426488;
    }
    else {
      if (param_1 == 0x11) {
        power_mgr_init();
        return;
      }
      if (param_1 == 0x20) {
        RobotState_SetWorkMode(1);
        return;
      }
    }
    uVar1 = 3;
    if ((param_1 - 1 < 10) || (uVar1 = 4, param_1 - 0xb < 3)) {
LAB_00426488:
      light_manager_offline(uVar1);
      return;
    }
  }
  return;
}


