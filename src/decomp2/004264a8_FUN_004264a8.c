/* 004264a8 FUN_004264a8 */

void FUN_004264a8(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 local_10 [3];
  
  power_mgr_data_update(param_2 + 0xf);
  iVar1 = power_mgr_calc_update();
  if ((iVar1 != 0) && (iVar1 = RobotState_GetWorkMode(), iVar1 != 2)) {
    local_10[0] = Power_GetHurtPercent();
    iVar1 = __gtsf2(local_10[0],0);
    if (0 < iVar1) {
      event_publish(&DAT_004916a4,local_10,4);
    }
  }
  return;
}


