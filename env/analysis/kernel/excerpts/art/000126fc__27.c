/* 000126fc _27 */

void _27(int *param_1,int param_2)

{
  int *piVar1;
  
  if (param_2 != 0) {
    Status = Status & 0xfffffffe;
  }
  piVar1 = (int *)*param_1;
  if (piVar1 != (int *)0x0) {
    *param_1 = *piVar1;
    *piVar1 = 0;
    if (*param_1 == 0) {
      param_1[1] = 0;
    }
    else {
      *(undefined4 *)(*param_1 + 4) = 0;
    }
    *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + -1;
  }
  if (param_2 != 0) {
    Status = Status | 1;
  }
  return;
}


