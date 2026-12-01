/* 80017d74 FUN_80017d74 */

int FUN_80017d74(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (((*(int *)(DAT_8002ac0c + 8) != 0xffffff) && (*(uint *)(DAT_8002ac0c + 0x20) <= param_1)) &&
     (iVar1 = DAT_8002ac0c,
     (*(uint *)(DAT_8002ac0c + 0x20) + *(int *)(DAT_8002ac0c + 0xc)) - 1 < param_1)) {
    iVar1 = 0;
  }
  return iVar1;
}


