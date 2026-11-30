/* 00436f80 atECDH */

undefined4 atECDH(int param_1)

{
  *(undefined1 *)(param_1 + 2) = 0x43;
  *(undefined1 *)(param_1 + 1) = 0x47;
  *(undefined2 *)(param_1 + 0x8a) = 0x23;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


