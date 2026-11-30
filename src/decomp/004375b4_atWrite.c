/* 004375b4 atWrite */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_write_opcode 0x12 /* Write command opcode */

undefined4 atWrite(int packet,char has_mac)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_write_opcode;
  *(undefined1 *)(packet + 1) = 7;
  if (*(char *)(packet + 3) < '\0') {
    count = 0x27;
  }
  else {
    count = 0xb;
  }
  *(undefined1 *)(packet + 1) = count;
  if (has_mac != '\0') {
    *(char *)(packet + 1) = *(char *)(packet + 1) + ' ';
  }
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


