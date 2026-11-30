/* 00431230 Shooter_SetFreqThreshold */

void Shooter_SetFreqThreshold(uint param_1,undefined2 param_2)

{
  *(undefined2 *)(&DAT_0049225a + (param_1 & 0xff) * 0x24) = param_2;
  return;
}


