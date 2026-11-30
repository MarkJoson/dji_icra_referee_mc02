/* 00418f80 ui_page_shooter_setup_cb (was FUN_00418f80) */
#define k_cmd_imu_calib_start 0x1203
#define k_cmd_imu_calib_cancel 0x1206
#define k_imu_calib_attr_interval_ms 500
#define k_ui_event_short_enter 4
void ui_page_shooter_setup_cb(int page) __asm__("FUN_00418f80");
void ui_page_shooter_setup_cb(int page) /* page: shooter setup page */

{
  int event_pending; /* pending event flag */
  undefined1 *tip_text; /* tip text */
  undefined4 duration_ms; /* tip duration */
  undefined4 wait_key; /* wait-for-key flag */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[4630];
#define payload_byte (*( undefined1 * )( __frame + 0 )) /* single-byte payload */
#define payload_buf (*( undefined1 (*)[7] )( __frame + 1 )) /* calibration payload buffer */

  payload_buf[0] = 0;
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) {
    return;
  }
  if (*(char *)(page + 4) == '\x01') {
    event_subscribe(ui_list_subs,k_cmd_imu_calib_start,0x12,0,imu_calib_ack_handle);
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_start,payload_buf,1);
    tip_text = TIPS_COMPASS_CALIBRATING;
    duration_ms = 5000;
    wait_key = 1;
  }
  else {
    if (*(char *)(page + 4) != '\x02') goto LAB_004190c0;
    payload_byte = 0xff;
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_cancel,&payload_byte,1);
    tip_text = TIPS_SETTING_SPEED_MON_ID_SUCCESS;
    duration_ms = 7000;
    wait_key = 0;
  }
  UiTips(page,tip_text,duration_ms,wait_key);
LAB_004190c0:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}


