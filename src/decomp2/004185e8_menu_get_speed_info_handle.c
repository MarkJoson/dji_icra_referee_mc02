/* 004185e8 menu_get_speed_info_handle */

void menu_get_speed_info_handle(undefined4 param_1,int param_2)

{
  if (*(char *)(param_2 + 0xf) == '\x01') {
    if ((*(byte *)(param_2 + 9) & 0x1f) == 0) {
      DAT_0048b309 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x10));
      DAT_0048b30d = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x14));
    }
    else {
      DAT_0048b333 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x10));
      DAT_0048b337 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x14));
    }
  }
  else if (*(char *)(param_2 + 0xf) == '\x02') {
    DAT_0048b31e = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x10));
    DAT_0048b322 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x14));
  }
  return;
}


