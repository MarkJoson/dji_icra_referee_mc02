/* 0043751c atVerify */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_verify_opcode 0x45 /* Verify command opcode */

undefined4 atVerify(int packet)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_verify_opcode;
  switch(*(undefined1 *)(packet + 3)) {
  case 0:
    count = 0x47;
    break;
  case 1:
  case 2:
    count = 0x87;
    break;
  case 3:
  case 7:
    count = 0x5a;
    break;
  default:
    return 0xe2;
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc();
  return 0;
}


