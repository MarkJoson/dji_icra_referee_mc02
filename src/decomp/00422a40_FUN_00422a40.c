/* 00422a40 light_manager_pulse_purple_ch3 (was FUN_00422a40) */
/* WARNING: Removing unreachable block (ram,0x00422aa8) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between purple pulses */

void light_manager_pulse_purple_ch3(void) __asm__("FUN_00422a40");
void light_manager_pulse_purple_ch3(void)

{
  undefined1 sendcfg_req_buf [28];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c == 0) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
    light_manager_send_color_cmd_6(sendcfg_req_buf,g_light_active_color);
  }
  if (g_light_fx_tick_c % k_light_blink_interval == 0) {
    light_manager_send_color_cmd_6(sendcfg_req_buf,LIGHT_PURPLE);
  }
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}


