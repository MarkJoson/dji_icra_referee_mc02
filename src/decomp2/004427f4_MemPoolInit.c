/* 004427f4 MemPoolInit */

void MemPoolInit(undefined4 *param_1,int *param_2,int param_3,int param_4)

{
  int iVar1;
  
  *(short *)(param_1 + 1) = (short)param_3;
  *(short *)((int)param_1 + 6) = (short)param_4;
  *param_1 = param_2;
  if (param_2 != (int *)0x0) {
    for (iVar1 = 0; iVar1 < param_3 + -1; iVar1 = iVar1 + 1) {
      *param_2 = (int)param_2 + param_4;
      param_2 = (int *)((int)param_2 + param_4);
    }
  }
  return;
}


