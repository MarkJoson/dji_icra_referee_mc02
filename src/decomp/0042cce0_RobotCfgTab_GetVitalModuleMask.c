/* 0042cce0 RobotCfgTab_GetVitalModuleMask */

undefined8 RobotCfgTab_GetVitalModuleMask(void)

{
  return CONCAT44(g_robot_cfg_vital_mask_hi,g_robot_cfg_vital_mask_lo);
}


