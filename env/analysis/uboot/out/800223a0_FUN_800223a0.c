/* 800223a0 FUN_800223a0 */

void FUN_800223a0(uint param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = 0x100000;
  uVar2 = 0x4d;
  if (param_1 < 0x100000) {
    uVar2 = 0x6b;
    uVar1 = 0x400;
  }
  uVar3 = param_1 / uVar1;
  if (uVar1 == 0) {
    trap(7);
  }
  uVar4 = ((param_1 - uVar3 * uVar1) * 10 + (uVar1 >> 1)) / uVar1;
  if (uVar1 == 0) {
    trap(7);
  }
  if (9 < uVar4) {
    uVar4 = uVar4 - 10;
    uVar3 = uVar3 + 1;
  }
  FUN_8001729c(DAT_8002abb4 + -0x6680,uVar3);
  if (uVar4 != 0) {
    FUN_8001729c(DAT_8002abb4 + -0x667c,uVar4);
  }
  FUN_8001729c(DAT_8002abb4 + -0x6674,uVar2,param_2);
  return;
}


