/* 0043a8ac verify_crc16 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc, bVar2 -> ok */
#define k_crc16_init 0x1862

bool verify_crc16(int data,uint len)

{
  uint crc;
  bool ok;
  
  if (data == 0) {
    ok = false;
  }
  else {
    ok = false;
    if (2 < len) {
      crc = get_crc16(data,len - 2,k_crc16_init);
      ok = false;
      if ((crc & 0xff) == (uint)*(byte *)(data + (len - 2))) {
        ok = (crc >> 8 & 0xffff) == (uint)*(byte *)(data + len + -1);
      }
    }
  }
  return ok;
}


