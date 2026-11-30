/* 00415ba4 UiPageUnRegister */

/* WARNING: Type propagation algorithm not settling */

undefined4 UiPageUnRegister(char *page_name,char *child_name) /* page_name: page name, child_name: child to remove */

{
  byte child_count; /* child count before removal */
  char *scan_page; /* registration scan cursor */
  int cmp_rc; /* strcmp result */
  char *cur_page; /* page being scanned */
  int child_idx; /* child index walker */
  uint child_index; /* child index */
  uint child_total; /* child total */
  unsigned char __pad16[16]; unsigned char __frame[216];
#define page_stack (*( undefined4 (*)[52] )( __frame + 0 )) /* page stack work buffer */
  page_stack[0] = 0;
  cur_page = p_ui_page_root;
  scan_page = page_name;
  if (p_ui_page_root != (char *)0x0) {
    while (scan_page != (char *)0x0) {
      while( true ) {
        cmp_rc = strcmp(*(char **)cur_page,page_name);
        child_idx = 0;
        if (cmp_rc != 0) break;
        child_count = cur_page[5];
        child_total = (uint)child_count;
        for (child_index = 0; (int)child_index < (int)child_total; child_index = (int)((child_index + 1) * 0x1000000) >> 0x18) {
          cmp_rc = strcmp(*(char **)(cur_page + (child_index + 5) * 4),child_name);
          if (cmp_rc == 0) {
            for (; ((int)child_index < (int)child_total && ((int)(child_index + 2) < 0x20));
                child_index = (int)((child_index + 1) * 0x1000000) >> 0x18) {
              *(undefined4 *)(cur_page + (child_index + 5) * 4) = *(undefined4 *)(cur_page + (child_index + 6) * 4);
              *(undefined4 *)(cur_page + (child_index + 0x26) * 4) =
                   *(undefined4 *)(cur_page + (child_index + 0x27) * 4);
              *(undefined4 *)(cur_page + (child_index + 0x46) * 4) =
                   *(undefined4 *)(cur_page + (child_index + 0x47) * 4);
            }
            cur_page[5] = child_count - 1;
            return 0;
          }
        }
        if (child_index == child_total) {
          return 0;
        }
      }
      for (; child_idx <= (int)(uint)(byte)cur_page[5]; child_idx = (child_idx + 1) * 0x1000000 >> 0x18) {
        if (*(int_u *)(cur_page + (child_idx + 0x25) * 4) != 0) {
          ui_page_stack_push(page_stack);
        }
        if (*(int_u *)(cur_page + (child_idx + 0x45) * 4) != 0) {
          ui_page_stack_push(page_stack);
        }
      }
      cur_page = (char *)ui_page_stack_pop(page_stack);
      scan_page = cur_page;
    }
  }
  return 1;
}


