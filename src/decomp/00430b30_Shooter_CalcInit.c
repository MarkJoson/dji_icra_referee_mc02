/* 00430b30 Shooter_CalcInit */

/* Heat/speed/frequency tables use one 36-byte row per shooter. */
#define k_shooter_heat_row_stride 0x24

void Shooter_CalcInit(uint shooter_id,undefined2 *heat_cfg,undefined4 *speed_cfg,undefined4 *freq_cfg)

{
  int tab_offset;
  int tab_idx;
  int cfg_off;
  int entry_idx;
  undefined2 freq_threshold;
  
  tab_offset = (shooter_id & 0xff) * k_shooter_heat_row_stride;
  *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = 0;
  *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = 0;
  (&g_shooter_heat_ratio_tab)[tab_offset] = *(undefined1 *)(heat_cfg + 8);
  *(undefined2 *)(&g_shooter_heat_cd_tab + tab_offset) = *(undefined2 *)((int)heat_cfg + 0x11);
  *(undefined2 *)(&g_shooter_heat_threshold_tab + tab_offset) = *heat_cfg;
  *(undefined4 *)(&g_shooter_speed_threshold_tab + tab_offset) = *speed_cfg;
  entry_idx = 0;
  do {
    cfg_off = entry_idx + 6;
    tab_idx = entry_idx + tab_offset;
    entry_idx = entry_idx + 1;
    (&g_shooter_speed_thr0_tab)[tab_idx] = *(undefined1 *)((int)speed_cfg + cfg_off);
  } while (entry_idx != 6);
  tab_offset = (shooter_id & 0xff) * k_shooter_heat_row_stride;
  freq_threshold = __fixsfsi(*freq_cfg);
  *(undefined2 *)(&g_shooter_freq_threshold_tab + tab_offset) = freq_threshold;
  entry_idx = 0;
  do {
    cfg_off = entry_idx + 6;
    tab_idx = entry_idx + tab_offset;
    entry_idx = entry_idx + 1;
    (&g_shooter_freq_thr0_tab)[tab_idx] = *(undefined1 *)((int)freq_cfg + cfg_off);
  } while (entry_idx != 6);
  return;
}


