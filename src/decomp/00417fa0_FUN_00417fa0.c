/* 00417fa0 ui_page_rfid_write_cb (was FUN_00417fa0) */
#define k_ui_event_short_enter 4
#define k_rfid_write_cmd 0x1605
#define k_rfid_write_done_cmd 0x1606
void ui_page_rfid_write_cb(undefined4 *page) __asm__("FUN_00417fa0");
void ui_page_rfid_write_cb(undefined4 *page) /* page: rfid write page */

{
  int tmp_rc; /* event flag/strncmp result */
  char *page_name; /* page name string */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[5653];
#define payload_mode (*( undefined1 * )( __frame + 0 )) /* payload mode byte */
#define payload_color (*( undefined1 * )( __frame + 1 )) /* payload color byte */
#define payload_field_hi (*( char * )( __frame + 2 )) /* payload high field byte */
#define payload_field_lo (*( char * )( __frame + 3 )) /* payload low field byte */

  CommonUiRefresh();
  tmp_rc = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_rc == 0) {
    return;
  }
  page_name = (char *)*page;
  tmp_rc = strncmp(page_name,"RFIDWriteRedSetupPage",0x16);
  if (tmp_rc != 0) {
    tmp_rc = strncmp(page_name,"RFIDWriteBlueSetupPage",0x17);
    payload_color = 2;
    if (tmp_rc == 0) goto LAB_00418010;
    tmp_rc = strncmp(page_name,"RFIDWriteICRASetupPage",0x17);
    if (tmp_rc == 0) {
      payload_field_lo = *(char *)(page + 1);
      payload_color = 0;
      payload_field_hi = payload_field_lo + '\x0f';
      payload_mode = 1;
      goto LAB_00418120;
    }
    payload_field_lo = '\0';
    payload_field_hi = '\0';
    payload_color = 0;
    goto LAB_0041811c;
  }
  payload_color = 1;
LAB_00418010:
  switch(*(char *)(page + 1) + -1) {
  case '\0':
    payload_field_lo = '\0';
    goto LAB_00418108;
  case '\x01':
    payload_field_lo = '\x01';
    goto LAB_00418108;
  case '\x02':
    payload_field_lo = '\x02';
LAB_00418108:
    payload_field_hi = '\x01';
    break;
  case '\x03':
    payload_field_lo = '\0';
    payload_field_hi = '\x02';
    break;
  case '\x04':
    payload_field_lo = '\0';
    payload_field_hi = '\x03';
    break;
  case '\x05':
    payload_field_lo = '\x01';
    goto LAB_0041808c;
  case '\x06':
    payload_field_lo = '\x02';
LAB_0041808c:
    payload_field_hi = '\x04';
    break;
  case '\a':
    payload_field_lo = '\0';
    payload_field_hi = '\x05';
    break;
  case '\b':
    payload_field_lo = '\0';
    payload_field_hi = '\x06';
    break;
  case '\t':
    payload_field_lo = '\0';
    goto LAB_004180c0;
  case '\n':
    payload_field_lo = '\x01';
    goto LAB_004180c0;
  case '\v':
    payload_field_lo = '\x02';
LAB_004180c0:
    payload_field_hi = '\a';
    break;
  case '\f':
    payload_field_lo = '\0';
    payload_field_hi = '\b';
    break;
  default:
    payload_field_lo = '\0';
    payload_field_hi = '\0';
  }
LAB_0041811c:
  payload_mode = 0;
LAB_00418120:
  protocol_sendcfg_receiver(cfg_buf,4,7,0x1f);
  protocol_sendcfg_attr(cfg_buf,1,0,0,0);
  protocol_sendcfg_version(cfg_buf,1);
  protocol_send(cfg_buf,k_rfid_write_cmd,&payload_mode,8);
  sleepms(500);
  protocol_send(cfg_buf,k_rfid_write_done_cmd,0,0);
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}


