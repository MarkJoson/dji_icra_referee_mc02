/* 004370ac atHMAC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_hmac_opcode 0x11 /* HMAC command opcode */

undefined4 atHMAC(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_hmac_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


