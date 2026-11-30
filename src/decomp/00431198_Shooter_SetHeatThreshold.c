/* 00431198 Shooter_SetHeatThreshold */

void Shooter_SetHeatThreshold(uint param_1,undefined2 param_2)

{
  *(undefined2 *)(&DAT_00492248 + (param_1 & 0xff) * 0x24) = param_2;
  return;
}


