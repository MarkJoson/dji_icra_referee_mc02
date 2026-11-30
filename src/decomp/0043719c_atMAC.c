/* 0043719c atMAC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_mac_opcode 8 /* MAC command opcode */

undefined4 atMAC(int packet)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_mac_opcode;
  if ((*(byte *)(packet + 3) & 1) == 0) {
    count = 0x27;
  }
  else {
    count = 7;
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


