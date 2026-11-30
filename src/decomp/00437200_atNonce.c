/* 00437200 atNonce */

undefined4 atNonce(int param_1)

{
  undefined2 uVar1;
  byte bVar2;
  
  bVar2 = *(byte *)(param_1 + 3) & 3;
  *(undefined1 *)(param_1 + 2) = 0x16;
  if (bVar2 < 2) {
    *(undefined1 *)(param_1 + 1) = 0x1b;
    uVar1 = 0x23;
  }
  else {
    if (bVar2 != 3) {
      return 0xe2;
    }
    *(undefined1 *)(param_1 + 1) = 0x27;
    uVar1 = 4;
  }
  *(undefined2 *)(param_1 + 0x8a) = uVar1;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


