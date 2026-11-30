/* 004181b8 ui_page_cap_measure_info_cb (was FUN_004181b8) */
#define k_ui_event_refresh 1
void ui_page_cap_measure_info_cb(int page) __asm__("FUN_004181b8");
void ui_page_cap_measure_info_cb(int page) /* page: capacitance measurement info page */

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int tmp_i; /* compare/event result, reused as energy */
  undefined4 work_a; /* float scratch/charge-out */
  undefined4 work_b; /* float scratch/charge-in */
  undefined8 d_value; /* value promoted to double */
  undefined8 d_rated; /* rated value promoted to double */
  undefined1 *p_label; /* line label string */
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  key_timeout_reset();
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  tmp_i = __eqsf2(g_ui_cap_info_fresh,k_ui_cap_info_unit_f);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  if (tmp_i == 0) {
    g_ui_cap_info_fresh = 0;
    *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_refresh);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  work_b = g_ui_cap_voltage;
  if (tmp_i == 0) {
    { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_r1",r); } return;
  }
  work_a = __mulsf3(g_ui_cap_capacitance,k_common_round_half_f);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  work_a = __mulsf3(work_a,work_b);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  work_b = __mulsf3(work_a,work_b);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  work_b = __addsf3(work_b,k_common_round_half_f);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  tmp_i = __fixsfsi(work_b);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  oled_clear(0);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  if (99999 < tmp_i) {
    tmp_i = 99999;
  }
  buffer_TextPrintf(0,0x56,0,0,CAP_INFO_PAGE_ENERGY,tmp_i);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  p_label = CAP_INFO_PAGE_TIME;
  work_b = __addsf3(g_ui_cap_time_remaining,k_common_round_half_f);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  work_b = __fixunssfsi(work_b);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0,0,p_label,work_b,0x78);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  p_label = CAP_INFO_PAGE_CAP;
  d_value = __extendsfdf2(g_ui_cap_capacitance);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  d_rated = __extendsfdf2(g_ui_cap_capacitance_rated);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0xc,0,p_label,work_b,d_value,d_rated);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  p_label = CAP_INFO_PAGE_VOLTAGE;
  d_value = __extendsfdf2(g_ui_cap_voltage);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  d_rated = __extendsfdf2(g_ui_cap_voltage_rated);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0x18,0,p_label,work_b,d_value,d_rated);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  p_label = CAP_INFO_PAGE_CURRENT;
  d_value = __extendsfdf2(g_ui_cap_current);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  d_rated = __extendsfdf2(g_ui_cap_current_rated);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0x24,0,p_label,work_b,d_value,d_rated);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  p_label = CAP_INFO_PAGE_CHARGE;
  work_b = __fixunssfsi(g_ui_cap_charge_in);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  work_a = __fixunssfsi(g_ui_cap_charge_out);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0x30,0,p_label,work_b,work_a);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  oled_refresh();
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  UiPageCleanEvent(page,k_ui_event_refresh);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  return;
}


