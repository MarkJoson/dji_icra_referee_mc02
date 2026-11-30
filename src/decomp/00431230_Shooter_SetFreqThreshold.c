/* 00431230 Shooter_SetFreqThreshold */

void Shooter_SetFreqThreshold(uint shooter_id,undefined2 threshold)

{
  *(undefined2 *)(&g_shooter_freq_threshold_tab + (shooter_id & 0xff) * 0x24) = threshold;
  return;
}


