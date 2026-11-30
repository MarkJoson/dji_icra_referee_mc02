/* 00436f24 atDeriveKey */

undefined4 atDeriveKey(int param_1,char param_2)

{
  undefined1 uVar1;
  
  *(undefined1 *)(param_1 + 2) = 0x1c;
  uVar1 = 0x27;
  if (param_2 == '\0') {
    uVar1 = 7;
  }
  *(undefined1 *)(param_1 + 1) = uVar1;
  *(undefined2 *)(param_1 + 0x8a) = 4;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


