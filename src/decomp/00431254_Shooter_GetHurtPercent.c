/* 00431254 Shooter_GetHurtPercent */

undefined4 Shooter_GetHurtPercent(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(&DAT_00492240 + (param_1 & 0xff) * 0x24);
  *(undefined4 *)(&DAT_00492240 + (param_1 & 0xff) * 0x24) = 0;
  return uVar1;
}


