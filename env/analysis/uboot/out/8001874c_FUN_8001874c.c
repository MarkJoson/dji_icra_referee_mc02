/* 8001874c FUN_8001874c */

undefined4 FUN_8001874c(int *param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  uVar5 = 0;
  while (iVar4 = 0, param_1 != (int *)0x0) {
    uVar5 = 0;
    for (; iVar4 < *param_1; iVar4 = iVar4 + 1) {
      piVar3 = (int *)(iVar4 * 0x14 + param_1[1]);
      piVar2 = (int *)*piVar3;
      if (piVar2 == (int *)0x0) {
        if (piVar3[2] != 0) {
          uVar5 = FUN_8001874c(piVar3[2],param_2 + 3);
        }
      }
      else {
        do {
          iVar1 = *piVar2;
          piVar2 = piVar2 + 1;
        } while (iVar1 != 0);
        iVar1 = piVar3[1];
        iVar6 = iVar1 << 2;
        for (; -1 < iVar1; iVar1 = iVar1 + -1) {
          FUN_8001ccc4(*(undefined4 *)(*piVar3 + iVar6));
          iVar6 = iVar6 + -4;
        }
        FUN_8001ccc4();
        piVar3[1] = 0;
        *piVar3 = 0;
      }
    }
    FUN_8001ccc4();
    param_1[1] = 0;
    piVar2 = (int *)param_1[2];
    param_1[2] = 0;
    FUN_8001ccc4(param_1);
    param_1 = piVar2;
  }
  return uVar5;
}


