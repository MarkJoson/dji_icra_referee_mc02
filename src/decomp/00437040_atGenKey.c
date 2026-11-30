/* 00437040 atGenKey */

undefined4 atGenKey(int param_1)

{
  undefined2 uVar1;
  
  *(undefined1 *)(param_1 + 2) = 0x40;
  if ((*(byte *)(param_1 + 3) & 0x10) == 0) {
    *(undefined1 *)(param_1 + 1) = 7;
    uVar1 = 0x4b;
  }
  else {
    *(undefined1 *)(param_1 + 1) = 10;
    uVar1 = 4;
  }
  *(undefined2 *)(param_1 + 0x8a) = uVar1;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


