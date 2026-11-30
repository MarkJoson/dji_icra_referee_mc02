extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 004159fc UiPageRegister */

/* WARNING: Type propagation algorithm not settling */

undefined4 UiPageRegister(char *page,char *page_name,char *child_name,int long_press) /* page: page object, page_name: name, child_name: child name, long_press: table selector */

{
  bool has_children; /* more children remain */
  char *scan_page; /* registration scan cursor */
  int tmp_rc; /* strcmp result/table index */
  char *cur_page; /* page being scanned */
  uint child_idx; /* child index */
  uint child_count; /* child count */
  unsigned s_raslot, s_ra0;
  unsigned char __pad16[16]; unsigned char __frame[216];
#define page_stack (*( undefined4 (*)[52] )( __frame + 0 )) /* page stack work buffer */
  cur_page = p_ui_page_root;
  page_stack[0] = 0;
  { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv)); s_raslot = spv + 300; s_ra0 = *(volatile unsigned *)s_raslot; if (!rm_quiet) dbgv("up_ra0",s_ra0); if (!rm_quiet) dbgv("up_rasl",s_raslot); if (!rm_quiet) dbgv("up_sp",spv); }
  UiPageDeInit(page);
  if (cur_page == (char *)0x0) {
    *(char **)page = page_name;
    p_ui_page_root = page;
    p_ui_page_current = page;
  }
  else {
    scan_page = page_name;
    if (page != (char *)0x0) {
      while (scan_page != (char *)0x0) {
        if (*(volatile unsigned *)s_raslot != s_ra0) { if (!rm_quiet) dbgv("up_rachg",*(volatile unsigned *)s_raslot); if (!rm_quiet) dbgv("up_ra0",s_ra0); if (!rm_quiet) dbgv("up_pc",(unsigned)(uintptr_t)cur_page); }
        while( true ) {
          if (!rm_quiet) dbgv("pgreg_p4",(unsigned)cur_page); if (!rm_quiet) dbgv("pgreg_p1",(unsigned)page); if (!rm_quiet) dbgv("pgreg_p2",(unsigned)page_name);
          tmp_rc = strcmp(*(char **)cur_page,page_name);
          child_idx = 0;
          if (tmp_rc != 0) break;
          if (child_name == (char *)0x0) {
            if (long_press == 0) {
              *(char **)(cur_page + 0x94) = page;
              { if (*(volatile unsigned *)s_raslot != s_ra0) { if (!rm_quiet) dbgv("ret_rachg",*(volatile unsigned *)s_raslot); if (!rm_quiet) dbgv("ret_ra0",s_ra0); } }
          return 1;
            }
            *(char **)(cur_page + 0x114) = page;
            { if (*(volatile unsigned *)s_raslot != s_ra0) { if (!rm_quiet) dbgv("ret_rachg",*(volatile unsigned *)s_raslot); if (!rm_quiet) dbgv("ret_ra0",s_ra0); } }
          return 1;
          }
          child_count = (uint)(byte)cur_page[5];
          has_children = child_count != 0;
          while (has_children) {
            tmp_rc = strcmp(*(char **)(cur_page + (child_idx + 5) * 4),child_name);
            if (tmp_rc == 0) {
              if (long_press == 0) {
                tmp_rc = child_idx + 0x25;
              }
              else {
                tmp_rc = child_idx + 0x45;
              }
              *(char **)(cur_page + (tmp_rc + 1) * 4) = page;
              { if (*(volatile unsigned *)s_raslot != s_ra0) { if (!rm_quiet) dbgv("ret_rachg",*(volatile unsigned *)s_raslot); if (!rm_quiet) dbgv("ret_ra0",s_ra0); } }
          return 1;
            }
            child_idx = (int)((child_idx + 1) * 0x1000000) >> 0x18;
            has_children = (int)child_idx < (int)child_count;
          }
          if (child_idx == child_count) {
            return 0;
          }
        }
        for (; (int)child_idx <= (int)(uint)(byte)cur_page[5];
            child_idx = (int)((child_idx + 1) * 0x1000000) >> 0x18) {
          if (*(int_u *)(cur_page + (child_idx + 0x25) * 4) != 0) {
            ui_page_stack_push(page_stack,*(uint *)(cur_page + (child_idx + 0x25) * 4));
          }
          if (*(int_u *)(cur_page + (child_idx + 0x45) * 4) != 0) {
            ui_page_stack_push(page_stack,*(uint *)(cur_page + (child_idx + 0x45) * 4));
          }
        }
        cur_page = (char *)ui_page_stack_pop(page_stack);
        scan_page = cur_page;
      }
    }
  }
  { if (*(volatile unsigned *)s_raslot != s_ra0) { if (!rm_quiet) dbgv("ret_rachg",*(volatile unsigned *)s_raslot); if (!rm_quiet) dbgv("ret_ra0",s_ra0); } }
  return 1;
}


