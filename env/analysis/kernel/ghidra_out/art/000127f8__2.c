/* 000127f8 _2 */

bool _2(int *param_1,int param_2)

{
  bool bVar1;
  
  if (param_1 == (int *)0x0) {
    printk("DK::illegal pointer passed to checkForEvents()\n");
    bVar1 = false;
  }
  else {
    if (param_2 != 0) {
      Status = Status & 0xfffffffe;
    }
    bVar1 = *param_1 != 0;
    if (param_2 != 0) {
      Status = Status | 1;
      return bVar1;
    }
  }
  return bVar1;
}


