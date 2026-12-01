/* 800135f0 FUN_800135f0 */

int FUN_800135f0(byte *param_1,byte *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  do {
    uVar2 = (uint)*param_1;
    uVar1 = (uint)*param_2;
    if (param_3 == 0) break;
    param_3 = param_3 + -1;
    param_1 = param_1 + 1;
    if (uVar1 != uVar2) goto LAB_80013614;
    param_2 = param_2 + 1;
  } while (uVar2 != 0);
  uVar2 = uVar1;
LAB_80013614:
  return uVar2 - uVar1;
}


