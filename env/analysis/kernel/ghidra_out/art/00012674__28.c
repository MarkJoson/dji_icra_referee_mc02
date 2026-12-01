/* 00012674 _28 */

undefined4 _28(int param_1,int *param_2,int param_3)

{
  undefined4 uVar1;
  
  if ((param_2 == (int *)0x0) || (param_1 == 0)) {
    printk("DK::illegal pointer passed to pushEvent()!\n");
    uVar1 = 0;
  }
  else {
    if (param_3 != 0) {
      Status = Status & 0xfffffffe;
    }
    if (*param_2 == 0) {
      *param_2 = param_1;
    }
    else {
      *(int *)param_2[1] = param_1;
      *(int *)(param_1 + 4) = param_2[1];
    }
    param_2[1] = param_1;
    *(short *)(param_2 + 2) = *(short *)(param_2 + 2) + 1;
    uVar1 = 1;
    if (param_3 != 0) {
      Status = Status | 1;
    }
  }
  return uVar1;
}


