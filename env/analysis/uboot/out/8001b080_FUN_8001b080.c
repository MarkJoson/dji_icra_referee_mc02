/* 8001b080 FUN_8001b080 */

bool FUN_8001b080(undefined1 *param_1)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  
  iVar3 = 0x186a1;
  while( true ) {
    iVar1 = FUN_800171d4();
    iVar3 = iVar3 + -1;
    if ((iVar1 != 0) || (iVar3 == 0)) break;
    FUN_8001e5dc(0x14);
  }
  iVar3 = FUN_800171d4();
  if (iVar3 != 0) {
    uVar2 = FUN_800171a4();
    *param_1 = uVar2;
  }
  return iVar3 != 0;
}


