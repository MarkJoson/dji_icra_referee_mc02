/* 00421ce8 FUN_00421ce8 */

void FUN_00421ce8(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = GameState_GetCurHP();
  if (iVar1 < 1) {
    return;
  }
  uVar4 = *(undefined4 *)(param_2 + 4);
  uVar2 = GameState_GetMaxHP();
  uVar2 = __floatsisf(uVar2);
  uVar2 = __mulsf3(uVar4,uVar2);
  uVar2 = __divsf3(uVar2,DAT_00449868);
  uVar2 = __addsf3(uVar2,DAT_00446434);
  iVar3 = __fixsfsi(uVar2);
  GameState_SetCurHP(iVar1 - iVar3 & ~(iVar1 - iVar3) >> 0x1f);
  return;
}


