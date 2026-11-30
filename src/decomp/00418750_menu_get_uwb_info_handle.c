/* 00418750 menu_get_uwb_info_handle */

void menu_get_uwb_info_handle(undefined4 param_1,int param_2)

{
  DAT_0048b304 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0xf));
  DAT_0048b300 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x13));
  DAT_0048b2f8 = *(undefined1 *)(param_2 + 0x21);
  return;
}


