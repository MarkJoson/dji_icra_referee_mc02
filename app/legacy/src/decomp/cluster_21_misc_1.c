/* Cluster: misc_1
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0041bcf4_developer_option_cmd BYTES=437 SHA256=78250bb8e636c3e1bddbf0142e1097fe8d6463c2f1df07b0988aca5486d1bdb8 ===== */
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



/* ===== UNIT END 0041bcf4_developer_option_cmd ===== */
/* ===== UNIT BEGIN 0041c4e8_set_ui_refresh_stop BYTES=190 SHA256=e0334c5a8dd9f68a458b8aef1d588f30b7e0b3215234dc5fd5504141b3bfeabe ===== */
/* 0041c4e8 set_ui_refresh_stop */

void set_ui_refresh_stop(undefined1 stop_flag) /* stop_flag: value stored in g_ui_refresh_stopped */

{
  g_ui_refresh_stopped = stop_flag;
  return;
}



/* ===== UNIT END 0041c4e8_set_ui_refresh_stop ===== */
/* ===== UNIT BEGIN 0041c4f4_get_key_raw_value BYTES=615 SHA256=5029b47b77a72737ef002440c0fdef407a15fd3f5c1425b03ff42138cdef7755 ===== */
/* 0041c4f4 get_key_raw_value */

void get_key_raw_value(int p_key_val0,int p_key_val1,int p_key_val2,int p_key_val3) /* p_key_val0..3: out raw key values (0 = pressed) */

{
  int raw_rc; /* key_read_raw result */
  
  if ((((p_key_val0 != 0) && (p_key_val1 != 0)) && (p_key_val2 != 0)) && (p_key_val3 != 0)) {
    raw_rc = key_read_raw(0x10);
    *(bool *)p_key_val0 = raw_rc == 0;
    raw_rc = key_read_raw(0xe);
    *(bool *)p_key_val1 = raw_rc == 0;
    raw_rc = key_read_raw(0xc);
    *(bool *)p_key_val2 = raw_rc == 0;
    raw_rc = key_read_raw(0xb);
    *(bool *)p_key_val3 = raw_rc == 0;
  }
  return;
}



/* ===== UNIT END 0041c4f4_get_key_raw_value ===== */
