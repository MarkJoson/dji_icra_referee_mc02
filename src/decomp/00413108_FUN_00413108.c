/* 00413108 app_update_mode_enter_handle (was FUN_00413108) */
void app_update_mode_enter_handle(void) __asm__("FUN_00413108");
void app_update_mode_enter_handle(void)

{
  undefined1 sendcfg_req_buf [28]; /* sendcfg packet scratch */
  
  set_ui_refresh_stop(1);
  oled_clear(0);
  buffer_TextPrintf(0,0,0,0,TIPS_UPDATING);
  oled_enable();
  oled_refresh();
  protocol_sendcfg_receiver(sendcfg_req_buf,1,0,0);
  protocol_send_v0(sendcfg_req_buf,0x8f,0,0);
  return;
}


