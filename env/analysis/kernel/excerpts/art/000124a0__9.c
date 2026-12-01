/* 000124a0 _9 */

void _9(int *param_1)

{
  int iVar1;
  
  if (param_1 != (int *)0x0) {
    Status = Status & 0xfffffffe;
    while ((int *)*param_1 != (int *)0x0) {
      iVar1 = *(int *)*param_1;
      kfree();
      *param_1 = iVar1;
      *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + -1;
    }
    Status = Status | 1;
  }
  return;
}


