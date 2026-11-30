/* 0043719c atMAC */

undefined4 atMAC(int param_1)

{
  undefined1 uVar1;
  
  *(undefined1 *)(param_1 + 2) = 8;
  if ((*(byte *)(param_1 + 3) & 1) == 0) {
    uVar1 = 0x27;
  }
  else {
    uVar1 = 7;
  }
  *(undefined1 *)(param_1 + 1) = uVar1;
  *(undefined2 *)(param_1 + 0x8a) = 0x23;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


