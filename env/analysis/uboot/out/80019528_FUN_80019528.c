/* 80019528 FUN_80019528 */

undefined4 FUN_80019528(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int *piVar6;
  undefined4 *puVar7;
  
  puVar5 = (undefined4 *)(DAT_8002abb4 + -0x5d24);
  puVar7 = (undefined4 *)(DAT_8002abb4 + -0x5ca0);
  uVar4 = *param_1;
  while (iVar1 = FUN_80018654(uVar4,*puVar5), iVar1 != 0) {
    puVar5 = puVar5 + 3;
    if (puVar7 <= puVar5) {
      return 0;
    }
    uVar4 = *param_1;
  }
  if ((puVar5[2] & 0x800) == 0) {
    if ((param_2[3] != 0) && (((int)param_2[4] >> (puVar5[1] & 0x1f) & 1U) != 0)) {
      uVar4 = puVar5[1];
      goto LAB_800196c8;
    }
    FUN_80018730();
  }
  else {
    uVar4 = FUN_800186d8(0x1c);
    if ((param_2[3] != 0xc) && (param_2[3] != 6)) {
      FUN_80022634(uVar4,param_2,0x1c);
      param_2[2] = 0;
      *param_2 = 0;
      uVar2 = FUN_80019430();
      param_2[1] = uVar2;
      param_2[2] = uVar2;
      param_2[3] = 0;
      param_2[5] = 0;
      param_2[4] = 0;
      FUN_8001890c(param_2);
      param_2[5] = uVar4;
      uVar4 = puVar5[1];
LAB_800196c8:
      param_2[3] = uVar4;
      uVar3 = puVar5[2];
      param_2[4] = uVar3;
      if ((uVar3 & 1) != 0) {
        FUN_80019480(param_2,1);
        piVar6 = (int *)param_2[5];
        *(undefined4 *)(*piVar6 + 8) = param_2[1];
        FUN_80022634(param_2,piVar6,0x1c);
        FUN_8001ccc4(piVar6);
      }
      goto LAB_800196ac;
    }
    FUN_80018730();
    FUN_8001ccc4(uVar4);
  }
  param_2[3] = 0xd;
LAB_800196ac:
  FUN_80018680(param_1);
  return 1;
}


