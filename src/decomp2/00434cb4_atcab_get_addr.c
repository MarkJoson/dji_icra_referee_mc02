/* 00434cb4 atcab_get_addr */

undefined4 atcab_get_addr(uint param_1,short param_2,uint param_3,ushort param_4,ushort *param_5)

{
  if ((param_5 == (ushort *)0x0) || ((param_1 & 3) == 3)) {
    return 0xe2;
  }
  *param_5 = 0;
  if ((param_1 & 3) == 2) {
    *param_5 = param_4 & 7 | param_2 << 3 | (ushort)((param_3 & 0xff) << 8);
  }
  else {
    *param_5 = param_4 & 7 | (ushort)((param_3 & 0xff) << 3);
  }
  return 0;
}


