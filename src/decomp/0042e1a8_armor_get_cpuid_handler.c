/* 0042e1a8 armor_get_cpuid_handler */
#define k_armor_cpuid_id_base 0x240
#define k_armor_cpuid_entry_size 0xe
#define k_armor_cpuid_len 0xc

void armor_get_cpuid_handler(undefined4 unused,int pkt)

{
  bool scan_more;
  uint cpuid_cnt;
  uint scan_idx;
  short_u *p_id_entry;
  short cpuid_id;
  
  cpuid_cnt = (uint)g_armor_cpuid_cnt;
  if (cpuid_cnt < 0xb) {
    cpuid_id = (*(byte *)(pkt + 9) & 0x1f) + k_armor_cpuid_id_base;
    scan_idx = 0;
    scan_more = cpuid_cnt != 0;
    p_id_entry = &g_armor_cpuid_id_tab;
    while (scan_more) {
      scan_idx = scan_idx + 1;
      if (*p_id_entry == cpuid_id) {
        return;
      }
      scan_more = scan_idx < cpuid_cnt;
      p_id_entry = p_id_entry + 7;
    }
    (&g_armor_cpuid_id_tab)[cpuid_cnt * 7] = cpuid_id;
    memcpy(&g_armor_cpuid_tab + cpuid_cnt * k_armor_cpuid_entry_size,(void *)(pkt + 0xf),k_armor_cpuid_len);
    armor_cpuid_format_scratch(&g_armor_cpuid_tab + (uint)g_armor_cpuid_cnt * k_armor_cpuid_entry_size);
    g_armor_cpuid_cnt = g_armor_cpuid_cnt + 1;
  }
  return;
}


