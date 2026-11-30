/* 0041572c UiPageEnterPageLine */

undefined4 UiPageEnterPageLine(char *page_name,byte line_index,char enter_kind) /* page_name: target page, line_index: child index, enter_kind: 0 short/1 long */

{
  uint *p_flags; /* page dirty/event flags pointer */
  undefined4 *page; /* current page */
  int cmp_rc; /* strcmp result */
  undefined4 *scan_page; /* page being scanned */
  int child_idx; /* child index walker */
  code *enter_cb; /* enter callback by kind */
  unsigned char __pad16[16]; unsigned char __frame[220];
#define page_stack (*( undefined4 (*)[53] )( __frame + 0 )) /* page stack work buffer */
  cmp_rc = strcmp(page_name,"None");
  if (cmp_rc == 0) {
    scan_page = p_ui_page_current;
    if (p_ui_page_current != (undefined4 *)0x0) {
LAB_0041583c:
      page = p_ui_page_current;
      if (*(byte *)((int)scan_page + 5) + 1 < (uint)line_index) {
        return 0xfffffffe;
      }
      p_flags = p_ui_page_current + 2;
      *(byte *)(p_ui_page_current + 1) = line_index;
      page[2] = *p_flags | 1;
      if (enter_kind == '\x01') {
        enter_cb = (code *)page[0x67];
      }
      else {
        if (enter_kind != '\0') {
          return 0xffffffff;
        }
        enter_cb = (code *)page[0x66];
      }
      if (enter_cb == (code *)0x0) {
        return 0xfffffffd;
      }
      (*enter_cb)();
      return 0;
    }
  }
  else {
    UiPageResumeMain();
    page_stack[0] = 0;
    if (p_ui_page_root != (undefined4 *)0x0) {
      scan_page = p_ui_page_root;
      if (page_name == (char *)0x0) {
        return 0xffffffff;
      }
      while( true ) {
        cmp_rc = strcmp((char *)*scan_page,page_name);
        child_idx = 0;
        if (cmp_rc == 0) break;
        for (; child_idx <= (int)(uint)*(byte *)((int)scan_page + 5);
            child_idx = (child_idx + 1) * 0x1000000 >> 0x18) {
          if (scan_page[child_idx + 0x25] != 0) {
            ui_page_stack_push(page_stack);
          }
          if (scan_page[child_idx + 0x45] != 0) {
            ui_page_stack_push(page_stack);
          }
        }
        scan_page = (undefined4 *)ui_page_stack_pop(page_stack);
        if (scan_page == (undefined4 *)0x0) {
          return 0xffffffff;
        }
      }
      if (scan_page == (undefined4 *)0x0) {
        return 0xffffffff;
      }
      UiPageSetCurrent(scan_page);
      goto LAB_0041583c;
    }
  }
  return 0xffffffff;
}


