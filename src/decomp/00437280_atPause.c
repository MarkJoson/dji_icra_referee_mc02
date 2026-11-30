/* 00437280 atPause */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_pause_opcode 1 /* Pause command opcode */

undefined4 atPause(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_pause_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


