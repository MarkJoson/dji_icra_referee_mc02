/* 004251f4 FUN_004251f4 */

void FUN_004251f4(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
  }
  uVar3 = 100;
  iVar1 = GameState_GetMaxHP();
  if (0 < iVar1) {
    iVar1 = GameState_GetCurHP();
    iVar2 = GameState_GetMaxHP();
    if (iVar2 == 0) {
      trap(0x1c00);
    }
    uVar3 = (iVar1 * 100) / iVar2 & 0xff;
    if (uVar3 == 0) {
      iVar1 = GameState_GetCurHP();
      uVar3 = (uint)(0 < iVar1);
    }
  }
  FUN_004250b4(DAT_004913c4,uVar3);
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


