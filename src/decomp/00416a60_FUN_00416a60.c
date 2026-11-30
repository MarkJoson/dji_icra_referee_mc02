/* 00416a60 ui_page_realtime_data_down_cb (was FUN_00416a60) */
#define k_ui_event_refresh 1
void ui_page_realtime_data_down_cb(int page) __asm__("FUN_00416a60");
void ui_page_realtime_data_down_cb(int page) /* page: realtime data page */

{
  int ext_speed_mon_en; /* extended speed monitor enabled */
  byte new_index; /* line index after moving down */
  
  new_index = *(char *)(page + 4) + 1;
  *(byte *)(page + 4) = new_index;
  ext_speed_mon_en = get_ext_speed_mon_en();
  if ((int)(4 - (uint)(ext_speed_mon_en == 0)) < (int)(uint)new_index) {
    *(undefined1 *)(page + 4) = 1;
  }
  if (*(char *)(page + 4) == '\x03') {
    g_ui_buff_info_text = 0;
    g_ui_buff_info_dirty = 0;
    g_ui_uwb_info_dirty = 0;
    g_ui_angle_info_dirty = 0;
    scroll_text_clear(&g_ui_buff_info_scroll_text);
  }
  UiPageSetEvent(page,k_ui_event_refresh);
  return;
}


