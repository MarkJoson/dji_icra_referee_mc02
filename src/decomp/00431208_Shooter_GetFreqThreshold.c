/* 00431208 Shooter_GetFreqThreshold */

int Shooter_GetFreqThreshold(uint shooter_id)

{
  return (int)*(short_u *)(&g_shooter_freq_threshold_tab + (shooter_id & 0xff) * 0x24);
}


