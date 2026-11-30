/* 0041bcf4 developer_option_cmd */

void developer_option_cmd(char enabled) /* enabled: nonzero enables the developer option page */

{
  if (g_ui_game_area_active == '\0') {
    if (enabled != '\0') {
      g_ui_page_function_line_count = 9;
      UiPageRegister(&p_ui_page_developer_option,"FunctionPage",LINE_NAME_DEVELOPER_OPTION,1
                    );
      return;
    }
    g_ui_page_function_line_count = 8;
  }
  return;
}


