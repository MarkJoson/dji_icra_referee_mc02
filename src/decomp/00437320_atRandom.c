/* 00437320 atRandom */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_random_opcode 0x1b /* Random command opcode */

undefined4 atRandom(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_random_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


