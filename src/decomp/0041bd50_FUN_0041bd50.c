extern void dbgv(const char*,unsigned);
/* 0041bd50 FUN_0041bd50 */

/* WARNING: Removing unreachable block (ram,0x0041c2d4) */

#define k_ui_key_short_enter 0x1000000
#define k_ui_key_short_esc 0x10000
#define k_ui_key_short_up 0x100
#define k_ui_key_short_down 1
#define k_ui_key_long_enter 0x2000000
#define k_ui_key_long_esc 0x20000
#define k_ui_key_long_up 0x200
#define k_ui_key_long_down 2
#define k_ui_key_idle_timeout 2999
#define k_ui_refresh_period_ticks 9
#define k_ui_watchdog_period_ticks 999
#define k_ui_loop_sleep_ms 10
void gui_loop(void) __asm__("FUN_0041bd50");
void gui_loop(void) /* main UI event loop */

{
  int fun_mask; /* cached function mask */
  uint key_val; /* raw key bitfield */
  int tmp_i; /* event/watchdog/strncmp scratch */
  undefined4 *cur_page; /* current page */
  ushort refresh_tick; /* refresh tick counter */
  char *page_name; /* page name string */
  ushort watchdog_tick; /* watchdog tick counter */
  uint atsha_err_count; /* atsha204 error count */
  
  fun_mask = sysparam_get_fun_mask();
  key_init();
  oled_enable();
  oled_init();
  UI_Init(0);
  event_subscriber_init(ui_info_subs,0);
  event_subscribe(ui_info_subs,0x1200,0x26,1,menu_get_speed_info_handle);
  event_subscribe(ui_info_subs,0x1700,0x25,5,menu_get_uwb_info_handle);
  event_subscribe(ui_info_subs,0x1204,0x1d,5,menu_get_angle_info_handle);
  event_subscribe(ui_info_subs,0x1416,0x92,1,menu_get_buff_info_handle);
  event_subscribe(ui_info_subs,0x39a0,0x23,0x10,menu_get_ext_mon_info_handle);
  event_subscribe(ui_info_subs,0x1a07,0x2d,1,menu_cap_info_push_handle);
  event_subscribe(ui_info_subs,0x1a08,0x31,4,menu_cap_rt_info_push_handle);
  event_subscriber_init(ui_list_subs,0);
  event_subscribe(ui_list_subs,0x80,0x29,0x10,0);
  event_unsubscribe(ui_list_subs,0x80);
  event_subscribe(ui_list_subs,0x1203,0x12,1,0);
  event_unsubscribe(ui_list_subs,0x1203);
  event_subscriber_init(atsha204_list_subs,0);
  event_subscribe(atsha204_list_subs,0x1408,0x12,2,atsha204a_get_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x1409,0x31,2,atsha204a_set_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x140a,0x12,2,atsha204a_get_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140b,0x112,2,atsha204a_set_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140c,0x12,2,atsha204a_lock_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x140d,0x12,2,atsha204a_lock_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140f,0x12,2,atsha204a_check_handle);
  event_subscribe(ui_info_subs,0x1410,0x12,2,gui_current_page_req_handle);
  cur_page = (undefined4 *)0x0;
  atsha_err_count = 0;
  watchdog_tick = 0;
  refresh_tick = 0;
  event_subscribe(ui_info_subs,0x1412,0x27,2,gui_set_page_handle);
  do {
    event_msg_process(ui_info_subs);
    event_msg_process(atsha204_list_subs);
    key_val = key_read();
    if (key_val == 0) {
      g_ui_key_idle_timer = g_ui_key_idle_timer + 1;
      if (k_ui_key_idle_timeout < g_ui_key_idle_timer) {
        g_ui_key_idle_timer = 0;
        tmp_i = UiPageCheckIsFirst();
        if (tmp_i == 0) {
          UiPageResumeMain();
        }
      }
    }
    else {
      g_ui_key_idle_timer = 0;
      if (cur_page != (undefined4 *)0x0) {
        if (((key_val & k_ui_key_short_enter) != 0) && ((code *)cur_page[0x67] != (code *)0x0)) {
          (*(code *)cur_page[0x67])(cur_page);
        }
        if (((key_val & k_ui_key_short_esc) != 0) && ((code *)cur_page[0x69] != (code *)0x0)) {
          (*(code *)cur_page[0x69])(cur_page);
        }
        if (((key_val & k_ui_key_short_up) != 0) && ((code *)cur_page[0x6b] != (code *)0x0)) {
          (*(code *)cur_page[0x6b])(cur_page);
        }
        if (((key_val & k_ui_key_short_down) != 0) && ((code *)cur_page[0x6d] != (code *)0x0)) {
          (*(code *)cur_page[0x6d])(cur_page);
        }
        if (((key_val & k_ui_key_long_enter) != 0) && ((code *)cur_page[0x66] != (code *)0x0)) {
          (*(code *)cur_page[0x66])(cur_page);
        }
        if (((key_val & k_ui_key_long_esc) != 0) && ((code *)cur_page[0x68] != (code *)0x0)) {
          (*(code *)cur_page[0x68])(cur_page);
        }
        if (((key_val & k_ui_key_long_up) != 0) && ((code *)cur_page[0x6a] != (code *)0x0)) {
          (*(code *)cur_page[0x6a])(cur_page);
        }
        if (((key_val & k_ui_key_long_down) != 0) && ((code *)cur_page[0x6c] != (code *)0x0)) {
          (*(code *)cur_page[0x6c])(cur_page);
        }
      }
      watchdog_tick = 0;
    }
    refresh_tick = refresh_tick + 1;
    if ((k_ui_refresh_period_ticks < refresh_tick) && (g_ui_refresh_stopped == '\0')) {
      cur_page = (undefined4 *)UiPageGetCurrent();
      dbgv("gui_p4",(unsigned)cur_page);
      if (cur_page != (undefined4 *)0x0) {
        tmp_i = sysparam_get_fun_mask();
        if (tmp_i != fun_mask) {
          page_name = (char *)*cur_page;
          fun_mask = tmp_i;
          if ((page_name != (char *)0x0) &&
             ((tmp_i = strncmp(page_name,"DebugOptionPage",0x10), tmp_i != 0 ||
              (tmp_i = strncmp(page_name,"MainPage",9), tmp_i != 0)))) {
            UiPageSetEvent(cur_page,1);
          }
        }
        dbgv("gui_cb65",(unsigned)cur_page[0x65]);
        (*(code *)cur_page[0x65])(cur_page);
      }
      refresh_tick = 0;
    }
    watchdog_tick = watchdog_tick + 1;
    if (k_ui_watchdog_period_ticks < watchdog_tick) {
      tmp_i = atsha204a_watchdog();
      if (tmp_i == 0) {
        atsha_err_count = 0;
        watchdog_tick = 0;
      }
      else {
        atsha_err_count = atsha_err_count + 1 & 0xffff;
        refresh_tick = 0;
        if (1 < atsha_err_count) {
          cur_page = (undefined4 *)UiPageGetCurrent();
      dbgv("gui_p4",(unsigned)cur_page);
          if (cur_page == (undefined4 *)0x0) {
            refresh_tick = 0;
          }
          else if (atsha_err_count % 10 == 0) {
            oled_clear(g_ui_oled_clear_mode);
            oled_refresh();
            g_ui_oled_clear_mode = g_ui_oled_clear_mode == '\0';
          }
        }
      }
    }
    sleepms(k_ui_loop_sleep_ms);
  } while( true );
}


