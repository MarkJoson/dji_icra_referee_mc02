/* 800205c4 FUN_800205c4 */

void FUN_800205c4(undefined4 param_1)

{
  undefined1 auStack_20 [8];
  byte local_18 [8];
  
  FUN_80022634(auStack_20,DAT_8002abbc + 0x6ac0,6);
  FUN_80022634(local_18,0x9f01fc00,6);
  if ((local_18[0] & 3) != 0) {
    FUN_80022634(local_18,auStack_20,6);
    *(undefined4 *)(DAT_8002abb4 + -0x3f50) = 1;
  }
  FUN_80022634(param_1,local_18,6);
  return;
}


