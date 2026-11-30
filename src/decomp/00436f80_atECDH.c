/* 00436f80 atECDH */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_ecdh_opcode 0x43 /* ECDH command opcode */

undefined4 atECDH(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_ecdh_opcode;
  *(undefined1 *)(packet + 1) = 0x47;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


