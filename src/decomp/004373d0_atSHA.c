/* 004373d0 atSHA */

undefined4 atSHA(int param_1)

{
  ushort uVar1;
  uint uVar2;
  char cVar3;
  
  uVar1 = *(ushort *)(param_1 + 4);
  if (0x40 < uVar1) {
    return 0xe2;
  }
  *(undefined1 *)(param_1 + 2) = 0x47;
  if (5 < *(byte *)(param_1 + 3)) {
    return 0xe2;
  }
  uVar2 = 1 << (*(byte *)(param_1 + 3) & 0x1f);
  if ((uVar2 & 0x24) == 0) {
    if ((uVar2 & 0x19) != 0) {
      *(undefined2 *)(param_1 + 0x8a) = 4;
      cVar3 = '\a';
      goto LAB_00437450;
    }
    if ((uVar2 & 2) == 0) {
      return 0xe2;
    }
    *(undefined2 *)(param_1 + 0x8a) = 0x23;
  }
  else {
    *(undefined2 *)(param_1 + 0x8a) = 0x23;
  }
  cVar3 = (char)uVar1 + '\a';
LAB_00437450:
  *(char *)(param_1 + 1) = cVar3;
  *(ushort *)(param_1 + 4) = uVar1 >> 8 | uVar1 << 8;
  atCalcCrc();
  return 0;
}


