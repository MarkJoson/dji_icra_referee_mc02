/* 00413108 FUN_00413108 */

void FUN_00413108(void)

{
  undefined1 auStack_20 [28];
  
  set_ui_refresh_stop(1);
  oled_clear(0);
  buffer_TextPrintf(0,0,0,0,TIPS_UPDATING);
  oled_enable();
  oled_refresh();
  protocol_sendcfg_receiver(auStack_20,1,0,0);
  protocol_send_v0(auStack_20,0x8f,0,0);
  return;
}


