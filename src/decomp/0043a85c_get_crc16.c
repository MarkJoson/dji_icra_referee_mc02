/* 0043a85c get_crc16 */
/* Renamed: param_1 -> data, param_2 -> len, param_3 -> crc_init, pbVar1 -> p */

uint get_crc16(byte *data,int len,uint crc_init)

{
  byte *p;
  
  crc_init = crc_init & 0xffff;
  if (data == (byte *)0x0) {
    return 0xffff;
  }
  p = data;
  while (p != data + len) {
    crc_init = (uint)*(ushort *)(&k_crc16_table + ((*p ^ crc_init) & 0xff) * 2) ^ crc_init >> 8;
    p = p + 1;
  }
  return crc_init;
}


