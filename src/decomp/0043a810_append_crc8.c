/* 0043a810 append_crc8 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc */
#define k_crc8_init 0x77

void append_crc8(int data,uint len)

{
  undefined1 crc;
  
  if ((data != 0) && (2 < len)) {
    crc = get_crc8(data,len - 1,k_crc8_init);
    *(undefined1 *)(data + (len - 1)) = crc;
  }
  return;
}


