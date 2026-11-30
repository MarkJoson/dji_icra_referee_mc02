/* 00442d84 FUN_00442d84 */

undefined4 FUN_00442d84(int param_1,int param_2,size_t param_3)

{
  size_t sVar1;
  ssize_t sVar2;
  undefined1 auStack_50 [64];
  
  if ((-1 < param_1) && (-1 < param_2)) {
    do {
      if (param_3 == 0) {
        return 0;
      }
      sVar1 = 0x40;
      if (((int)param_3 < 0x41) && (-1 < (int)param_3)) {
        sVar1 = param_3;
      }
      sVar1 = read(param_2,auStack_50,sVar1);
      if (sVar1 == 0) {
        return 0;
      }
      if ((int)sVar1 < 0) {
        return 0xffffffff;
      }
      sVar2 = write(param_1,auStack_50,sVar1);
      param_3 = param_3 - sVar2;
    } while (-1 < sVar2);
  }
  return 0xffffffff;
}


