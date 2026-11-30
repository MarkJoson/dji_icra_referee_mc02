/* 00422e28 light_manager_show_steady_team_ch2 (was FUN_00422e28) */
/* WARNING: Removing unreachable block (ram,0x00422e64) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between color updates */

void light_manager_show_steady_team_ch2(void) __asm__("FUN_00422e28");
void light_manager_show_steady_team_ch2(void)

{
  undefined1 sendcfg_req_buf [28];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b % k_light_blink_interval == 0) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
    light_manager_send_color_cmd_5(sendcfg_req_buf,g_light_active_color);
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}


