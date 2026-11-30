/* 00443d90 debug_log_init */

#define k_debug_flags_mask 0x1f /* low 5 bits of the severity byte carry flags */

undefined4
debug_log_init(undefined1 init_word,undefined1 source_id,undefined1 log_code,char severity,byte flags,
              undefined4 arg6,undefined4 arg7)

{
  g_debug_log_cfg_word_init = init_word;
  g_debug_log_cfg_severity = severity << 5 | flags & k_debug_flags_mask;
  g_debug_log_cfg_source = source_id;
  g_debug_log_cfg_arg6 = arg6;
  g_debug_log_cfg_code = log_code;
  g_debug_log_cfg_arg7 = arg7;
  return 0;
}


