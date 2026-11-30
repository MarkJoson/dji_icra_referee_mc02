/* 00416afc ui_page_realtime_data_up_cb (was FUN_00416afc) */
#define k_ui_event_refresh 1
void ui_page_realtime_data_up_cb(int page) __asm__("FUN_00416afc");
void ui_page_realtime_data_up_cb(int page) /* page: realtime data page */

{
  char new_index; /* line index after moving up */
  int ext_speed_mon_en; /* extended speed monitor enabled */
  
  new_index = *(char *)(page + 4) + -1;
  *(char *)(page + 4) = new_index;
  if (new_index == '\0') {
    ext_speed_mon_en = get_ext_speed_mon_en();
    *(char *)(page + 4) = '\x04' - (ext_speed_mon_en == 0);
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


