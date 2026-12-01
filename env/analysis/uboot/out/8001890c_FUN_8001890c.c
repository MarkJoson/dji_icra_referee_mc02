/* 8001890c FUN_8001890c */

undefined4 FUN_8001890c(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  piVar1 = (int *)*param_1;
  piVar4 = (int *)param_1[2];
  if (piVar1 != (int *)0x0) {
    if (piVar1[2] == 0) {
      if (*piVar1 == 0) {
        return 0;
      }
      iVar2 = *piVar4;
    }
    else {
      iVar2 = *piVar4;
    }
    *piVar4 = iVar2 + 1;
  }
  iVar2 = FUN_800188b4(piVar4[1],(*piVar4 + 1) * 0x14);
  piVar4[1] = iVar2;
  puVar3 = (undefined4 *)(*piVar4 * 0x14 + iVar2);
  *puVar3 = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  *param_1 = (int)puVar3;
  puVar3[4] = param_1[6];
  return 0;
}


