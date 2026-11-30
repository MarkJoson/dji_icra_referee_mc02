/* 004227f8 light_manager_flash_dark_ch3 (was FUN_004227f8) */
/* sendcfg_req_buf: scratch buffer for channel-3 color commands */

void light_manager_flash_dark_ch3(void) __asm__("FUN_004227f8");
void light_manager_flash_dark_ch3(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c < 3) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,1);
  }
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}


