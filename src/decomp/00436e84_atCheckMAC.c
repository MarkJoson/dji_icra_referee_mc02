/* 00436e84 atCheckMAC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_checkmac_opcode 0x28 /* CheckMac command opcode */

undefined4 atCheckMAC(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_checkmac_opcode;
  *(undefined1 *)(packet + 1) = 0x54;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


