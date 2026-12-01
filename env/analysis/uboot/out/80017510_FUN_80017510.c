/* 80017510 FUN_80017510 */

undefined4 FUN_80017510(int param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  uint *puVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  
  puVar1 = DAT_8002ad48;
  if (param_1 == 0) {
    uVar6 = 1;
  }
  else {
    if (param_1 < 0) {
      return 0xffffffff;
    }
    uVar6 = 2;
    if (2 < param_1) {
      return 0xffffffff;
    }
  }
  iVar5 = 1;
  while( true ) {
    iVar2 = FUN_800184c0(*puVar1);
    if (iVar2 < iVar5) {
      return 0xffffffff;
    }
    puVar3 = (uint *)FUN_80018488(*puVar1,iVar5);
    iVar2 = FUN_80016ed0(param_2,puVar3 + 2);
    if (iVar2 == 0) break;
    iVar5 = iVar5 + 1;
  }
  if ((uVar6 & *puVar3) == 0) {
    return 0xffffffff;
  }
  uVar4 = FUN_80016efc(param_1,puVar3);
  return uVar4;
}


