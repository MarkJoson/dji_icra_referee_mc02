/* 80022660 FUN_80022660 */

void FUN_80022660(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  
  if (param_2 < param_1) {
    while( true ) {
      param_3 = param_3 + -1;
      if (param_3 == -1) break;
      *(undefined1 *)(param_1 + param_3) = *(undefined1 *)(param_2 + param_3);
    }
  }
  else {
    for (iVar1 = 0; iVar1 != param_3; iVar1 = iVar1 + 1) {
      *(undefined1 *)(param_1 + iVar1) = *(undefined1 *)(param_2 + iVar1);
    }
  }
  return;
}


