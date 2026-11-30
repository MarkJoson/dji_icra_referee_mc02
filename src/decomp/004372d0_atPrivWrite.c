/* 004372d0 atPrivWrite */

undefined4 atPrivWrite(int param_1)

{
  *(undefined1 *)(param_1 + 2) = 0x46;
  *(undefined1 *)(param_1 + 1) = 0x4b;
  *(undefined2 *)(param_1 + 0x8a) = 4;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


