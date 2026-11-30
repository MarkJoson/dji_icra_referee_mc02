/* 00412d6c ui_lang_dynamic_str_load_handle (was FUN_00412d6c) */
/* event_id: unused; payload: 0x1418 language data; dynamic_lang_en: feature bit */

void ui_lang_dynamic_str_load_handle(undefined4 event_id,int payload) __asm__("FUN_00412d6c");
void ui_lang_dynamic_str_load_handle(undefined4 event_id,int payload)

{
  undefined4 dynamic_lang_en;
  
  ui_lang_set_dynamicy_str(payload + 0xf,1);
  dynamic_lang_en = sysparam_get_fun_en(2);
  ui_lang_load_dynamicy_str(dynamic_lang_en);
  g_game_ui_lang_loaded = 1;
  return;
}


