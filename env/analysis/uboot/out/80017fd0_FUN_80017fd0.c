/* 80017fd0 FUN_80017fd0 */

int * FUN_80017fd0(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = FUN_8001cf14();
  piVar2 = (int *)FUN_8001cf14(8);
  if (piVar2 == (int *)0x0) {
LAB_8001804c:
    FUN_8001ccc4(iVar1);
    FUN_8001ccc4(piVar2);
    piVar2 = (int *)0x0;
  }
  else {
    if (iVar1 == 0) {
      if (param_1 != 0) goto LAB_8001804c;
      *piVar2 = 0;
    }
    else {
      *piVar2 = iVar1;
    }
    piVar2[1] = param_1;
  }
  return piVar2;
}


