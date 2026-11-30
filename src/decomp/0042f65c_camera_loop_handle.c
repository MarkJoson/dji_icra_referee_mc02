/* 0042f65c camera_loop_handle */

void camera_loop_handle(void)

{
  uint now_ms;
  int send_status;
  char next_state;
  undefined1 sendcfg_buf [28];
  
  switch(g_camera_state + -1) {
  case '\0':
    g_camera_version = -1;
    g_camera_country_code = 0xff;
    g_camera_cur_channel = '\0';
    g_camera_setted_channel = '\0';
    protocol_sendcfg_receiver(sendcfg_buf,6,0,0);
    protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
    protocol_sendcfg_version(sendcfg_buf,1);
    protocol_send(sendcfg_buf,0x1303,0,0);
    g_camera_init_tick_ms = get_systemtime_ms(1);
    next_state = '\x02';
    break;
  case '\x01':
    next_state = '\x03';
    if (g_camera_version != 1) {
      now_ms = get_systemtime_ms(1);
      if (now_ms <= g_camera_init_tick_ms + 2000U) {
        return;
      }
      g_camera_version = 0;
      send_status = sysparam_get_fun_en(1);
      if (send_status == 0) {
        next_state = '\x05';
      }
      else {
        next_state = '\x03';
      }
    }
    break;
  case '\x02':
    send_status = camera_send_vtm_channel();
    next_state = '\x01';
    if (send_status != -1) {
      send_status = get_systemtime_ms(1);
      g_camera_last_send_ms = send_status + 1000;
      goto LAB_0042f8d4;
    }
    break;
  case '\x03':
    now_ms = get_systemtime_ms(1);
    if (now_ms <= g_camera_last_send_ms + 1000U) {
      return;
    }
    g_camera_last_send_ms = get_systemtime_ms(1);
    protocol_sendcfg_receiver(sendcfg_buf,6,0,0);
    if (g_camera_version == 0) {
      protocol_send_v0(sendcfg_buf,0x1301,0,0);
      send_status = 0;
    }
    else if (g_camera_version == 1) {
      protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
      protocol_sendcfg_version(sendcfg_buf,1);
      protocol_send(sendcfg_buf,0x1305,&g_camera_setted_channel,1);
      send_status = 1;
    }
    else {
      send_status = -1;
    }
    if (send_status == -1) {
      g_camera_state = '\x01';
    }
    if (g_camera_cur_channel == g_camera_setted_channel) {
      return;
    }
    send_status = camera_send_vtm_channel();
    if (send_status == -1) {
      g_camera_state = 1;
      return;
    }
    return;
  case '\x04':
    send_status = sysparam_get_fun_en(1);
    if (send_status == 0) {
      return;
    }
LAB_0042f8d4:
    next_state = '\x04';
    break;
  default:
    goto switchD_0042f69c_default;
  }
  g_camera_state = next_state;
switchD_0042f69c_default:
  return;
}


