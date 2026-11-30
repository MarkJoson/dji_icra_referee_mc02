/* 00418a70 menu_cap_rt_info_push_handle */

void menu_cap_rt_info_push_handle(undefined4 ctx,int packet) /* ctx: unused, packet: realtime capacitance packet */

{
  g_ui_cap_capacitance = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x23));
  g_ui_cap_voltage_rated = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x1b));
  g_ui_cap_voltage = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0xf));
  g_ui_cap_time_remaining = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x1f));
  g_ui_cap_charge_in = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x27));
  g_ui_cap_charge_out = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x2b));
  g_ui_cap_current = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x17));
  g_ui_cap_current_rated = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x13));
  g_ui_cap_info_fresh = k_ui_cap_info_unit_f;
  return;
}


