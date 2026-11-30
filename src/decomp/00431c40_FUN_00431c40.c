/* 00431c40 key_scan (was FUN_00431c40) */
undefined4 key_scan(int key_idx,undefined4 gpio_pin) __asm__("FUN_00431c40");
undefined4 key_scan(int key_idx,undefined4 gpio_pin)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  char debounce_cnt;
  bool is_pressed;
  int gpio_level;
  undefined4 key_event;
  char *p_state_entry;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  /* Debounce state machine per key (table stride 3): 0 idle, 1 pressed,
     2 held, 3/4 autorepeat. Returns a key event code. */
  gpio_level = gpio_read(gpio_pin);
  { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_gp",r); }
  is_pressed = gpio_level == 0;
  switch((&g_key_debounce_state_tab)[key_idx * 3]) {
  case 0:
    if (is_pressed) {
      (&g_key_debounce_state_tab)[key_idx * 3] = 1;
    }
    break;
  case 1:
    if (is_pressed) {
      (&g_key_debounce_state_tab)[key_idx * 3] = 2;
      (&g_key_debounce_cnt_tab)[key_idx * 3] = 0;
    }
    break;
  case 2:
    if (!is_pressed) {
      key_idx = key_idx * 3;
      (&g_key_debounce_state_tab)[key_idx] = 0;
      if ((&g_key_press_flag_tab)[key_idx] == '\0') {
        { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_r1",r); } return 1;
      }
      (&g_key_press_flag_tab)[key_idx] = 0;
      { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_r21",r); } return 0x21;
    }
    key_event = 0;
    if ((&g_key_debounce_cnt_tab)[key_idx * 3] == '\0') {
      (&g_key_press_flag_tab)[key_idx * 3] = 1;
      key_event = 0x10;
    }
    key_idx = key_idx * 3;
    p_state_entry = &g_key_debounce_state_tab + key_idx;
    debounce_cnt = (&g_key_debounce_cnt_tab)[key_idx];
    (&g_key_debounce_cnt_tab)[key_idx] = debounce_cnt + 1U;
    if ((byte)(debounce_cnt + 1U) < 0x50) {
      return key_event;
    }
    goto LAB_00431d80;
  case 3:
    key_idx = key_idx * 3;
    p_state_entry = &g_key_debounce_state_tab + key_idx;
    if (!is_pressed) {
LAB_00431da0:
      *p_state_entry = '\0';
      return 0x20;
    }
    debounce_cnt = (&g_key_debounce_cnt_tab)[key_idx];
    (&g_key_debounce_cnt_tab)[key_idx] = debounce_cnt + 1U;
    if ((byte)(debounce_cnt + 1U) < 0x28) {
      return 0;
    }
LAB_00431d80:
    *p_state_entry = *p_state_entry + '\x01';
LAB_00431dd0:
    p_state_entry[2] = '\0';
    return 2;
  case 4:
    key_idx = key_idx * 3;
    p_state_entry = &g_key_debounce_state_tab + key_idx;
    if (!is_pressed) goto LAB_00431da0;
    if ((byte)((&g_key_debounce_cnt_tab)[key_idx] + 1) < 0x14) {
      (&g_key_debounce_cnt_tab)[key_idx] = (&g_key_debounce_cnt_tab)[key_idx] + 1;
      return 0;
    }
    goto LAB_00431dd0;
  }
  { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_r0",r); } return 0;
}


