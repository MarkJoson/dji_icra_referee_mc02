/* 0043a9c4 append_crc16 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc */
#define k_crc16_init 0x1862

void append_crc16(int data,uint len)

{
  undefined2 crc;
  
  if ((data != 0) && (2 < len)) {
    crc = get_crc16(data,len - 2,k_crc16_init);
    *(char *)(data + (len - 2)) = (char)crc;
    *(char *)(data + len + -1) = (char)((ushort)crc >> 8);
  }
  return;
}


