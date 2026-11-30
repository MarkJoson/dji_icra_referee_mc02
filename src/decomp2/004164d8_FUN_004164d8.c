/* 004164d8 FUN_004164d8 */

undefined4 FUN_004164d8(uint param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_2 == 0) {
    sleepms();
  }
  else {
    uVar3 = 0;
    bVar1 = param_1 != 0;
    do {
      if (!bVar1) {
        return 0;
      }
      sleepms(10);
      uVar3 = uVar3 + 10;
      uVar2 = key_read();
      bVar1 = uVar3 < param_1;
    } while ((uVar2 & 0x3030303) == 0);
  }
  return 0;
}


