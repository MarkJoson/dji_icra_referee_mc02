/* 00437370 atRead */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_read_opcode 2 /* Read command opcode */

undefined4 atRead(int packet)

{
  undefined2 rsp_size;
  
  *(undefined1 *)(packet + 2) = k_atca_read_opcode;
  *(undefined1 *)(packet + 1) = 7;
  if (*(char *)(packet + 3) < '\0') {
    rsp_size = 0x23;
  }
  else {
    rsp_size = 7;
  }
  *(undefined2 *)(packet + 0x8a) = rsp_size;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


