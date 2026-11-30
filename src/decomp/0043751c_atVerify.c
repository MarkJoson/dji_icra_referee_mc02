/* 0043751c atVerify */

undefined4 atVerify(int param_1)

{
  undefined1 uVar1;
  
  *(undefined1 *)(param_1 + 2) = 0x45;
  switch(*(undefined1 *)(param_1 + 3)) {
  case 0:
    uVar1 = 0x47;
    break;
  case 1:
  case 2:
    uVar1 = 0x87;
    break;
  case 3:
  case 7:
    uVar1 = 0x5a;
    break;
  default:
    return 0xe2;
  }
  *(undefined1 *)(param_1 + 1) = uVar1;
  *(undefined2 *)(param_1 + 0x8a) = 4;
  *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) >> 8 | *(ushort *)(param_1 + 4) << 8;
  atCalcCrc();
  return 0;
}


