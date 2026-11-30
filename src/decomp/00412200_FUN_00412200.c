/* 00412200 app_main_loop (was FUN_00412200) */
void app_main_loop(void) __asm__("FUN_00412200");
void app_main_loop(void)

{
  bool progress_due;
  bool ir_poll_toggle;
  undefined4 ntp_ip;
  int conn_stat;
  short wifi_tick_countdown;
  short usb_tick_countdown;
  short progress_tick_countdown;
  undefined1 sendcfg_req_buf [24]; /* sendcfg packet scratch */
  undefined1 progress_payload [12]; /* cmd 0x2e progress byte */
  
  IR_init();
  progress_tick_countdown = 10;
  WIFI_Init();
  usb_tick_countdown = 10;
  ntp_ip = sysparam_get_ntp_ip();
  ntp_init(ntp_ip,0);
  wifi_tick_countdown = 0x14;
  ir_poll_toggle = false;
  coredump_init();
  do {
    if (wifi_tick_countdown == 10) {
      wifi_tick_countdown = 9;
      wifi_update_state_pre();
    }
    else {
      if (wifi_tick_countdown == 0) {
        WIFI_UpdateConnStat();
        conn_stat = WIFI_UpdateConnStat();
        wifi_tick_countdown = 0x13;
        if (conn_stat != -2) goto LAB_00412298;
        wifi_tick_countdown = 0xb;
      }
      wifi_tick_countdown = wifi_tick_countdown + -1;
    }
LAB_00412298:
    if (usb_tick_countdown == 0) {
      usb_tick_countdown = 10;
      usb_loop_handler();
    }
    else {
      usb_tick_countdown = usb_tick_countdown + -1;
    }
    progress_due = progress_tick_countdown == 0;
    progress_tick_countdown = progress_tick_countdown + -1;
    if (progress_due) {
      progress_tick_countdown = 10;
      progress_payload[0] = GameState_GetProgress();
      protocol_sendcfg_receiver(sendcfg_req_buf,0xff,7,0x1f);
      protocol_send_v0(sendcfg_req_buf,0x2e,progress_payload,1);
    }
    sleepms(100);
    if (ir_poll_toggle) {
      ir_poll_toggle = false;
    }
    else {
      ir_poll_toggle = true;
      IR_UpdateData();
      IR_GetCode();
    }
  } while( true );
}


