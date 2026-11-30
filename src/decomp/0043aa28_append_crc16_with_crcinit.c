/* 0043aa28 append_crc16_with_crcinit */
/* Renamed: param_1 -> data, param_2 -> len, param_3 -> crc_init, uVar1 -> crc */

void append_crc16_with_crcinit(int data,uint len,undefined2 crc_init)

{
  undefined2 crc;
  
  if ((data != 0) && (2 < len)) {
    crc = get_crc16(data,len - 2,crc_init);
    *(char *)(data + (len - 2)) = (char)crc;
    *(char *)(data + len + -1) = (char)((ushort)crc >> 8);
  }
  return;
}


