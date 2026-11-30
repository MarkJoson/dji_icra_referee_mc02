/* 00431170 Shooter_GetHeatThreshold */

int Shooter_GetHeatThreshold(uint param_1)

{
  return (int)*(short_u *)(&DAT_00492248 + (param_1 & 0xff) * 0x24);
}


