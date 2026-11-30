/* 00418c3c ui_page_debug_option_game_cb (was FUN_00418c3c) */
#define k_ui_fun_mask_base_shield 8
#define k_ui_module_list_count 0x21
#define k_ui_event_refresh 1
#define k_ui_event_short_enter 4
void ui_page_debug_option_game_cb(int page) __asm__("FUN_00418c3c");
void ui_page_debug_option_game_cb(int page) /* page: debug option page */

{
  char sel_index; /* selected line index */
  uint fun_mask; /* sysparam function mask */
  int event_pending; /* pending event flag */
  undefined1 *tip_text; /* tip text */
  undefined4 *cfg_page_buf [6]; /* protocol/dynamic page buffer */
  
  fun_mask = sysparam_get_fun_mask();
  CommonUiRefreshCheckBoxEx(page,(uint)((fun_mask & k_ui_fun_mask_base_shield) != 0) << 1,2);
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_index = *(char *)(page + 4);
    if (sel_index == '\x02') {
      sysparam_set_fun_mask(fun_mask ^ k_ui_fun_mask_base_shield);
      RobotCfgTab_SetValid(0);
      sysparam_save();
    }
    else if (sel_index == '\x04') {
      if (g_ui_settings_base_shield_state == '\x02') {
        g_ui_settings_base_shield_state = '\x01';
        protocol_sendcfg_receiver(cfg_page_buf,0x93,0,0);
        protocol_send_v0(cfg_page_buf,0x2003,&g_ui_settings_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_ON;
      }
      else {
        g_ui_settings_base_shield_state = '\x02';
        protocol_sendcfg_receiver(cfg_page_buf,0x93,0,0);
        protocol_send_v0(cfg_page_buf,0x2003,&g_ui_settings_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_OFF;
      }
      UiTips(page,tip_text,2000,1);
    }
    else if (sel_index == '\x01') {
      UiPageDynamicInit(cfg_page_buf,k_ui_module_list_count,0);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_module_error_list_cb;
      *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      *(undefined1 *)((int)cfg_page_buf[0] + 5) = 0;
    }
    UiPageSetEvent(page,k_ui_event_refresh);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  return;
}


