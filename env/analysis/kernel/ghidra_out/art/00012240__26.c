/* 00012240 _26 */

undefined4 _26(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_38 [6];
  undefined4 local_20 [7];
  
  local_20[0] = 0x18100000;
  printk(&_LC0,0x18100000);
  local_38[0] = 0xffffff;
  iVar1 = _0(0,local_20,local_38,0x2f,1,0,0);
  uVar2 = 0;
  if (iVar1 < 0) {
    printk(&_LC1);
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


