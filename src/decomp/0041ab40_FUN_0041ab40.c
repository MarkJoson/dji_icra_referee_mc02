/* 0041ab40 ui_page_max_heat_42mm_cb (was FUN_0041ab40) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_heat_42mm_cb(int page) __asm__("FUN_0041ab40");
void ui_page_max_heat_42mm_cb(int page) /* page: 42mm max heat page */

{
  int event_pending; /* pending event flag */
  undefined4 heat_f; /* heat threshold as float */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    Shooter_SetHeatThreshold(1,(int)(short)(&k_shooter_max_heat_42mm_table)[*(byte *)(page + 4) - 1]);
    heat_f = __floatsisf((int)(short)(&k_shooter_max_heat_42mm_table)[*(byte *)(page + 4) - 1]);
    GameState_SetShootHeatThreshold(1,heat_f);
    UiTips(page,TIPS_SETTING_MAX_HEAT_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}


