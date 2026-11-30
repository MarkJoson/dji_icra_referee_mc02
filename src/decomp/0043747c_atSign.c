/* 0043747c atSign */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_sign_opcode 0x41 /* Sign command opcode */

undefined4 atSign(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_sign_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 0x43;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


