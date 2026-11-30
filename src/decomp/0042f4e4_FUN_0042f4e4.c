/* 0042f4e4 camera_send_vtm_channel (was FUN_0042f4e4) */
undefined4 camera_send_vtm_channel(void) __asm__("FUN_0042f4e4");
undefined4 camera_send_vtm_channel(void)

{
  undefined4 send_result;
  undefined1 sendcfg_buf [28];
  
  g_camera_setted_channel = camera_get_vtm_channel();
  protocol_sendcfg_receiver(sendcfg_buf,6,0,0);
  if (g_camera_version == 0) {
    protocol_send_v0(sendcfg_buf,0x1300,&g_camera_setted_channel,1);
    g_camera_last_send_ms = get_systemtime_ms(1);
    send_result = 0;
  }
  else if (g_camera_version == 1) {
    protocol_sendcfg_attr(sendcfg_buf,2,500,1,2);
    protocol_sendcfg_version(sendcfg_buf,1);
    protocol_send(sendcfg_buf,0x1304,&g_camera_setted_channel,1);
    g_camera_last_send_ms = get_systemtime_ms(1);
    send_result = 1;
  }
  else {
    send_result = 0xffffffff;
  }
  return send_result;
}


