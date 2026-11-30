/* 00419d28 ui_page_debug_option_cb (was FUN_00419d28) */
#define k_ui_debug_visible_mask 0x7c
#define k_ui_module_list_count 0x21
#define k_ui_fun_mask_base_shield 8
#define k_ui_option_light 0x20
#define k_ui_option_bullet_test 0x40
#define k_cmd_base_shield_set 0x2003
#define k_ui_cfg_receiver 0x93
#define k_ui_event_short_enter 4
#define k_ui_event_refresh 1
#define k_ui_event_enter_mask 0xc
void ui_page_debug_option_cb(int page) __asm__("FUN_00419d28");
void ui_page_debug_option_cb(int page) /* page: debug option page */

{
  uint fun_mask; /* sysparam function mask */
  int tmp_i; /* event/fun_en result */
  undefined4 module_num; /* module count */
  uint checked_bits; /* checked bits */
  undefined1 *tip_text; /* tip text */
  undefined4 *cfg_page_buf [6]; /* protocol/dynamic page buffer */
  
  fun_mask = sysparam_get_fun_mask();
  checked_bits = (fun_mask & 1) << 4;
  if ((fun_mask & k_ui_fun_mask_base_shield) != 0) {
    checked_bits = checked_bits | 4;
  }
  CommonUiRefreshCheckBoxEx(page,checked_bits | g_ui_robot_cfg_option_flags,k_ui_debug_visible_mask);
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if ((tmp_i != 0) && (*(char *)(page + 4) != '\0')) {
    switch(*(char *)(page + 4)) {
    case '\x01':
      UiPageDynamicInit(cfg_page_buf,k_ui_module_list_count,0);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_module_error_list_cb;
      *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      *(undefined1 *)((int)cfg_page_buf[0] + 5) = 0;
      break;
    case '\x03':
      sysparam_set_fun_mask(fun_mask ^ k_ui_fun_mask_base_shield);
      RobotCfgTab_SetValid(0);
      break;
    case '\x04':
      g_ui_robot_cfg_option_flags = g_ui_robot_cfg_option_flags ^ k_ui_fun_mask_base_shield;
      break;
    case '\x05':
      sysparam_set_fun_mask(fun_mask ^ 1);
      break;
    case '\x06':
      g_ui_robot_cfg_option_flags = g_ui_robot_cfg_option_flags ^ k_ui_option_light;
      break;
    case '\a':
      g_ui_robot_cfg_option_flags = g_ui_robot_cfg_option_flags ^ k_ui_option_bullet_test;
      break;
    case '\t':
      if (g_ui_robot_cfg_base_shield_state == '\x02') {
        g_ui_robot_cfg_base_shield_state = '\x01';
        protocol_sendcfg_receiver(cfg_page_buf,k_ui_cfg_receiver,0,0);
        protocol_send_v0(cfg_page_buf,k_cmd_base_shield_set,&g_ui_robot_cfg_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_ON;
      }
      else {
        g_ui_robot_cfg_base_shield_state = '\x02';
        protocol_sendcfg_receiver(cfg_page_buf,k_ui_cfg_receiver,0,0);
        protocol_send_v0(cfg_page_buf,k_cmd_base_shield_set,&g_ui_robot_cfg_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_OFF;
      }
      UiTips(page,tip_text,2000,1);
    }
    sysparam_save();
    tmp_i = sysparam_get_fun_en(0);
    if (tmp_i != 0) {
      enter_offline_mode();
    }
    if ((g_ui_robot_cfg_option_flags & k_ui_fun_mask_base_shield) == 0) {
      RobotState_SetModuleInUse(0);
    }
    else {
      module_num = RobotCfgTab_GetModuleNum();
      RobotState_ModuleInUseUpdate(module_num);
    }
    if ((g_ui_robot_cfg_option_flags & k_ui_option_light) == 0) {
      light_manager_off();
    }
    else {
      light_manager_on();
    }
    if ((g_ui_robot_cfg_option_flags & k_ui_option_bullet_test) == 0) {
      light_manager_bullet_test_off();
    }
    else {
      light_manager_bullet_test_on();
    }
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}


