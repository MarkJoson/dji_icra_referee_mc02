/* 00412a58 get_ext_speed_mon_en */

bool get_ext_speed_mon_en(void)

{
  bool bVar1;
  
  bVar1 = false;
  if ((DAT_0048a87c & 8) != 0) {
    if (2 < DAT_0048a85c - 1) {
      return DAT_0048a85c == 5;
    }
    bVar1 = true;
  }
  return bVar1;
}


