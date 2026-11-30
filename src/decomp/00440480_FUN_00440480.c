/* 00440480 FUN_00440480 */

void FUN_00440480(uint *param_1,int_u *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = *param_1;
  uVar1 = param_1[1];
  iVar3 = 0;
  do {
    iVar3 = iVar3 + -0x61c88647;
    uVar2 = uVar2 + (uVar1 * 0x10 + *param_2 ^ (uVar1 >> 5) + param_2[1] ^ uVar1 + iVar3);
    uVar1 = uVar1 + (uVar2 * 0x10 + param_2[2] ^ (uVar2 >> 5) + param_2[3] ^ uVar2 + iVar3);
  } while (iVar3 != -0x1c886470);
  *param_1 = uVar2;
  param_1[1] = uVar1;
  return;
}


