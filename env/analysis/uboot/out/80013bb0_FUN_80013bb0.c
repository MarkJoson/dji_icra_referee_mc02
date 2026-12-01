/* 80013bb0 FUN_80013bb0 */

bool FUN_80013bb0(undefined4 param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  if (param_3 != 4) {
    FUN_80016a80();
    return true;
  }
  iVar2 = FUN_80011ee8(*param_4,4);
  if (iVar2 < 3) {
    if (iVar2 < 1) {
      bVar1 = iVar2 != -2;
      iVar2 = 0;
      if (bVar1) goto LAB_80013c74;
      uVar3 = param_4[2];
      uVar4 = param_4[1];
      uVar5 = param_4[3];
      goto LAB_80013c54;
    }
  }
  else if (iVar2 != 4) {
LAB_80013c74:
    FUN_8001730c(DAT_8002abbc + 0x7c50);
    return true;
  }
  uVar3 = param_4[2];
  uVar4 = param_4[1];
  uVar5 = param_4[3];
LAB_80013c54:
  iVar2 = FUN_800138e8(uVar3,uVar4,uVar5,iVar2);
  return iVar2 == 0;
}


