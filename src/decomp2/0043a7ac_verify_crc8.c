/* 0043a7ac verify_crc8 */

bool verify_crc8(int param_1,uint param_2)

{
  uint uVar1;
  bool bVar2;
  
  if (param_1 == 0) {
    bVar2 = false;
  }
  else {
    bVar2 = false;
    if (2 < param_2) {
      uVar1 = get_crc8(param_1,param_2 - 1,0x77);
      bVar2 = *(byte *)(param_1 + (param_2 - 1)) == uVar1;
    }
  }
  return bVar2;
}


