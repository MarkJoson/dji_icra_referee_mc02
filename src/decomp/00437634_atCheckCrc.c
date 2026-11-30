/* 00437634 atCheckCrc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

byte atCheckCrc(byte *packet)

{
  byte status;
  uint data_len;
  unsigned char __pad16[16]; unsigned char __frame[246];
#define crc_byte0 (*( byte * )( __frame + 0 ))
#define crc_byte1 (*( byte * )( __frame + 1 ))

  status = 0xe2;
  if (1 < *packet) {
    data_len = (uint)(byte)(*packet - 2);
    atCRC(data_len,packet,&crc_byte0);
    status = 0xe5;
    if (crc_byte0 == packet[data_len]) {
      status = -(crc_byte1 != (packet + data_len)[1]) & 0xe5;
    }
  }
  return status;
}


