/* 0043a8ac verify_crc16 */

bool verify_crc16(int param_1,uint param_2)

{
  uint uVar1;
  bool bVar2;
  
  if (param_1 == 0) {
    bVar2 = false;
  }
  else {
    bVar2 = false;
    if (2 < param_2) {
      uVar1 = get_crc16(param_1,param_2 - 2,0x1862);
      bVar2 = false;
      if ((uVar1 & 0xff) == (uint)*(byte *)(param_1 + (param_2 - 2))) {
        bVar2 = (uVar1 >> 8 & 0xffff) == (uint)*(byte *)(param_1 + param_2 + -1);
      }
    }
  }
  return bVar2;
}


