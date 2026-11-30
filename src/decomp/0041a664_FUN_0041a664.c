/* 0041a664 ui_page_game_setup_cb (was FUN_0041a664) */
/* WARNING: Removing unreachable block (ram,0x0041a9a8) */

#define k_ui_game_setup_max_lines 10
#define k_gamestate_max_hp_count 9
#define k_power_max_count 7
#define k_shooter_speed17_count 5
#define k_shooter_speed42_count 5
#define k_shooter_heat17_count 6
#define k_shooter_heat42_count 4
#define k_ui_event_short_enter 4
void ui_page_game_setup_cb(int page) __asm__("FUN_0041a664");
void ui_page_game_setup_cb(int page) /* page: game setup page */

{
  int tmp_i; /* event/table offset/count scratch */
  undefined4 work_val; /* max hp/scale float */
  uint frac; /* fractional digit */
  int item_idx; /* item index */
  undefined4 value_f; /* table value float */
  char *param0;
  undefined4 *cfg_page_buf [2]; /* protocol/dynamic page buffer */
  
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  oled_clear(0);
  if (*(byte *)(page + 4) < 2) {
    work_val = GameState_GetMaxHP();
    GameState_SetCurHP(work_val);
    UiTips(page,TIPS_RESET_HP_SUCCESS,1000,1);
    goto LAB_0041ab08;
  }
  UiPageDynamicInit(cfg_page_buf,k_ui_game_setup_max_lines,0);
  if (cfg_page_buf[0] == (undefined4 *)0x0) {
    return;
  }
  *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
  switch(*(char *)(page + 4) + -2) {
  case '\0':
    cfg_page_buf[0][0x65] = ui_page_max_hp_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(int_u *)((int)&k_gamestate_max_hp_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  Unlimit",LINE_NAME_MAX_HP_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  %d",LINE_NAME_MAX_HP_PREFIX,
                *(int_u *)((int)&k_gamestate_max_hp_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 4;
    } while (item_idx != k_gamestate_max_hp_count);
    tmp_i = k_gamestate_max_hp_count;
    break;
  case '\x01':
    cfg_page_buf[0][0x65] = ui_page_max_power_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(short_u *)((int)&k_power_max_threshold_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  Unlimit",LINE_NAME_MAX_POWER_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  %d",LINE_NAME_MAX_POWER_PREFIX,
                (int)*(short_u *)((int)&k_power_max_threshold_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 2;
    } while (item_idx != k_power_max_count);
    tmp_i = k_power_max_count;
    break;
  case '\x02':
    cfg_page_buf[0][0x65] = ui_page_max_speed_17mm_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(short_u *)((int)&k_shooter_max_speed_17mm_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: Unlimit",LINE_NAME_MAX_SPEED0_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: %d",LINE_NAME_MAX_SPEED0_PREFIX,
                (int)*(short_u *)((int)&k_shooter_max_speed_17mm_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 2;
    } while (item_idx != k_shooter_speed17_count);
    tmp_i = k_shooter_speed17_count;
    break;
  case '\x03':
    cfg_page_buf[0][0x65] = ui_page_max_speed_42mm_cb;
    work_val = k_common_scale_ten_f;
    item_idx = 0;
    tmp_i = 0;
    do {
      value_f = *(undefined4 *)((int)&k_shooter_max_speed_42mm_table + tmp_i);
      tmp_i = __lesf2(value_f,0);
      if (tmp_i < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: Unlimit",LINE_NAME_MAX_SPEED1_PREFIX);
      }
      else {
        param0 = (char *)cfg_page_buf[0][item_idx + 5];
        tmp_i = __fixunssfsi(value_f);
        value_f = __mulsf3(value_f,work_val);
        frac = __fixunssfsi(value_f);
        sprintf(param0,"%s: %d.%d",LINE_NAME_MAX_SPEED1_PREFIX,tmp_i,frac % 10);
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 4;
    } while (item_idx != k_shooter_speed42_count);
    tmp_i = k_shooter_speed42_count;
    break;
  case '\x04':
    cfg_page_buf[0][0x65] = ui_page_max_heat_17mm_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(short_u *)((int)&k_shooter_max_heat_17mm_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: Unlimit",LINE_NAME_MAX_HEAT0_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: %d",LINE_NAME_MAX_HEAT0_PREFIX,
                (int)*(short_u *)((int)&k_shooter_max_heat_17mm_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 2;
    } while (item_idx != k_shooter_heat17_count);
    tmp_i = k_shooter_heat17_count;
    break;
  case '\x05':
    cfg_page_buf[0][0x65] = ui_page_max_heat_42mm_cb;
    tmp_i = 0;
    item_idx = 0;
    do {
      if (*(short_u *)((int)&k_shooter_max_heat_42mm_table + item_idx) < 1) {
        sprintf((char *)cfg_page_buf[0][tmp_i + 5],"%s: Unlimit",LINE_NAME_MAX_HEAT1_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][tmp_i + 5],"%s: %d",LINE_NAME_MAX_HEAT1_PREFIX,
                (int)*(short_u *)((int)&k_shooter_max_heat_42mm_table + item_idx));
      }
      tmp_i = tmp_i + 1;
      item_idx = tmp_i * 2;
    } while (tmp_i != k_shooter_heat42_count);
    break;
  default:
    goto switchD_0041a764_default;
  }
  *(char *)((int)cfg_page_buf[0] + 5) = (char)tmp_i;
  *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
switchD_0041a764_default:
  CommonUiRefresh(cfg_page_buf[0]);
LAB_0041ab08:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}


