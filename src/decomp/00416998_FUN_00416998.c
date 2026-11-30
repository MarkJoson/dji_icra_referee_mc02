/* 00416998 ui_page_cap_measure_cb (was FUN_00416998) */
#define k_ui_event_short_enter 4
#define k_cap_measure_payload_word0 0x78000000
#define k_cap_measure_payload_word1 0xc8000000
void ui_page_cap_measure_cb(int page) __asm__("FUN_00416998");
void ui_page_cap_measure_cb(int page) /* page: capacitance measure page */

{
  int event_pending; /* pending event flag */
  undefined4 cmd_id; /* protocol command id */
  undefined4 *p_payload; /* payload pointer */
  undefined4 payload_len; /* payload length */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[20];
#define payload_word0 (*( undefined4 * )( __frame + 0 )) /* first payload word */
#define payload_word1 (*( undefined4 * )( __frame + 4 )) /* second payload word */

  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) goto LAB_00416a48;
  if (*(char *)(page + 4) == '\x01') {
    payload_word0 = k_cap_measure_payload_word0;
    payload_word1 = k_cap_measure_payload_word1;
    protocol_sendcfg_receiver(cfg_buf,0x10,0,0);
    cmd_id = 0x1a03;
    p_payload = &payload_word0;
    payload_len = 8;
LAB_00416a28:
    protocol_send_v0(cfg_buf,cmd_id,p_payload,payload_len);
    UiPageSetCurrent(&p_ui_page_cap_measure_info);
  }
  else if (*(char *)(page + 4) == '\x02') {
    protocol_sendcfg_receiver(cfg_buf,0x10,0,0);
    cmd_id = 0x1a05;
    p_payload = (undefined4 *)0x0;
    payload_len = 0;
    goto LAB_00416a28;
  }
  UiPageCleanEvent(page,k_ui_event_short_enter);
LAB_00416a48:
  CommonUiRefresh(page);
  return;
}


