/* 00436fd0 atGenDig */

undefined4 atGenDig(int param_1,char param_2)

{
  undefined1 uVar1;
  
  *(undefined1 *)(param_1 + 2) = 0x15;
  if (*(char *)(param_1 + 3) == '\x03') {
    uVar1 = 0x27;
  }
  else {
    uVar1 = 0xb;
    if (param_2 == '\0') {
      uVar1 = 7;
    }
  }
  *(undefined1 *)(param_1 + 1) = uVar1;
  *(undefined2 *)(param_1 + 0x8a) = 4;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


