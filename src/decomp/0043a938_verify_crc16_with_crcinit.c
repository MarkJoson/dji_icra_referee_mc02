/* 0043a938 verify_crc16_with_crcinit */
/* Renamed: param_1 -> data, param_2 -> len, param_3 -> crc_init, uVar1 -> crc, bVar2 -> ok */

bool verify_crc16_with_crcinit(int data,uint len,undefined2 crc_init)

{
  uint crc;
  bool ok;
  
  if (data == 0) {
    ok = false;
  }
  else {
    ok = false;
    if (2 < len) {
      crc = get_crc16(data,len - 2,crc_init);
      ok = false;
      if ((crc & 0xff) == (uint)*(byte *)(data + (len - 2))) {
        ok = (crc >> 8 & 0xffff) == (uint)*(byte *)(data + len + -1);
      }
    }
  }
  return ok;
}


