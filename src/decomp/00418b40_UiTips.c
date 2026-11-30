/* 00418b40 UiTips */

#define k_ui_text_char_width 6
#define k_ui_oled_line_width 0x80
#define k_ui_tips_scroll_offset 0x15
#define k_ui_event_refresh 1
void UiTips(undefined4 page,char *text,undefined4 duration_ms,char wait_key) /* page: page object, text: tip text, duration_ms: show time, wait_key: wait for key */

{
  size_t text_len;
  int x_pos; /* centered x position */
  char *p_text; /* printed text */
  uint pixel_width; /* text pixel width */
  
  text_len = strlen(text);
  pixel_width = text_len * k_ui_text_char_width & 0xffff; /* tip text length */
  oled_clear_ll(0);
  if (pixel_width < 0x81) {
    x_pos = (int)(k_ui_oled_line_width - pixel_width) >> 1;
    p_text = text;
  }
  else {
    p_text = text + k_ui_tips_scroll_offset;
    buffer_TextPrintf(1,0,0xc,0,&k_ui_tips_truncate_fmt,text);
    x_pos = 0;
  }
  buffer_TextPrintf(1,x_pos,0x18,0,"%s",p_text);
  ui_tips_pause(duration_ms,(int)wait_key);
  UiPageSetEvent(page,k_ui_event_refresh);
  return;
}


