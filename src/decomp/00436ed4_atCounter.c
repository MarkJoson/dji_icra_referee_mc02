/* 00436ed4 atCounter */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_counter_opcode 0x24 /* Counter command opcode */

undefined4 atCounter(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_counter_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 7;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


