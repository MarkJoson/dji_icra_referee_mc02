/* 0042706c enter_offline_mode */

void enter_offline_mode(void)

{
  /* wave 2: p_health_cfg points at the health config; cfg_value holds fetched limits. */
  int area_or_cfg;
  undefined4 cfg_value;
  short_u *p_health_cfg;
  
  area_or_cfg = RobotState_GetArea();
  if (area_or_cfg == 1) {
    return;
  }
  area_or_cfg = WIFI_GetSetupSsidType();
  if (area_or_cfg != 0) {
    WIFI_ConnToSsidType(0);
  }
  cfg_value = sysparam_get_robottype();
  RobotCfgTab_Load(cfg_value);
  cfg_value = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(cfg_value);
  p_health_cfg = (short_u *)RobotCfgTab_GetHealthCalc();
  GameState_SetCurHP((int)*p_health_cfg);
  area_or_cfg = RobotCfgTab_GetHealthCalc();
  GameState_SetMaxHP((int)*(short_u *)(area_or_cfg + 2));
  area_or_cfg = RobotCfgTab_GetHeatLimit(0);
  cfg_value = __floatunsisf(*(undefined2 *)(area_or_cfg + 0x11));
  GameState_SetShootHeatCD(0,cfg_value);
  area_or_cfg = RobotCfgTab_GetHeatLimit(1);
  cfg_value = __floatunsisf(*(undefined2 *)(area_or_cfg + 0x11));
  GameState_SetShootHeatCD(1,cfg_value);
  GameState_SetLevel(1);
  RobotState_SetArea(0);
  module_mon_apply_work_mode(1);
  return;
}


