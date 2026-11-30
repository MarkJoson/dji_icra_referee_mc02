/* 0042c4dc robot_cfg_update_vital_mask (was FUN_0042c4dc) */
void robot_cfg_update_vital_mask(void) __asm__("FUN_0042c4dc");
void robot_cfg_update_vital_mask(void)

{
  g_robot_cfg_vital_mask_hi = -(uint)((workCfgTab[5] & 3) != 0) & 0x7fe;
  if ((workCfgTab[5] & 0x10) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x2800;
  }
  if ((workCfgTab[5] & 0x20) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x1000;
  }
  if ((workCfgTab[5] & 0x80) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x4000;
  }
  if ((workCfgTab[5] & 0x40) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x8000;
  }
  if ((workCfgTab[5] & 8) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x20000;
  }
  if ((workCfgTab[5] & 4) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 1;
  }
  if ((workCfgTab[6] & 1) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x10000;
  }
  if ((workCfgTab[6] & 4) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x40000;
  }
  if ((workCfgTab[6] & 0x40) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x3f80000;
  }
  if ((workCfgTab[7] & 4) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0x1c000000;
  }
  if ((workCfgTab[7] & 0x20) != 0) {
    g_robot_cfg_vital_mask_hi = g_robot_cfg_vital_mask_hi | 0xe0000000;
  }
  g_robot_cfg_vital_mask_lo = 0;
  return;
}


