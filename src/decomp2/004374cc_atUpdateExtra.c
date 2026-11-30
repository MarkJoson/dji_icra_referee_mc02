/* 004374cc atUpdateExtra */

undefined4 atUpdateExtra(int param_1)

{
  *(undefined1 *)(param_1 + 2) = 0x20;
  *(undefined1 *)(param_1 + 1) = 7;
  *(undefined2 *)(param_1 + 0x8a) = 4;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


