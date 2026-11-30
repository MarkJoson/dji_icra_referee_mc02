/* 0043a7ac verify_crc8 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc, bVar2 -> ok */
#define k_crc8_init 0x77

bool verify_crc8(int data,uint len)

{
  uint crc;
  bool ok;
  
  if (data == 0) {
    ok = false;
  }
  else {
    ok = false;
    if (2 < len) {
      crc = get_crc8(data,len - 1,k_crc8_init);
      ok = *(byte *)(data + (len - 1)) == crc;
    }
  }
  return ok;
}


