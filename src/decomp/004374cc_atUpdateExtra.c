/* 004374cc atUpdateExtra */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_updateextra_opcode 0x20 /* UpdateExtra command opcode */

undefined4 atUpdateExtra(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_updateextra_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


