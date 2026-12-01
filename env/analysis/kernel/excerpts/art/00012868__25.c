/* 00012868 _25 */

int _25(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined4 local_10 [2];
  
  local_10[0] = 0;
  _20(0,0xb8060090,4,local_10);
  printk("CHIP REV ID: %x\n",local_10[0]);
  iVar1 = _11();
  if (iVar1 < 0) {
    pcVar3 = "DK::Cannot register device \n";
  }
  else {
    _24();
    iVar2 = _26();
    if (iVar2 == 0) {
      return 0;
    }
    pcVar3 = "Error in initializing wmac \n";
  }
  printk(pcVar3);
  return iVar1;
}


