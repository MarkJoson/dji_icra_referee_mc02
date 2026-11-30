/* 004372d0 atPrivWrite */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_privwrite_opcode 0x46 /* PrivWrite command opcode */

undefined4 atPrivWrite(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_privwrite_opcode;
  *(undefined1 *)(packet + 1) = 0x4b;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


