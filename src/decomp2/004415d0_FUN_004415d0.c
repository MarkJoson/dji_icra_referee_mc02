/* 004415d0 FUN_004415d0 */

void FUN_004415d0(int param_1)

{
  int *piVar1;
  
  for (piVar1 = (int *)DAT_01893738; (piVar1 != (int *)0x0 && (piVar1[1] != param_1));
      piVar1 = (int *)*piVar1) {
  }
  return;
}


