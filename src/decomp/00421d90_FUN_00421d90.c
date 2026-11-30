/* 00421d90 FUN_00421d90 */

void FUN_00421d90(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = GameState_GetCurHP();
  uVar4 = *param_2;
  if (iVar1 < 1) {
    return;
  }
  uVar2 = GameState_GetMaxHP();
  uVar2 = __floatsisf(uVar2);
  uVar4 = __mulsf3(uVar4,uVar2);
  uVar4 = __divsf3(uVar4,DAT_00449868);
  uVar4 = __addsf3(uVar4,DAT_00446434);
  iVar3 = __fixsfsi(uVar4);
  GameState_SetCurHP(iVar1 - iVar3 & ~(iVar1 - iVar3) >> 0x1f);
  return;
}


