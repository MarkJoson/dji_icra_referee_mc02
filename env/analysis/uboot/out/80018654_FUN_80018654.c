/* 80018654 FUN_80018654 */

int FUN_80018654(byte *param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  
  bVar1 = *param_1;
  do {
    uVar3 = (uint)bVar1;
    uVar2 = (uint)*param_2;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    if (uVar2 != uVar3) goto LAB_80018674;
    bVar1 = *param_1;
  } while (uVar3 != 0);
  uVar3 = uVar2;
LAB_80018674:
  return uVar3 - uVar2;
}


