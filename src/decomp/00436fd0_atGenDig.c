/* 00436fd0 atGenDig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_opcode 0x15 /* GenDig command opcode */

undefined4 atGenDig(int packet,char has_data)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_gendig_opcode;
  if (*(char *)(packet + 3) == '\x03') {
    count = 0x27;
  }
  else {
    count = 0xb;
    if (has_data == '\0') {
      count = 7;
    }
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


