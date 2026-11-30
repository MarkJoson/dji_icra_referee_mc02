/* 004375b4 atWrite */

undefined4 atWrite(int param_1,char param_2)

{
  undefined1 uVar1;
  
  *(undefined1 *)(param_1 + 2) = 0x12;
  *(undefined1 *)(param_1 + 1) = 7;
  if (*(char *)(param_1 + 3) < '\0') {
    uVar1 = 0x27;
  }
  else {
    uVar1 = 0xb;
  }
  *(undefined1 *)(param_1 + 1) = uVar1;
  if (param_2 != '\0') {
    *(char *)(param_1 + 1) = *(char *)(param_1 + 1) + ' ';
  }
  *(undefined2 *)(param_1 + 0x8a) = 4;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


