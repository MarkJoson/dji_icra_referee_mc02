/* 00418750 menu_get_uwb_info_handle */

void menu_get_uwb_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: uwb info packet */

{
  g_ui_uwb_x = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0xf));
  g_ui_uwb_y = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x13));
  g_ui_uwb_status = *(undefined1 *)(packet + 0x21);
  return;
}


