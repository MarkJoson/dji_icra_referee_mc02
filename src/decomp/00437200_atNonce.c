/* 00437200 atNonce */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_nonce_opcode 0x16 /* Nonce command opcode */

undefined4 atNonce(int packet)

{
  undefined2 rsp_size;
  byte mode;
  
  mode = *(byte *)(packet + 3) & 3;
  *(undefined1 *)(packet + 2) = k_atca_nonce_opcode;
  if (mode < 2) {
    *(undefined1 *)(packet + 1) = 0x1b;
    rsp_size = 0x23;
  }
  else {
    if (mode != 3) {
      return 0xe2;
    }
    *(undefined1 *)(packet + 1) = 0x27;
    rsp_size = 4;
  }
  *(undefined2 *)(packet + 0x8a) = rsp_size;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


