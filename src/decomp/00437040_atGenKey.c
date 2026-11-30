/* 00437040 atGenKey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_genkey_opcode 0x40 /* GenKey command opcode */

undefined4 atGenKey(int packet)

{
  undefined2 rsp_size;
  
  *(undefined1 *)(packet + 2) = k_atca_genkey_opcode;
  if ((*(byte *)(packet + 3) & 0x10) == 0) {
    *(undefined1 *)(packet + 1) = 7;
    rsp_size = 0x4b;
  }
  else {
    *(undefined1 *)(packet + 1) = 10;
    rsp_size = 4;
  }
  *(undefined2 *)(packet + 0x8a) = rsp_size;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


