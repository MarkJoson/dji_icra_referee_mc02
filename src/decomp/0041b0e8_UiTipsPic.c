/* 0041b0e8 UiTipsPic */

#define k_ui_oled_line_width 0x80
#define k_ui_oled_line_height 0x33
#define k_ui_tip_pic_y_base 0xd
#define k_ui_tips_refresh_ms 100
#define k_ui_event_refresh 1
void UiTipsPic(undefined4 page,undefined4 text,ushort *pic,int duration_ms,char wait_key) /* page: page object, text: scroll text, pic: picture, duration_ms: show time, wait_key: wait for key */

{
  uint x_pos; /* centered x position */
  uint y_pos; /* centered y position */
  undefined1 scroll_ctx [152]; /* scroll text context */
  ushort *pic_ptr; /* picture pointer */
  
  pic_ptr = pic;
  oled_clear(0);
  x_pos = 0;
  if (*pic_ptr < k_ui_oled_line_width) {
    x_pos = (int)(k_ui_oled_line_width - (uint)*pic_ptr) >> 1 & 0xff;
  }
  y_pos = k_ui_tip_pic_y_base;
  if (pic_ptr[1] < k_ui_oled_line_height) {
    y_pos = ((int)(k_ui_oled_line_height - (uint)pic_ptr[1]) >> 1) + k_ui_tip_pic_y_base & 0xff;
  }
  oled_show_picture(x_pos,y_pos,pic_ptr,0);
  scroll_text(scroll_ctx,0,0,k_ui_oled_line_width,2,100,"%s",text);
  oled_refresh();
  for (; 0 < duration_ms; duration_ms = duration_ms + -k_ui_tips_refresh_ms) {
    ui_tips_pause(k_ui_tips_refresh_ms,(int)wait_key);
    scroll_text_refresh(scroll_ctx);
    oled_refresh();
  }
  UiPageSetEvent(page,k_ui_event_refresh);
  return;
}


