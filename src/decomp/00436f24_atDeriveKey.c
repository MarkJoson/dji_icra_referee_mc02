/* 00436f24 atDeriveKey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_derivekey_opcode 0x1c /* DeriveKey command opcode */

undefined4 atDeriveKey(int packet,char has_mac)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_derivekey_opcode;
  count = 0x27;
  if (has_mac == '\0') {
    count = 7;
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


