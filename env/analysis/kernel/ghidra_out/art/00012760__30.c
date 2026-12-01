/* 00012760 _30 */

undefined4 _30(int *param_1,int *param_2,int param_3)

{
  undefined4 uVar1;
  
  if ((param_2 == (int *)0x0) || (param_1 == (int *)0x0)) {
    printk("DK::illegal pointer passed to removeEvent()\n");
    uVar1 = 0;
  }
  else {
    if (param_3 != 0) {
      Status = Status & 0xfffffffe;
    }
    if ((int *)param_1[1] == (int *)0x0) {
      *param_2 = *param_1;
    }
    else {
      *(int *)param_1[1] = *param_1;
    }
    if (*param_1 == 0) {
      param_2[1] = param_1[1];
    }
    else {
      *(int *)(*param_1 + 4) = param_1[1];
    }
    param_1[1] = 0;
    *param_1 = 0;
    *(short *)(param_2 + 2) = *(short *)(param_2 + 2) + -1;
    uVar1 = 1;
    if (param_3 != 0) {
      Status = Status | 1;
    }
  }
  return uVar1;
}


