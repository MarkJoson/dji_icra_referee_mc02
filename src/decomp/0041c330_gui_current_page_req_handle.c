/* 0041c330 gui_current_page_req_handle */

#define k_ui_current_page_payload_size 0x1a6
#define k_ui_page_name_len 0x13
#define k_ui_page_name_stride 0x14
#define k_cmd_current_page_req 0x1411
void gui_current_page_req_handle(undefined4 ctx,int req) /* ctx: unused, req: current page request packet */

{
  undefined4 *cur_page; /* current page */
  int tmp_i; /* current page scratch */
  uint child_idx; /* child index */
  char *__dest;
  char page_name [20]; /* page name buffer */
  char children_text [400]; /* children names buffer */
  unsigned char __pad16[16]; unsigned char __frame[17];
#define selected_idx (*( undefined1 * )( __frame + 0 )) /* selected line index */
#define child_count (*( undefined1 * )( __frame + 1 )) /* child count */

  undefined1 cfg_buf [24]; /* protocol send config buffer */
  
  memset(page_name,0,k_ui_current_page_payload_size);
  __dest = children_text;
  cur_page = (undefined4 *)UiPageGetCurrent();
  strncpy(page_name,(char *)*cur_page,k_ui_page_name_len);
  for (child_idx = 0; tmp_i = UiPageGetCurrent(), child_idx < *(byte *)(tmp_i + 5); child_idx = child_idx + 1) {
    tmp_i = UiPageGetCurrent();
    strncpy(__dest,*(char **)(tmp_i + (child_idx + 4) * 4 + 4),k_ui_page_name_len);
    __dest = __dest + k_ui_page_name_stride;
  }
  tmp_i = UiPageGetCurrent();
  selected_idx = *(undefined1 *)(tmp_i + 4);
  tmp_i = UiPageGetCurrent();
  child_count = *(undefined1 *)(tmp_i + 5);
  protocol_sendcfg_receiver
            (cfg_buf,*(undefined1 *)(req + 8),*(byte *)(req + 9) >> 5,
             *(byte *)(req + 9) & 0x1f);
  protocol_send_v0(cfg_buf,k_cmd_current_page_req,page_name,k_ui_current_page_payload_size);
  return;
}


