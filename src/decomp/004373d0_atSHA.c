/* 004373d0 atSHA */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_sha_opcode 0x47 /* SHA command opcode */

undefined4 atSHA(int packet)

{
  ushort data_len;
  uint mode_bit;
  char count;
  
  data_len = *(ushort *)(packet + 4);
  if (0x40 < data_len) {
    return 0xe2;
  }
  *(undefined1 *)(packet + 2) = k_atca_sha_opcode;
  if (5 < *(byte *)(packet + 3)) {
    return 0xe2;
  }
  mode_bit = 1 << (*(byte *)(packet + 3) & 0x1f);
  if ((mode_bit & 0x24) == 0) {
    if ((mode_bit & 0x19) != 0) {
      *(undefined2 *)(packet + 0x8a) = 4;
      count = '\a';
      goto LAB_00437450;
    }
    if ((mode_bit & 2) == 0) {
      return 0xe2;
    }
    *(undefined2 *)(packet + 0x8a) = 0x23;
  }
  else {
    *(undefined2 *)(packet + 0x8a) = 0x23;
  }
  count = (char)data_len + '\a';
LAB_00437450:
  *(char *)(packet + 1) = count;
  *(ushort *)(packet + 4) = data_len >> 8 | data_len << 8;
  atCalcCrc();
  return 0;
}


