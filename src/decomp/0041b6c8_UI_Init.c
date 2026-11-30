/* 0041b6c8 UI_Init */

void UI_Init(int game_area) /* game_area: 0 full menu / 1 game area */

{ extern void dbgv(const char*,unsigned); unsigned ra_exp;

  undefined4 lang_idx; /* language index */
  int tmp_i; /* robot type/line count scratch */
  undefined **p_page; /* page to register */
  char *parent_name; /* parent page name */
  undefined1 *line_name; /* line name */
  
  { __asm__ volatile("lw %0,236($30)":"=r"(ra_exp)); }
  g_ui_game_area_active = game_area != 0;
  lang_idx = sysparam_get_fun_en(2);
  language_update(lang_idx);
  if (game_area == 0) {
    UiPageRegister(&p_ui_page_main,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_real_time_data,"MainPage",0,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"RealTimeDataPage","Line 1",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"RealTimeDataPage","Line 2",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"RealTimeDataPage","Line 3",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_id_setup,"FunctionPage",
                   LINE_NAME_ROBOT_ID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_type_setup,"FunctionPage",LINE_NAME_ROBOT_TYPE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_module_setup,"FunctionPage",LINE_NAME_MODULE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_game_setup,"FunctionPage",LINE_NAME_GAME_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_wifi_setup,"FunctionPage",LINE_NAME_WIFI_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_language_setup,"FunctionPage",LINE_NAME_LANGUAGE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 8) {
      g_ui_page_debug_option_line_count = 8;
    }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 0x80) {
      g_ui_page_debug_option_line_count = 9;
    }
    UiPageRegister(&p_ui_page_debug_option,"FunctionPage",LINE_NAME_DEBUG_OPTIONS,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_read_version,"FunctionPage",LINE_NAME_READ_VERSION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_option,"FunctionPage",LINE_NAME_DEVELOPER_OPTION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_red_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_RED,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_blue_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_BLUE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_neutral_robot_id_setup,"RobotIDSetupPage",
                   LINE_NAME_ROBOT_NEUTRAL,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_ext_module_setup,"DebugOptionPage",LINE_NAME_EXT_MODULE_SETUP,1
                  ); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_inquire_ext_mon,"DebugOptionPage",LINE_NAME_EXT_MON_INQUIRE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_rfid_write,"DeveloperOptionPage",
                   LINE_NAME_RFID_WRITE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_vtm_code,"DeveloperOptionPage",LINE_NAME_VTM_COUNTRY_CODE
                   ,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_special_mode_code,"DeveloperOptionPage",
                   LINE_NAME_SPECIAL_MODE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_coredump,"DeveloperOptionPage",LINE_NAME_COREDUMP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_cap_measure,"ModuleSetupPage",LINE_NAME_COREDUMP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_armor_id_setup,"ExtModuleSetupPage",LINE_NAME_ARMOR_ID_SETUP,1)
    ;
    UiPageRegister(&p_ui_page_shooter_setup,"ExtModuleSetupPage",LINE_NAME_SHOOTER_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_rfid_setup,"ExtModuleSetupPage",LINE_NAME_RFID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_cap_measure_info,"CapMeasurePage",
                   LINE_NAME_CAPACITANCE_MEASURE_INFO,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_rfid_write_red_setup,"RFIDSetupPage",
                   LINE_NAME_RFID_WRITE_RED_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_rfid_write_blue_setup,"RFIDSetupPage",
                   LINE_NAME_RFID_WRITE_BLUE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    p_page = &p_ui_page_rfid_write_icra_setup;
    parent_name = "RFIDSetupPage";
    line_name = LINE_NAME_RFID_WRITE_ICRA_SETUP;
  }
  else {
    if (game_area != 1) {
      g_ui_page_function_line_count = 8;
      return;
    }
    UiPageRegister(&p_ui_page_main,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_real_time_data,"MainPage",0,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"RealTimeDataPage","Line 1",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"RealTimeDataPage","Line 2",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"RealTimeDataPage","Line 3",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_id_setup,"FunctionPage",
                   LINE_NAME_ROBOT_ID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_type_setup,"FunctionPage",LINE_NAME_ROBOT_TYPE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_module_setup,"FunctionPage",LINE_NAME_MODULE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_wifi_setup_game,"FunctionPage",LINE_NAME_WIFI_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 8) {
      g_ui_page_debug_option_line_count = 3;
    }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 0x80) {
      g_ui_page_debug_option_line_count = 4;
    }
    UiPageRegister(&p_ui_page_debug_option_game,"FunctionPage",LINE_NAME_DEBUG_OPTIONS,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_read_version,"FunctionPage",LINE_NAME_READ_VERSION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_red_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_RED,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_blue_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_BLUE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_neutral_robot_id_setup,"RobotIDSetupPage",
                   LINE_NAME_ROBOT_NEUTRAL,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    p_page = &p_ui_page_inquire_ext_mon;
    parent_name = "DebugOptionPage";
    line_name = LINE_NAME_EXT_MON_INQUIRE;
  }
  UiPageRegister(p_page,parent_name,line_name,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
  g_ui_page_function_line_count = 8;
  return;
}


