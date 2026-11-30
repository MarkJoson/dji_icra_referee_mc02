/* 004427a0 MemAddBlksToPool */

void MemAddBlksToPool(int_u *param_1,int_u *param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  int_u *piVar3;
  int iVar4;
  
  if (param_2 != (int_u *)0x0) {
    iVar4 = *param_1;
    *(short_u *)(param_1 + 1) = (short)param_3 + *(short_u *)(param_1 + 1);
    *param_1 = (int)param_2;
    iVar2 = 0;
    while (bVar1 = iVar2 < param_3 + -1, iVar2 = iVar2 + 1, bVar1) {
      piVar3 = (int_u *)((int)param_2 + (uint)*(ushort *)((int)param_1 + 6));
      *param_2 = (int)piVar3;
      param_2 = piVar3;
    }
    *param_2 = iVar4;
  }
  return;
}


