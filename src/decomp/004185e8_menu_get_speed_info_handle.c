/* 004185e8 menu_get_speed_info_handle */

void menu_get_speed_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: speed info packet */

{
  if (*(char *)(packet + 0xf) == '\x01') {
    if ((*(byte *)(packet + 9) & 0x1f) == 0) {
      g_ui_speed_chassis0_a = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x10));
      g_ui_speed_chassis0_b = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x14));
    }
    else {
      g_ui_speed_chassis1_a = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x10));
      g_ui_speed_chassis1_b = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x14));
    }
  }
  else if (*(char *)(packet + 0xf) == '\x02') {
    g_ui_speed_type2_a = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x10));
    g_ui_speed_type2_b = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x14));
  }
  return;
}


