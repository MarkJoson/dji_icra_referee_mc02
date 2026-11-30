/* 00437370 atRead */

undefined4 atRead(int param_1)

{
  undefined2 uVar1;
  
  *(undefined1 *)(param_1 + 2) = 2;
  *(undefined1 *)(param_1 + 1) = 7;
  if (*(char *)(param_1 + 3) < '\0') {
    uVar1 = 0x23;
  }
  else {
    uVar1 = 7;
  }
  *(undefined2 *)(param_1 + 0x8a) = uVar1;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


