/* 004261f0 module_mon_apply_work_mode (was FUN_004261f0) */
void module_mon_apply_work_mode(undefined4 work_mode) __asm__("FUN_004261f0");
void module_mon_apply_work_mode(undefined4 work_mode)

{
  /* wave 2: work_mode is applied; scratch variables hold per-shooter limits. */
  int hp_or_shooter_idx;
  undefined4 power_or_heat;
  undefined4 speed_limit;
  undefined4 freq_limit;
  int next_shooter_idx;
  
  hp_or_shooter_idx = GameState_GetCurHP();
  if (0 < hp_or_shooter_idx) {
    enterLiveState();
  }
  RobotState_SetWorkMode(work_mode);
  power_or_heat = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(power_or_heat);
  hp_or_shooter_idx = 0;
  do {
    power_or_heat = RobotCfgTab_GetHeatLimit(hp_or_shooter_idx);
    speed_limit = RobotCfgTab_GetSpeedLimit(hp_or_shooter_idx);
    freq_limit = RobotCfgTab_GetFreqLimit(hp_or_shooter_idx);
    Shooter_CalcInit(hp_or_shooter_idx,power_or_heat,speed_limit,freq_limit);
    power_or_heat = Shooter_GetHeatThreshold(hp_or_shooter_idx);
    power_or_heat = __floatsisf(power_or_heat);
    next_shooter_idx = hp_or_shooter_idx + 1;
    GameState_SetShootHeatThreshold(hp_or_shooter_idx,power_or_heat);
    hp_or_shooter_idx = next_shooter_idx;
  } while (next_shooter_idx != 3);
  module_mon_send_robot_info(0xff,7,0x1f);
  return;
}


