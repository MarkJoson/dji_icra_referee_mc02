/* 0041aed4 ui_page_max_hp_cb (was FUN_0041aed4) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_hp_cb(int page) __asm__("FUN_0041aed4");
void ui_page_max_hp_cb(int page) /* page: max hp page */

{
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    GameState_SetCurHP((&k_gamestate_max_hp_table)[*(byte *)(page + 4) - 1]);
    GameState_SetMaxHP((&k_gamestate_max_hp_table)[*(byte *)(page + 4) - 1]);
    UiTips(page,TIPS_SETTING_MAX_HP_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}


