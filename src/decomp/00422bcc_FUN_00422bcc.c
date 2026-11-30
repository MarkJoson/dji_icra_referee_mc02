/* 00422bcc light_manager_flash_lights_off_ch2 (was FUN_00422bcc) */
/* sendcfg_req_buf: scratch buffer for channel-2 color commands */

void light_manager_flash_lights_off_ch2(void) __asm__("FUN_00422bcc");
void light_manager_flash_lights_off_ch2(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b < 3) {
    light_manager_send_color_cmd_5(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}


