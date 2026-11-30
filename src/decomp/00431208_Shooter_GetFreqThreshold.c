/* 00431208 Shooter_GetFreqThreshold */

int Shooter_GetFreqThreshold(uint param_1)

{
  return (int)*(short_u *)(&DAT_0049225a + (param_1 & 0xff) * 0x24);
}


