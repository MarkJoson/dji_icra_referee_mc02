/* 00436e68 atCalcCrc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atCalcCrc(int packet)

{
  uint crc_len;
  
  crc_len = *(byte *)(packet + 1) - 2 & 0xff;
  atCRC(crc_len,packet + 1,packet + 1 + crc_len);
  return;
}


