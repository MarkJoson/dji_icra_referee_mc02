/* 00436e0c atCRC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_crc_poly 0x8005 /* ATCA CRC-16 polynomial */

void atCRC(int length,byte *data,undefined1 *crc_out)

{
  uint crc;
  byte bit_mask;
  byte *data_end;
  int bit_count;
  uint crc_bit;
  
  data_end = data + length;
  crc = 0;
  for (; bit_count = 8, data != data_end; data = data + 1) {
    bit_mask = 1;
    do {
      crc_bit = crc >> 0xf;
      crc = (crc & 0x7fff) << 1;
      if (((bit_mask & *data) != 0) != crc_bit) {
        crc = crc ^ k_atca_crc_poly;
      }
      bit_count = bit_count + -1;
      bit_mask = bit_mask << 1;
    } while (bit_count != 0);
  }
  *crc_out = (char)crc;
  crc_out[1] = (char)(crc >> 8);
  return;
}


