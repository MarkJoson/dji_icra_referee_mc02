/* 00431148 Shooter_GetHeat */

undefined4 Shooter_GetHeat(uint param_1)

{
  return *(undefined4 *)(&DAT_0049224c + (param_1 & 0xff) * 0x24);
}


