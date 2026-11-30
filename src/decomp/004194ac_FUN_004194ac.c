/* 004194ac ui_page_rfid_write_setup_cb (was FUN_004194ac) */
#define k_ui_line_text_size 0x20
#define k_rfid_digit_count 0x1e
#define k_rfid_write_cmd 0x1605
#define k_rfid_write_done_cmd 0x1606
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_rfid_write_setup_cb(int page) __asm__("FUN_004194ac");
void ui_page_rfid_write_setup_cb(int page) /* page: rfid write setup page */

{
  int event_pending; /* pending event flag */
  byte sel_index; /* selected line index */
  undefined4 *cfg_page_buf [6]; /* protocol/dynamic page buffer */
  unsigned char __pad16[16]; unsigned char __frame[5653];
#define payload_type (*( byte * )( __frame + 0 )) /* payload card type */
#define payload_area (*( byte * )( __frame + 1 )) /* payload card area */
#define payload_id (*( byte * )( __frame + 2 )) /* payload card id */
#define payload_sub_id (*( byte * )( __frame + 3 )) /* payload card sub id */

  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    snprintf(*(char **)(page + 0x14),k_ui_line_text_size,LINE_NAME_CARD_TYPE_SET,(uint)g_ui_rfid_card_type);
    snprintf(*(char **)(page + 0x18),k_ui_line_text_size,LINE_NAME_CARD_AREA_SET,(uint)g_ui_rfid_card_area);
    snprintf(*(char **)(page + 0x1c),k_ui_line_text_size,LINE_NAME_CARD_ID_SET,(uint)g_ui_rfid_card_id);
    snprintf(*(char **)(page + k_ui_line_text_size),k_ui_line_text_size,LINE_NAME_CARD_SUBID_SET,(uint)g_ui_rfid_card_sub_id);
    UiPageCleanEvent(page,k_ui_event_refresh_req);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_index = *(byte *)(page + 4);
    if (sel_index < 5) {
      if (sel_index == 2) {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_area;
      }
      else if (sel_index == 3) {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_id;
      }
      else if (sel_index == 1) {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_type;
      }
      else {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_sub_id;
      }
      UiPageDynamicInit(cfg_page_buf,k_rfid_digit_count,p_ui_rfid_card_edit_field);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_rfid_digit_edit_cb;
      *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      *(undefined1 *)((int)cfg_page_buf[0] + 5) = k_rfid_digit_count;
      sel_index = *(byte *)(page + 4);
    }
    if (sel_index == 5) {
      payload_area = g_ui_rfid_card_area;
      payload_type = g_ui_rfid_card_type;
      payload_id = g_ui_rfid_card_id;
      payload_sub_id = g_ui_rfid_card_sub_id;
      protocol_sendcfg_receiver(cfg_page_buf,4,7,0x1f);
      protocol_sendcfg_attr(cfg_page_buf,1,0,0,0);
      protocol_sendcfg_version(cfg_page_buf,1);
      protocol_send(cfg_page_buf,k_rfid_write_cmd,&payload_type,8);
      UiTips(page,TIPS_COMMAND_SENT,500,1);
      protocol_send(cfg_page_buf,k_rfid_write_done_cmd,0,0);
      UiPageCleanEvent(page,k_ui_event_short_enter);
    }
  }
  CommonUiRefresh(page);
  return;
}


