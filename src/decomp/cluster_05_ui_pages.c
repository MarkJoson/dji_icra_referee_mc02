/* Cluster: ui_pages
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00412d6c_FUN_00412d6c BYTES=530 SHA256=2fc2594e9c3275c216476891ba2edcd4eae23cd6e2c6d08c694348bbb24d9478 ===== */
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



/* ===== UNIT END 00412d6c_FUN_00412d6c ===== */
/* ===== UNIT BEGIN 00415120_FUN_00415120 BYTES=498 SHA256=bc635cf4dd3673ddf52347a7da92aa46b6d50dc54dd915524b8299bd5295c4ee ===== */
/* 00415120 ui_page_stack_push (was FUN_00415120) */
#define k_ui_page_stack_max_depth 0x30
undefined4 ui_page_stack_push(uint *stack,uint page) __asm__("FUN_00415120");
undefined4 ui_page_stack_push(uint *stack,uint page) /* stack: [0]=depth, [2..]=entries; page: entry to push */

{
  uint depth; /* current stack depth */
  
  if ((stack == (uint *)0x0) || (depth = *stack, k_ui_page_stack_max_depth < depth)) {
    return 0;
  }
  *stack = depth + 1;
  stack[depth + 2] = page;
  return 1;
}



/* ===== UNIT END 00415120_FUN_00415120 ===== */
/* ===== UNIT BEGIN 00415164_FUN_00415164 BYTES=403 SHA256=1cefdd1a254621f6515715d90b6fdfb076fb8c6ca63d4255476beba3944a2ab6 ===== */
/* 00415164 ui_page_stack_pop (was FUN_00415164) */
int ui_page_stack_pop(int_u *stack) __asm__("FUN_00415164");
int ui_page_stack_pop(int_u *stack) /* stack: [0]=depth, [2..]=entries */

{
  int depth; /* current stack depth (0 = empty) */
  
  if (stack == (int_u *)0x0) {
    return 0;
  }
  depth = *stack;
  if (depth == 0) {
    return 0;
  }
  *stack = depth + -1;
  return stack[depth + 1];
}



/* ===== UNIT END 00415164_FUN_00415164 ===== */
/* ===== UNIT BEGIN 004151a4_CommonLongPressEnter BYTES=611 SHA256=8a3732b22aa9143c92e0ccf7e1d132290f771923bdc8321b2c940cce78593df4 ===== */
/* 004151a4 CommonLongPressEnter */

void CommonLongPressEnter(int page) /* long press enter: target page = long-press-enter table[selected index] */

{
  int target_page; /* target_page: subpage opened by long ENTER */
  
  target_page = *(int_u *)(page + (*(byte *)(page + 4) + 0x24) * 4 + 4);
  if (target_page == 0) {
    *(uint *)(page + 8) = *(uint *)(page + 8) | 8;
    return;
  }
  p_ui_page_current = target_page;
  *(int_u *)(target_page + 0xc) = page;
  *(bool *)(target_page + 4) = *(char *)(target_page + 5) != '\0';
  *(uint *)(target_page + 8) = *(uint *)(target_page + 8) | 0x11;
  return;
}



/* ===== UNIT END 004151a4_CommonLongPressEnter ===== */
/* ===== UNIT BEGIN 00415204_CommonShortPressEnter BYTES=616 SHA256=8dc7c71d83a3200222a5391b778420e9d0d30b0e14043f1a127d4bd574173a51 ===== */
/* 00415204 CommonShortPressEnter */

void CommonShortPressEnter(int page) /* short press enter: target page = short-press-enter table[selected index] */

{
  int target_page; /* target_page: subpage opened by short ENTER */
  
  target_page = *(int_u *)(page + (*(byte *)(page + 4) + 0x44) * 4 + 4);
  if (target_page == 0) {
    *(uint *)(page + 8) = *(uint *)(page + 8) | 4;
    return;
  }
  p_ui_page_current = target_page;
  *(int_u *)(target_page + 0xc) = page;
  *(bool *)(target_page + 4) = *(char *)(target_page + 5) != '\0';
  *(uint *)(target_page + 8) = *(uint *)(target_page + 8) | 0x11;
  return;
}



/* ===== UNIT END 00415204_CommonShortPressEnter ===== */
/* ===== UNIT BEGIN 00415264_CommonLongPressEsc BYTES=277 SHA256=1b8bf4dbc09556015946cf77323481b05b14840587421fd419792dd0b30f549b ===== */
/* 00415264 CommonLongPressEsc */

void CommonLongPressEsc(int page) /* page object whose long ESC returns to root page */

{
  if (page != 0) {
    p_ui_page_current = p_ui_page_root;
    *(uint *)(p_ui_page_root + 8) = *(uint *)(p_ui_page_root + 8) | 0x11;
  }
  return;
}



/* ===== UNIT END 00415264_CommonLongPressEsc ===== */
/* ===== UNIT BEGIN 00415290_CommonShortPressEsc BYTES=343 SHA256=b82c6d746127462ecd6bc78bf4030c879b2cd79768fa79c1e78e32e753c19f25 ===== */
/* 00415290 CommonShortPressEsc */

void CommonShortPressEsc(int page) /* page object whose short ESC returns to parent page */

{
  if (page != 0) {
    if (*(int_u *)(page + 0xc) != 0) {
      p_ui_page_current = *(int_u *)(page + 0xc);
    }
    *(uint *)(p_ui_page_current + 8) = *(uint *)(p_ui_page_current + 8) | 0x11;
  }
  return;
}



/* ===== UNIT END 00415290_CommonShortPressEsc ===== */
/* ===== UNIT BEGIN 004152cc_CommonShortPressUp BYTES=391 SHA256=618244af7e1331590f7ec22b637b4a72d81c371c70b09988c3665beb05b8e5bf ===== */
/* 004152cc CommonShortPressUp */

void CommonShortPressUp(int page) /* page object; wraps selection up */

{
  char new_index; /* new_index: selection index after moving up */
  
  new_index = *(byte *)(page + 4) - 1;
  if (*(byte *)(page + 4) < 2) {
    new_index = *(char *)(page + 5);
  }
  *(char *)(page + 4) = new_index;
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}



/* ===== UNIT END 004152cc_CommonShortPressUp ===== */
/* ===== UNIT BEGIN 00415300_CommonLongPressUp BYTES=389 SHA256=0a618ddaf89eba314de7cbaab3d61600059e1cb2cb2d5f15b429e400cd09f2d1 ===== */
/* 00415300 CommonLongPressUp */

void CommonLongPressUp(int page) /* page object; wraps selection up */

{
  char new_index; /* new_index: selection index after moving up */
  
  new_index = *(byte *)(page + 4) - 1;
  if (*(byte *)(page + 4) < 2) {
    new_index = *(char *)(page + 5);
  }
  *(char *)(page + 4) = new_index;
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}



/* ===== UNIT END 00415300_CommonLongPressUp ===== */
/* ===== UNIT BEGIN 00415334_CommonShortPressDown BYTES=360 SHA256=01cd2ee2b974662f10ff20880b555ce9a51c4a0132ceea4a116f55740bad1110 ===== */
/* 00415334 CommonShortPressDown */

void CommonShortPressDown(int page) /* page object; moves selection down with wrap */

{
  if (*(byte *)(page + 4) < *(byte *)(page + 5)) {
    *(byte *)(page + 4) = *(byte *)(page + 4) + 1;
  }
  else {
    *(bool *)(page + 4) = *(byte *)(page + 5) != 0;
  }
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}



/* ===== UNIT END 00415334_CommonShortPressDown ===== */
/* ===== UNIT BEGIN 00415370_CommonLongPressDown BYTES=358 SHA256=a96483d9155b76917036f9ae3ac6be7455271c88e74783d7636e89d4397fd987 ===== */
/* 00415370 CommonLongPressDown */

void CommonLongPressDown(int page) /* page object; moves selection down with wrap */

{
  if (*(byte *)(page + 4) < *(byte *)(page + 5)) {
    *(byte *)(page + 4) = *(byte *)(page + 4) + 1;
  }
  else {
    *(bool *)(page + 4) = *(byte *)(page + 5) != 0;
  }
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}



/* ===== UNIT END 00415370_CommonLongPressDown ===== */
/* ===== UNIT BEGIN 004153ac_CommonDynamicShortPressEsc BYTES=242 SHA256=4edfcc95514f6c86c6f77956da1e0894948ca3cf2593d3a3180434b11e1ebb3d ===== */
/* 004153ac CommonDynamicShortPressEsc */

void CommonDynamicShortPressEsc(int page) /* heap-allocated dynamic page freed on short ESC */

{
  CommonShortPressEsc();
  heap_free(*(undefined4 *)(page + 0x14));
  heap_free(page);
  return;
}



/* ===== UNIT END 004153ac_CommonDynamicShortPressEsc ===== */
/* ===== UNIT BEGIN 004153e0_CommonDynamicLongPressEsc BYTES=238 SHA256=53457633c5883561e2f5ad7366ef16cf2dfe9c918200cf1d9051392a0946e73c ===== */
/* 004153e0 CommonDynamicLongPressEsc */

void CommonDynamicLongPressEsc(int page) /* heap-allocated dynamic page freed on long ESC */

{
  CommonLongPressEsc();
  heap_free(*(undefined4 *)(page + 0x14));
  heap_free(page);
  return;
}



/* ===== UNIT END 004153e0_CommonDynamicLongPressEsc ===== */
/* ===== UNIT BEGIN 00415414_CommonUiRefresh BYTES=1781 SHA256=fcbf35b3dd02fee19d0e4efffb5585d286b0e3089974cbd46bffc10a8e9727ae ===== */
/* 00415414 CommonUiRefresh */

void CommonUiRefresh(int page) /* page: page object to redraw */

{
  bool not_selected; /* true when the row is NOT the selected one */
  uint flags; /* dirty flags, reused as row index */
  uint selected; /* selected row index */
  undefined4 p_text; /* row text pointer */
  char y_char; /* y coordinate, bottom-up mode */
  int y_pos; /* y coordinate, top-down mode */
  int row_ptr; /* row text pointer walker */
  
  flags = *(uint *)(page + 8);
  if ((flags & 3) == 0) {
    return;
  }
  if ((flags & 1) != 0) {
    *(uint *)(page + 8) = flags & 0xfffffffe;
  }
  oled_clear(0);
  if (*(byte *)(page + 5) < *(byte *)(page + 4)) {
    *(byte *)(page + 4) = *(byte *)(page + 5);
  }
  flags = (uint)*(byte *)(page + 4);
  if (flags < 6) {
    y_pos = 0;
    row_ptr = page;
    for (flags = 0; ((flags & 0xff) < (uint)*(byte *)(page + 5) && (flags != 5));
        flags = flags + 1) {
      not_selected = flags != *(byte *)(page + 4) - 1;
      if (not_selected) {
        p_text = *(undefined4 *)(row_ptr + 0x14);
      }
      else {
        p_text = *(undefined4 *)(row_ptr + 0x14);
      }
      row_ptr = row_ptr + 4;
      buffer_TextPrintf(0,0,y_pos,!not_selected,p_text);
      y_pos = y_pos + 0xc;
    }
  }
  else {
    y_char = '0';
    while( true ) {
      flags = flags - 1 & 0xff;
      selected = (uint)*(byte *)(page + 4);
      if (5 < (int)(selected - flags)) break;
      not_selected = flags != selected - 1;
      if (not_selected) {
        p_text = *(undefined4 *)(page + (flags + 4) * 4 + 4);
      }
      else {
        p_text = *(undefined4 *)(page + (selected + 3) * 4 + 4);
      }
      buffer_TextPrintf(0,0,y_char,!not_selected,p_text);
      y_char = y_char + -0xc;
    }
  }
  oled_refresh();
  return;
}



/* ===== UNIT END 00415414_CommonUiRefresh ===== */
/* ===== UNIT BEGIN 004155e0_UiPageGetCurrent BYTES=229 SHA256=4d801d2d3fc57f54fbfb43a84e17e142f1a80c1beefd3aea2e0de66e3146b4a2 ===== */
extern void dbgv(const char*,unsigned);
/* 004155e0 UiPageGetCurrent */

undefined4 UiPageGetCurrent(void)

{
  if (getenv("RM_NOPAGE")) return (void *)0;
  dbgv("gcur",(unsigned)p_ui_page_current); return p_ui_page_current;
}



/* ===== UNIT END 004155e0_UiPageGetCurrent ===== */
/* ===== UNIT BEGIN 004155f0_UiListAllPage BYTES=880 SHA256=ad4dcbfc73576c618cc8ec4c271c14eecf5da5b26c9f0ec2668bf5527e33ded5 ===== */
/* 004155f0 UiListAllPage */

void UiListAllPage(void) /* dumps all registered pages and their children */

{
  undefined4 *param2;
  int child_idx; /* child index walker */
  unsigned char __pad16[16]; unsigned char __frame[220];
#define page_stack (*( undefined4 (*)[53] )( __frame + 0 )) /* depth+entries page stack buffer */
  page_stack[0] = 0;
  param2 = p_ui_page_root;
  while (param2 != (undefined4 *)0x0) {
    printf("NAME:%s ADDR:%x\r\n",(char *)*param2,(uint)param2);
    for (child_idx = 0; child_idx <= (int)(uint)*(byte *)((int)param2 + 5);
        child_idx = (child_idx + 1) * 0x1000000 >> 0x18) {
      if (param2[child_idx + 0x25] != 0) {
        ui_page_stack_push(page_stack);
      }
      if (param2[child_idx + 0x45] != 0) {
        ui_page_stack_push(page_stack);
      }
    }
    param2 = (undefined4 *)ui_page_stack_pop(page_stack);
  }
  return;
}



/* ===== UNIT END 004155f0_UiListAllPage ===== */
/* ===== UNIT BEGIN 004156b8_UiPageSetCurrent BYTES=370 SHA256=4219876da7a6538bafdda7963ca93a0bd889026bf2108293aa42db7f9d0d37b9 ===== */
/* 004156b8 UiPageSetCurrent */

void UiPageSetCurrent(int page) /* page: page to make current */

{
  int new_current; /* page becoming current */
  
  new_current = page;
  *(int_u *)(page + 0xc) = p_ui_page_current;
  p_ui_page_current = new_current;
  *(bool *)(page + 4) = *(char *)(page + 5) != '\0';
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}



/* ===== UNIT END 004156b8_UiPageSetCurrent ===== */
/* ===== UNIT BEGIN 004156e8_UiPageCheckIsFirst BYTES=118 SHA256=302b841a1d7471363e8cfac7f35a50528611dc7417ef33edff87d59898ebbe71 ===== */
/* 004156e8 UiPageCheckIsFirst */

bool UiPageCheckIsFirst(void)

{
  return p_ui_page_current == p_ui_page_root;
}



/* ===== UNIT END 004156e8_UiPageCheckIsFirst ===== */
/* ===== UNIT BEGIN 00415708_UiPageResumeMain BYTES=185 SHA256=d706dc23e6a888a95e9b69e28471fd2ee5ba7f81c14c7d35b12002bbdbd6f1c0 ===== */
/* 00415708 UiPageResumeMain */

void UiPageResumeMain(void)

{
  p_ui_page_current = p_ui_page_root;
  *(uint *)(p_ui_page_root + 8) = *(uint *)(p_ui_page_root + 8) | 1;
  return;
}



/* ===== UNIT END 00415708_UiPageResumeMain ===== */
/* ===== UNIT BEGIN 0041572c_UiPageEnterPageLine BYTES=2387 SHA256=97c96c890225b19175d9c6e0fce674770635093a308f75e6d4fad604c77545ee ===== */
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



/* ===== UNIT END 0041572c_UiPageEnterPageLine ===== */
/* ===== UNIT BEGIN 004158d8_UiPageSetEvent BYTES=200 SHA256=4d259989d42925e2f9f0ca6e124c432026a85d8c2508d0655d9943f0ffb68705 ===== */
/* 004158d8 UiPageSetEvent */

void UiPageSetEvent(int page,uint event_mask) /* page: page object, event_mask: event bits */

{
  *(uint *)(page + 8) = *(uint *)(page + 8) | event_mask;
  return;
}



/* ===== UNIT END 004158d8_UiPageSetEvent ===== */
/* ===== UNIT BEGIN 004158ec_UiPageGetEvent BYTES=182 SHA256=0d611aed761e5bbba619036eb64315cd4a08d796a5e12cd089e2e5308d6e21da ===== */
/* 004158ec UiPageGetEvent */

bool UiPageGetEvent(int page,uint event_mask) /* page: page object, event_mask: event bits */

{
  return (event_mask & *(uint *)(page + 8)) != 0;
}



/* ===== UNIT END 004158ec_UiPageGetEvent ===== */
/* ===== UNIT BEGIN 00415900_UiPageCleanEvent BYTES=205 SHA256=b4e3475e3588a5f756476db32c3ee015681f903787698e8dcbb1923d574539ee ===== */
/* 00415900 UiPageCleanEvent */

void UiPageCleanEvent(int page,uint event_mask) /* page: page object, event_mask: event bits */

{
  *(uint *)(page + 8) = *(uint *)(page + 8) & ~event_mask;
  return;
}



/* ===== UNIT END 00415900_UiPageCleanEvent ===== */
/* ===== UNIT BEGIN 00415914_UiPageDeInit BYTES=1057 SHA256=f48caabf13f0923bb22d4b71f446958630024f64c39ba4f5a10f8592b9da04a6 ===== */
/* 00415914 UiPageDeInit */

void UiPageDeInit(int page) /* page: page object to fill with default callbacks */

{
  if (page != 0) {
    if (*(int_u *)(page + 0x194) == 0) {
      *(code **)(page + 0x194) = CommonUiRefresh;
    }
    if (*(int_u *)(page + 0x19c) == 0) {
      *(code **)(page + 0x19c) = CommonShortPressEnter;
    }
    if (*(int_u *)(page + 0x1a4) == 0) {
      *(code **)(page + 0x1a4) = CommonShortPressEsc;
    }
    if (*(int_u *)(page + 0x1ac) == 0) {
      *(code **)(page + 0x1ac) = CommonShortPressUp;
    }
    if (*(int_u *)(page + 0x1b4) == 0) {
      *(code **)(page + 0x1b4) = CommonShortPressDown;
    }
    if (*(int_u *)(page + 0x198) == 0) {
      *(code **)(page + 0x198) = CommonLongPressEnter;
    }
    if (*(int_u *)(page + 0x1a0) == 0) {
      *(code **)(page + 0x1a0) = CommonLongPressEsc;
    }
    if (*(int_u *)(page + 0x1a8) == 0) {
      *(code **)(page + 0x1a8) = CommonLongPressUp;
    }
    if (*(int_u *)(page + 0x1b0) == 0) {
      *(code **)(page + 0x1b0) = CommonLongPressDown;
    }
  }
  return;
}



/* ===== UNIT END 00415914_UiPageDeInit ===== */
/* ===== UNIT BEGIN 004159fc_UiPageRegister BYTES=4081 SHA256=4dcced82412896bf7d51a5bb7df29ba3c4d333d1dfb4b0f9e55e7d44242931ac ===== */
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



/* ===== UNIT END 004159fc_UiPageRegister ===== */
/* ===== UNIT BEGIN 00415ba4_UiPageUnRegister BYTES=2471 SHA256=7335832971c174961e4711522e906b1c44eaf00a9e0e3f91a569d00038062dc9 ===== */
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



/* ===== UNIT END 00415ba4_UiPageUnRegister ===== */
/* ===== UNIT BEGIN 00415d3c_CommonUiRefreshCheckBox BYTES=2610 SHA256=b5f95fe7b6d9019d1bd958672fdd21c4297bedf019ac2af1fdfef59822400c10 ===== */
/* 00415d3c CommonUiRefreshCheckBox */

void CommonUiRefreshCheckBox(int page,uint checked_mask) /* page: page object, checked_mask: checked item bits */

{
  uint flags; /* dirty flags, reused as item index */
  uint sel_index; /* selected index, reused as item bit */
  undefined *p_pic; /* checkbox picture */
  undefined4 highlight; /* selected-row highlight */
  char y_scroll; /* scrolling y origin */
  int y_pos; /* y coordinate */
  uint prev_idx; /* previous item index */
  int row_ptr; /* row data pointer walker */
  
  flags = *(uint *)(page + 8);
  if ((flags & 3) == 0) {
    return;
  }
  if ((flags & 1) != 0) {
    *(uint *)(page + 8) = flags & 0xfffffffe;
  }
  oled_clear(0);
  if (*(byte *)(page + 5) < *(byte *)(page + 4)) {
    *(byte *)(page + 4) = *(byte *)(page + 5);
  }
  flags = (uint)*(byte *)(page + 4);
  if (flags < 6) {
    y_pos = 0;
    row_ptr = page;
    for (flags = 0; ((flags & 0xff) < (uint)*(byte *)(page + 5) && (flags != 5));
        flags = flags + 1) {
      if (flags == *(byte *)(page + 4) - 1) {
        buffer_TextPrintf(0,0x10,y_pos,1,*(undefined4 *)(row_ptr + 0x14));
        p_pic = &k_ui_checkbox_pic_on;
        if ((1 << (flags & 0x1f) & checked_mask) == 0) {
          p_pic = &k_ui_checkbox_pic_off;
        }
        highlight = 1;
      }
      else {
        buffer_TextPrintf(0,0x10,y_pos,0,*(undefined4 *)(row_ptr + 0x14));
        p_pic = &k_ui_checkbox_pic_on;
        if ((1 << (flags & 0x1f) & checked_mask) == 0) {
          p_pic = &k_ui_checkbox_pic_off;
        }
        highlight = 0;
      }
      row_ptr = row_ptr + 4;
      oled_show_picture(0,y_pos,p_pic,highlight);
      y_pos = y_pos + 0xc;
    }
  }
  else {
    y_scroll = '0';
    while( true ) {
      prev_idx = flags - 1;
      flags = prev_idx & 0xff;
      sel_index = (uint)*(byte *)(page + 4);
      if (5 < (int)(sel_index - flags)) break;
      if (flags == sel_index - 1) {
        buffer_TextPrintf(0,0x10,y_scroll,1,*(undefined4 *)(page + (sel_index + 3) * 4 + 4));
        p_pic = &k_ui_checkbox_pic_on;
        if ((1 << (prev_idx & 0x1f) & checked_mask) == 0) {
          p_pic = &k_ui_checkbox_pic_off;
        }
        highlight = 1;
      }
      else {
        buffer_TextPrintf(0,0x10,y_scroll,0,*(undefined4 *)(page + (flags + 4) * 4 + 4));
        p_pic = &k_ui_checkbox_pic_on;
        if ((1 << (prev_idx & 0x1f) & checked_mask) == 0) {
          p_pic = &k_ui_checkbox_pic_off;
        }
        highlight = 0;
      }
      oled_show_picture(0,y_scroll,p_pic,highlight);
      y_scroll = y_scroll + -0xc;
    }
  }
  oled_refresh();
  return;
}



/* ===== UNIT END 00415d3c_CommonUiRefreshCheckBox ===== */
/* ===== UNIT BEGIN 00415fec_CommonUiRefreshCheckBoxEx BYTES=3135 SHA256=dc9c8e60449731a2e7f3ec9a96acfee970b9889e8cc1a52655303c1fd5d4dbec ===== */
/* 00415fec CommonUiRefreshCheckBoxEx */

void CommonUiRefreshCheckBoxEx(int page,uint checked_mask,uint visible_mask) /* page: page object, checked_mask: checked bits, visible_mask: visible bits */

{
  uint flags; /* dirty flags, reused as item index */
  uint sel_index; /* selected index, reused as item bit */
  undefined *p_pic; /* checkbox picture */
  undefined4 highlight; /* selected-row highlight */
  int y_pos; /* y coordinate */
  char y_scroll; /* scrolling y origin */
  uint prev_idx; /* previous item index */
  int row_ptr; /* row data pointer walker */
  
  flags = *(uint *)(page + 8);
  if ((flags & 3) == 0) {
    return;
  }
  if ((flags & 1) != 0) {
    *(uint *)(page + 8) = flags & 0xfffffffe;
  }
  oled_clear(0);
  if (*(byte *)(page + 5) < *(byte *)(page + 4)) {
    *(byte *)(page + 4) = *(byte *)(page + 5);
  }
  flags = (uint)*(byte *)(page + 4);
  if (flags < 6) {
    y_pos = 0;
    row_ptr = page;
    for (flags = 0; ((flags & 0xff) < (uint)*(byte *)(page + 5) && (flags != 5));
        flags = flags + 1) {
      if (flags == *(byte *)(page + 4) - 1) {
        buffer_TextPrintf(0,0,y_pos,1,*(undefined4 *)(row_ptr + 0x14));
        sel_index = 1 << (flags & 0x1f);
        if ((sel_index & visible_mask) != 0) {
          p_pic = &k_ui_checkbox_pic_on;
          if ((sel_index & checked_mask) == 0) {
            p_pic = &k_ui_checkbox_pic_off;
          }
          highlight = 1;
LAB_0041629c:
          oled_show_picture(0x70,y_pos,p_pic,highlight);
        }
      }
      else {
        buffer_TextPrintf(0,0,y_pos,0,*(undefined4 *)(row_ptr + 0x14));
        sel_index = 1 << (flags & 0x1f);
        if ((sel_index & visible_mask) != 0) {
          p_pic = &k_ui_checkbox_pic_on;
          if ((sel_index & checked_mask) == 0) {
            p_pic = &k_ui_checkbox_pic_off;
          }
          highlight = 0;
          goto LAB_0041629c;
        }
      }
      y_pos = y_pos + 0xc;
      row_ptr = row_ptr + 4;
    }
  }
  else {
    y_scroll = '0';
    while( true ) {
      prev_idx = flags - 1;
      flags = prev_idx & 0xff;
      sel_index = (uint)*(byte *)(page + 4);
      if (5 < (int)(sel_index - flags)) break;
      if (flags == sel_index - 1) {
        buffer_TextPrintf(0,0,y_scroll,1,*(undefined4 *)(page + (sel_index + 3) * 4 + 4));
        sel_index = 1 << (prev_idx & 0x1f);
        if ((sel_index & visible_mask) != 0) {
          p_pic = &k_ui_checkbox_pic_on;
          if ((sel_index & checked_mask) == 0) {
            p_pic = &k_ui_checkbox_pic_off;
          }
          highlight = 1;
LAB_00416180:
          oled_show_picture(0x70,y_scroll,p_pic,highlight);
        }
      }
      else {
        buffer_TextPrintf(0,0,y_scroll,0,*(undefined4 *)(page + (flags + 4) * 4 + 4));
        sel_index = 1 << (prev_idx & 0x1f);
        if ((sel_index & visible_mask) != 0) {
          p_pic = &k_ui_checkbox_pic_on;
          if ((sel_index & checked_mask) == 0) {
            p_pic = &k_ui_checkbox_pic_off;
          }
          highlight = 0;
          goto LAB_00416180;
        }
      }
      y_scroll = y_scroll + -0xc;
    }
  }
  oled_refresh();
  return;
}



/* ===== UNIT END 00415fec_CommonUiRefreshCheckBoxEx ===== */
/* ===== UNIT BEGIN 004162dc_UiPageDynamicInit BYTES=1223 SHA256=cfe91b192348fabde1276f2d1c9131889ff8519f6d75ec9cb8e8123ce2e052f5 ===== */
/* 004162dc UiPageDynamicInit */

#define k_ui_page_struct_size 0x1b8
#define k_ui_page_item_stride 0x16
void UiPageDynamicInit(undefined4 *out_page,uint item_count,undefined4 page_arg) /* out_page: allocated page, item_count: item count, page_arg: page argument */

{
  void *__s;
  int item_data; /* item record block */
  int item_idx; /* item index */
  
  *out_page = 0;
  __s = (void *)heap_malloc(k_ui_page_struct_size);
  if (__s != (void *)0x0) {
    item_data = heap_malloc((item_count & 0xff) * k_ui_page_item_stride);
    if (item_data == 0) {
      heap_free();
      return;
    }
    memset(__s,0,k_ui_page_struct_size);
    UiPageDeInit(__s);
    *(code **)((int)__s + 0x1a4) = CommonDynamicShortPressEsc;
    *(code **)((int)__s + 0x1a0) = CommonDynamicLongPressEsc;
    for (item_idx = 0; item_idx < (int)(item_count & 0xff); item_idx = item_idx + 1) {
      *(int_u *)((int)__s + item_idx * 4 + 0x14) = item_data;
      item_data = item_data + k_ui_page_item_stride;
    }
    *(undefined4 *)((int)__s + 0x10) = page_arg;
    *(void **)((int)__s + 0xc) = p_ui_page_current;
    p_ui_page_current = __s;
    *(uint *)((int)__s + 8) = *(uint *)((int)__s + 8) | 0x11;
    *out_page = __s;
  }
  return;
}



/* ===== UNIT END 004162dc_UiPageDynamicInit ===== */
/* ===== UNIT BEGIN 004164d8_FUN_004164d8 BYTES=1332 SHA256=fa56269a8f9e5110e5e589ec396c874a05e95eeb59d117d156df1fcc78998206 ===== */
/* 004164d8 ui_tips_pause (was FUN_004164d8) */
#define k_ui_tips_poll_ms 10
undefined4 ui_tips_pause(uint timeout_ms,int wait_key) __asm__("FUN_004164d8");
undefined4 ui_tips_pause(uint timeout_ms,int wait_key) /* timeout_ms: wait limit, wait_key: wait for key when nonzero */

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  bool still_waiting; /* wait loop still active */
  uint key_val; /* last raw key value */
  uint elapsed_ms; /* elapsed wait in ms */
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (wait_key == 0) {
    sleepms();
  }
  else {
    elapsed_ms = 0;
    still_waiting = timeout_ms != 0;
    do {
      if (!still_waiting) {
        { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fd_r0",r); dbgv("fd_e0",exp_ra);} } return 0;
      }
      sleepms(k_ui_tips_poll_ms); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fd_sl",r); }
      elapsed_ms = elapsed_ms + k_ui_tips_poll_ms;
      key_val = key_read(); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fd_kr",r); }
      still_waiting = elapsed_ms < timeout_ms;
    } while ((key_val & 0x3030303) == 0);
  }
  { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fd_ret",r); dbgv("fd_exp",exp_ra);} } return 0;
}



/* ===== UNIT END 004164d8_FUN_004164d8 ===== */
/* ===== UNIT BEGIN 00416554_FUN_00416554 BYTES=663 SHA256=b3d9232099486ec9627a5f05376417a26b10d1e6f99e3774886722d89e180a32 ===== */
/* 00416554 ui_page_developer_option_cb (was FUN_00416554) */
#define k_ui_event_short_enter 4
#define k_ui_event_refresh_req 0x10
void ui_page_developer_option_cb(undefined4 page) __asm__("FUN_00416554");
void ui_page_developer_option_cb(undefined4 page) /* page: page object */

{
  int event_pending; /* pending event flag */
  
  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  CommonUiRefresh(page);
  return;
}



/* ===== UNIT END 00416554_FUN_00416554 ===== */
/* ===== UNIT BEGIN 004165dc_FUN_004165dc BYTES=1220 SHA256=c9e673db53b8cc6171d43e63cad2c6ae17320784ddc05a1999ec2725c8cb4967 ===== */
/* 004165dc ui_page_wifi_info_cb (was FUN_004165dc) */
void ui_page_wifi_info_cb(int page) __asm__("FUN_004165dc");
void ui_page_wifi_info_cb(int page) /* page: page object with ssid/signal/rssi/rate lines */

{
  int tmp_int; /* reused int scratch */
  char *line_buf; /* text line buffer */
  undefined4 rssi_f; /* rssi as float */
  char *param0;
  double rssi_value; /* rssi as double */
  
  tmp_int = WIFI_GetCurConnSsidType();
  if ((tmp_int == 0) || (tmp_int = WIFI_GetCurConnSsidType(), tmp_int == 5)) {
    param0 = *(char **)(page + 0x14);
    line_buf = (char *)WIFI_GetCurSsid();
    sprintf(param0,"SSID:%s",line_buf);
  }
  else {
    strcpy(*(char **)(page + 0x14),"SSID:********");
  }
  line_buf = *(char **)(page + 0x18);
  tmp_int = WIFI_GetCurSignal();
  sprintf(line_buf,"Signal:%2d dBm",tmp_int);
  line_buf = *(char **)(page + 0x1c);
  rssi_f = WIFI_GetCurRssi();
  rssi_f = __floatunsisf(rssi_f);
  rssi_f = __divsf3(rssi_f,k_wifi_rssi_scale);
  __extendsfdf2(rssi_f);
  sprintf(line_buf,"Rssi:%3.2f",rssi_value);
  line_buf = *(char **)(page + 0x20);
  tmp_int = WIFI_GetCurRate();
  sprintf(line_buf,"Rate:%3d MBit/s",tmp_int);
  UiPageSetEvent(page,2);
  CommonUiRefresh(page);
  return;
}



/* ===== UNIT END 004165dc_FUN_004165dc ===== */
/* ===== UNIT BEGIN 004166f4_FUN_004166f4 BYTES=2829 SHA256=e36766079aa8d4b0c6a0bed62ba225191e2b5dbc5cca010b7679d9a85e4f6620 ===== */
/* 004166f4 ui_page_inquire_ext_mon_cb (was FUN_004166f4) */
#define k_ui_event_short_enter 4
#define k_ui_event_refresh_req 0x10
#define k_ui_ext_mon_entry_stride 0x15
void ui_page_inquire_ext_mon_cb(int page) __asm__("FUN_004166f4");
void ui_page_inquire_ext_mon_cb(int page) /* page: page object listing extended module info */

{
  int tmp_i; /* event flag/entry index */
  undefined1 *display_mode; /* display mode pointer */
  uint sn_value; /* module serial number word */
  char *param6;
  char *param0;
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  
  tmp_i = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (tmp_i != 0) {
    memset(&g_ui_ext_mon_info_table,0,0xa8);
    memset(&g_ui_ext_mon_info_text,0,0xc0);
    protocol_sendcfg_receiver(cfg_buf,0xff,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,1,0,0,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,0x39a0,0,0);
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i != 0) {
    if (*(char *)(page + 4) == '\x01') {
      display_mode = LINE_NAME_SET_DISPLAY_VERSION;
      if (*(undefined1 **)(page + 0x14) == LINE_NAME_SET_DISPLAY_VERSION) {
        display_mode = LINE_NAME_SET_DISPLAY_NAME;
      }
      *(undefined1 **)(page + 0x14) = display_mode;
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
    UiPageSetEvent(page,k_ui_event_refresh_req);
  }
  if (g_ui_ext_mon_info_dirty != '\0') {
    g_ui_ext_mon_info_dirty = '\0';
    *(undefined1 *)(page + 5) = 1;
    param0 = &g_ui_ext_mon_info_text;
    param6 = (char *)0x48b1c5;
    tmp_i = 0;
    do {
      if (param6[-5] != '\0') {
        if (*(undefined1 **)(page + 0x14) == LINE_NAME_SET_DISPLAY_VERSION) {
          snprintf(param0,0x18,"%02X-%X-%X:%s",(uint)(byte)param6[0xe],
                   (uint)((byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] >> 5),
                   (byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] & 0x1f,param6);
        }
        else {
          sn_value = *(uint *)((int)&g_ui_ext_mon_entry_sn + tmp_i * k_ui_ext_mon_entry_stride);
          snprintf(param0,0x18,"%02X-%X-%X:V%d:%d:%d:%d",(uint)(byte)param6[0xe],
                   (uint)((byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] >> 5),
                   (byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] & 0x1f,sn_value & 0xff,(sn_value & 0xff00) >> 8,
                   (sn_value >> 8 & 0xff00) >> 8,sn_value >> 0x18);
        }
        *(char *)(page + 5) = *(char *)(page + 5) + '\x01';
      }
      tmp_i = tmp_i + 1;
      param0 = param0 + 0x18;
      param6 = param6 + k_ui_ext_mon_entry_stride;
    } while (tmp_i != 8);
    UiPageSetEvent(page,1);
  }
  CommonUiRefresh(page);
  return;
}



/* ===== UNIT END 004166f4_FUN_004166f4 ===== */
/* ===== UNIT BEGIN 00416998_FUN_00416998 BYTES=1591 SHA256=38543544ad7bf7197498875b71dc4ff8933f7e54444f031496d451f48426d91b ===== */
/* 00416998 ui_page_cap_measure_cb (was FUN_00416998) */
#define k_ui_event_short_enter 4
#define k_cap_measure_payload_word0 0x78000000
#define k_cap_measure_payload_word1 0xc8000000
void ui_page_cap_measure_cb(int page) __asm__("FUN_00416998");
void ui_page_cap_measure_cb(int page) /* page: capacitance measure page */

{
  int event_pending; /* pending event flag */
  undefined4 cmd_id; /* protocol command id */
  undefined4 *p_payload; /* payload pointer */
  undefined4 payload_len; /* payload length */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[20];
#define payload_word0 (*( undefined4 * )( __frame + 0 )) /* first payload word */
#define payload_word1 (*( undefined4 * )( __frame + 4 )) /* second payload word */

  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) goto LAB_00416a48;
  if (*(char *)(page + 4) == '\x01') {
    payload_word0 = k_cap_measure_payload_word0;
    payload_word1 = k_cap_measure_payload_word1;
    protocol_sendcfg_receiver(cfg_buf,0x10,0,0);
    cmd_id = 0x1a03;
    p_payload = &payload_word0;
    payload_len = 8;
LAB_00416a28:
    protocol_send_v0(cfg_buf,cmd_id,p_payload,payload_len);
    UiPageSetCurrent(&p_ui_page_cap_measure_info);
  }
  else if (*(char *)(page + 4) == '\x02') {
    protocol_sendcfg_receiver(cfg_buf,0x10,0,0);
    cmd_id = 0x1a05;
    p_payload = (undefined4 *)0x0;
    payload_len = 0;
    goto LAB_00416a28;
  }
  UiPageCleanEvent(page,k_ui_event_short_enter);
LAB_00416a48:
  CommonUiRefresh(page);
  return;
}



/* ===== UNIT END 00416998_FUN_00416998 ===== */
/* ===== UNIT BEGIN 00416a60_FUN_00416a60 BYTES=861 SHA256=e198f632e6e16a6109842ff83b80534d62b12a4c41e7087f4112fa7dfd18c864 ===== */
/* 00416a60 ui_page_realtime_data_down_cb (was FUN_00416a60) */
#define k_ui_event_refresh 1
void ui_page_realtime_data_down_cb(int page) __asm__("FUN_00416a60");
void ui_page_realtime_data_down_cb(int page) /* page: realtime data page */

{
  int ext_speed_mon_en; /* extended speed monitor enabled */
  byte new_index; /* line index after moving down */
  
  new_index = *(char *)(page + 4) + 1;
  *(byte *)(page + 4) = new_index;
  ext_speed_mon_en = get_ext_speed_mon_en();
  if ((int)(4 - (uint)(ext_speed_mon_en == 0)) < (int)(uint)new_index) {
    *(undefined1 *)(page + 4) = 1;
  }
  if (*(char *)(page + 4) == '\x03') {
    g_ui_buff_info_text = 0;
    g_ui_buff_info_dirty = 0;
    g_ui_uwb_info_dirty = 0;
    g_ui_angle_info_dirty = 0;
    scroll_text_clear(&g_ui_buff_info_scroll_text);
  }
  UiPageSetEvent(page,k_ui_event_refresh);
  return;
}



/* ===== UNIT END 00416a60_FUN_00416a60 ===== */
/* ===== UNIT BEGIN 00416afc_FUN_00416afc BYTES=835 SHA256=e69d30e5f9ddaf5cc9bb8d5ab366194586395c98b4eb287d559ee611e647e907 ===== */
/* 00416afc ui_page_realtime_data_up_cb (was FUN_00416afc) */
#define k_ui_event_refresh 1
void ui_page_realtime_data_up_cb(int page) __asm__("FUN_00416afc");
void ui_page_realtime_data_up_cb(int page) /* page: realtime data page */

{
  char new_index; /* line index after moving up */
  int ext_speed_mon_en; /* extended speed monitor enabled */
  
  new_index = *(char *)(page + 4) + -1;
  *(char *)(page + 4) = new_index;
  if (new_index == '\0') {
    ext_speed_mon_en = get_ext_speed_mon_en();
    *(char *)(page + 4) = '\x04' - (ext_speed_mon_en == 0);
  }
  if (*(char *)(page + 4) == '\x03') {
    g_ui_buff_info_text = 0;
    g_ui_buff_info_dirty = 0;
    g_ui_uwb_info_dirty = 0;
    g_ui_angle_info_dirty = 0;
    scroll_text_clear(&g_ui_buff_info_scroll_text);
  }
  UiPageSetEvent(page,k_ui_event_refresh);
  return;
}



/* ===== UNIT END 00416afc_FUN_00416afc ===== */
/* ===== UNIT BEGIN 00417efc_FUN_00417efc BYTES=898 SHA256=01db363889097e2b75057e48db2e5658b0762f06361945d9415f21b69f4ce6f4 ===== */
/* 00417efc ui_page_wifi_setup_game_cb (was FUN_00417efc) */
#define k_ui_event_short_enter 4
void ui_page_wifi_setup_game_cb(int page) __asm__("FUN_00417efc");
void ui_page_wifi_setup_game_cb(int page) /* page: wifi setup game page */

{
  int event_pending; /* pending event flag */
  undefined4 *dyn_page [3]; /* out dynamic page pointer array */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    if (*(char *)(page + 4) == '\x01') {
      UiPageDynamicInit(dyn_page,4,0);
      if (dyn_page[0] == (undefined4 *)0x0) {
        return;
      }
      dyn_page[0][0x65] = ui_page_wifi_info_cb;
      *dyn_page[0] = LINE_NAME_WIFI_INFO;
      *(undefined1 *)(dyn_page[0] + 1) = 1;
      *(undefined1 *)((int)dyn_page[0] + 5) = 4;
      CommonUiRefresh();
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  return;
}



/* ===== UNIT END 00417efc_FUN_00417efc ===== */
/* ===== UNIT BEGIN 00417fa0_FUN_00417fa0 BYTES=3133 SHA256=1323197404c2095ad86a0b69535fdabd244d782c3924818957e36b73841ecc70 ===== */
/* 00417fa0 ui_page_rfid_write_cb (was FUN_00417fa0) */
#define k_ui_event_short_enter 4
#define k_rfid_write_cmd 0x1605
#define k_rfid_write_done_cmd 0x1606
void ui_page_rfid_write_cb(undefined4 *page) __asm__("FUN_00417fa0");
void ui_page_rfid_write_cb(undefined4 *page) /* page: rfid write page */

{
  int tmp_rc; /* event flag/strncmp result */
  char *page_name; /* page name string */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[5653];
#define payload_mode (*( undefined1 * )( __frame + 0 )) /* payload mode byte */
#define payload_color (*( undefined1 * )( __frame + 1 )) /* payload color byte */
#define payload_field_hi (*( char * )( __frame + 2 )) /* payload high field byte */
#define payload_field_lo (*( char * )( __frame + 3 )) /* payload low field byte */

  CommonUiRefresh();
  tmp_rc = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_rc == 0) {
    return;
  }
  page_name = (char *)*page;
  tmp_rc = strncmp(page_name,"RFIDWriteRedSetupPage",0x16);
  if (tmp_rc != 0) {
    tmp_rc = strncmp(page_name,"RFIDWriteBlueSetupPage",0x17);
    payload_color = 2;
    if (tmp_rc == 0) goto LAB_00418010;
    tmp_rc = strncmp(page_name,"RFIDWriteICRASetupPage",0x17);
    if (tmp_rc == 0) {
      payload_field_lo = *(char *)(page + 1);
      payload_color = 0;
      payload_field_hi = payload_field_lo + '\x0f';
      payload_mode = 1;
      goto LAB_00418120;
    }
    payload_field_lo = '\0';
    payload_field_hi = '\0';
    payload_color = 0;
    goto LAB_0041811c;
  }
  payload_color = 1;
LAB_00418010:
  switch(*(char *)(page + 1) + -1) {
  case '\0':
    payload_field_lo = '\0';
    goto LAB_00418108;
  case '\x01':
    payload_field_lo = '\x01';
    goto LAB_00418108;
  case '\x02':
    payload_field_lo = '\x02';
LAB_00418108:
    payload_field_hi = '\x01';
    break;
  case '\x03':
    payload_field_lo = '\0';
    payload_field_hi = '\x02';
    break;
  case '\x04':
    payload_field_lo = '\0';
    payload_field_hi = '\x03';
    break;
  case '\x05':
    payload_field_lo = '\x01';
    goto LAB_0041808c;
  case '\x06':
    payload_field_lo = '\x02';
LAB_0041808c:
    payload_field_hi = '\x04';
    break;
  case '\a':
    payload_field_lo = '\0';
    payload_field_hi = '\x05';
    break;
  case '\b':
    payload_field_lo = '\0';
    payload_field_hi = '\x06';
    break;
  case '\t':
    payload_field_lo = '\0';
    goto LAB_004180c0;
  case '\n':
    payload_field_lo = '\x01';
    goto LAB_004180c0;
  case '\v':
    payload_field_lo = '\x02';
LAB_004180c0:
    payload_field_hi = '\a';
    break;
  case '\f':
    payload_field_lo = '\0';
    payload_field_hi = '\b';
    break;
  default:
    payload_field_lo = '\0';
    payload_field_hi = '\0';
  }
LAB_0041811c:
  payload_mode = 0;
LAB_00418120:
  protocol_sendcfg_receiver(cfg_buf,4,7,0x1f);
  protocol_sendcfg_attr(cfg_buf,1,0,0,0);
  protocol_sendcfg_version(cfg_buf,1);
  protocol_send(cfg_buf,k_rfid_write_cmd,&payload_mode,8);
  sleepms(500);
  protocol_send(cfg_buf,k_rfid_write_done_cmd,0,0);
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}



/* ===== UNIT END 00417fa0_FUN_00417fa0 ===== */
/* ===== UNIT BEGIN 004181b8_FUN_004181b8 BYTES=4984 SHA256=7f9408311b5fa4d2c81fd3de40463875370c5c590f9a3f0efb58e759f00f3e27 ===== */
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



/* ===== UNIT END 004181b8_FUN_004181b8 ===== */
/* ===== UNIT BEGIN 00418468_FUN_00418468 BYTES=878 SHA256=9f16c82ffc4500bf3e466cb1a9323ed3bdb18861f79f568ecff707aac6c7a620 ===== */
/* 00418468 ui_page_rfid_digit_edit_cb (was FUN_00418468) */
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_rfid_digit_edit_cb(int page) __asm__("FUN_00418468");
void ui_page_rfid_digit_edit_cb(int page) /* page: rfid digit edit page */

{
  int tmp_i; /* event flag/digit index */
  
  tmp_i = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (tmp_i != 0) {
    for (tmp_i = 0; tmp_i < (int)(uint)*(byte *)(page + 5); tmp_i = tmp_i + 1) {
      snprintf(*(char **)(page + tmp_i * 4 + 0x14),0x20,"%d",tmp_i);
    }
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    CommonUiRefresh(page);
    return;
  }
  **(char **)(page + 0x10) = *(char *)(page + 4) + -1;
  UiPageCleanEvent(page,k_ui_event_short_enter);
  CommonDynamicShortPressEsc(page);
  return;
}



/* ===== UNIT END 00418468_FUN_00418468 ===== */
/* ===== UNIT BEGIN 004185e8_menu_get_speed_info_handle BYTES=809 SHA256=b1bee7bd2de26b8a728883f98928e8eeec4c8a8cac5f158c3c5aa1c9d6f503cb ===== */
/* 004185e8 menu_get_speed_info_handle */

void menu_get_speed_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: speed info packet */

{
  if (*(char *)(packet + 0xf) == '\x01') {
    if ((*(byte *)(packet + 9) & 0x1f) == 0) {
      g_ui_speed_chassis0_a = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x10));
      g_ui_speed_chassis0_b = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x14));
    }
    else {
      g_ui_speed_chassis1_a = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x10));
      g_ui_speed_chassis1_b = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x14));
    }
  }
  else if (*(char *)(packet + 0xf) == '\x02') {
    g_ui_speed_type2_a = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x10));
    g_ui_speed_type2_b = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x14));
  }
  return;
}



/* ===== UNIT END 004185e8_menu_get_speed_info_handle ===== */
/* ===== UNIT BEGIN 004186c4_menu_get_angle_info_handle BYTES=592 SHA256=9f90cc8d0a85680c53851a108e12851c81c4fde69cda8e541bd2b21303b316c4 ===== */
/* 004186c4 menu_get_angle_info_handle */

void menu_get_angle_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: gimbal angle packet */

{
  int online_rc; /* module online check result */
  
  online_rc = RobotState_ModuleIsOnLine(0xc);
  if (online_rc == 0) {
    online_rc = RobotState_ModuleIsOnLine(0xb);
    if (online_rc == 0) {
      return;
    }
    if ((*(byte *)(packet + 9) & 0x1f) != 0) {
      return;
    }
  }
  else if ((*(byte *)(packet + 9) & 0x1f) != 1) {
    return;
  }
  g_ui_gimbal_angle = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0xf));
  return;
}



/* ===== UNIT END 004186c4_menu_get_angle_info_handle ===== */
/* ===== UNIT BEGIN 00418750_menu_get_uwb_info_handle BYTES=341 SHA256=bff4662ce0ac9d8ae8305cf43ba48ee8c2f298fe4fb4dc2f2a91ae337cc8270b ===== */
/* 00418750 menu_get_uwb_info_handle */

void menu_get_uwb_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: uwb info packet */

{
  g_ui_uwb_x = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0xf));
  g_ui_uwb_y = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x13));
  g_ui_uwb_status = *(undefined1 *)(packet + 0x21);
  return;
}



/* ===== UNIT END 00418750_menu_get_uwb_info_handle ===== */
/* ===== UNIT BEGIN 004187a4_menu_get_buff_info_handle BYTES=1538 SHA256=49a11a479ab9b06970a75a72a9b9ebc680024991e81c11e8f67fca6a00874ad5 ===== */
/* 004187a4 menu_get_buff_info_handle */

#define k_ui_buff_info_text_size 0x80
#define k_ui_buff_info_max_len 0x7f
void menu_get_buff_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: buff info packet */

{
  int text_len; /* text length/write position */
  int written; /* snprintf return value */
  undefined1 *suffix_fmt; /* suffix format string */
  int param3;
  char item_buf [15]; /* copied buff item string */
  unsigned char __pad16[16]; unsigned char __frame[16];
#define str_terminator (*( undefined1 * )( __frame + 0 )) /* nul terminator after memcpy */
  text_len = snprintf(&g_ui_buff_info_text,k_ui_buff_info_text_size,REAL_TIME_PAGE_BUFF_INFO_FMT,(uint)*(byte *)(packet + 0xf),
                   &k_ui_buff_info_empty_str);
  param3 = 0;
  if (*(char *)(packet + 0xf) == '\0') {
    suffix_fmt = REAL_TIME_PAGE_BUFF_INFO_NONE;
  }
  else {
    while (param3 < (int)(uint)*(byte *)(packet + 0xf)) {
      memcpy(item_buf,(void *)(packet + param3 * 0x10 + 0x10),0x10);
      param3 = param3 + 1;
      str_terminator = 0;
      written = snprintf(&g_ui_buff_info_text + text_len,k_ui_buff_info_text_size - text_len,"%d.%s ",param3,item_buf);
      if ((written < 0) || (text_len = text_len + written, k_ui_buff_info_max_len < text_len)) break;
    }
    if (k_ui_buff_info_max_len < text_len) {
      g_ui_buff_info_dirty = 1;
      return;
    }
    suffix_fmt = "   ";
  }
  snprintf(&g_ui_buff_info_text + text_len,k_ui_buff_info_text_size - text_len,suffix_fmt);
  g_ui_buff_info_dirty = 1;
  return;
}



/* ===== UNIT END 004187a4_menu_get_buff_info_handle ===== */
/* ===== UNIT BEGIN 00418904_menu_get_ext_mon_info_handle BYTES=1244 SHA256=a3bc56ca79e268c14b1696af9cec70b1e11d44a40027c6c78a57c2b42b6fa2cf ===== */
/* 00418904 menu_get_ext_mon_info_handle */

#define k_ui_ext_mon_entry_stride 0x15
void menu_get_ext_mon_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: extended module info packet */

{
  undefined1 version_byte; /* module version byte */
  int entry_idx; /* entry index, reused as byte offset */
  int next_idx; /* next entry index */
  char *table_ptr; /* entry table walker */
  char sn_buf [20]; /* module serial number buffer */
  
  strncpy(sn_buf,(char *)(packet + 0x13),0xe);
  table_ptr = &g_ui_ext_mon_info_table;
  entry_idx = 0;
  do {
    next_idx = entry_idx + 1;
    if (*table_ptr == '\0') {
      entry_idx = entry_idx * k_ui_ext_mon_entry_stride;
      memcpy((void *)((int)&g_ui_ext_mon_entry_sn + entry_idx),(void *)(packet + 0xf),0x12);
      (&g_ui_ext_mon_entry_status)[entry_idx] = *(undefined1 *)(packet + 8);
      version_byte = *(undefined1 *)(packet + 9);
      (&g_ui_ext_mon_entry_reserved)[entry_idx] = 0;
      (&g_ui_ext_mon_entry_version)[entry_idx] = version_byte;
      (&g_ui_ext_mon_info_table)[entry_idx] = 1;
      g_ui_ext_mon_info_dirty = 1;
      return;
    }
    table_ptr = table_ptr + k_ui_ext_mon_entry_stride;
    entry_idx = next_idx;
  } while (next_idx != 8);
  return;
}



/* ===== UNIT END 00418904_menu_get_ext_mon_info_handle ===== */
/* ===== UNIT BEGIN 004189b4_menu_cap_info_push_handle BYTES=749 SHA256=157edf94471992c3aae0400de56cefbb84d2e9efbf1ac3d1aedf320cd3ca9e08 ===== */
/* 004189b4 menu_cap_info_push_handle */

void menu_cap_info_push_handle(undefined4 ctx,int packet) /* ctx: unused, packet: capacitance info packet */

{
  g_ui_cap_capacitance = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x23));
  g_ui_cap_capacitance_rated = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x27));
  g_ui_cap_voltage = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x13));
  g_ui_cap_voltage_rated = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0xf));
  g_ui_cap_time_remaining = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x17));
  g_ui_cap_charge_in = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x1f));
  g_ui_cap_charge_out = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x1b));
  g_ui_cap_info_fresh = k_ui_cap_info_unit_f;
  return;
}



/* ===== UNIT END 004189b4_menu_cap_info_push_handle ===== */
/* ===== UNIT BEGIN 00418a70_menu_cap_rt_info_push_handle BYTES=827 SHA256=a011c37c00f20cfe7cd7f631d84ac93b39be707ba7cafc6fe170c2926683cc70 ===== */
/* 00418a70 menu_cap_rt_info_push_handle */

void menu_cap_rt_info_push_handle(undefined4 ctx,int packet) /* ctx: unused, packet: realtime capacitance packet */

{
  g_ui_cap_capacitance = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x23));
  g_ui_cap_voltage_rated = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x1b));
  g_ui_cap_voltage = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0xf));
  g_ui_cap_time_remaining = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x1f));
  g_ui_cap_charge_in = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x27));
  g_ui_cap_charge_out = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x2b));
  g_ui_cap_current = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x17));
  g_ui_cap_current_rated = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0x13));
  g_ui_cap_info_fresh = k_ui_cap_info_unit_f;
  return;
}



/* ===== UNIT END 00418a70_menu_cap_rt_info_push_handle ===== */
/* ===== UNIT BEGIN 00418b40_UiTips BYTES=985 SHA256=7924d4c12338d122ce34d8320bbcdd7f88cd45c714de29855a33daa177182e85 ===== */
/* 00418b40 UiTips */

#define k_ui_text_char_width 6
#define k_ui_oled_line_width 0x80
#define k_ui_tips_scroll_offset 0x15
#define k_ui_event_refresh 1
void UiTips(undefined4 page,char *text,undefined4 duration_ms,char wait_key) /* page: page object, text: tip text, duration_ms: show time, wait_key: wait for key */

{
  size_t text_len;
  int x_pos; /* centered x position */
  char *p_text; /* printed text */
  uint pixel_width; /* text pixel width */
  
  text_len = strlen(text);
  pixel_width = text_len * k_ui_text_char_width & 0xffff; /* tip text length */
  oled_clear_ll(0);
  if (pixel_width < 0x81) {
    x_pos = (int)(k_ui_oled_line_width - pixel_width) >> 1;
    p_text = text;
  }
  else {
    p_text = text + k_ui_tips_scroll_offset;
    buffer_TextPrintf(1,0,0xc,0,&k_ui_tips_truncate_fmt,text);
    x_pos = 0;
  }
  buffer_TextPrintf(1,x_pos,0x18,0,"%s",p_text);
  ui_tips_pause(duration_ms,(int)wait_key);
  UiPageSetEvent(page,k_ui_event_refresh);
  return;
}



/* ===== UNIT END 00418b40_UiTips ===== */
/* ===== UNIT BEGIN 00418c3c_FUN_00418c3c BYTES=2178 SHA256=acb27f9c2257dc2cd676bb3cf1e06b98dd82d158b789467808d0e85ecb7413a4 ===== */
/* 00418c3c ui_page_debug_option_game_cb (was FUN_00418c3c) */
#define k_ui_fun_mask_base_shield 8
#define k_ui_module_list_count 0x21
#define k_ui_event_refresh 1
#define k_ui_event_short_enter 4
void ui_page_debug_option_game_cb(int page) __asm__("FUN_00418c3c");
void ui_page_debug_option_game_cb(int page) /* page: debug option page */

{
  char sel_index; /* selected line index */
  uint fun_mask; /* sysparam function mask */
  int event_pending; /* pending event flag */
  undefined1 *tip_text; /* tip text */
  undefined4 *cfg_page_buf [6]; /* protocol/dynamic page buffer */
  
  fun_mask = sysparam_get_fun_mask();
  CommonUiRefreshCheckBoxEx(page,(uint)((fun_mask & k_ui_fun_mask_base_shield) != 0) << 1,2);
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_index = *(char *)(page + 4);
    if (sel_index == '\x02') {
      sysparam_set_fun_mask(fun_mask ^ k_ui_fun_mask_base_shield);
      RobotCfgTab_SetValid(0);
      sysparam_save();
    }
    else if (sel_index == '\x04') {
      if (g_ui_settings_base_shield_state == '\x02') {
        g_ui_settings_base_shield_state = '\x01';
        protocol_sendcfg_receiver(cfg_page_buf,0x93,0,0);
        protocol_send_v0(cfg_page_buf,0x2003,&g_ui_settings_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_ON;
      }
      else {
        g_ui_settings_base_shield_state = '\x02';
        protocol_sendcfg_receiver(cfg_page_buf,0x93,0,0);
        protocol_send_v0(cfg_page_buf,0x2003,&g_ui_settings_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_OFF;
      }
      UiTips(page,tip_text,2000,1);
    }
    else if (sel_index == '\x01') {
      UiPageDynamicInit(cfg_page_buf,k_ui_module_list_count,0);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_module_error_list_cb;
      *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      *(undefined1 *)((int)cfg_page_buf[0] + 5) = 0;
    }
    UiPageSetEvent(page,k_ui_event_refresh);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  return;
}



/* ===== UNIT END 00418c3c_FUN_00418c3c ===== */
/* ===== UNIT BEGIN 00418de4_FUN_00418de4 BYTES=2176 SHA256=0e7a42709c3941bfd70cf3a537800452ff0467999062ec3fa2ec3649ca6d25fa ===== */
/* 00418de4 ui_page_module_error_list_cb (was FUN_00418de4) */
#define k_ui_module_count 0x21
#define k_ui_event_refresh 1
#define k_ui_event_short_enter 4
void ui_page_module_error_list_cb(int page) __asm__("FUN_00418de4");
void ui_page_module_error_list_cb(int page) /* page: module error list page */

{
  char errno_code; /* module errno */
  char *param2;
  int param3;
  undefined4 status_code; /* status code string */
  int module_id; /* module id/index */
  uint err_count; /* error module count */
  char *param0;
  undefined1 cur_module_id; /* module id under cursor */
  unsigned char __pad16[16]; unsigned char __frame[28];
#define error_ids_word0 (*( undefined4 * )( __frame + 0 )) /* error id buffer word 0 */
#define error_ids_word1 (*( undefined4 * )( __frame + 4 )) /* error id buffer word 1 */
#define error_ids_word2 (*( undefined4 * )( __frame + 8 )) /* error id buffer word 2 */
#define error_ids_word3 (*( undefined4 * )( __frame + 12 )) /* error id buffer word 3 */

  error_ids_word0 = 0;
  error_ids_word1 = 0;
  error_ids_word2 = 0;
  error_ids_word3 = 0;
  module_id = 0;
  err_count = 0;
  do {
    errno_code = module_state_errno_get(module_id);
    if ((byte)(errno_code - 1U) < 0xfe) {
      param0 = *(char **)(page + (err_count + 4) * 4 + 4);
      param2 = (char *)GetModuleNameStr(module_id);
      param3 = module_state_errno_get(module_id);
      sprintf(param0,"%s: %d",param2,param3);
      *(char *)((int)&error_ids_word0 + err_count) = (char)module_id;
      err_count = err_count + 1 & 0xffff;
    }
    module_id = module_id + 1;
  } while (module_id != k_ui_module_count);
  *(char *)(page + 5) = (char)err_count;
  UiPageSetEvent(page,k_ui_event_refresh);
  CommonUiRefresh(page);
  if (err_count == 0) {
    UiTips(page,TIPS_NOT_EXCEPT_MODULE,5000,1);
    (**(code **)(page + 0x1a4))(page);
  }
  module_id = UiPageGetEvent(page,k_ui_event_short_enter);
  if (module_id == 0) {
    return;
  }
  status_code = module_state_errno_get((&cur_module_id)[*(byte *)(page + 4)]);
  status_code = module_status_code_str_get(status_code);
  UiTips(page,status_code,10000,1);
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}



/* ===== UNIT END 00418de4_FUN_00418de4 ===== */
/* ===== UNIT BEGIN 00418f80_FUN_00418f80 BYTES=1944 SHA256=86d1a2bda305a2d3576ba3fcca8831153988abba6273efbfc4a5415ed4c57391 ===== */
/* 00418f80 ui_page_shooter_setup_cb (was FUN_00418f80) */
#define k_cmd_imu_calib_start 0x1203
#define k_cmd_imu_calib_cancel 0x1206
#define k_imu_calib_attr_interval_ms 500
#define k_ui_event_short_enter 4
void ui_page_shooter_setup_cb(int page) __asm__("FUN_00418f80");
void ui_page_shooter_setup_cb(int page) /* page: shooter setup page */

{
  int event_pending; /* pending event flag */
  undefined1 *tip_text; /* tip text */
  undefined4 duration_ms; /* tip duration */
  undefined4 wait_key; /* wait-for-key flag */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[4630];
#define payload_byte (*( undefined1 * )( __frame + 0 )) /* single-byte payload */
#define payload_buf (*( undefined1 (*)[7] )( __frame + 1 )) /* calibration payload buffer */

  payload_buf[0] = 0;
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) {
    return;
  }
  if (*(char *)(page + 4) == '\x01') {
    event_subscribe(ui_list_subs,k_cmd_imu_calib_start,0x12,0,imu_calib_ack_handle);
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_start,payload_buf,1);
    tip_text = TIPS_COMPASS_CALIBRATING;
    duration_ms = 5000;
    wait_key = 1;
  }
  else {
    if (*(char *)(page + 4) != '\x02') goto LAB_004190c0;
    payload_byte = 0xff;
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_cancel,&payload_byte,1);
    tip_text = TIPS_SETTING_SPEED_MON_ID_SUCCESS;
    duration_ms = 7000;
    wait_key = 0;
  }
  UiTips(page,tip_text,duration_ms,wait_key);
LAB_004190c0:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}



/* ===== UNIT END 00418f80_FUN_00418f80 ===== */
/* ===== UNIT BEGIN 004190d8_FUN_004190d8 BYTES=2241 SHA256=f7ee6e5a3405f651a61331973fbc5bf9f2b31a7a1b802559f84e673f054db70a ===== */
/* 004190d8 ui_page_coredump_cb (was FUN_004190d8) */
#define k_coredump_tips_ms 1000
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
#define k_ui_event_refresh 1
void ui_page_coredump_cb(int page) __asm__("FUN_004190d8");
void ui_page_coredump_cb(int page) /* page: coredump page */

{
  char sel_index; /* selected line index */
  int tmp_i; /* event/enable flag scratch */
  undefined4 work_f; /* float scratch */
  undefined8 d_value; /* value promoted to double */
  undefined1 *p_label; /* line label string */
  unsigned char __pad16[16]; unsigned char __frame[68];
#define usage_float (*( undefined4 * )( __frame + 0 )) /* coredump usage float */
#define usage_int (*( undefined4 * )( __frame + 4 )) /* coredump usage int */

  tmp_i = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (tmp_i != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i != 0) {
    sel_index = *(char *)(page + 4);
    if (sel_index == '\x02') {
      coredump_clear(page);
      UiTips(page,*(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4),k_coredump_tips_ms,1);
    }
    else if (sel_index == '\x03') {
      UiTips(page,*(undefined4 *)(page + 0x1c),k_coredump_tips_ms,1);
      coredump_test();
    }
    else if (sel_index == '\x01') {
      tmp_i = get_coredump_enable();
      set_coredump_enable(tmp_i == 0,1);
      UiPageSetEvent(page,k_ui_event_refresh);
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_refresh);
  if (tmp_i != 0) {
    get_coredump_info(&usage_int,&usage_float);
    tmp_i = get_coredump_enable();
    CommonUiRefreshCheckBoxEx(page,tmp_i != 0,1);
    CommonUiRefresh(page);
    p_label = COREDUMP_PAGE_USEAGE;
    d_value = __extendsfdf2(usage_float);
    buffer_TextPrintf(0,0,0x24,0,p_label,usage_int,d_value);
    work_f = get_coredump_free_space();
    p_label = COREDUMP_PAGE_USEAGE2;
    work_f = __floatunsisf(work_f);
    work_f = __mulsf3(work_f,k_coredump_inv1024_f);
    work_f = __mulsf3(work_f,k_coredump_inv1024_f);
    d_value = __extendsfdf2(work_f);
    buffer_TextPrintf(0,0,0x30,0,p_label,usage_int,d_value);
    oled_refresh();
  }
  return;
}



/* ===== UNIT END 004190d8_FUN_004190d8 ===== */
/* ===== UNIT BEGIN 004192a0_FUN_004192a0 BYTES=1211 SHA256=c45a6b9d8031be11e8003cbe8a61042777133208c6ee23bbeb2d7e663732f960 ===== */
/* 004192a0 ui_page_special_mode_cb (was FUN_004192a0) */
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_special_mode_cb(int page) __asm__("FUN_004192a0");
void ui_page_special_mode_cb(int page) /* page: special mode page */

{
  int event_pending; /* pending event flag */
  undefined4 work_mode; /* work mode id */
  
  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) goto LAB_0041937c;
  UiTips(page,*(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4),1000,1);
  switch(*(char *)(page + 4) + -1) {
  case '\0':
    work_mode = 1;
    break;
  case '\x01':
    work_mode = 2;
    break;
  case '\x02':
    work_mode = 3;
    break;
  case '\x03':
    work_mode = 4;
    break;
  case '\x04':
    work_mode = 5;
    break;
  default:
    goto switchD_0041933c_default;
  }
  prepare_work_mode(work_mode);
switchD_0041933c_default:
  UiPageCleanEvent(page,k_ui_event_short_enter);
LAB_0041937c:
  CommonUiRefresh(page);
  return;
}



/* ===== UNIT END 004192a0_FUN_004192a0 ===== */
/* ===== UNIT BEGIN 00419390_FUN_00419390 BYTES=1425 SHA256=d91aa2f45545d249dbe7632311d312ee1686129bf85afc8811a381cb9c18cd11 ===== */
/* 00419390 ui_page_vtm_country_code_cb (was FUN_00419390) */
#define k_cmd_vtm_country_code_set 0x1406
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_vtm_country_code_cb(int page) __asm__("FUN_00419390");
void ui_page_vtm_country_code_cb(int page) /* page: vtm country code page */

{
  char sel_index; /* selected line index */
  int event_pending; /* pending event flag */
  undefined1 cfg_buf [28]; /* protocol send config buffer */
  
  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_index = *(char *)(page + 4);
    if (sel_index == '\x02') {
      g_ui_vtm_country_code = 1;
    }
    else if (sel_index == '\x03') {
      g_ui_vtm_country_code = 2;
    }
    else {
      g_ui_vtm_country_code = 0xff;
      if (sel_index == '\x01') {
        g_ui_vtm_country_code = 0;
      }
    }
    protocol_sendcfg_receiver(cfg_buf,4,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,1,0,0,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_vtm_country_code_set,&g_ui_vtm_country_code,1);
    UiTips(page,TIPS_COMMAND_SENT,2000,1);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  CommonUiRefresh(page);
  return;
}



/* ===== UNIT END 00419390_FUN_00419390 ===== */
/* ===== UNIT BEGIN 004194ac_FUN_004194ac BYTES=3183 SHA256=f1a0090eaf683de315942e64c372bf810479ed7b1e571654dbe2fe64f3647ba7 ===== */
/* 004194ac ui_page_rfid_write_setup_cb (was FUN_004194ac) */
#define k_ui_line_text_size 0x20
#define k_rfid_digit_count 0x1e
#define k_rfid_write_cmd 0x1605
#define k_rfid_write_done_cmd 0x1606
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_rfid_write_setup_cb(int page) __asm__("FUN_004194ac");
void ui_page_rfid_write_setup_cb(int page) /* page: rfid write setup page */

{
  int event_pending; /* pending event flag */
  byte sel_index; /* selected line index */
  undefined4 *cfg_page_buf [6]; /* protocol/dynamic page buffer */
  unsigned char __pad16[16]; unsigned char __frame[5653];
#define payload_type (*( byte * )( __frame + 0 )) /* payload card type */
#define payload_area (*( byte * )( __frame + 1 )) /* payload card area */
#define payload_id (*( byte * )( __frame + 2 )) /* payload card id */
#define payload_sub_id (*( byte * )( __frame + 3 )) /* payload card sub id */

  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    snprintf(*(char **)(page + 0x14),k_ui_line_text_size,LINE_NAME_CARD_TYPE_SET,(uint)g_ui_rfid_card_type);
    snprintf(*(char **)(page + 0x18),k_ui_line_text_size,LINE_NAME_CARD_AREA_SET,(uint)g_ui_rfid_card_area);
    snprintf(*(char **)(page + 0x1c),k_ui_line_text_size,LINE_NAME_CARD_ID_SET,(uint)g_ui_rfid_card_id);
    snprintf(*(char **)(page + k_ui_line_text_size),k_ui_line_text_size,LINE_NAME_CARD_SUBID_SET,(uint)g_ui_rfid_card_sub_id);
    UiPageCleanEvent(page,k_ui_event_refresh_req);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_index = *(byte *)(page + 4);
    if (sel_index < 5) {
      if (sel_index == 2) {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_area;
      }
      else if (sel_index == 3) {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_id;
      }
      else if (sel_index == 1) {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_type;
      }
      else {
        p_ui_rfid_card_edit_field = &g_ui_rfid_card_sub_id;
      }
      UiPageDynamicInit(cfg_page_buf,k_rfid_digit_count,p_ui_rfid_card_edit_field);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_rfid_digit_edit_cb;
      *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      *(undefined1 *)((int)cfg_page_buf[0] + 5) = k_rfid_digit_count;
      sel_index = *(byte *)(page + 4);
    }
    if (sel_index == 5) {
      payload_area = g_ui_rfid_card_area;
      payload_type = g_ui_rfid_card_type;
      payload_id = g_ui_rfid_card_id;
      payload_sub_id = g_ui_rfid_card_sub_id;
      protocol_sendcfg_receiver(cfg_page_buf,4,7,0x1f);
      protocol_sendcfg_attr(cfg_page_buf,1,0,0,0);
      protocol_sendcfg_version(cfg_page_buf,1);
      protocol_send(cfg_page_buf,k_rfid_write_cmd,&payload_type,8);
      UiTips(page,TIPS_COMMAND_SENT,500,1);
      protocol_send(cfg_page_buf,k_rfid_write_done_cmd,0,0);
      UiPageCleanEvent(page,k_ui_event_short_enter);
    }
  }
  CommonUiRefresh(page);
  return;
}



/* ===== UNIT END 004194ac_FUN_004194ac ===== */
/* ===== UNIT BEGIN 004196f8_FUN_004196f8 BYTES=814 SHA256=2fed3ac0848cdd032abf273cd11fa312be79b2a7769eadc70866f3439b68d60e ===== */
/* 004196f8 ui_page_robot_id_neutral_cb (was FUN_004196f8) */
#define k_robot_id_neutral_offset 0x38
#define k_ui_event_short_enter 4
void ui_page_robot_id_neutral_cb(int page) __asm__("FUN_004196f8");
void ui_page_robot_id_neutral_cb(int page) /* page: robot id (neutral) page */

{
  char sel_id; /* selected robot id digit */
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_id = *(char *)(page + 4);
    UiTips(page,TIPS_REBOOT,1,0);
    sysparam_set_robotid(sel_id + -k_robot_id_neutral_offset);
    sysparam_save();
    WIFI_ConnToSsidType(0);
    UiPageCleanEvent(page,k_ui_event_short_enter);
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}



/* ===== UNIT END 004196f8_FUN_004196f8 ===== */
/* ===== UNIT BEGIN 00419780_FUN_00419780 BYTES=794 SHA256=32000c2c49713d00fc74aec389452365407a15d1e51bb02f07ffaf342fcce70f ===== */
/* 00419780 ui_page_robot_id_blue_cb (was FUN_00419780) */
#define k_robot_id_blue_offset 'd'
#define k_ui_event_short_enter 4
void ui_page_robot_id_blue_cb(int page) __asm__("FUN_00419780");
void ui_page_robot_id_blue_cb(int page) /* page: robot id (blue) page */

{
  char sel_id; /* selected robot id digit */
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_id = *(char *)(page + 4);
    UiTips(page,TIPS_REBOOT,1,0);
    sysparam_set_robotid(sel_id + k_robot_id_blue_offset);
    sysparam_save();
    WIFI_ConnToSsidType(0);
    UiPageCleanEvent(page,k_ui_event_short_enter);
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}



/* ===== UNIT END 00419780_FUN_00419780 ===== */
/* ===== UNIT BEGIN 00419808_FUN_00419808 BYTES=742 SHA256=b244dfb91916444cd30cae60fa31a0687c21bfd2bed385059b30e6e0506dd686 ===== */
/* 00419808 ui_page_robot_id_red_cb (was FUN_00419808) */
#define k_ui_event_short_enter 4
void ui_page_robot_id_red_cb(int page) __asm__("FUN_00419808");
void ui_page_robot_id_red_cb(int page) /* page: robot id (red) page */

{
  undefined1 robot_id; /* selected robot id */
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    robot_id = *(undefined1 *)(page + 4);
    UiTips(page,TIPS_REBOOT,1,0);
    sysparam_set_robotid(robot_id);
    sysparam_save();
    WIFI_ConnToSsidType(0);
    UiPageCleanEvent(page,k_ui_event_short_enter);
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}



/* ===== UNIT END 00419808_FUN_00419808 ===== */
/* ===== UNIT BEGIN 0041988c_FUN_0041988c BYTES=4150 SHA256=e4d2381bf09c64e6a3d84d427c871b580fbb7c5e5afc69adec8c71c81406881c ===== */
/* 0041988c ui_page_read_version_cb (was FUN_0041988c) */
#define k_ui_version_table_size 0x40
#define k_ui_read_version_event_id 0x80
#define k_ui_version_table_count 0x10
#define k_ui_event_short_enter 4
void ui_page_read_version_cb(int page) __asm__("FUN_0041988c");
void ui_page_read_version_cb(int page) /* page: read version page */

{
  int tmp_i; /* event/rssi result */
  uint ver_word; /* version word */
  unsigned char __pad16[16]; unsigned char __frame[275];
#define mac_word (*( uint * )( __frame + 0 )) /* mac high word */
#define mac_low (*( undefined2 * )( __frame + 4 )) /* mac low half */

  undefined4 *work_page; /* ip holder/module list page */
  undefined4 *app_info_page; /* app info page */
  
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i != 0) {
    switch(*(char *)(page + 4) + -1) {
    case '\0':
      g_ui_read_version_module_type = 1;
      break;
    case '\x01':
      g_ui_read_version_module_type = 2;
      break;
    case '\x02':
      g_ui_read_version_module_type = 0xf;
      break;
    case '\x03':
      g_ui_read_version_module_type = 3;
      break;
    case '\x04':
      g_ui_read_version_module_type = 4;
      break;
    case '\x05':
      g_ui_read_version_module_type = 5;
      break;
    case '\x06':
      g_ui_read_version_module_type = 6;
      break;
    case '\a':
      g_ui_read_version_module_type = 0xe;
      break;
    case '\b':
      g_ui_read_version_module_type = 0x10;
      break;
    case '\t':
      g_ui_read_version_module_type = 0x20;
      break;
    case '\n':
      g_ui_read_version_module_type = 0x21;
      break;
    case '\v':
      g_ui_read_version_module_type = 0x22;
      break;
    default:
      goto switchD_004198ec_default;
    }
    oled_clear(0);
    if (g_ui_read_version_module_type == 1) {
      UiPageDynamicInit(&app_info_page,4,0);
      if (app_info_page == (undefined4 *)0x0) {
        return;
      }
      *app_info_page = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)((int)app_info_page + 5) = 4;
      *(undefined1 *)(app_info_page + 1) = 1;
      mac_word = 0;
      mac_low = 0;
      work_page = (undefined4 *)0x0;
      ver_word = sysparam_get_appver();
      sprintf((char *)app_info_page[5],"APP:%d.%d.%d.%d",ver_word >> 0x18,ver_word >> 0x10 & 0xff,
              ver_word >> 8 & 0xff,ver_word & 0xff);
      ver_word = sysparam_get_loaderver();
      sprintf((char *)app_info_page[6],"Loader:%d.%d.%d.%d",ver_word >> 0x18,ver_word >> 0x10 & 0xff,
              ver_word >> 8 & 0xff,ver_word & 0xff);
      tmp_i = WIFI_GetCurRssi();
      if (tmp_i != 0) {
        wifi_get_ip(&work_page);
      }
      sprintf((char *)app_info_page[7],"IP  %d.%d.%d.%d",(uint)work_page >> 0x18,
              (uint)work_page >> 0x10 & 0xff,(uint)work_page >> 8 & 0xff,(uint)work_page & 0xff);
      wifi_get_mac(&mac_word);
      sprintf((char *)app_info_page[8],"MAC %02X:%02X:%02X:%02X:%02X:%02X",mac_word >> 0x18,
              mac_word >> 0x10 & 0xff,mac_word >> 8 & 0xff,mac_word & 0xff,(uint)mac_low._0_1_,
              (uint)(byte)mac_low);
      *(undefined1 *)((int)app_info_page + 5) = 4;
      CommonUiRefresh();
    }
    else {
      memset(&g_ui_read_version_table,0,k_ui_version_table_size);
      event_subscribe(ui_list_subs,k_ui_read_version_event_id,0x29,0,read_version_module_info_handle);
      protocol_sendcfg_receiver(&mac_word,g_ui_read_version_module_type & 0xff,7,0x1f);
      protocol_send_v0(&mac_word,k_ui_read_version_event_id,0,0);
      UiTips(page,TIPS_FOR_READ_VERSION,500,0);
      event_msg_process(ui_list_subs);
      event_unsubscribe(ui_list_subs,k_ui_read_version_event_id);
      UiPageDynamicInit(&work_page,k_ui_version_table_count,0);
      if (work_page == (undefined4 *)0x0) {
        return;
      }
      work_page[0x65] = ui_page_read_version_list_cb;
      *work_page = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)((int)work_page + 5) = 0;
      *(undefined1 *)(work_page + 1) = 1;
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
switchD_004198ec_default:
  return;
}



/* ===== UNIT END 0041988c_FUN_0041988c ===== */
/* ===== UNIT BEGIN 00419be4_FUN_00419be4 BYTES=1499 SHA256=f046cd4c8a3fd5720f66483442c341aec17043c3346d0d3003b5e6ccc24ec596 ===== */
/* 00419be4 ui_page_read_version_list_cb (was FUN_00419be4) */
#define k_ui_version_table_count 0x10
#define k_fw_version_damaged 0xffffffff
void ui_page_read_version_list_cb(int page) __asm__("FUN_00419be4");
void ui_page_read_version_list_cb(int page) /* page: read version list page */

{
  int table_off; /* version table byte offset */
  char *param0;
  uint ver_word; /* module version word */
  int param2;
  uint line_count; /* version line count */
  
  param2 = 0;
  line_count = 0;
  table_off = 0;
  do {
    ver_word = *(uint *)((int)&g_ui_read_version_table + table_off);
    if (ver_word != 0) {
      param0 = *(char **)(page + (line_count + 4) * 4 + 4);
      if (ver_word == k_fw_version_damaged) {
        sprintf(param0,"Module%d: Firmware Damaged",param2);
      }
      else {
        sprintf(param0,"Module%d: %d.%d.%d.%d",param2,ver_word >> 0x18,ver_word >> k_ui_version_table_count & 0xff,
                ver_word >> 8 & 0xff,ver_word & 0xff);
      }
      line_count = line_count + 1 & 0xffff;
    }
    param2 = param2 + 1;
    table_off = param2 * 4;
  } while (param2 != k_ui_version_table_count);
  *(char *)(page + 5) = (char)line_count;
  CommonUiRefresh(page);
  if (line_count == 0) {
    UiTips(page,TIPS_MODULE_NOT_FOUND,5000,1);
                    /* WARNING: Could not recover jumptable at 0x00419cfc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(page + 0x1a4))(page);
    return;
  }
  return;
}



/* ===== UNIT END 00419be4_FUN_00419be4 ===== */
/* ===== UNIT BEGIN 00419d28_FUN_00419d28 BYTES=3639 SHA256=60eab61e4d6c42bbcaf695e316a22747870eede2bce1a5a4277ce503347dd5ee ===== */
/* 00419d28 ui_page_debug_option_cb (was FUN_00419d28) */
#define k_ui_debug_visible_mask 0x7c
#define k_ui_module_list_count 0x21
#define k_ui_fun_mask_base_shield 8
#define k_ui_option_light 0x20
#define k_ui_option_bullet_test 0x40
#define k_cmd_base_shield_set 0x2003
#define k_ui_cfg_receiver 0x93
#define k_ui_event_short_enter 4
#define k_ui_event_refresh 1
#define k_ui_event_enter_mask 0xc
void ui_page_debug_option_cb(int page) __asm__("FUN_00419d28");
void ui_page_debug_option_cb(int page) /* page: debug option page */

{
  uint fun_mask; /* sysparam function mask */
  int tmp_i; /* event/fun_en result */
  undefined4 module_num; /* module count */
  uint checked_bits; /* checked bits */
  undefined1 *tip_text; /* tip text */
  undefined4 *cfg_page_buf [6]; /* protocol/dynamic page buffer */
  
  fun_mask = sysparam_get_fun_mask();
  checked_bits = (fun_mask & 1) << 4;
  if ((fun_mask & k_ui_fun_mask_base_shield) != 0) {
    checked_bits = checked_bits | 4;
  }
  CommonUiRefreshCheckBoxEx(page,checked_bits | g_ui_robot_cfg_option_flags,k_ui_debug_visible_mask);
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if ((tmp_i != 0) && (*(char *)(page + 4) != '\0')) {
    switch(*(char *)(page + 4)) {
    case '\x01':
      UiPageDynamicInit(cfg_page_buf,k_ui_module_list_count,0);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_module_error_list_cb;
      *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      *(undefined1 *)((int)cfg_page_buf[0] + 5) = 0;
      break;
    case '\x03':
      sysparam_set_fun_mask(fun_mask ^ k_ui_fun_mask_base_shield);
      RobotCfgTab_SetValid(0);
      break;
    case '\x04':
      g_ui_robot_cfg_option_flags = g_ui_robot_cfg_option_flags ^ k_ui_fun_mask_base_shield;
      break;
    case '\x05':
      sysparam_set_fun_mask(fun_mask ^ 1);
      break;
    case '\x06':
      g_ui_robot_cfg_option_flags = g_ui_robot_cfg_option_flags ^ k_ui_option_light;
      break;
    case '\a':
      g_ui_robot_cfg_option_flags = g_ui_robot_cfg_option_flags ^ k_ui_option_bullet_test;
      break;
    case '\t':
      if (g_ui_robot_cfg_base_shield_state == '\x02') {
        g_ui_robot_cfg_base_shield_state = '\x01';
        protocol_sendcfg_receiver(cfg_page_buf,k_ui_cfg_receiver,0,0);
        protocol_send_v0(cfg_page_buf,k_cmd_base_shield_set,&g_ui_robot_cfg_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_ON;
      }
      else {
        g_ui_robot_cfg_base_shield_state = '\x02';
        protocol_sendcfg_receiver(cfg_page_buf,k_ui_cfg_receiver,0,0);
        protocol_send_v0(cfg_page_buf,k_cmd_base_shield_set,&g_ui_robot_cfg_base_shield_state,3);
        tip_text = TIPS_BASE_SHIELD_TURN_OFF;
      }
      UiTips(page,tip_text,2000,1);
    }
    sysparam_save();
    tmp_i = sysparam_get_fun_en(0);
    if (tmp_i != 0) {
      enter_offline_mode();
    }
    if ((g_ui_robot_cfg_option_flags & k_ui_fun_mask_base_shield) == 0) {
      RobotState_SetModuleInUse(0);
    }
    else {
      module_num = RobotCfgTab_GetModuleNum();
      RobotState_ModuleInUseUpdate(module_num);
    }
    if ((g_ui_robot_cfg_option_flags & k_ui_option_light) == 0) {
      light_manager_off();
    }
    else {
      light_manager_on();
    }
    if ((g_ui_robot_cfg_option_flags & k_ui_option_bullet_test) == 0) {
      light_manager_bullet_test_off();
    }
    else {
      light_manager_bullet_test_on();
    }
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}



/* ===== UNIT END 00419d28_FUN_00419d28 ===== */
/* ===== UNIT BEGIN 00419fe0_FUN_00419fe0 BYTES=941 SHA256=a0abbd4f7186a78935ee6839ca90f28faf7109c6db4bffd564bd98500c56fa92 ===== */
/* 00419fe0 ui_page_language_setup_cb (was FUN_00419fe0) */
#define k_sysparam_fun_en_language 2
#define k_ui_event_short_enter 4
void ui_page_language_setup_cb(int page) __asm__("FUN_00419fe0");
void ui_page_language_setup_cb(int page) /* page: language setup page */

{
  int event_pending; /* pending event flag */
  undefined4 lang_idx; /* language index */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) {
    return;
  }
  if (*(char *)(page + 4) == '\x01') {
    lang_idx = 0;
  }
  else {
    if (*(char *)(page + 4) != '\x02') goto LAB_0041a03c;
    lang_idx = 1;
  }
  sysparam_set_fun_en(k_sysparam_fun_en_language,lang_idx);
LAB_0041a03c:
  UiTips(page,TIPS_SETUP_SUCCESS,2,0);
  sleep(2);
  UiPageCleanEvent(page,k_ui_event_short_enter);
  sysparam_save();
  lang_idx = sysparam_get_fun_en(k_sysparam_fun_en_language);
  language_update(lang_idx);
  return;
}



/* ===== UNIT END 00419fe0_FUN_00419fe0 ===== */
/* ===== UNIT BEGIN 0041a09c_FUN_0041a09c BYTES=3442 SHA256=a66e8b2022d72ee623bd884abca585a978b4c6e5a7f19d42046f3ccea01afdbb ===== */
/* 0041a09c ui_page_wifi_setup_cb (was FUN_0041a09c) */
#define k_wifi_ssid_text_size 0x15
#define k_wifi_scan_max_count 0x10
#define k_ui_wifi_status_y 0x18
#define k_wifi_info_line_count 4
#define k_ui_event_short_enter 4
void ui_page_wifi_setup_cb(int page) __asm__("FUN_0041a09c");
void ui_page_wifi_setup_cb(int page) /* page: wifi setup page */

{
  int tmp_i; /* event/scan index/strcmp result */
  char *ssid; /* ssid string */
  undefined1 *tip_text; /* tip text */
  undefined4 wait_key; /* wait-for-key flag */
  char *param0;
  undefined4 *cfg_page_buf [3]; /* protocol/dynamic page buffer */
  
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  switch(*(char *)(page + 4) + -1) {
  case '\0':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,k_ui_wifi_status_y,0,TIPS_WIFI_SCANNING);
    WIFI_StartScanSsid();
    tmp_i = WIFI_GetScanStatus();
    if (tmp_i == 2) {
      UiPageDynamicInit(cfg_page_buf,k_wifi_scan_max_count,0);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_wifi_scan_list_cb;
      tmp_i = 0;
      oled_clear(0);
      do {
        ssid = (char *)WIFI_GetScanSsid(tmp_i);
        if (*ssid == '\0') break;
        param0 = (char *)cfg_page_buf[0][tmp_i + 5];
        ssid = (char *)WIFI_GetScanSsid(tmp_i);
        tmp_i = tmp_i + 1;
        snprintf(param0,k_wifi_ssid_text_size,"%d: %s",tmp_i,ssid);
      } while (tmp_i != k_wifi_scan_max_count);
      *cfg_page_buf[0] = LINE_NAME_WIFI_SCAN;
      *(char *)((int)cfg_page_buf[0] + 5) = (char)tmp_i;
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      goto LAB_0041a2ac;
    }
    tip_text = TIPS_WIFI_SCAN_TIMEOUT;
    wait_key = 0;
    goto LAB_0041a33c;
  case '\x01':
    sysparam_set_remember_ssid("uNkNoWn1297nxiFwp2Lk");
    WIFI_ConnToSsidType(0);
    tmp_i = sysparam_save();
    if (tmp_i != 0) goto switchD_0041a108_default;
    tip_text = TIPS_WIFI_FORGET_SUCCESS;
    goto LAB_0041a334;
  case '\x02':
    UiPageDynamicInit(cfg_page_buf,k_wifi_info_line_count,0);
    if (cfg_page_buf[0] == (undefined4 *)0x0) {
      return;
    }
    cfg_page_buf[0][0x65] = ui_page_wifi_info_cb;
    *cfg_page_buf[0] = LINE_NAME_WIFI_INFO;
    *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
    *(undefined1 *)((int)cfg_page_buf[0] + 5) = k_wifi_info_line_count;
    ui_page_wifi_info_cb();
LAB_0041a2ac:
    CommonUiRefresh(cfg_page_buf[0]);
    goto switchD_0041a108_default;
  case '\x03':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,k_ui_wifi_status_y,0,MAIN_PAGE_WIFI_CONNECTING);
    WIFI_ConnToSsidType(1);
    ssid = (char *)WIFI_GetCurSsid();
    if (*ssid != '\0') {
      tip_text = rm_game_ssid_ext;
LAB_0041a30c:
      tmp_i = strcmp(ssid,tip_text);
      if (tmp_i != 0) {
        tip_text = TIPS_WIFI_CONNECT_TIMEOUT;
        goto LAB_0041a334;
      }
    }
    break;
  case '\x04':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,k_ui_wifi_status_y,0,MAIN_PAGE_WIFI_CONNECTING);
    WIFI_ConnToSsidType(2);
    ssid = (char *)WIFI_GetCurSsid();
    if (*ssid != '\0') {
      tip_text = rm_ready_ssid_ext;
      goto LAB_0041a30c;
    }
    break;
  default:
    goto switchD_0041a108_default;
  }
  tip_text = TIPS_WIFI_CONNECT_SUCCESS;
LAB_0041a334:
  wait_key = 1;
LAB_0041a33c:
  UiTips(page,tip_text,1000,wait_key);
switchD_0041a108_default:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}



/* ===== UNIT END 0041a09c_FUN_0041a09c ===== */
/* ===== UNIT BEGIN 0041a3d0_FUN_0041a3d0 BYTES=3106 SHA256=cf4894c3b0ac80e3be7713c84308dea6e4ca49c9ab3ddd15a1448e56e7858d46 ===== */
/* 0041a3d0 ui_page_wifi_scan_list_cb (was FUN_0041a3d0) */
#define k_ui_scan_index_none 0xffffffff
#define k_wifi_ssid_max_len 0x1f
#define k_wifi_connect_retry_count 10
#define k_ui_oled_line_width 0x80
#define k_ui_event_enter_mask 0xc
#define k_ui_event_short_enter 4
#define k_ui_event_long_enter 8
void ui_page_wifi_scan_list_cb(int page) __asm__("FUN_0041a3d0");
void ui_page_wifi_scan_list_cb(int page) /* page: wifi scan list page */

{
  int tmp_i; /* event/loop/strcmp scratch */
  char *cur_ssid; /* current ssid */
  size_t ssid_len; /* ssid length */
  char *scan_ssid; /* scanned ssid */
  int cmp_rc; /* strcmp result */
  undefined4 ssid_val; /* ssid value/handle */
  undefined1 *tip_text; /* tip text */
  uint scan_idx; /* selected scan index */
  
  scan_idx = k_ui_scan_index_none;
  if (*(byte *)(page + 4) != 0) {
    scan_idx = (int)((*(byte *)(page + 4) - 1) * 0x1000000) >> 0x18;
  }
  CommonUiRefresh(page);
  tmp_i = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (tmp_i == 0) {
    return;
  }
  if (-1 < (int)scan_idx) {
    oled_clear_ll(0);
    cur_ssid = (char *)WIFI_GetScanSsid(scan_idx);
    ssid_len = strlen(cur_ssid);
    if ((ssid_len & 0xffff) < k_wifi_ssid_max_len) {
      buffer_TextPrintf(1,0,0xc,0,TIPS_WIFI_CONNECTING);
      cur_ssid = (char *)WIFI_GetScanSsid(scan_idx);
      ssid_len = strlen(cur_ssid);
      ssid_val = WIFI_GetScanSsid(scan_idx);
      buffer_TextPrintf(1,k_ui_oled_line_width - ((int)(ssid_len * 0x6000000) >> 0x18) >> 1,0x18,0,"%s",ssid_val);
      ssid_val = WIFI_GetScanSsid(scan_idx);
      tmp_i = k_wifi_connect_retry_count;
      WIFI_ConnToCostomerSsid(ssid_val);
      RobotState_SetArea(7);
      do {
        cur_ssid = (char *)WIFI_GetCurSsid();
        scan_ssid = (char *)WIFI_GetScanSsid(scan_idx);
        cmp_rc = strcmp(cur_ssid,scan_ssid);
        if (cmp_rc == 0) break;
        buffer_TextPrintf(1,0,0x28,0,TIPS_WIFI_CONNECT_LAST,tmp_i);
        tmp_i = tmp_i + -1;
        sleepms(1000);
      } while (tmp_i != 0);
      cur_ssid = (char *)WIFI_GetCurSsid();
      scan_ssid = (char *)WIFI_GetScanSsid(scan_idx);
      tmp_i = strcmp(cur_ssid,scan_ssid);
      if (tmp_i == 0) {
        tip_text = TIPS_WIFI_CONNECT_SUCCESS;
      }
      else {
        tip_text = TIPS_WIFI_CONNECT_TIMEOUT;
      }
    }
    else {
      tip_text = TIPS_WIFI_SSID_ILLEGAL;
    }
    UiTips(page,tip_text,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_short_enter);
  tmp_i = UiPageGetEvent(page,k_ui_event_long_enter);
  if (tmp_i != 0) {
    ssid_val = WIFI_GetScanSsid(scan_idx & 0xff);
    sysparam_set_remember_ssid(ssid_val);
    tmp_i = sysparam_save();
    if (tmp_i == 0) {
      UiTips(page,TIPS_WIFI_REMEMBER_SSID_SUCCESS,1000,1);
    }
    UiPageCleanEvent(page,k_ui_event_long_enter);
  }
  tmp_i = sysparam_get_fun_en(0);
  if (tmp_i != 0) {
    sysparam_set_fun_en(0,0);
    sysparam_save();
  }
                    /* WARNING: Could not recover jumptable at 0x0041a63c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(page + 0x1a4))(page);
  return;
}



/* ===== UNIT END 0041a3d0_FUN_0041a3d0 ===== */
/* ===== UNIT BEGIN 0041a664_FUN_0041a664 BYTES=5597 SHA256=054c0e4464cef58f1057dc350c916689c7f88d3af86f5ea7ec2685ac6c841889 ===== */
/* 0041a664 ui_page_game_setup_cb (was FUN_0041a664) */
/* WARNING: Removing unreachable block (ram,0x0041a9a8) */

#define k_ui_game_setup_max_lines 10
#define k_gamestate_max_hp_count 9
#define k_power_max_count 7
#define k_shooter_speed17_count 5
#define k_shooter_speed42_count 5
#define k_shooter_heat17_count 6
#define k_shooter_heat42_count 4
#define k_ui_event_short_enter 4
void ui_page_game_setup_cb(int page) __asm__("FUN_0041a664");
void ui_page_game_setup_cb(int page) /* page: game setup page */

{
  int tmp_i; /* event/table offset/count scratch */
  undefined4 work_val; /* max hp/scale float */
  uint frac; /* fractional digit */
  int item_idx; /* item index */
  undefined4 value_f; /* table value float */
  char *param0;
  undefined4 *cfg_page_buf [2]; /* protocol/dynamic page buffer */
  
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  oled_clear(0);
  if (*(byte *)(page + 4) < 2) {
    work_val = GameState_GetMaxHP();
    GameState_SetCurHP(work_val);
    UiTips(page,TIPS_RESET_HP_SUCCESS,1000,1);
    goto LAB_0041ab08;
  }
  UiPageDynamicInit(cfg_page_buf,k_ui_game_setup_max_lines,0);
  if (cfg_page_buf[0] == (undefined4 *)0x0) {
    return;
  }
  *cfg_page_buf[0] = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
  switch(*(char *)(page + 4) + -2) {
  case '\0':
    cfg_page_buf[0][0x65] = ui_page_max_hp_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(int_u *)((int)&k_gamestate_max_hp_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  Unlimit",LINE_NAME_MAX_HP_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  %d",LINE_NAME_MAX_HP_PREFIX,
                *(int_u *)((int)&k_gamestate_max_hp_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 4;
    } while (item_idx != k_gamestate_max_hp_count);
    tmp_i = k_gamestate_max_hp_count;
    break;
  case '\x01':
    cfg_page_buf[0][0x65] = ui_page_max_power_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(short_u *)((int)&k_power_max_threshold_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  Unlimit",LINE_NAME_MAX_POWER_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s:  %d",LINE_NAME_MAX_POWER_PREFIX,
                (int)*(short_u *)((int)&k_power_max_threshold_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 2;
    } while (item_idx != k_power_max_count);
    tmp_i = k_power_max_count;
    break;
  case '\x02':
    cfg_page_buf[0][0x65] = ui_page_max_speed_17mm_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(short_u *)((int)&k_shooter_max_speed_17mm_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: Unlimit",LINE_NAME_MAX_SPEED0_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: %d",LINE_NAME_MAX_SPEED0_PREFIX,
                (int)*(short_u *)((int)&k_shooter_max_speed_17mm_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 2;
    } while (item_idx != k_shooter_speed17_count);
    tmp_i = k_shooter_speed17_count;
    break;
  case '\x03':
    cfg_page_buf[0][0x65] = ui_page_max_speed_42mm_cb;
    work_val = k_common_scale_ten_f;
    item_idx = 0;
    tmp_i = 0;
    do {
      value_f = *(undefined4 *)((int)&k_shooter_max_speed_42mm_table + tmp_i);
      tmp_i = __lesf2(value_f,0);
      if (tmp_i < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: Unlimit",LINE_NAME_MAX_SPEED1_PREFIX);
      }
      else {
        param0 = (char *)cfg_page_buf[0][item_idx + 5];
        tmp_i = __fixunssfsi(value_f);
        value_f = __mulsf3(value_f,work_val);
        frac = __fixunssfsi(value_f);
        sprintf(param0,"%s: %d.%d",LINE_NAME_MAX_SPEED1_PREFIX,tmp_i,frac % 10);
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 4;
    } while (item_idx != k_shooter_speed42_count);
    tmp_i = k_shooter_speed42_count;
    break;
  case '\x04':
    cfg_page_buf[0][0x65] = ui_page_max_heat_17mm_cb;
    item_idx = 0;
    tmp_i = 0;
    do {
      if (*(short_u *)((int)&k_shooter_max_heat_17mm_table + tmp_i) < 1) {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: Unlimit",LINE_NAME_MAX_HEAT0_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][item_idx + 5],"%s: %d",LINE_NAME_MAX_HEAT0_PREFIX,
                (int)*(short_u *)((int)&k_shooter_max_heat_17mm_table + tmp_i));
      }
      item_idx = item_idx + 1;
      tmp_i = item_idx * 2;
    } while (item_idx != k_shooter_heat17_count);
    tmp_i = k_shooter_heat17_count;
    break;
  case '\x05':
    cfg_page_buf[0][0x65] = ui_page_max_heat_42mm_cb;
    tmp_i = 0;
    item_idx = 0;
    do {
      if (*(short_u *)((int)&k_shooter_max_heat_42mm_table + item_idx) < 1) {
        sprintf((char *)cfg_page_buf[0][tmp_i + 5],"%s: Unlimit",LINE_NAME_MAX_HEAT1_PREFIX);
      }
      else {
        sprintf((char *)cfg_page_buf[0][tmp_i + 5],"%s: %d",LINE_NAME_MAX_HEAT1_PREFIX,
                (int)*(short_u *)((int)&k_shooter_max_heat_42mm_table + item_idx));
      }
      tmp_i = tmp_i + 1;
      item_idx = tmp_i * 2;
    } while (tmp_i != k_shooter_heat42_count);
    break;
  default:
    goto switchD_0041a764_default;
  }
  *(char *)((int)cfg_page_buf[0] + 5) = (char)tmp_i;
  *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
switchD_0041a764_default:
  CommonUiRefresh(cfg_page_buf[0]);
LAB_0041ab08:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}



/* ===== UNIT END 0041a664_FUN_0041a664 ===== */
/* ===== UNIT BEGIN 0041ab40_FUN_0041ab40 BYTES=861 SHA256=d0241518810e73fa12732ffebc5ae800f1c4a686dba4aebacea17567d3669ee1 ===== */
/* 0041ab40 ui_page_max_heat_42mm_cb (was FUN_0041ab40) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_heat_42mm_cb(int page) __asm__("FUN_0041ab40");
void ui_page_max_heat_42mm_cb(int page) /* page: 42mm max heat page */

{
  int event_pending; /* pending event flag */
  undefined4 heat_f; /* heat threshold as float */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    Shooter_SetHeatThreshold(1,(int)(short)(&k_shooter_max_heat_42mm_table)[*(byte *)(page + 4) - 1]);
    heat_f = __floatsisf((int)(short)(&k_shooter_max_heat_42mm_table)[*(byte *)(page + 4) - 1]);
    GameState_SetShootHeatThreshold(1,heat_f);
    UiTips(page,TIPS_SETTING_MAX_HEAT_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}



/* ===== UNIT END 0041ab40_FUN_0041ab40 ===== */
/* ===== UNIT BEGIN 0041ac0c_FUN_0041ac0c BYTES=861 SHA256=0584d6819afe12a3e1531a2a6ae38a3b9af8dd0b410bb7390c8d4eec64461ae4 ===== */
/* 0041ac0c ui_page_max_heat_17mm_cb (was FUN_0041ac0c) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_heat_17mm_cb(int page) __asm__("FUN_0041ac0c");
void ui_page_max_heat_17mm_cb(int page) /* page: 17mm max heat page */

{
  int event_pending; /* pending event flag */
  undefined4 heat_f; /* heat threshold as float */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    Shooter_SetHeatThreshold(0,(int)(short)(&k_shooter_max_heat_17mm_table)[*(byte *)(page + 4) - 1]);
    heat_f = __floatsisf((int)(short)(&k_shooter_max_heat_17mm_table)[*(byte *)(page + 4) - 1]);
    GameState_SetShootHeatThreshold(0,heat_f);
    UiTips(page,TIPS_SETTING_MAX_HEAT_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}



/* ===== UNIT END 0041ac0c_FUN_0041ac0c ===== */
/* ===== UNIT BEGIN 0041acd8_FUN_0041acd8 BYTES=661 SHA256=64c91c3cd5aa530845cb4236acad309a934f617e064ace81f4627e1383f1eb44 ===== */
/* 0041acd8 ui_page_max_speed_42mm_cb (was FUN_0041acd8) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_speed_42mm_cb(int page) __asm__("FUN_0041acd8");
void ui_page_max_speed_42mm_cb(int page) /* page: 42mm max speed page */

{
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    Shooter_SetSpeedThreshold(1,(&k_shooter_max_speed_42mm_table)[*(byte *)(page + 4) - 1]);
    UiTips(page,TIPS_SETTING_MAX_SPEED_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}



/* ===== UNIT END 0041acd8_FUN_0041acd8 ===== */
/* ===== UNIT BEGIN 0041ad6c_FUN_0041ad6c BYTES=762 SHA256=97dd4eab132bb377590e3acd9a1f782a6d8d2f58332f8bb470e24fa6874da2c7 ===== */
/* 0041ad6c ui_page_max_speed_17mm_cb (was FUN_0041ad6c) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_speed_17mm_cb(int page) __asm__("FUN_0041ad6c");
void ui_page_max_speed_17mm_cb(int page) /* page: 17mm max speed page */

{
  int event_pending; /* pending event flag */
  undefined4 speed_f; /* speed threshold as float */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    speed_f = __floatsisf((int)(short)(&k_shooter_max_speed_17mm_table)[*(byte *)(page + 4) - 1]);
    Shooter_SetSpeedThreshold(0,speed_f);
    UiTips(page,TIPS_SETTING_MAX_SPEED_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}



/* ===== UNIT END 0041ad6c_FUN_0041ad6c ===== */
/* ===== UNIT BEGIN 0041ae0c_FUN_0041ae0c BYTES=1010 SHA256=065d19bbadce0edc0426a87083cfa8bc7bb95cf2355d0579ddf0586c4981718c ===== */
/* 0041ae0c ui_page_max_power_cb (was FUN_0041ae0c) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_power_cb(int page) __asm__("FUN_0041ae0c");
void ui_page_max_power_cb(int page) /* page: max power page */

{
  undefined2 power_threshold; /* selected power threshold */
  int event_pending; /* pending event flag */
  undefined1 *p_power_limit; /* power limit value pointer */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    Power_SetThreshold((int)(short)(&k_power_max_threshold_table)[*(byte *)(page + 4) - 1]);
    p_power_limit = (undefined1 *)RobotCfgTab_GetPowerLimit();
    power_threshold = (&k_power_max_threshold_table)[*(byte *)(page + 4) - 1];
    *p_power_limit = (char)((ushort)power_threshold >> 8);
    p_power_limit[1] = (char)power_threshold;
    UiTips(page,TIPS_SETTING_MAX_POWER_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}



/* ===== UNIT END 0041ae0c_FUN_0041ae0c ===== */
/* ===== UNIT BEGIN 0041aed4_FUN_0041aed4 BYTES=689 SHA256=8aac48519576caf4d813ec9dd87f6019006a722ca568dcd29a9d70601bac9bf0 ===== */
/* 0041aed4 ui_page_max_hp_cb (was FUN_0041aed4) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_hp_cb(int page) __asm__("FUN_0041aed4");
void ui_page_max_hp_cb(int page) /* page: max hp page */

{
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    GameState_SetCurHP((&k_gamestate_max_hp_table)[*(byte *)(page + 4) - 1]);
    GameState_SetMaxHP((&k_gamestate_max_hp_table)[*(byte *)(page + 4) - 1]);
    UiTips(page,TIPS_SETTING_MAX_HP_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}



/* ===== UNIT END 0041aed4_FUN_0041aed4 ===== */
/* ===== UNIT BEGIN 0041af94_FUN_0041af94 BYTES=1191 SHA256=800b489cd0f51e98b761a1169509e1718c1a2388506f8bdea068b14c6d2c8dc3 ===== */
/* 0041af94 ui_page_robot_type_setup_cb (was FUN_0041af94) */
#define k_ui_robot_type_count 0xc
#define k_ui_fun_mask_clear_base_shield 0xfffffff7
#define k_ui_event_short_enter 4
void ui_page_robot_type_setup_cb(int page) __asm__("FUN_0041af94");
void ui_page_robot_type_setup_cb(int page) /* page: robot type setup page */

{
  int event_pending; /* pending event flag */
  uint idx_tmp; /* selected index/mask */
  uint robot_type; /* robot type id */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) {
    return;
  }
  idx_tmp = *(byte *)(page + 4) - 1 & 0xff;
  robot_type = 0;
  if (idx_tmp < k_ui_robot_type_count) {
    robot_type = (uint)*(byte *)((int)&k_ui_robot_type_select_map + idx_tmp);
  }
  UiTips(page,TIPS_REBOOT,1,0);
  if (2 < robot_type - 1) {
    idx_tmp = sysparam_get_fun_mask();
    sysparam_set_fun_mask(idx_tmp & k_ui_fun_mask_clear_base_shield);
  }
  sysparam_set_robottype(robot_type);
  sysparam_save();
  WIFI_ConnToSsidType(0);
  UiPageCleanEvent(page,k_ui_event_short_enter);
                    /* WARNING: Subroutine does not return */
  if (getenv("RM_STAY") == (char *)0x0) exit(0);
}



/* ===== UNIT END 0041af94_FUN_0041af94 ===== */
/* ===== UNIT BEGIN 0041b0e8_UiTipsPic BYTES=1288 SHA256=758d46ddbb77f581803dac8baf3c3e24299dc4a107b6fbb77a3d3bbfe6739d11 ===== */
/* 0041b0e8 UiTipsPic */

#define k_ui_oled_line_width 0x80
#define k_ui_oled_line_height 0x33
#define k_ui_tip_pic_y_base 0xd
#define k_ui_tips_refresh_ms 100
#define k_ui_event_refresh 1
void UiTipsPic(undefined4 page,undefined4 text,ushort *pic,int duration_ms,char wait_key) /* page: page object, text: scroll text, pic: picture, duration_ms: show time, wait_key: wait for key */

{
  uint x_pos; /* centered x position */
  uint y_pos; /* centered y position */
  undefined1 scroll_ctx [152]; /* scroll text context */
  ushort *pic_ptr; /* picture pointer */
  
  pic_ptr = pic;
  oled_clear(0);
  x_pos = 0;
  if (*pic_ptr < k_ui_oled_line_width) {
    x_pos = (int)(k_ui_oled_line_width - (uint)*pic_ptr) >> 1 & 0xff;
  }
  y_pos = k_ui_tip_pic_y_base;
  if (pic_ptr[1] < k_ui_oled_line_height) {
    y_pos = ((int)(k_ui_oled_line_height - (uint)pic_ptr[1]) >> 1) + k_ui_tip_pic_y_base & 0xff;
  }
  oled_show_picture(x_pos,y_pos,pic_ptr,0);
  scroll_text(scroll_ctx,0,0,k_ui_oled_line_width,2,100,"%s",text);
  oled_refresh();
  for (; 0 < duration_ms; duration_ms = duration_ms + -k_ui_tips_refresh_ms) {
    ui_tips_pause(k_ui_tips_refresh_ms,(int)wait_key);
    scroll_text_refresh(scroll_ctx);
    oled_refresh();
  }
  UiPageSetEvent(page,k_ui_event_refresh);
  return;
}



/* ===== UNIT END 0041b0e8_UiTipsPic ===== */
/* ===== UNIT BEGIN 0041b208_FUN_0041b208 BYTES=2600 SHA256=346abc5fac02ee6785ae3216f2379675a3e0a2238bcf54a8aaaf2bcef8e97d0d ===== */
/* 0041b208 ui_page_armor_id_setup_cb (was FUN_0041b208) */
#define k_module_fault_mask 0x7fe
#define k_module_errno_absent 0x52
#define k_armor_id_broadcast 0xff
#define k_cmd_armor_id_set 0x1005
#define k_ui_event_short_enter 4
void ui_page_armor_id_setup_cb(int page) __asm__("FUN_0041b208");
void ui_page_armor_id_setup_cb(int page) /* page: armor id setup page */

{
  int tmp_i; /* event/errno result */
  byte armor_id; /* armor id value */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  undefined1 fault_buf [12]; /* fault status buffer */
  unsigned char __pad16[16]; unsigned char __frame[2062];
#define fault_mask (*( uint * )( __frame + 0 )) /* module fault mask */
#define payload (*( byte (*)[12] )( __frame + 4 )) /* armor id payload */

  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  payload[0] = *(byte *)(page + 4);
  module_state_errno_fault_get(fault_buf);
  if ((((((fault_mask & k_module_fault_mask) != 0) && (tmp_i = module_state_errno_get(1), tmp_i != k_module_errno_absent)) &&
       (tmp_i = module_state_errno_get(2), tmp_i != k_module_errno_absent)) &&
      ((((tmp_i = module_state_errno_get(3), tmp_i != k_module_errno_absent &&
         (tmp_i = module_state_errno_get(4), tmp_i != k_module_errno_absent)) &&
        ((tmp_i = module_state_errno_get(5), tmp_i != k_module_errno_absent &&
         ((tmp_i = module_state_errno_get(6), tmp_i != k_module_errno_absent &&
          (tmp_i = module_state_errno_get(7), tmp_i != k_module_errno_absent)))))) &&
       (tmp_i = module_state_errno_get(8), tmp_i != k_module_errno_absent)))) &&
     (((tmp_i = module_state_errno_get(9), tmp_i != k_module_errno_absent &&
       (tmp_i = module_state_errno_get(10), tmp_i != k_module_errno_absent)) && (payload[0] == 1)))) {
    UiTips(page,TIPS_SETTING_ARMOR_CONFLICT,2000,1);
    goto LAB_0041b3ec;
  }
  if (payload[0] == 1) {
    armor_id = k_armor_id_broadcast;
LAB_0041b344:
    payload[0] = armor_id;
  }
  else {
    armor_id = payload[0] - 2;
    if (1 < payload[0]) goto LAB_0041b344;
  }
  protocol_sendcfg_receiver(cfg_buf,2,7,0x1f);
  protocol_sendcfg_attr(cfg_buf,1,0,0,0);
  protocol_sendcfg_version(cfg_buf,1);
  protocol_send(cfg_buf,k_cmd_armor_id_set,payload,1);
  if (payload[0] == k_armor_id_broadcast) {
    UiTipsPic(page,TIPS_SETTING_ARMOR_ID_SUCCESS,&k_ui_tips_armor_id_success_pic,5000,1);
  }
  else {
    UiTips(page,TIPS_SETTING_ARMOR_ID_SUCCESS,2000,1);
  }
  armon_set_autoid_state(5);
LAB_0041b3ec:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}



/* ===== UNIT END 0041b208_FUN_0041b208 ===== */
/* ===== UNIT BEGIN 0041b408_FUN_0041b408 BYTES=3672 SHA256=64994dc39b588d55b858013c1d55a3bc75e723251a7296668649725d35c112fa ===== */
/* 0041b408 ui_page_module_setup_cb (was FUN_0041b408) */
#define k_module_fault_mask 0x7fe
#define k_module_errno_absent 0x52
#define k_cmd_armor_id_set 0x1005
#define k_cmd_imu_calib_start 0x1203
#define k_cmd_imu_calib_cancel 0x1206
#define k_imu_calib_attr_interval_ms 500
#define k_ui_event_short_enter 4
void ui_page_module_setup_cb(int page) __asm__("FUN_0041b408");
void ui_page_module_setup_cb(int page) /* page: module setup page */

{
  char sel_index; /* selected line index */
  int tmp_i; /* event/errno result */
  undefined1 *tip_text; /* tip text */
  undefined4 duration_ms; /* tip duration */
  undefined4 wait_key; /* wait-for-key flag */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  undefined1 fault_buf [12]; /* fault status buffer */
  unsigned char __pad16[16]; unsigned char __frame[4631];
#define fault_mask (*( uint * )( __frame + 0 )) /* module fault mask */
#define payload_byte (*( undefined1 * )( __frame + 4 )) /* single-byte payload */
#define payload (*( undefined1 (*)[11] )( __frame + 5 )) /* payload byte array */

  payload_byte = 0;
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  sel_index = *(char *)(page + 4);
  if (sel_index == '\x02') {
    payload[0] = 0xff;
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_cancel,payload,1);
    tip_text = TIPS_SETTING_SPEED_MON_ID_SUCCESS;
    duration_ms = 7000;
    wait_key = 0;
  }
  else {
    if (sel_index != '\x03') {
      if (sel_index != '\x01') goto LAB_0041b6ac;
      module_state_errno_fault_get(fault_buf);
      if (((((((fault_mask & k_module_fault_mask) != 0) && (tmp_i = module_state_errno_get(1), tmp_i != k_module_errno_absent)) &&
            (tmp_i = module_state_errno_get(2), tmp_i != k_module_errno_absent)) &&
           ((tmp_i = module_state_errno_get(3), tmp_i != k_module_errno_absent &&
            (tmp_i = module_state_errno_get(4), tmp_i != k_module_errno_absent)))) &&
          ((tmp_i = module_state_errno_get(5), tmp_i != k_module_errno_absent &&
           ((tmp_i = module_state_errno_get(6), tmp_i != k_module_errno_absent &&
            (tmp_i = module_state_errno_get(7), tmp_i != k_module_errno_absent)))))) &&
         ((tmp_i = module_state_errno_get(8), tmp_i != k_module_errno_absent &&
          (tmp_i = module_state_errno_get(9), tmp_i != k_module_errno_absent)))) {
        tmp_i = module_state_errno_get(10);
        duration_ms = 2000;
        if (tmp_i != k_module_errno_absent) {
          tip_text = TIPS_SETTING_ARMOR_CONFLICT;
          goto LAB_0041b69c;
        }
      }
      payload[0] = 0xff;
      protocol_sendcfg_receiver(cfg_buf,2,7,0x1f);
      protocol_sendcfg_attr(cfg_buf,1,0,0,0);
      protocol_sendcfg_version(cfg_buf,1);
      protocol_send(cfg_buf,k_cmd_armor_id_set,payload,1);
      UiTipsPic(page,TIPS_SETTING_ARMOR_ID_SUCCESS,&k_ui_tips_armor_id_success_pic,5000,1);
      armon_set_autoid_state(5);
      goto LAB_0041b6ac;
    }
    event_subscribe(ui_list_subs,k_cmd_imu_calib_start,0x12,0,imu_calib_ack_handle);
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_start,&payload_byte,1);
    tip_text = TIPS_COMPASS_CALIBRATING;
    duration_ms = 5000;
LAB_0041b69c:
    wait_key = 1;
  }
  UiTips(page,tip_text,duration_ms,wait_key);
LAB_0041b6ac:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}



/* ===== UNIT END 0041b408_FUN_0041b408 ===== */
/* ===== UNIT BEGIN 0041b6c8_UI_Init BYTES=10187 SHA256=0e202961b01b5994dc6feaef45c8e1d1dad4f6b66353d4ad884181a170651a26 ===== */
/* 0041b6c8 UI_Init */

void UI_Init(int game_area) /* game_area: 0 full menu / 1 game area */

{ extern void dbgv(const char*,unsigned); unsigned ra_exp;

  undefined4 lang_idx; /* language index */
  int tmp_i; /* robot type/line count scratch */
  undefined **p_page; /* page to register */
  char *parent_name; /* parent page name */
  undefined1 *line_name; /* line name */
  
  { __asm__ volatile("lw %0,236($30)":"=r"(ra_exp)); }
  g_ui_game_area_active = game_area != 0;
  lang_idx = sysparam_get_fun_en(2);
  language_update(lang_idx);
  if (game_area == 0) {
    UiPageRegister(&p_ui_page_main,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_real_time_data,"MainPage",0,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"RealTimeDataPage","Line 1",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"RealTimeDataPage","Line 2",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function,"RealTimeDataPage","Line 3",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_id_setup,"FunctionPage",
                   LINE_NAME_ROBOT_ID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_type_setup,"FunctionPage",LINE_NAME_ROBOT_TYPE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_module_setup,"FunctionPage",LINE_NAME_MODULE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_game_setup,"FunctionPage",LINE_NAME_GAME_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_wifi_setup,"FunctionPage",LINE_NAME_WIFI_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_language_setup,"FunctionPage",LINE_NAME_LANGUAGE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 8) {
      g_ui_page_debug_option_line_count = 8;
    }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 0x80) {
      g_ui_page_debug_option_line_count = 9;
    }
    UiPageRegister(&p_ui_page_debug_option,"FunctionPage",LINE_NAME_DEBUG_OPTIONS,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_read_version,"FunctionPage",LINE_NAME_READ_VERSION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_option,"FunctionPage",LINE_NAME_DEVELOPER_OPTION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_red_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_RED,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_blue_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_BLUE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_neutral_robot_id_setup,"RobotIDSetupPage",
                   LINE_NAME_ROBOT_NEUTRAL,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_ext_module_setup,"DebugOptionPage",LINE_NAME_EXT_MODULE_SETUP,1
                  ); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_inquire_ext_mon,"DebugOptionPage",LINE_NAME_EXT_MON_INQUIRE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_rfid_write,"DeveloperOptionPage",
                   LINE_NAME_RFID_WRITE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_vtm_code,"DeveloperOptionPage",LINE_NAME_VTM_COUNTRY_CODE
                   ,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_special_mode_code,"DeveloperOptionPage",
                   LINE_NAME_SPECIAL_MODE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_developer_coredump,"DeveloperOptionPage",LINE_NAME_COREDUMP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_cap_measure,"ModuleSetupPage",LINE_NAME_COREDUMP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_armor_id_setup,"ExtModuleSetupPage",LINE_NAME_ARMOR_ID_SETUP,1)
    ;
    UiPageRegister(&p_ui_page_shooter_setup,"ExtModuleSetupPage",LINE_NAME_SHOOTER_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_rfid_setup,"ExtModuleSetupPage",LINE_NAME_RFID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_cap_measure_info,"CapMeasurePage",
                   LINE_NAME_CAPACITANCE_MEASURE_INFO,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_rfid_write_red_setup,"RFIDSetupPage",
                   LINE_NAME_RFID_WRITE_RED_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_rfid_write_blue_setup,"RFIDSetupPage",
                   LINE_NAME_RFID_WRITE_BLUE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    p_page = &p_ui_page_rfid_write_icra_setup;
    parent_name = "RFIDSetupPage";
    line_name = LINE_NAME_RFID_WRITE_ICRA_SETUP;
  }
  else {
    if (game_area != 1) {
      g_ui_page_function_line_count = 8;
      return;
    }
    UiPageRegister(&p_ui_page_main,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_real_time_data,"MainPage",0,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"RealTimeDataPage","Line 1",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"RealTimeDataPage","Line 2",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_function_game,"RealTimeDataPage","Line 3",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_id_setup,"FunctionPage",
                   LINE_NAME_ROBOT_ID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_robot_type_setup,"FunctionPage",LINE_NAME_ROBOT_TYPE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_module_setup,"FunctionPage",LINE_NAME_MODULE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_wifi_setup_game,"FunctionPage",LINE_NAME_WIFI_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 8) {
      g_ui_page_debug_option_line_count = 3;
    }
    tmp_i = sysparam_get_robottype();
    if (tmp_i == 0x80) {
      g_ui_page_debug_option_line_count = 4;
    }
    UiPageRegister(&p_ui_page_debug_option_game,"FunctionPage",LINE_NAME_DEBUG_OPTIONS,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_read_version,"FunctionPage",LINE_NAME_READ_VERSION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_red_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_RED,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_blue_robot_id_setup,"RobotIDSetupPage",LINE_NAME_ROBOT_BLUE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&p_ui_page_neutral_robot_id_setup,"RobotIDSetupPage",
                   LINE_NAME_ROBOT_NEUTRAL,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    p_page = &p_ui_page_inquire_ext_mon;
    parent_name = "DebugOptionPage";
    line_name = LINE_NAME_EXT_MON_INQUIRE;
  }
  UiPageRegister(p_page,parent_name,line_name,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
  g_ui_page_function_line_count = 8;
  return;
}



/* ===== UNIT END 0041b6c8_UI_Init ===== */
/* ===== UNIT BEGIN 0041bcd8_UI_EnterGameArea BYTES=518 SHA256=cdf7a96f94c736e67102521a031aa3c9362064f11cec9ad849230a3c421f70fb ===== */
extern void dbgv(const char*,unsigned);
/* 0041bcd8 UI_EnterGameArea */

void UI_EnterGameArea(void)

{
  unsigned e_slot=0,e_ra0=0;
  { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv)); e_slot = spv + 44; e_ra0 = *(volatile unsigned *)e_slot; dbgv("ent_ra0",e_ra0); }
  UI_Init(1);
  if (*(volatile unsigned *)e_slot != e_ra0) { dbgv("ent_chg1",*(volatile unsigned *)e_slot); }
  UiPageResumeMain();
  if (*(volatile unsigned *)e_slot != e_ra0) { dbgv("ent_chg2",*(volatile unsigned *)e_slot); }
  return;
}



/* ===== UNIT END 0041bcd8_UI_EnterGameArea ===== */
/* ===== UNIT BEGIN 0041bd50_FUN_0041bd50 BYTES=6112 SHA256=1391e56c80d66eca119ae6571a9c8b08bd3985433e12b2ac422a4ab0522403d1 ===== */
extern void dbgv(const char*,unsigned);
/* 0041bd50 FUN_0041bd50 */

/* WARNING: Removing unreachable block (ram,0x0041c2d4) */

#define k_ui_key_short_enter 0x1000000
#define k_ui_key_short_esc 0x10000
#define k_ui_key_short_up 0x100
#define k_ui_key_short_down 1
#define k_ui_key_long_enter 0x2000000
#define k_ui_key_long_esc 0x20000
#define k_ui_key_long_up 0x200
#define k_ui_key_long_down 2
#define k_ui_key_idle_timeout 2999
#define k_ui_refresh_period_ticks 9
#define k_ui_watchdog_period_ticks 999
#define k_ui_loop_sleep_ms 10
void gui_loop(void) __asm__("FUN_0041bd50");
void gui_loop(void) /* main UI event loop */

{
  int fun_mask; /* cached function mask */
  uint key_val; /* raw key bitfield */
  int tmp_i; /* event/watchdog/strncmp scratch */
  undefined4 *cur_page; /* current page */
  ushort refresh_tick; /* refresh tick counter */
  char *page_name; /* page name string */
  ushort watchdog_tick; /* watchdog tick counter */
  uint atsha_err_count; /* atsha204 error count */
  
  fun_mask = sysparam_get_fun_mask();
  key_init();
  oled_enable();
  oled_init();
  UI_Init(0);
  event_subscriber_init(ui_info_subs,0);
  event_subscribe(ui_info_subs,0x1200,0x26,1,menu_get_speed_info_handle);
  event_subscribe(ui_info_subs,0x1700,0x25,5,menu_get_uwb_info_handle);
  event_subscribe(ui_info_subs,0x1204,0x1d,5,menu_get_angle_info_handle);
  event_subscribe(ui_info_subs,0x1416,0x92,1,menu_get_buff_info_handle);
  event_subscribe(ui_info_subs,0x39a0,0x23,0x10,menu_get_ext_mon_info_handle);
  event_subscribe(ui_info_subs,0x1a07,0x2d,1,menu_cap_info_push_handle);
  event_subscribe(ui_info_subs,0x1a08,0x31,4,menu_cap_rt_info_push_handle);
  event_subscriber_init(ui_list_subs,0);
  event_subscribe(ui_list_subs,0x80,0x29,0x10,0);
  event_unsubscribe(ui_list_subs,0x80);
  event_subscribe(ui_list_subs,0x1203,0x12,1,0);
  event_unsubscribe(ui_list_subs,0x1203);
  event_subscriber_init(atsha204_list_subs,0);
  event_subscribe(atsha204_list_subs,0x1408,0x12,2,atsha204a_get_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x1409,0x31,2,atsha204a_set_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x140a,0x12,2,atsha204a_get_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140b,0x112,2,atsha204a_set_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140c,0x12,2,atsha204a_lock_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x140d,0x12,2,atsha204a_lock_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140f,0x12,2,atsha204a_check_handle);
  event_subscribe(ui_info_subs,0x1410,0x12,2,gui_current_page_req_handle);
  cur_page = (undefined4 *)0x0;
  atsha_err_count = 0;
  watchdog_tick = 0;
  refresh_tick = 0;
  event_subscribe(ui_info_subs,0x1412,0x27,2,gui_set_page_handle);
  do {
    event_msg_process(ui_info_subs);
    event_msg_process(atsha204_list_subs);
    key_val = key_read();
    if (key_val == 0) {
      g_ui_key_idle_timer = g_ui_key_idle_timer + 1;
      if (k_ui_key_idle_timeout < g_ui_key_idle_timer) {
        g_ui_key_idle_timer = 0;
        tmp_i = UiPageCheckIsFirst();
        if (tmp_i == 0) {
          UiPageResumeMain();
        }
      }
    }
    else {
      g_ui_key_idle_timer = 0;
      if (cur_page != (undefined4 *)0x0) {
        if (((key_val & k_ui_key_short_enter) != 0) && ((code *)cur_page[0x67] != (code *)0x0)) {
          (*(code *)cur_page[0x67])(cur_page);
        }
        if (((key_val & k_ui_key_short_esc) != 0) && ((code *)cur_page[0x69] != (code *)0x0)) {
          (*(code *)cur_page[0x69])(cur_page);
        }
        if (((key_val & k_ui_key_short_up) != 0) && ((code *)cur_page[0x6b] != (code *)0x0)) {
          (*(code *)cur_page[0x6b])(cur_page);
        }
        if (((key_val & k_ui_key_short_down) != 0) && ((code *)cur_page[0x6d] != (code *)0x0)) {
          (*(code *)cur_page[0x6d])(cur_page);
        }
        if (((key_val & k_ui_key_long_enter) != 0) && ((code *)cur_page[0x66] != (code *)0x0)) {
          (*(code *)cur_page[0x66])(cur_page);
        }
        if (((key_val & k_ui_key_long_esc) != 0) && ((code *)cur_page[0x68] != (code *)0x0)) {
          (*(code *)cur_page[0x68])(cur_page);
        }
        if (((key_val & k_ui_key_long_up) != 0) && ((code *)cur_page[0x6a] != (code *)0x0)) {
          (*(code *)cur_page[0x6a])(cur_page);
        }
        if (((key_val & k_ui_key_long_down) != 0) && ((code *)cur_page[0x6c] != (code *)0x0)) {
          (*(code *)cur_page[0x6c])(cur_page);
        }
      }
      watchdog_tick = 0;
    }
    refresh_tick = refresh_tick + 1;
    if ((k_ui_refresh_period_ticks < refresh_tick) && (g_ui_refresh_stopped == '\0')) {
      cur_page = (undefined4 *)UiPageGetCurrent();
      dbgv("gui_p4",(unsigned)cur_page);
      if (cur_page != (undefined4 *)0x0) {
        tmp_i = sysparam_get_fun_mask();
        if (tmp_i != fun_mask) {
          page_name = (char *)*cur_page;
          fun_mask = tmp_i;
          if ((page_name != (char *)0x0) &&
             ((tmp_i = strncmp(page_name,"DebugOptionPage",0x10), tmp_i != 0 ||
              (tmp_i = strncmp(page_name,"MainPage",9), tmp_i != 0)))) {
            UiPageSetEvent(cur_page,1);
          }
        }
        dbgv("gui_cb65",(unsigned)cur_page[0x65]);
        (*(code *)cur_page[0x65])(cur_page);
      }
      refresh_tick = 0;
    }
    watchdog_tick = watchdog_tick + 1;
    if (k_ui_watchdog_period_ticks < watchdog_tick) {
      tmp_i = atsha204a_watchdog();
      if (tmp_i == 0) {
        atsha_err_count = 0;
        watchdog_tick = 0;
      }
      else {
        atsha_err_count = atsha_err_count + 1 & 0xffff;
        refresh_tick = 0;
        if (1 < atsha_err_count) {
          cur_page = (undefined4 *)UiPageGetCurrent();
      dbgv("gui_p4",(unsigned)cur_page);
          if (cur_page == (undefined4 *)0x0) {
            refresh_tick = 0;
          }
          else if (atsha_err_count % 10 == 0) {
            oled_clear(g_ui_oled_clear_mode);
            oled_refresh();
            g_ui_oled_clear_mode = g_ui_oled_clear_mode == '\0';
          }
        }
      }
    }
    sleepms(k_ui_loop_sleep_ms);
  } while( true );
}



/* ===== UNIT END 0041bd50_FUN_0041bd50 ===== */
/* ===== UNIT BEGIN 0041c330_gui_current_page_req_handle BYTES=1679 SHA256=221436fd5122603a6e58e35257536d35dbdc85de4c287c460b2c986a75e8802a ===== */
/* 0041c330 gui_current_page_req_handle */

#define k_ui_current_page_payload_size 0x1a6
#define k_ui_page_name_len 0x13
#define k_ui_page_name_stride 0x14
#define k_cmd_current_page_req 0x1411
void gui_current_page_req_handle(undefined4 ctx,int req) /* ctx: unused, req: current page request packet */

{
  undefined4 *cur_page; /* current page */
  int tmp_i; /* current page scratch */
  uint child_idx; /* child index */
  char *__dest;
  char page_name [20]; /* page name buffer */
  char children_text [400]; /* children names buffer */
  unsigned char __pad16[16]; unsigned char __frame[17];
#define selected_idx (*( undefined1 * )( __frame + 0 )) /* selected line index */
#define child_count (*( undefined1 * )( __frame + 1 )) /* child count */

  undefined1 cfg_buf [24]; /* protocol send config buffer */
  
  memset(page_name,0,k_ui_current_page_payload_size);
  __dest = children_text;
  cur_page = (undefined4 *)UiPageGetCurrent();
  strncpy(page_name,(char *)*cur_page,k_ui_page_name_len);
  for (child_idx = 0; tmp_i = UiPageGetCurrent(), child_idx < *(byte *)(tmp_i + 5); child_idx = child_idx + 1) {
    tmp_i = UiPageGetCurrent();
    strncpy(__dest,*(char **)(tmp_i + (child_idx + 4) * 4 + 4),k_ui_page_name_len);
    __dest = __dest + k_ui_page_name_stride;
  }
  tmp_i = UiPageGetCurrent();
  selected_idx = *(undefined1 *)(tmp_i + 4);
  tmp_i = UiPageGetCurrent();
  child_count = *(undefined1 *)(tmp_i + 5);
  protocol_sendcfg_receiver
            (cfg_buf,*(undefined1 *)(req + 8),*(byte *)(req + 9) >> 5,
             *(byte *)(req + 9) & 0x1f);
  protocol_send_v0(cfg_buf,k_cmd_current_page_req,page_name,k_ui_current_page_payload_size);
  return;
}



/* ===== UNIT END 0041c330_gui_current_page_req_handle ===== */
/* ===== UNIT BEGIN 0041c420_gui_set_page_handle BYTES=902 SHA256=eb9eda95271caaef0105227b1af7750bd7ee6abae1257096d4352515b9aa6084 ===== */
/* 0041c420 gui_set_page_handle */

#define k_cmd_set_page 0x1413
void gui_set_page_handle(undefined4 ctx,int req) /* ctx: unused, req: set page request packet */

{
  uint enter_rc; /* enter page return code */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[16];
#define rc_be (*( uint (*)[2] )( __frame + 0 )) /* big-endian return code */
  enter_rc = UiPageEnterPageLine(req + 0xf,*(undefined1 *)(req + 0x23),
                              *(undefined1 *)(req + 0x24));
  if (enter_rc == 0) {
    g_ui_key_idle_timer = 0;
  }
  rc_be[0] = enter_rc << 0x18 | enter_rc >> 0x18 | enter_rc >> 8 & 0xff00 | (enter_rc & 0xff00) << 8;
  protocol_sendcfg_receiver
            (cfg_buf,*(undefined1 *)(req + 8),*(byte *)(req + 9) >> 5,
             *(byte *)(req + 9) & 0x1f);
  protocol_send_v0(cfg_buf,k_cmd_set_page,rc_be,4);
  return;
}



/* ===== UNIT END 0041c420_gui_set_page_handle ===== */
/* ===== UNIT BEGIN 0041c588_key_timeout_reset BYTES=107 SHA256=1a1d381c916f26ee7d4d11ae934171541a788e6fc89870226fed1790e7fa24da ===== */
/* 0041c588 key_timeout_reset */

void key_timeout_reset(void)

{
  g_ui_key_idle_timer = 0;
  return;
}



/* ===== UNIT END 0041c588_key_timeout_reset ===== */
/* ===== UNIT BEGIN 0041c7f0_ui_lang_init_dynamicy_str BYTES=852 SHA256=183b5600e5143926c8039b3af819b80c87ae27ecf3c3fb2d334109bc26e0844a ===== */
/* 0041c7f0 ui_lang_init_dynamicy_str */

#define k_param_read_ok 0x94
#define k_dynamic_str_magic -0x78ed45ff
#define k_param_id_dynamic_str 0xb
#define k_dynamic_str_size 0x90
void ui_lang_init_dynamicy_str(void) /* loads the dynamic language string block once */

{
  int read_rc; /* param_read return code */
  unsigned char __pad16[16]; unsigned char __frame[164];
#define magic_word (*( int_u * )( __frame + 0 )) /* dynamic string magic word */
  undefined1 dyn_str_buf [148]; /* dynamic string buffer */
  
  if (dynamic_str_initflag == '\0') {
    read_rc = param_read(0,k_param_id_dynamic_str,0);
    if ((read_rc == k_param_read_ok) && (param_read(0,k_param_id_dynamic_str,&magic_word), magic_word == k_dynamic_str_magic)) {
      memcpy(dynamic_str,dyn_str_buf,k_dynamic_str_size);
    }
    dynamic_str_initflag = '\x01';
  }
  return;
}



/* ===== UNIT END 0041c7f0_ui_lang_init_dynamicy_str ===== */
/* ===== UNIT BEGIN 0041c880_ui_lang_load_dynamicy_str BYTES=4168 SHA256=136ba52c4589f3cdac5a396d229d3b1ec1cb474daa30a5182e2afb7e5aa90797 ===== */
/* 0041c880 ui_lang_load_dynamicy_str */

#define k_lang_robot_name_len 0x40
#define k_lang_short_name_len 0xc
void ui_lang_load_dynamicy_str(char lang_sel) /* lang_sel: 1 static Chinese, else dynamic strings */

{
  char *__src;
  
  if (dynamic_str_initflag == '\0') {
    ui_lang_init_dynamicy_str();
  }
  if (lang_sel == '\x01') {
    strncpy(LINE_NAME_ROBOT_TYPE_10,&DAT_0048934c,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_11,&DAT_00489364,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_12,&DAT_0048937c,k_lang_robot_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_X,&DAT_0048934c,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Y,&DAT_00489364,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Z,&DAT_0048937c,k_lang_short_name_len);
    strncpy(COMM_MODULE_EXT_A0,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A0,"0");
    strncpy(COMM_MODULE_EXT_A1,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A1,"1");
    strncpy(COMM_MODULE_EXT_A2,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A2,"2");
    strncpy(COMM_MODULE_EXT_A3,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A3,"3");
    strncpy(COMM_MODULE_EXT_A4,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A4,"4");
    strncpy(COMM_MODULE_EXT_A5,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A5,"5");
    strncpy(COMM_MODULE_EXT_A6,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A6,"6");
    strncpy(COMM_MODULE_EXT_B0,&DAT_004893ac,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B0,"0");
    strncpy(COMM_MODULE_EXT_B1,&DAT_004893ac,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B1,"1");
    strncpy(COMM_MODULE_EXT_B2,&DAT_004893ac,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B2,"2");
    strncpy(COMM_MODULE_EXT_C0,&DAT_004893c4,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C0,"0");
    strncpy(COMM_MODULE_EXT_C1,&DAT_004893c4,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C1,"1");
    __src = &DAT_004893c4;
  }
  else {
    strncpy(LINE_NAME_ROBOT_TYPE_10,"Robot  ",k_lang_robot_name_len);
    strncat(LINE_NAME_ROBOT_TYPE_10,dynamic_str,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_11,"Robot  ",k_lang_robot_name_len);
    strncat(LINE_NAME_ROBOT_TYPE_11,s_EquipY_00489358,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_12,"Robot  ",k_lang_robot_name_len);
    strncat(LINE_NAME_ROBOT_TYPE_12,s_EquipZ_00489370,k_lang_robot_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_X,dynamic_str,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Y,s_EquipY_00489358,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Z,s_EquipZ_00489370,k_lang_short_name_len);
    strncpy(COMM_MODULE_EXT_A0,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A0,"0");
    strncpy(COMM_MODULE_EXT_A1,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A1,"1");
    strncpy(COMM_MODULE_EXT_A2,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A2,"2");
    strncpy(COMM_MODULE_EXT_A3,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A3,"3");
    strncpy(COMM_MODULE_EXT_A4,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A4,"4");
    strncpy(COMM_MODULE_EXT_A5,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A5,"5");
    strncpy(COMM_MODULE_EXT_A6,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A6,"6");
    strncpy(COMM_MODULE_EXT_B0,&DAT_004893a0,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B0,"0");
    strncpy(COMM_MODULE_EXT_B1,&DAT_004893a0,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B1,"1");
    strncpy(COMM_MODULE_EXT_B2,&DAT_004893a0,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B2,"2");
    strncpy(COMM_MODULE_EXT_C0,&DAT_004893b8,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C0,"0");
    strncpy(COMM_MODULE_EXT_C1,&DAT_004893b8,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C1,"1");
    __src = &DAT_004893b8;
  }
  strncpy(COMM_MODULE_EXT_C2,__src,k_lang_short_name_len);
  strcat(COMM_MODULE_EXT_C2,"1");
  return;
}



/* ===== UNIT END 0041c880_ui_lang_load_dynamicy_str ===== */
/* ===== UNIT BEGIN 0041ce04_language_update BYTES=55685 SHA256=742a4bf959a3de508cbe32742b0071ea8f4b2bce6052d16c0b0ffcdd9759aedc ===== */
/* 0041ce04 language_update */

#define k_language_count 2
#define k_language_chinese 1
#define k_language_english 0
void language_update(byte language) /* language: 1 Chinese, otherwise English */

{
  undefined4 load_sel; /* language loader selector */
  
  if ((language < k_language_count) && (language == k_language_chinese)) {
    strcpy(LINE_NAME_SYSTEM_SETUP,p_lang_chinese_line_name_system_setup);
    strcpy(LINE_NAME_GAME_SETUP,p_lang_chinese_line_name_game_setup);
    strcpy(LINE_NAME_DEBUG_OPTIONS,p_lang_chinese_line_name_debug_options);
    strcpy(LINE_NAME_ROBOT_ID_SETUP,p_lang_chinese_line_name_robot_id_setup);
    strcpy(LINE_NAME_MODULE_SETUP,p_lang_chinese_line_name_module_setup);
    strcpy(LINE_NAME_ROBOT_TYPE_SETUP,p_lang_chinese_line_name_robot_type_setup);
    strcpy(LINE_NAME_ARMOR_ID_SETUP,p_lang_chinese_line_name_armor_id_setup);
    strcpy(LINE_NAME_READ_VERSION,p_lang_chinese_line_name_read_version);
    strcpy(LINE_NAME_SHOOTER_SETUP,p_lang_chinese_line_name_shooter_setup);
    strcpy(LINE_NAME_RFID_SETUP,p_lang_chinese_line_name_rfid_setup);
    strcpy(LINE_NAME_WIFI_SETUP,p_lang_chinese_line_name_wifi_setup);
    strcpy(LINE_NAME_EXT_MON_INQUIRE,p_lang_chinese_line_name_ext_mon_inquire);
    strcpy(LINE_NAME_SET_DISPLAY_VERSION,p_lang_chinese_line_name_set_display_version);
    strcpy(LINE_NAME_SET_DISPLAY_NAME,p_lang_chinese_line_name_set_display_name);
    strcpy(LINE_NAME_ROBOT_RED,p_lang_chinese_line_name_robot_red);
    strcpy(LINE_NAME_ROBOT_BLUE,p_lang_chinese_line_name_robot_blue);
    strcpy(LINE_NAME_ROBOT_NEUTRAL,p_lang_chinese_line_name_robot_neutral);
    strcpy(LINE_NAME_ROBOT_ID_RED_1,p_lang_chinese_line_name_robot_id_red_1);
    strcpy(LINE_NAME_ROBOT_ID_RED_2,p_lang_chinese_line_name_robot_id_red_2);
    strcpy(LINE_NAME_ROBOT_ID_RED_3,p_lang_chinese_line_name_robot_id_red_3);
    strcpy(LINE_NAME_ROBOT_ID_RED_4,p_lang_chinese_line_name_robot_id_red_4);
    strcpy(LINE_NAME_ROBOT_ID_RED_5,p_lang_chinese_line_name_robot_id_red_5);
    strcpy(LINE_NAME_ROBOT_ID_RED_6,p_lang_chinese_line_name_robot_id_red_6);
    strcpy(LINE_NAME_ROBOT_ID_RED_7,p_lang_chinese_line_name_robot_id_red_7);
    strcpy(LINE_NAME_ROBOT_ID_RED_8,p_lang_chinese_line_name_robot_id_red_8);
    strcpy(LINE_NAME_ROBOT_ID_RED_9,p_lang_chinese_line_name_robot_id_red_9);
    strcpy(LINE_NAME_ROBOT_ID_RED_10,p_lang_chinese_line_name_robot_id_red_10);
    strcpy(LINE_NAME_ROBOT_ID_RED_11,p_lang_chinese_line_name_robot_id_red_11);
    strcpy(LINE_NAME_ROBOT_ID_RED_12,p_lang_chinese_line_name_robot_id_red_12);
    strcpy(LINE_NAME_ROBOT_ID_RED_13,p_lang_chinese_line_name_robot_id_red_13);
    strcpy(LINE_NAME_ROBOT_ID_RED_14,p_lang_chinese_line_name_robot_id_red_14);
    strcpy(LINE_NAME_ROBOT_ID_RED_15,p_lang_chinese_line_name_robot_id_red_15);
    strcpy(LINE_NAME_ROBOT_ID_RED_16,p_lang_chinese_line_name_robot_id_red_16);
    strcpy(LINE_NAME_ROBOT_ID_RED_17,p_lang_chinese_line_name_robot_id_red_17);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_1,p_lang_chinese_line_name_robot_id_blue_1);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_2,p_lang_chinese_line_name_robot_id_blue_2);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_3,p_lang_chinese_line_name_robot_id_blue_3);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_4,p_lang_chinese_line_name_robot_id_blue_4);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_5,p_lang_chinese_line_name_robot_id_blue_5);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_6,p_lang_chinese_line_name_robot_id_blue_6);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_7,p_lang_chinese_line_name_robot_id_blue_7);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_8,p_lang_chinese_line_name_robot_id_blue_8);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_9,p_lang_chinese_line_name_robot_id_blue_9);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_10,p_lang_chinese_line_name_robot_id_blue_10);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_11,p_lang_chinese_line_name_robot_id_blue_11);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_12,p_lang_chinese_line_name_robot_id_blue_12);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_13,p_lang_chinese_line_name_robot_id_blue_13);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_14,p_lang_chinese_line_name_robot_id_blue_14);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_15,p_lang_chinese_line_name_robot_id_blue_15);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_16,p_lang_chinese_line_name_robot_id_blue_16);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_17,p_lang_chinese_line_name_robot_id_blue_17);
    strcpy(LINE_NAME_ROBOT_TYPE_1,p_lang_chinese_line_name_robot_type_1);
    strcpy(LINE_NAME_ROBOT_TYPE_2,p_lang_chinese_line_name_robot_type_2);
    strcpy(LINE_NAME_ROBOT_TYPE_3,p_lang_chinese_line_name_robot_type_3);
    strcpy(LINE_NAME_ROBOT_TYPE_4,p_lang_chinese_line_name_robot_type_4);
    strcpy(LINE_NAME_ROBOT_TYPE_5,p_lang_chinese_line_name_robot_type_5);
    strcpy(LINE_NAME_ROBOT_TYPE_6,p_lang_chinese_line_name_robot_type_6);
    strcpy(LINE_NAME_ROBOT_TYPE_7,p_lang_chinese_line_name_robot_type_7);
    strcpy(LINE_NAME_ROBOT_TYPE_8,p_lang_chinese_line_name_robot_type_8);
    strcpy(LINE_NAME_ROBOT_TYPE_9,p_lang_chinese_line_name_robot_type_9);
    strcpy(LINE_NAME_ROBOT_TYPE_10,p_lang_chinese_line_name_robot_type_10);
    strcpy(LINE_NAME_ROBOT_TYPE_11,p_lang_chinese_line_name_robot_type_11);
    strcpy(LINE_NAME_ROBOT_TYPE_12,p_lang_chinese_line_name_robot_type_12);
    strcpy(LINE_NAME_ARMOR_ID_RESET,p_lang_chinese_line_name_armor_id_reset);
    strcpy(LINE_NAME_ARMOR_ID_0,p_lang_chinese_line_name_armor_id_0);
    strcpy(LINE_NAME_ARMOR_ID_1,p_lang_chinese_line_name_armor_id_1);
    strcpy(LINE_NAME_ARMOR_ID_2,p_lang_chinese_line_name_armor_id_2);
    strcpy(LINE_NAME_ARMOR_ID_3,p_lang_chinese_line_name_armor_id_3);
    strcpy(LINE_NAME_ARMOR_ID_4,p_lang_chinese_line_name_armor_id_4);
    strcpy(LINE_NAME_ARMOR_ID_5,p_lang_chinese_line_name_armor_id_5);
    strcpy(LINE_NAME_ARMOR_ID_6,p_lang_chinese_line_name_armor_id_6);
    strcpy(LINE_NAME_ARMOR_ID_7,p_lang_chinese_line_name_armor_id_7);
    strcpy(LINE_NAME_ARMOR_ID_8,p_lang_chinese_line_name_armor_id_8);
    strcpy(LINE_NAME_ARMOR_ID_9,p_lang_chinese_line_name_armor_id_9);
    strcpy(LINE_NAME_ARMOR_ID_RAND,p_lang_chinese_line_name_armor_id_rand);
    strcpy(LINE_NAME_SHOOTER_COMPASS_CALIB,p_lang_chinese_line_name_shooter_compass_calib);
    strcpy(LINE_NAME_SHOOTER_SET_ID,p_lang_chinese_line_name_shooter_set_id);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE,p_lang_chinese_line_name_capacitance_measure);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE_START,p_lang_chinese_line_name_capacitance_measure_start);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE_STOP,p_lang_chinese_line_name_capacitance_measure_stop);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE_INFO,p_lang_chinese_line_name_capacitance_measure_info);
    strcpy(LINE_NAME_RFID_WRITE_SETUP,p_lang_chinese_line_name_rfid_write_setup);
    strcpy(LINE_NAME_RFID_WRITE_RED_SETUP,p_lang_chinese_line_name_rfid_write_red_setup);
    strcpy(LINE_NAME_RFID_WRITE_BLUE_SETUP,p_lang_chinese_line_name_rfid_write_blue_setup);
    strcpy(LINE_NAME_RFID_WRITE_ICRA_SETUP,p_lang_chinese_line_name_rfid_write_icra_setup);
    strcpy(LINE_NAME_RFID_WRITE_OPERATE,p_lang_chinese_line_name_rfid_write_operate);
    strcpy(LINE_NAME_RFID_WRITE_TYPE,p_lang_chinese_line_name_rfid_write_type);
    strcpy(LINE_NAME_RFID_WRITE_AREA,p_lang_chinese_line_name_rfid_write_area);
    strcpy(LINE_NAME_RFID_WRITE_ID,p_lang_chinese_line_name_rfid_write_id);
    strcpy(LINE_NAME_RFID_WRITE_SUBID,p_lang_chinese_line_name_rfid_write_subid);
    strcpy(LINE_NAME_RFID_WRITE_DATA2,p_lang_chinese_line_name_rfid_write_data2);
    strcpy(LINE_NAME_RFID_WRITE_DATA3,p_lang_chinese_line_name_rfid_write_data3);
    strcpy(LINE_NAME_RFID_WRITE_DATA4,p_lang_chinese_line_name_rfid_write_data4);
    strcpy(LINE_NAME_RFID_WRITE_DATA5,p_lang_chinese_line_name_rfid_write_data5);
    strcpy(LINE_NAME_RFID_CARD_BASE_ZONE_0,p_lang_chinese_line_name_rfid_card_base_zone_0);
    strcpy(LINE_NAME_RFID_CARD_BASE_ZONE_1,p_lang_chinese_line_name_rfid_card_base_zone_1);
    strcpy(LINE_NAME_RFID_CARD_BASE_ZONE_2,p_lang_chinese_line_name_rfid_card_base_zone_2);
    strcpy(LINE_NAME_RFID_CARD_POWER_RUNE,p_lang_chinese_line_name_rfid_card_power_rune);
    strcpy(LINE_NAME_RFID_CARD_ELEVATED_GROUND,p_lang_chinese_line_name_rfid_card_elevated_ground);
    strcpy(LINE_NAME_RFID_CARD_LAUNCH_RAMP_START,p_lang_chinese_line_name_rfid_card_launch_ramp_start);
    strcpy(LINE_NAME_RFID_CARD_LAUNCH_RAMP_END,p_lang_chinese_line_name_rfid_card_launch_ramp_end);
    strcpy(LINE_NAME_RFID_CARD_OUTPOST_ZONE,p_lang_chinese_line_name_rfid_card_outpost_zone);
    strcpy(LINE_NAME_RFID_CARD_RESOURCE_ISLAND,p_lang_chinese_line_name_rfid_card_resource_island);
    strcpy(LINE_NAME_RFID_CARD_RESTORATION_LEFT,p_lang_chinese_line_name_rfid_card_restoration_left);
    strcpy(LINE_NAME_RFID_CARD_RESTORATION_RIGHT,p_lang_chinese_line_name_rfid_card_restoration_right);
    strcpy(LINE_NAME_RFID_CARD_RESTORATION_OUTSIDE,p_lang_chinese_line_name_rfid_card_restoration_outside);
    strcpy(LINE_NAME_RFID_CARD_ICRA_1,p_lang_chinese_line_name_rfid_card_icra_1);
    strcpy(LINE_NAME_RFID_CARD_ICRA_2,p_lang_chinese_line_name_rfid_card_icra_2);
    strcpy(LINE_NAME_RFID_CARD_ICRA_3,p_lang_chinese_line_name_rfid_card_icra_3);
    strcpy(LINE_NAME_RFID_CARD_ICRA_4,p_lang_chinese_line_name_rfid_card_icra_4);
    strcpy(LINE_NAME_RFID_CARD_ICRA_5,p_lang_chinese_line_name_rfid_card_icra_5);
    strcpy(LINE_NAME_RFID_CARD_ICRA_6,p_lang_chinese_line_name_rfid_card_icra_6);
    strcpy(LINE_NAME_RFID_CARD_ENGINEER,p_lang_chinese_line_name_rfid_card_engineer);
    strcpy(LINE_NAME_WIFI_SCAN,p_lang_chinese_line_name_wifi_scan);
    strcpy(LINE_NAME_WIFI_FORGET,p_lang_chinese_line_name_wifi_forget);
    strcpy(LINE_NAME_WIFI_INFO,p_lang_chinese_line_name_wifi_info);
    strcpy(LINE_NAME_WIFI_GAMEAP,p_lang_chinese_line_name_wifi_gameap);
    strcpy(LINE_NAME_WIFI_READYAP,p_lang_chinese_line_name_wifi_readyap);
    strcpy(LINE_NAME_READ_VER_MC,p_lang_chinese_line_name_read_ver_mc);
    strcpy(LINE_NAME_READ_VER_ARMOR,p_lang_chinese_line_name_read_ver_armor);
    strcpy(LINE_NAME_READ_VER_POWER,p_lang_chinese_line_name_read_ver_power);
    strcpy(LINE_NAME_READ_VER_SHOOTER,p_lang_chinese_line_name_read_ver_shooter);
    strcpy(LINE_NAME_READ_VER_RFID,p_lang_chinese_line_name_read_ver_rfid);
    strcpy(LINE_NAME_READ_VER_LIGHT_BAR,p_lang_chinese_line_name_read_ver_light_bar);
    strcpy(LINE_NAME_READ_VER_CAMERA,p_lang_chinese_line_name_read_ver_camera);
    strcpy(LINE_NAME_READ_VER_LOCATOR,p_lang_chinese_line_name_read_ver_locator);
    strcpy(LINE_NAME_READ_VER_CAPACITANCE,p_lang_chinese_line_name_read_ver_capacitance);
    strcpy(LINE_NAME_READ_VER_EXT_A,p_lang_chinese_line_name_read_ver_ext_a);
    strcpy(LINE_NAME_READ_VER_EXT_B,p_lang_chinese_line_name_read_ver_ext_b);
    strcpy(LINE_NAME_READ_VER_EXT_C,p_lang_chinese_line_name_read_ver_ext_c);
    strcpy(LINE_NAME_RESET_HP,p_lang_chinese_line_name_reset_hp);
    strcpy(LINE_NAME_MAX_HP,p_lang_chinese_line_name_max_hp);
    strcpy(LINE_NAME_MAX_POWER,p_lang_chinese_line_name_max_power);
    strcpy(LINE_NAME_MAX_SPEED0,p_lang_chinese_line_name_max_speed0);
    strcpy(LINE_NAME_MAX_SPEED1,p_lang_chinese_line_name_max_speed1);
    strcpy(LINE_NAME_MAX_HEAT0,p_lang_chinese_line_name_max_heat0);
    strcpy(LINE_NAME_MAX_HEAT1,p_lang_chinese_line_name_max_heat1);
    strcpy(LINE_NAME_MAX_HP_PREFIX,p_lang_chinese_line_name_max_hp_prefix);
    strcpy(LINE_NAME_MAX_POWER_PREFIX,p_lang_chinese_line_name_max_power_prefix);
    strcpy(LINE_NAME_MAX_SPEED0_PREFIX,p_lang_chinese_line_name_max_speed0_prefix);
    strcpy(LINE_NAME_MAX_SPEED1_PREFIX,p_lang_chinese_line_name_max_speed1_prefix);
    strcpy(LINE_NAME_MAX_HEAT0_PREFIX,p_lang_chinese_line_name_max_heat0_prefix);
    strcpy(LINE_NAME_MAX_HEAT1_PREFIX,p_lang_chinese_line_name_max_heat1_prefix);
    strcpy(LINE_NAME_IGNORE_CUR_OFFLINE,p_lang_chinese_line_name_ignore_cur_offline);
    strcpy(LINE_NAME_IGNORE_ALL_OFFLINE,p_lang_chinese_line_name_ignore_all_offline);
    strcpy(LINE_NAME_FUNCTION_MASK,p_lang_chinese_line_name_function_mask);
    strcpy(LINE_NAME_MODULE_ERRNO,p_lang_chinese_line_name_module_errno);
    strcpy(LINE_NAME_ALL_LIGHT_CONTROL,p_lang_chinese_line_name_all_light_control);
    strcpy(LINE_NAME_BULLET_TEST,p_lang_chinese_line_name_bullet_test);
    strcpy(LINE_NAME_EXT_SPEED_MON,p_lang_chinese_line_name_ext_speed_mon);
    strcpy(LINE_NAME_EXT_MODULE_SETUP,p_lang_chinese_line_name_ext_module_setup);
    strcpy(LINE_NAME_LANGUAGE_SETUP,p_lang_chinese_line_name_language_setup);
    strcpy(LINE_NAME_BASE_SHIELD_CTRL,p_lang_chinese_line_name_base_shield_ctrl);
    strcpy(LINE_NAME_OFFLINE_MODE,p_lang_chinese_line_name_offline_mode);
    strcpy(LINE_NAME_AUTO_CAMERA_CHAN,p_lang_chinese_line_name_auto_camera_chan);
    strcpy(LINE_NAME_LANGUAGE_ENGLISH,p_lang_chinese_line_name_language_english);
    strcpy(LINE_NAME_LANGUAGE_CHINESE,p_lang_chinese_line_name_language_chinese);
    strcpy(LINE_NAME_OPTION_ENABLE,p_lang_chinese_line_name_option_enable);
    strcpy(LINE_NAME_OPTION_DISABLE,p_lang_chinese_line_name_option_disable);
    strcpy(LINE_NAME_DEVELOPER_OPTION,p_lang_chinese_line_name_developer_option);
    strcpy(LINE_NAME_VTM_COUNTRY_CODE,p_lang_chinese_line_name_vtm_country_code);
    strcpy(LINE_NAME_SPECIAL_MODE,p_lang_chinese_line_name_special_mode);
    strcpy(LINE_NAME_COREDUMP,p_lang_chinese_line_name_coredump);
    strcpy(LINE_NAME_CARD_TYPE_SET,p_lang_chinese_line_name_card_type_set);
    strcpy(LINE_NAME_CARD_AREA_SET,p_lang_chinese_line_name_card_area_set);
    strcpy(LINE_NAME_CARD_ID_SET,p_lang_chinese_line_name_card_id_set);
    strcpy(LINE_NAME_CARD_SUBID_SET,p_lang_chinese_line_name_card_subid_set);
    strcpy(LINE_NAME_SET_TO_CHINA_LEGAL,p_lang_chinese_line_name_set_to_china_legal);
    strcpy(LINE_NAME_SET_TO_CHINA_ILLEGAL,p_lang_chinese_line_name_set_to_china_illegal);
    strcpy(LINE_NAME_SET_TO_JAPAN,p_lang_chinese_line_name_set_to_japan);
    strcpy(LINE_NAME_SET_TO_INACTIVATED,p_lang_chinese_line_name_set_to_inactivated);
    strcpy(LINE_NAME_GAME,p_lang_chinese_line_name_game);
    strcpy(LINE_NAME_READY,p_lang_chinese_line_name_ready);
    strcpy(LINE_NAME_VTM_READY,p_lang_chinese_line_name_vtm_ready);
    strcpy(LINE_NAME_UNOFFICIAL_GAME,p_lang_chinese_line_name_unofficial_game);
    strcpy(LINE_NAME_UNOFFICIAL_READY,p_lang_chinese_line_name_unofficial_ready);
    strcpy(LINE_NAME_UNOFFICIAL_VTM_READY,p_lang_chinese_line_name_unofficial_vtm_ready);
    strcpy(LINE_NAME_COREDUMP_ENBALE,p_lang_chinese_line_name_coredump_enbale);
    strcpy(LINE_NAME_COREDUMP_CLEAR,p_lang_chinese_line_name_coredump_clear);
    strcpy(LINE_NAME_COREDUMP_TEST,p_lang_chinese_line_name_coredump_test);
    strcpy(COREDUMP_PAGE_USEAGE,p_lang_chinese_coredump_page_useage);
    strcpy(COREDUMP_PAGE_USEAGE2,p_lang_chinese_coredump_page_useage2);
    strcpy(CAP_INFO_PAGE_TIME,p_lang_chinese_cap_info_page_time);
    strcpy(CAP_INFO_PAGE_ENERGY,p_lang_chinese_cap_info_page_energy);
    strcpy(CAP_INFO_PAGE_VOLTAGE,p_lang_chinese_cap_info_page_voltage);
    strcpy(CAP_INFO_PAGE_CURRENT,p_lang_chinese_cap_info_page_current);
    strcpy(CAP_INFO_PAGE_CAP,p_lang_chinese_cap_info_page_cap);
    strcpy(CAP_INFO_PAGE_CHARGE,p_lang_chinese_cap_info_page_charge);
    strcpy(TIPS_SETUP_SUCCESS,p_lang_chinese_tips_setup_success);
    strcpy(TIPS_SETUP_FAIL,p_lang_chinese_tips_setup_fail);
    strcpy(TIPS_COMPASS_CALIBRATING,p_lang_chinese_tips_compass_calibrating);
    strcpy(TIPS_COMPASS_CALIB_TIME_LEFT,p_lang_chinese_tips_compass_calib_time_left);
    strcpy(TIPS_UPDATING,p_lang_chinese_tips_updating);
    strcpy(TIPS_REBOOT,p_lang_chinese_tips_reboot);
    strcpy(TIPS_OLED_RESET,p_lang_chinese_tips_oled_reset);
    strcpy(TIPS_MODULE_NOT_FOUND,p_lang_chinese_tips_module_not_found);
    strcpy(TIPS_FOR_READ_VERSION,p_lang_chinese_tips_for_read_version);
    strcpy(TIPS_SETTING_MAX_POWER_SUCCESS,p_lang_chinese_tips_setting_max_power_success);
    strcpy(TIPS_SETTING_MAX_SPEED_SUCCESS,p_lang_chinese_tips_setting_max_speed_success);
    strcpy(TIPS_SETTING_MAX_HEAT_SUCCESS,p_lang_chinese_tips_setting_max_heat_success);
    strcpy(TIPS_SETTING_MAX_HP_SUCCESS,p_lang_chinese_tips_setting_max_hp_success);
    strcpy(TIPS_RESET_HP_SUCCESS,p_lang_chinese_tips_reset_hp_success);
    strcpy(TIPS_SAVE_PARAM_SUCCESS,p_lang_chinese_tips_save_param_success);
    strcpy(TIPS_IGNORE_OFFLINE_MODULE,p_lang_chinese_tips_ignore_offline_module);
    strcpy(TIPS_SETTING_ARMOR_ID_SUCCESS,p_lang_chinese_tips_setting_armor_id_success);
    strcpy(TIPS_SETTING_ARMOR_CONFLICT,p_lang_chinese_tips_setting_armor_conflict);
    strcpy(TIPS_SPEED_MON_CAL_SUCCESS,p_lang_chinese_tips_speed_mon_cal_success);
    strcpy(TIPS_SPEED_MON_CAL_FAIL,p_lang_chinese_tips_speed_mon_cal_fail);
    strcpy(TIPS_SPEED_MON_CAL_TIMEOUT,p_lang_chinese_tips_speed_mon_cal_timeout);
    strcpy(TIPS_SETTING_SPEED_MON_ID_SUCCESS,p_lang_chinese_tips_setting_speed_mon_id_success);
    strcpy(TIPS_WIFI_CONNECT_TIMEOUT,p_lang_chinese_tips_wifi_connect_timeout);
    strcpy(TIPS_WIFI_SCANNING,p_lang_chinese_tips_wifi_scanning);
    strcpy(TIPS_WIFI_SSID_ILLEGAL,p_lang_chinese_tips_wifi_ssid_illegal);
    strcpy(TIPS_WIFI_CONNECT_SUCCESS,p_lang_chinese_tips_wifi_connect_success);
    strcpy(TIPS_WIFI_CONNECTING,p_lang_chinese_tips_wifi_connecting);
    strcpy(TIPS_WIFI_CONNECT_LAST,p_lang_chinese_tips_wifi_connect_last);
    strcpy(TIPS_WIFI_REMEMBER_SSID_SUCCESS,p_lang_chinese_tips_wifi_remember_ssid_success);
    strcpy(TIPS_WIFI_SCAN_TIMEOUT,p_lang_chinese_tips_wifi_scan_timeout);
    strcpy(TIPS_WIFI_FORGET_SUCCESS,p_lang_chinese_tips_wifi_forget_success);
    strcpy(TIPS_NOT_EXCEPT_MODULE,p_lang_chinese_tips_not_except_module);
    strcpy(TIPS_ALL_LIGHT_ON,p_lang_chinese_tips_all_light_on);
    strcpy(TIPS_ALL_LIGHT_OFF,p_lang_chinese_tips_all_light_off);
    strcpy(TIPS_SPEED_MON_LIGHT_ON,p_lang_chinese_tips_speed_mon_light_on);
    strcpy(TIPS_SPEED_MON_LIGHT_OFF,p_lang_chinese_tips_speed_mon_light_off);
    strcpy(TIPS_BASE_SHIELD_TURN_ON,p_lang_chinese_tips_base_shield_turn_on);
    strcpy(TIPS_BASE_SHIELD_TURN_OFF,p_lang_chinese_tips_base_shield_turn_off);
    strcpy(TIPS_COMMAND_SENT,p_lang_chinese_tips_command_sent);
    strcpy(MAIN_PAGE_WIFI_CONNECTING,p_lang_chinese_main_page_wifi_connecting);
    strcpy(MAIN_PAGE_LOGGING_IN,p_lang_chinese_main_page_logging_in);
    strcpy(MAIN_PAGE_SINGLE_MODULE_STRFMT,p_lang_chinese_main_page_single_module_strfmt);
    strcpy(MAIN_PAGE_MUTI_MODULE_STRFMT,p_lang_chinese_main_page_muti_module_strfmt);
    strcpy(MAIN_PAGE_MODULE_FAULT,p_lang_chinese_main_page_module_fault);
    strcpy(MAIN_PAGE_MODULE_OFFLINE_STRFMT,p_lang_chinese_main_page_module_offline_strfmt);
    strcpy(MAIN_PAGE_MODULE_FAULT_STRFMT,p_lang_chinese_main_page_module_fault_strfmt);
    strcpy(REAL_TIME_PAGE_17MM_RS,p_lang_chinese_real_time_page_17mm_rs);
    strcpy(REAL_TIME_PAGE_17MM_RH,p_lang_chinese_real_time_page_17mm_rh);
    strcpy(REAL_TIME_PAGE_17MM_RF,p_lang_chinese_real_time_page_17mm_rf);
    strcpy(REAL_TIME_PAGE_RP,p_lang_chinese_real_time_page_rp);
    strcpy(REAL_TIME_PAGE_RPB,p_lang_chinese_real_time_page_rpb);
    strcpy(REAL_TIME_PAGE_RHP,p_lang_chinese_real_time_page_rhp);
    strcpy(REAL_TIME_PAGE_POSITION,p_lang_chinese_real_time_page_position);
    strcpy(REAL_TIME_PAGE_42MM_RGS,p_lang_chinese_real_time_page_42mm_rgs);
    strcpy(REAL_TIME_PAGE_42MM_RGH,p_lang_chinese_real_time_page_42mm_rgh);
    strcpy(REAL_TIME_PAGE_42MM_RGF,p_lang_chinese_real_time_page_42mm_rgf);
    strcpy(REAL_TIME_PAGE_VERSION,p_lang_chinese_real_time_page_version);
    strcpy(REAL_TIME_PAGE_WIFI_READY,p_lang_chinese_real_time_page_wifi_ready);
    strcpy(REAL_TIME_PAGE_WIFI_GAME,p_lang_chinese_real_time_page_wifi_game);
    strcpy(REAL_TIME_PAGE_WIFI_CUSTOMER,p_lang_chinese_real_time_page_wifi_customer);
    strcpy(REAL_TIME_PAGE_WIFI_UNKNOWN,p_lang_chinese_real_time_page_wifi_unknown);
    strcpy(REAL_TIME_PAGE_OFFLINE_MODE,p_lang_chinese_real_time_page_offline_mode);
    strcpy(REAL_TIME_PAGE_BUFF_INFO_FMT,p_lang_chinese_real_time_page_buff_info_fmt);
    strcpy(REAL_TIME_PAGE_BUFF_INFO_GETTING,p_lang_chinese_real_time_page_buff_info_getting);
    strcpy(REAL_TIME_PAGE_BUFF_INFO_NONE,p_lang_chinese_real_time_page_buff_info_none);
    strcpy(REAL_TIME_PAGE_NOT_CONNECTED,p_lang_chinese_real_time_page_not_connected);
    strcpy(REAL_TIME_PAGE_AP_CONNECTED_FMT,p_lang_chinese_real_time_page_ap_connected_fmt);
    strcpy(REAL_TIME_PAGE_AP_CONNECTING_FMT,p_lang_chinese_real_time_page_ap_connecting_fmt);
    strcpy(REAL_TIME_PAGE_AP_AUTH_FAILED,p_lang_chinese_real_time_page_ap_auth_failed);
    strcpy(REAL_TIME_PAGE_AP_IN_AUTH,p_lang_chinese_real_time_page_ap_in_auth);
    strcpy(REAL_TIME_PAGE_AP_IP_GET_FAILED,p_lang_chinese_real_time_page_ap_ip_get_failed);
    strcpy(REAL_TIME_PAGE_SERVER_NOT_LOGGED,p_lang_chinese_real_time_page_server_not_logged);
    strcpy(REAL_TIME_PAGE_SERVER_CANT_FOUND,p_lang_chinese_real_time_page_server_cant_found);
    strcpy(REAL_TIME_PAGE_SERVER_CONNECT_LOST,p_lang_chinese_real_time_page_server_connect_lost);
    strcpy(REAL_TIME_PAGE_SERVER_LOGIN_DENY,p_lang_chinese_real_time_page_server_login_deny);
    strcpy(REAL_TIME_PAGE_SERVER_LOGIN_CONFLICT,p_lang_chinese_real_time_page_server_login_conflict);
    strcpy(REAL_TIME_PAGE_SERVER_LOGGED,p_lang_chinese_real_time_page_server_logged);
    strcpy(REAL_TIME_PAGE_BASE_SHILED,p_lang_chinese_real_time_page_base_shiled);
    strcpy(REAL_TIME_PAGE_EXT_SPEED_MON_INFO,p_lang_chinese_real_time_page_ext_speed_mon_info);
    strcpy(COMM_ROBOT_TYPE_STANDARD,p_lang_chinese_comm_robot_type_standard);
    strcpy(COMM_ROBOT_TYPE_HERO,p_lang_chinese_comm_robot_type_hero);
    strcpy(COMM_ROBOT_TYPE_ENGINEER,p_lang_chinese_comm_robot_type_engineer);
    strcpy(COMM_ROBOT_TYPE_SENTRY,p_lang_chinese_comm_robot_type_sentry);
    strcpy(COMM_ROBOT_TYPE_AERIAL,p_lang_chinese_comm_robot_type_aerial);
    strcpy(COMM_ROBOT_TYPE_BASE,p_lang_chinese_comm_robot_type_base);
    strcpy(COMM_ROBOT_TYPE_DARTLAUNCH,p_lang_chinese_comm_robot_type_dartlaunch);
    strcpy(COMM_ROBOT_TYPE_RADAR,p_lang_chinese_comm_robot_type_radar);
    strcpy(COMM_ROBOT_TYPE_OUTPOST,p_lang_chinese_comm_robot_type_outpost);
    strcpy(COMM_ROBOT_TYPE_EQUIPMENT_X,p_lang_chinese_comm_robot_type_equipment_x);
    strcpy(COMM_ROBOT_TYPE_EQUIPMENT_Y,p_lang_chinese_comm_robot_type_equipment_y);
    strcpy(COMM_ROBOT_TYPE_EQUIPMENT_Z,p_lang_chinese_comm_robot_type_equipment_z);
    strcpy(COMM_ROBOT_INVAILID,p_lang_chinese_comm_robot_invailid);
    strcpy(COMM_ROBOT_ID_RED1,p_lang_chinese_comm_robot_id_red1);
    strcpy(COMM_ROBOT_ID_RED2,p_lang_chinese_comm_robot_id_red2);
    strcpy(COMM_ROBOT_ID_RED3,p_lang_chinese_comm_robot_id_red3);
    strcpy(COMM_ROBOT_ID_RED4,p_lang_chinese_comm_robot_id_red4);
    strcpy(COMM_ROBOT_ID_RED5,p_lang_chinese_comm_robot_id_red5);
    strcpy(COMM_ROBOT_ID_RED6,p_lang_chinese_comm_robot_id_red6);
    strcpy(COMM_ROBOT_ID_RED7,p_lang_chinese_comm_robot_id_red7);
    strcpy(COMM_ROBOT_ID_RED8,p_lang_chinese_comm_robot_id_red8);
    strcpy(COMM_ROBOT_ID_RED9,p_lang_chinese_comm_robot_id_red9);
    strcpy(COMM_ROBOT_ID_RED10,p_lang_chinese_comm_robot_id_red10);
    strcpy(COMM_ROBOT_ID_RED11,p_lang_chinese_comm_robot_id_red11);
    strcpy(COMM_ROBOT_ID_RED12,p_lang_chinese_comm_robot_id_red12);
    strcpy(COMM_ROBOT_ID_RED13,p_lang_chinese_comm_robot_id_red13);
    strcpy(COMM_ROBOT_ID_RED14,p_lang_chinese_comm_robot_id_red14);
    strcpy(COMM_ROBOT_ID_RED15,p_lang_chinese_comm_robot_id_red15);
    strcpy(COMM_ROBOT_ID_RED16,p_lang_chinese_comm_robot_id_red16);
    strcpy(COMM_ROBOT_ID_RED17,p_lang_chinese_comm_robot_id_red17);
    strcpy(COMM_ROBOT_ID_BLUE1,p_lang_chinese_comm_robot_id_blue1);
    strcpy(COMM_ROBOT_ID_BLUE2,p_lang_chinese_comm_robot_id_blue2);
    strcpy(COMM_ROBOT_ID_BLUE3,p_lang_chinese_comm_robot_id_blue3);
    strcpy(COMM_ROBOT_ID_BLUE4,p_lang_chinese_comm_robot_id_blue4);
    strcpy(COMM_ROBOT_ID_BLUE5,p_lang_chinese_comm_robot_id_blue5);
    strcpy(COMM_ROBOT_ID_BLUE6,p_lang_chinese_comm_robot_id_blue6);
    strcpy(COMM_ROBOT_ID_BLUE7,p_lang_chinese_comm_robot_id_blue7);
    strcpy(COMM_ROBOT_ID_BLUE8,p_lang_chinese_comm_robot_id_blue8);
    strcpy(COMM_ROBOT_ID_BLUE9,p_lang_chinese_comm_robot_id_blue9);
    strcpy(COMM_ROBOT_ID_BLUE10,p_lang_chinese_comm_robot_id_blue10);
    strcpy(COMM_ROBOT_ID_BLUE11,p_lang_chinese_comm_robot_id_blue11);
    strcpy(COMM_ROBOT_ID_BLUE12,p_lang_chinese_comm_robot_id_blue12);
    strcpy(COMM_ROBOT_ID_BLUE13,p_lang_chinese_comm_robot_id_blue13);
    strcpy(COMM_ROBOT_ID_BLUE14,p_lang_chinese_comm_robot_id_blue14);
    strcpy(COMM_ROBOT_ID_BLUE15,p_lang_chinese_comm_robot_id_blue15);
    strcpy(COMM_ROBOT_ID_BLUE16,p_lang_chinese_comm_robot_id_blue16);
    strcpy(COMM_ROBOT_ID_BLUE17,p_lang_chinese_comm_robot_id_blue17);
    strcpy(COMM_ROBOT_ID_NEUTRAL1,p_lang_chinese_comm_robot_id_neutral1);
    strcpy(COMM_ROBOT_ID_NEUTRAL2,p_lang_chinese_comm_robot_id_neutral2);
    strcpy(COMM_ROBOT_ID_NEUTRAL3,p_lang_chinese_comm_robot_id_neutral3);
    strcpy(COMM_ROBOT_ID_NEUTRAL4,p_lang_chinese_comm_robot_id_neutral4);
    strcpy(COMM_ROBOT_ID_NEUTRAL5,p_lang_chinese_comm_robot_id_neutral5);
    strcpy(COMM_ROBOT_ID_NEUTRAL6,p_lang_chinese_comm_robot_id_neutral6);
    strcpy(COMM_ROBOT_ID_NEUTRAL7,p_lang_chinese_comm_robot_id_neutral7);
    strcpy(COMM_ROBOT_ID_NEUTRAL8,p_lang_chinese_comm_robot_id_neutral8);
    strcpy(COMM_ROBOT_ID_NEUTRAL9,p_lang_chinese_comm_robot_id_neutral9);
    strcpy(COMM_ROBOT_ID_NEUTRAL10,p_lang_chinese_comm_robot_id_neutral10);
    strcpy(COMM_MODULE_LIGHTIND,p_lang_chinese_comm_module_lightind);
    strcpy(COMM_MODULE_ARMOR0,p_lang_chinese_comm_module_armor0);
    strcpy(COMM_MODULE_ARMOR1,p_lang_chinese_comm_module_armor1);
    strcpy(COMM_MODULE_ARMOR2,p_lang_chinese_comm_module_armor2);
    strcpy(COMM_MODULE_ARMOR3,p_lang_chinese_comm_module_armor3);
    strcpy(COMM_MODULE_ARMOR4,p_lang_chinese_comm_module_armor4);
    strcpy(COMM_MODULE_ARMOR5,p_lang_chinese_comm_module_armor5);
    strcpy(COMM_MODULE_ARMOR6,p_lang_chinese_comm_module_armor6);
    strcpy(COMM_MODULE_ARMOR7,p_lang_chinese_comm_module_armor7);
    strcpy(COMM_MODULE_ARMOR8,p_lang_chinese_comm_module_armor8);
    strcpy(COMM_MODULE_ARMOR9,p_lang_chinese_comm_module_armor9);
    strcpy(COMM_MODULE_SPEEDMON0,p_lang_chinese_comm_module_speedmon0);
    strcpy(COMM_MODULE_SPEEDMON1,p_lang_chinese_comm_module_speedmon1);
    strcpy(COMM_MODULE_SPEEDMON2,p_lang_chinese_comm_module_speedmon2);
    strcpy(COMM_MODULE_RFID,p_lang_chinese_comm_module_rfid);
    strcpy(COMM_MODULE_CAMERA,p_lang_chinese_comm_module_camera);
    strcpy(COMM_MODULE_LOCATOR,p_lang_chinese_comm_module_locator);
    strcpy(COMM_MODULE_POWERMGR,p_lang_chinese_comm_module_powermgr);
    strcpy(COMM_MODULE_CAPACITANCE,p_lang_chinese_comm_module_capacitance);
    strcpy(COMM_MODULE_EXT_A0,p_lang_chinese_comm_module_ext_a0);
    strcpy(COMM_MODULE_EXT_A1,p_lang_chinese_comm_module_ext_a1);
    strcpy(COMM_MODULE_EXT_A2,p_lang_chinese_comm_module_ext_a2);
    strcpy(COMM_MODULE_EXT_A3,p_lang_chinese_comm_module_ext_a3);
    strcpy(COMM_MODULE_EXT_A4,p_lang_chinese_comm_module_ext_a4);
    strcpy(COMM_MODULE_EXT_A5,p_lang_chinese_comm_module_ext_a5);
    strcpy(COMM_MODULE_EXT_A6,p_lang_chinese_comm_module_ext_a6);
    strcpy(COMM_MODULE_EXT_B0,p_lang_chinese_comm_module_ext_b0);
    strcpy(COMM_MODULE_EXT_B1,p_lang_chinese_comm_module_ext_b1);
    strcpy(COMM_MODULE_EXT_B2,p_lang_chinese_comm_module_ext_b2);
    strcpy(COMM_MODULE_EXT_C0,p_lang_chinese_comm_module_ext_c0);
    strcpy(COMM_MODULE_EXT_C1,p_lang_chinese_comm_module_ext_c1);
    strcpy(COMM_MODULE_EXT_C2,p_lang_chinese_comm_module_ext_c2);
    strcpy(COMM_MODULE_SERVER,p_lang_chinese_comm_module_server);
    strcpy(COMM_MODULE_,p_lang_chinese_comm_module_);
    strcpy(MAIN_FACTORY_TIP,p_lang_chinese_main_factory_tip);
    strcpy(MODULE_STATUS_CODE_STR_0,p_lang_chinese_module_status_code_str_0);
    strcpy(MODULE_STATUS_CODE_STR_1,p_lang_chinese_module_status_code_str_1);
    strcpy(MODULE_STATUS_CODE_STR_2,p_lang_chinese_module_status_code_str_2);
    strcpy(MODULE_STATUS_CODE_STR_3,p_lang_chinese_module_status_code_str_3);
    strcpy(MODULE_STATUS_CODE_STR_50,p_lang_chinese_module_status_code_str_50);
    strcpy(MODULE_STATUS_CODE_STR_51,p_lang_chinese_module_status_code_str_51);
    strcpy(MODULE_STATUS_CODE_STR_52,p_lang_chinese_module_status_code_str_52);
    strcpy(MODULE_STATUS_CODE_STR_53,p_lang_chinese_module_status_code_str_53);
    strcpy(MODULE_STATUS_CODE_STR_60,p_lang_chinese_module_status_code_str_60);
    strcpy(MODULE_STATUS_CODE_STR_61,p_lang_chinese_module_status_code_str_61);
    strcpy(MODULE_STATUS_CODE_STR_62,p_lang_chinese_module_status_code_str_62);
    strcpy(MODULE_STATUS_CODE_STR_63,p_lang_chinese_module_status_code_str_63);
    strcpy(MODULE_STATUS_CODE_STR_64,p_lang_chinese_module_status_code_str_64);
    strcpy(MODULE_STATUS_CODE_STR_65,p_lang_chinese_module_status_code_str_65);
    strcpy(MODULE_STATUS_CODE_STR_70,p_lang_chinese_module_status_code_str_70);
    strcpy(MODULE_STATUS_CODE_STR_71,p_lang_chinese_module_status_code_str_71);
    strcpy(MODULE_STATUS_CODE_STR_90,p_lang_chinese_module_status_code_str_90);
    strcpy(MODULE_STATUS_CODE_STR_A0,p_lang_chinese_module_status_code_str_a0);
    strcpy(MODULE_STATUS_CODE_STR_A1,p_lang_chinese_module_status_code_str_a1);
    strcpy(MODULE_STATUS_CODE_STR_A2,p_lang_chinese_module_status_code_str_a2);
    strcpy(MODULE_STATUS_CODE_STR_A3,p_lang_chinese_module_status_code_str_a3);
    strcpy(MODULE_STATUS_CODE_STR_AA,p_lang_chinese_module_status_code_str_aa);
    strcpy(MODULE_STATUS_CODE_STR_B0,p_lang_chinese_module_status_code_str_b0);
    strcpy(MODULE_STATUS_CODE_STR_FF,p_lang_chinese_module_status_code_str_ff);
    strcpy(MODULE_STATUS_CODE_STR_RES,p_lang_chinese_module_status_code_str_res);
    load_sel = k_language_chinese;
  }
  else {
    strcpy(LINE_NAME_SYSTEM_SETUP,LANG_LINE_NAME_SYSTEM_SETUP);
    strcpy(LINE_NAME_GAME_SETUP,LANG_LINE_NAME_GAME_SETUP);
    strcpy(LINE_NAME_DEBUG_OPTIONS,LANG_LINE_NAME_DEBUG_OPTIONS);
    strcpy(LINE_NAME_ROBOT_ID_SETUP,LANG_LINE_NAME_ROBOT_ID_SETUP);
    strcpy(LINE_NAME_MODULE_SETUP,LANG_LINE_NAME_MODULE_SETUP);
    strcpy(LINE_NAME_ROBOT_TYPE_SETUP,LANG_LINE_NAME_ROBOT_TYPE_SETUP);
    strcpy(LINE_NAME_ARMOR_ID_SETUP,LANG_LINE_NAME_ARMOR_ID_SETUP);
    strcpy(LINE_NAME_READ_VERSION,LANG_LINE_NAME_READ_VERSION);
    strcpy(LINE_NAME_SHOOTER_SETUP,LANG_LINE_NAME_SHOOTER_SETUP);
    strcpy(LINE_NAME_RFID_SETUP,LANG_LINE_NAME_RFID_SETUP);
    strcpy(LINE_NAME_WIFI_SETUP,LANG_LINE_NAME_WIFI_SETUP);
    strcpy(LINE_NAME_EXT_MON_INQUIRE,LANG_LINE_NAME_EXT_MON_INQUIRE);
    strcpy(LINE_NAME_SET_DISPLAY_VERSION,LANG_LINE_NAME_SET_DISPLAY_VERSION);
    strcpy(LINE_NAME_SET_DISPLAY_NAME,LANG_LINE_NAME_SET_DISPLAY_NAME);
    strcpy(LINE_NAME_ROBOT_RED,LANG_LINE_NAME_ROBOT_RED);
    strcpy(LINE_NAME_ROBOT_BLUE,LANG_LINE_NAME_ROBOT_BLUE);
    strcpy(LINE_NAME_ROBOT_NEUTRAL,LANG_LINE_NAME_ROBOT_NEUTRAL);
    strcpy(LINE_NAME_ROBOT_ID_RED_1,LANG_LINE_NAME_ROBOT_ID_RED_1);
    strcpy(LINE_NAME_ROBOT_ID_RED_2,LANG_LINE_NAME_ROBOT_ID_RED_2);
    strcpy(LINE_NAME_ROBOT_ID_RED_3,LANG_LINE_NAME_ROBOT_ID_RED_3);
    strcpy(LINE_NAME_ROBOT_ID_RED_4,LANG_LINE_NAME_ROBOT_ID_RED_4);
    strcpy(LINE_NAME_ROBOT_ID_RED_5,LANG_LINE_NAME_ROBOT_ID_RED_5);
    strcpy(LINE_NAME_ROBOT_ID_RED_6,LANG_LINE_NAME_ROBOT_ID_RED_6);
    strcpy(LINE_NAME_ROBOT_ID_RED_7,LANG_LINE_NAME_ROBOT_ID_RED_7);
    strcpy(LINE_NAME_ROBOT_ID_RED_8,LANG_LINE_NAME_ROBOT_ID_RED_8);
    strcpy(LINE_NAME_ROBOT_ID_RED_9,LANG_LINE_NAME_ROBOT_ID_RED_9);
    strcpy(LINE_NAME_ROBOT_ID_RED_10,LANG_LINE_NAME_ROBOT_ID_RED_10);
    strcpy(LINE_NAME_ROBOT_ID_RED_11,LANG_LINE_NAME_ROBOT_ID_RED_11);
    strcpy(LINE_NAME_ROBOT_ID_RED_12,LANG_LINE_NAME_ROBOT_ID_RED_12);
    strcpy(LINE_NAME_ROBOT_ID_RED_13,LANG_LINE_NAME_ROBOT_ID_RED_13);
    strcpy(LINE_NAME_ROBOT_ID_RED_14,LANG_LINE_NAME_ROBOT_ID_RED_14);
    strcpy(LINE_NAME_ROBOT_ID_RED_15,LANG_LINE_NAME_ROBOT_ID_RED_15);
    strcpy(LINE_NAME_ROBOT_ID_RED_16,LANG_LINE_NAME_ROBOT_ID_RED_16);
    strcpy(LINE_NAME_ROBOT_ID_RED_17,LANG_LINE_NAME_ROBOT_ID_RED_17);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_1,LANG_LINE_NAME_ROBOT_ID_BLUE_1);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_2,LANG_LINE_NAME_ROBOT_ID_BLUE_2);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_3,LANG_LINE_NAME_ROBOT_ID_BLUE_3);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_4,LANG_LINE_NAME_ROBOT_ID_BLUE_4);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_5,LANG_LINE_NAME_ROBOT_ID_BLUE_5);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_6,LANG_LINE_NAME_ROBOT_ID_BLUE_6);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_7,LANG_LINE_NAME_ROBOT_ID_BLUE_7);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_8,LANG_LINE_NAME_ROBOT_ID_BLUE_8);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_9,LANG_LINE_NAME_ROBOT_ID_BLUE_9);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_10,LANG_LINE_NAME_ROBOT_ID_BLUE_10);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_11,LANG_LINE_NAME_ROBOT_ID_BLUE_11);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_12,LANG_LINE_NAME_ROBOT_ID_BLUE_12);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_13,LANG_LINE_NAME_ROBOT_ID_BLUE_13);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_14,LANG_LINE_NAME_ROBOT_ID_BLUE_14);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_15,LANG_LINE_NAME_ROBOT_ID_BLUE_15);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_16,LANG_LINE_NAME_ROBOT_ID_BLUE_16);
    strcpy(LINE_NAME_ROBOT_ID_BLUE_17,LANG_LINE_NAME_ROBOT_ID_BLUE_17);
    strcpy(LINE_NAME_ROBOT_TYPE_1,LANG_LINE_NAME_ROBOT_TYPE_1);
    strcpy(LINE_NAME_ROBOT_TYPE_2,LANG_LINE_NAME_ROBOT_TYPE_2);
    strcpy(LINE_NAME_ROBOT_TYPE_3,LANG_LINE_NAME_ROBOT_TYPE_3);
    strcpy(LINE_NAME_ROBOT_TYPE_4,LANG_LINE_NAME_ROBOT_TYPE_4);
    strcpy(LINE_NAME_ROBOT_TYPE_5,LANG_LINE_NAME_ROBOT_TYPE_5);
    strcpy(LINE_NAME_ROBOT_TYPE_6,LANG_LINE_NAME_ROBOT_TYPE_6);
    strcpy(LINE_NAME_ROBOT_TYPE_7,LANG_LINE_NAME_ROBOT_TYPE_7);
    strcpy(LINE_NAME_ROBOT_TYPE_8,LANG_LINE_NAME_ROBOT_TYPE_8);
    strcpy(LINE_NAME_ROBOT_TYPE_9,LANG_LINE_NAME_ROBOT_TYPE_9);
    strcpy(LINE_NAME_ROBOT_TYPE_10,LANG_LINE_NAME_ROBOT_TYPE_10);
    strcpy(LINE_NAME_ROBOT_TYPE_11,LANG_LINE_NAME_ROBOT_TYPE_11);
    strcpy(LINE_NAME_ROBOT_TYPE_12,LANG_LINE_NAME_ROBOT_TYPE_12);
    strcpy(LINE_NAME_ARMOR_ID_RESET,LANG_LINE_NAME_ARMOR_ID_RESET);
    strcpy(LINE_NAME_ARMOR_ID_0,LANG_LINE_NAME_ARMOR_ID_0);
    strcpy(LINE_NAME_ARMOR_ID_1,LANG_LINE_NAME_ARMOR_ID_1);
    strcpy(LINE_NAME_ARMOR_ID_2,LANG_LINE_NAME_ARMOR_ID_2);
    strcpy(LINE_NAME_ARMOR_ID_3,LANG_LINE_NAME_ARMOR_ID_3);
    strcpy(LINE_NAME_ARMOR_ID_4,LANG_LINE_NAME_ARMOR_ID_4);
    strcpy(LINE_NAME_ARMOR_ID_5,LANG_LINE_NAME_ARMOR_ID_5);
    strcpy(LINE_NAME_ARMOR_ID_6,LANG_LINE_NAME_ARMOR_ID_6);
    strcpy(LINE_NAME_ARMOR_ID_7,LANG_LINE_NAME_ARMOR_ID_7);
    strcpy(LINE_NAME_ARMOR_ID_8,LANG_LINE_NAME_ARMOR_ID_8);
    strcpy(LINE_NAME_ARMOR_ID_9,LANG_LINE_NAME_ARMOR_ID_9);
    strcpy(LINE_NAME_ARMOR_ID_RAND,LANG_LINE_NAME_ARMOR_ID_RAND);
    strcpy(LINE_NAME_SHOOTER_COMPASS_CALIB,LANG_LINE_NAME_SHOOTER_COMPASS_CALIB);
    strcpy(LINE_NAME_SHOOTER_SET_ID,LANG_LINE_NAME_SHOOTER_SET_ID);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE,LANG_LINE_NAME_CAPACITANCE_MEASURE);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE_START,LANG_LINE_NAME_CAPACITANCE_MEASURE_START);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE_STOP,LANG_LINE_NAME_CAPACITANCE_MEASURE_STOP);
    strcpy(LINE_NAME_CAPACITANCE_MEASURE_INFO,LANG_LINE_NAME_CAPACITANCE_MEASURE_INFO);
    strcpy(LINE_NAME_RFID_WRITE_SETUP,LANG_LINE_NAME_RFID_WRITE_SETUP);
    strcpy(LINE_NAME_RFID_WRITE_RED_SETUP,LANG_LINE_NAME_RFID_WRITE_RED_SETUP);
    strcpy(LINE_NAME_RFID_WRITE_BLUE_SETUP,LANG_LINE_NAME_RFID_WRITE_BLUE_SETUP);
    strcpy(LINE_NAME_RFID_WRITE_ICRA_SETUP,LANG_LINE_NAME_RFID_WRITE_ICRA_SETUP);
    strcpy(LINE_NAME_RFID_WRITE_OPERATE,LANG_LINE_NAME_RFID_WRITE_OPERATE);
    strcpy(LINE_NAME_RFID_WRITE_TYPE,LANG_LINE_NAME_RFID_WRITE_TYPE);
    strcpy(LINE_NAME_RFID_WRITE_AREA,LANG_LINE_NAME_RFID_WRITE_AREA);
    strcpy(LINE_NAME_RFID_WRITE_ID,LANG_LINE_NAME_RFID_WRITE_ID);
    strcpy(LINE_NAME_RFID_WRITE_SUBID,LANG_LINE_NAME_RFID_WRITE_SUBID);
    strcpy(LINE_NAME_RFID_WRITE_DATA2,LANG_LINE_NAME_RFID_WRITE_DATA2);
    strcpy(LINE_NAME_RFID_WRITE_DATA3,LANG_LINE_NAME_RFID_WRITE_DATA3);
    strcpy(LINE_NAME_RFID_WRITE_DATA4,LANG_LINE_NAME_RFID_WRITE_DATA4);
    strcpy(LINE_NAME_RFID_WRITE_DATA5,LANG_LINE_NAME_RFID_WRITE_DATA5);
    strcpy(LINE_NAME_RFID_CARD_BASE_ZONE_0,LANG_LINE_NAME_RFID_CARD_BASE_ZONE_0);
    strcpy(LINE_NAME_RFID_CARD_BASE_ZONE_1,LANG_LINE_NAME_RFID_CARD_BASE_ZONE_1);
    strcpy(LINE_NAME_RFID_CARD_BASE_ZONE_2,LANG_LINE_NAME_RFID_CARD_BASE_ZONE_2);
    strcpy(LINE_NAME_RFID_CARD_POWER_RUNE,LANG_LINE_NAME_RFID_CARD_POWER_RUNE);
    strcpy(LINE_NAME_RFID_CARD_ELEVATED_GROUND,LANG_LINE_NAME_RFID_CARD_ELEVATED_GROUND);
    strcpy(LINE_NAME_RFID_CARD_LAUNCH_RAMP_START,LANG_LINE_NAME_RFID_CARD_LAUNCH_RAMP_START);
    strcpy(LINE_NAME_RFID_CARD_LAUNCH_RAMP_END,LANG_LINE_NAME_RFID_CARD_LAUNCH_RAMP_END);
    strcpy(LINE_NAME_RFID_CARD_OUTPOST_ZONE,LANG_LINE_NAME_RFID_CARD_OUTPOST_ZONE);
    strcpy(LINE_NAME_RFID_CARD_RESOURCE_ISLAND,LANG_LINE_NAME_RFID_CARD_RESOURCE_ISLAND);
    strcpy(LINE_NAME_RFID_CARD_RESTORATION_LEFT,LANG_LINE_NAME_RFID_CARD_RESTORATION_LEFT);
    strcpy(LINE_NAME_RFID_CARD_RESTORATION_RIGHT,LANG_LINE_NAME_RFID_CARD_RESTORATION_RIGHT);
    strcpy(LINE_NAME_RFID_CARD_RESTORATION_OUTSIDE,LANG_LINE_NAME_RFID_CARD_RESTORATION_OUTSIDE);
    strcpy(LINE_NAME_RFID_CARD_ICRA_1,LANG_LINE_NAME_RFID_CARD_ICRA_1);
    strcpy(LINE_NAME_RFID_CARD_ICRA_2,LANG_LINE_NAME_RFID_CARD_ICRA_2);
    strcpy(LINE_NAME_RFID_CARD_ICRA_3,LANG_LINE_NAME_RFID_CARD_ICRA_3);
    strcpy(LINE_NAME_RFID_CARD_ICRA_4,LANG_LINE_NAME_RFID_CARD_ICRA_4);
    strcpy(LINE_NAME_RFID_CARD_ICRA_5,LANG_LINE_NAME_RFID_CARD_ICRA_5);
    strcpy(LINE_NAME_RFID_CARD_ICRA_6,LANG_LINE_NAME_RFID_CARD_ICRA_6);
    strcpy(LINE_NAME_RFID_CARD_ENGINEER,LANG_LINE_NAME_RFID_CARD_ENGINEER);
    strcpy(LINE_NAME_WIFI_SCAN,LANG_LINE_NAME_WIFI_SCAN);
    strcpy(LINE_NAME_WIFI_FORGET,LANG_LINE_NAME_WIFI_FORGET);
    strcpy(LINE_NAME_WIFI_INFO,LANG_LINE_NAME_WIFI_INFO);
    strcpy(LINE_NAME_WIFI_GAMEAP,LANG_LINE_NAME_WIFI_GAMEAP);
    strcpy(LINE_NAME_WIFI_READYAP,LANG_LINE_NAME_WIFI_READYAP);
    strcpy(LINE_NAME_READ_VER_MC,LANG_LINE_NAME_READ_VER_MC);
    strcpy(LINE_NAME_READ_VER_ARMOR,LANG_LINE_NAME_READ_VER_ARMOR);
    strcpy(LINE_NAME_READ_VER_POWER,LANG_LINE_NAME_READ_VER_POWER);
    strcpy(LINE_NAME_READ_VER_SHOOTER,LANG_LINE_NAME_READ_VER_SHOOTER);
    strcpy(LINE_NAME_READ_VER_RFID,LANG_LINE_NAME_READ_VER_RFID);
    strcpy(LINE_NAME_READ_VER_LIGHT_BAR,LANG_LINE_NAME_READ_VER_LIGHT_BAR);
    strcpy(LINE_NAME_READ_VER_CAMERA,LANG_LINE_NAME_READ_VER_CAMERA);
    strcpy(LINE_NAME_READ_VER_LOCATOR,LANG_LINE_NAME_READ_VER_LOCATOR);
    strcpy(LINE_NAME_READ_VER_CAPACITANCE,LANG_LINE_NAME_READ_VER_CAPACITANCE);
    strcpy(LINE_NAME_READ_VER_EXT_A,LANG_LINE_NAME_READ_VER_EXT_A);
    strcpy(LINE_NAME_READ_VER_EXT_B,LANG_LINE_NAME_READ_VER_EXT_B);
    strcpy(LINE_NAME_READ_VER_EXT_C,LANG_LINE_NAME_READ_VER_EXT_C);
    strcpy(LINE_NAME_RESET_HP,LANG_LINE_NAME_RESET_HP);
    strcpy(LINE_NAME_MAX_HP,LANG_LINE_NAME_MAX_HP);
    strcpy(LINE_NAME_MAX_POWER,LANG_LINE_NAME_MAX_POWER);
    strcpy(LINE_NAME_MAX_SPEED0,LANG_LINE_NAME_MAX_SPEED0);
    strcpy(LINE_NAME_MAX_SPEED1,LANG_LINE_NAME_MAX_SPEED1);
    strcpy(LINE_NAME_MAX_HEAT0,LANG_LINE_NAME_MAX_HEAT0);
    strcpy(LINE_NAME_MAX_HEAT1,LANG_LINE_NAME_MAX_HEAT1);
    strcpy(LINE_NAME_MAX_HP_PREFIX,LANG_LINE_NAME_MAX_HP_PREFIX);
    strcpy(LINE_NAME_MAX_POWER_PREFIX,LANG_LINE_NAME_MAX_POWER_PREFIX);
    strcpy(LINE_NAME_MAX_SPEED0_PREFIX,LANG_LINE_NAME_MAX_SPEED0_PREFIX);
    strcpy(LINE_NAME_MAX_SPEED1_PREFIX,LANG_LINE_NAME_MAX_SPEED1_PREFIX);
    strcpy(LINE_NAME_MAX_HEAT0_PREFIX,LANG_LINE_NAME_MAX_HEAT0_PREFIX);
    strcpy(LINE_NAME_MAX_HEAT1_PREFIX,LANG_LINE_NAME_MAX_HEAT1_PREFIX);
    strcpy(LINE_NAME_IGNORE_CUR_OFFLINE,LANG_LINE_NAME_IGNORE_CUR_OFFLINE);
    strcpy(LINE_NAME_IGNORE_ALL_OFFLINE,LANG_LINE_NAME_IGNORE_ALL_OFFLINE);
    strcpy(LINE_NAME_FUNCTION_MASK,LANG_LINE_NAME_FUNCTION_MASK);
    strcpy(LINE_NAME_MODULE_ERRNO,LANG_LINE_NAME_MODULE_ERRNO);
    strcpy(LINE_NAME_ALL_LIGHT_CONTROL,LANG_LINE_NAME_ALL_LIGHT_CONTROL);
    strcpy(LINE_NAME_BULLET_TEST,LANG_LINE_NAME_BULLET_TEST);
    strcpy(LINE_NAME_EXT_SPEED_MON,LANG_LINE_NAME_EXT_SPEED_MON);
    strcpy(LINE_NAME_EXT_MODULE_SETUP,LANG_LINE_NAME_EXT_MODULE_SETUP);
    strcpy(LINE_NAME_LANGUAGE_SETUP,LANG_LINE_NAME_LANGUAGE_SETUP);
    strcpy(LINE_NAME_BASE_SHIELD_CTRL,LANG_LINE_NAME_BASE_SHIELD_CTRL);
    strcpy(LINE_NAME_OFFLINE_MODE,LANG_LINE_NAME_OFFLINE_MODE);
    strcpy(LINE_NAME_AUTO_CAMERA_CHAN,LANG_LINE_NAME_AUTO_CAMERA_CHAN);
    strcpy(LINE_NAME_LANGUAGE_ENGLISH,LANG_LINE_NAME_LANGUAGE_ENGLISH);
    strcpy(LINE_NAME_LANGUAGE_CHINESE,LANG_LINE_NAME_LANGUAGE_CHINESE);
    strcpy(LINE_NAME_OPTION_ENABLE,LANG_LINE_NAME_OPTION_ENABLE);
    strcpy(LINE_NAME_OPTION_DISABLE,LANG_LINE_NAME_OPTION_DISABLE);
    strcpy(LINE_NAME_DEVELOPER_OPTION,LANG_LINE_NAME_DEVELOPER_OPTION);
    strcpy(LINE_NAME_VTM_COUNTRY_CODE,LANG_LINE_NAME_VTM_COUNTRY_CODE);
    strcpy(LINE_NAME_SPECIAL_MODE,LANG_LINE_NAME_SPECIAL_MODE);
    strcpy(LINE_NAME_COREDUMP,LANG_LINE_NAME_COREDUMP);
    strcpy(LINE_NAME_CARD_TYPE_SET,LANG_LINE_NAME_CARD_TYPE_SET);
    strcpy(LINE_NAME_CARD_AREA_SET,LANG_LINE_NAME_CARD_AREA_SET);
    strcpy(LINE_NAME_CARD_ID_SET,LANG_LINE_NAME_CARD_ID_SET);
    strcpy(LINE_NAME_CARD_SUBID_SET,LANG_LINE_NAME_CARD_SUBID_SET);
    strcpy(LINE_NAME_SET_TO_CHINA_LEGAL,LANG_LINE_NAME_SET_TO_CHINA_LEGAL);
    strcpy(LINE_NAME_SET_TO_CHINA_ILLEGAL,LANG_LINE_NAME_SET_TO_CHINA_ILLEGAL);
    strcpy(LINE_NAME_SET_TO_JAPAN,LANG_LINE_NAME_SET_TO_JAPAN);
    strcpy(LINE_NAME_SET_TO_INACTIVATED,LANG_LINE_NAME_SET_TO_INACTIVATED);
    strcpy(LINE_NAME_GAME,LANG_LINE_NAME_GAME);
    strcpy(LINE_NAME_READY,LANG_LINE_NAME_READY);
    strcpy(LINE_NAME_VTM_READY,LANG_LINE_NAME_VTM_READY);
    strcpy(LINE_NAME_UNOFFICIAL_GAME,LANG_LINE_NAME_UNOFFICIAL_GAME);
    strcpy(LINE_NAME_UNOFFICIAL_READY,LANG_LINE_NAME_UNOFFICIAL_READY);
    strcpy(LINE_NAME_UNOFFICIAL_VTM_READY,LANG_LINE_NAME_UNOFFICIAL_VTM_READY);
    strcpy(LINE_NAME_COREDUMP_ENBALE,LANG_LINE_NAME_COREDUMP_ENBALE);
    strcpy(LINE_NAME_COREDUMP_CLEAR,LANG_LINE_NAME_COREDUMP_CLEAR);
    strcpy(LINE_NAME_COREDUMP_TEST,LANG_LINE_NAME_COREDUMP_TEST);
    strcpy(COREDUMP_PAGE_USEAGE,LANG_COREDUMP_PAGE_USEAGE);
    strcpy(COREDUMP_PAGE_USEAGE2,LANG_COREDUMP_PAGE_USEAGE2);
    strcpy(CAP_INFO_PAGE_TIME,LANG_CAP_INFO_PAGE_TIME);
    strcpy(CAP_INFO_PAGE_ENERGY,LANG_CAP_INFO_PAGE_ENERGY);
    strcpy(CAP_INFO_PAGE_VOLTAGE,LANG_CAP_INFO_PAGE_VOLTAGE);
    strcpy(CAP_INFO_PAGE_CURRENT,LANG_CAP_INFO_PAGE_CURRENT);
    strcpy(CAP_INFO_PAGE_CAP,LANG_CAP_INFO_PAGE_CAP);
    strcpy(CAP_INFO_PAGE_CHARGE,LANG_CAP_INFO_PAGE_CHARGE);
    strcpy(TIPS_SETUP_SUCCESS,LANG_TIPS_SETUP_SUCCESS);
    strcpy(TIPS_SETUP_FAIL,LANG_TIPS_SETUP_FAIL);
    strcpy(TIPS_COMPASS_CALIBRATING,LANG_TIPS_COMPASS_CALIBRATING);
    strcpy(TIPS_COMPASS_CALIB_TIME_LEFT,LANG_TIPS_COMPASS_CALIB_TIME_LEFT);
    strcpy(TIPS_UPDATING,LANG_TIPS_UPDATING);
    strcpy(TIPS_REBOOT,LANG_TIPS_REBOOT);
    strcpy(TIPS_OLED_RESET,LANG_TIPS_OLED_RESET);
    strcpy(TIPS_MODULE_NOT_FOUND,LANG_TIPS_MODULE_NOT_FOUND);
    strcpy(TIPS_FOR_READ_VERSION,LANG_TIPS_FOR_READ_VERSION);
    strcpy(TIPS_SETTING_MAX_POWER_SUCCESS,LANG_TIPS_SETTING_MAX_POWER_SUCCESS);
    strcpy(TIPS_SETTING_MAX_SPEED_SUCCESS,LANG_TIPS_SETTING_MAX_SPEED_SUCCESS);
    strcpy(TIPS_SETTING_MAX_HEAT_SUCCESS,LANG_TIPS_SETTING_MAX_HEAT_SUCCESS);
    strcpy(TIPS_SETTING_MAX_HP_SUCCESS,LANG_TIPS_SETTING_MAX_HP_SUCCESS);
    strcpy(TIPS_RESET_HP_SUCCESS,LANG_TIPS_RESET_HP_SUCCESS);
    strcpy(TIPS_SAVE_PARAM_SUCCESS,LANG_TIPS_SAVE_PARAM_SUCCESS);
    strcpy(TIPS_IGNORE_OFFLINE_MODULE,LANG_TIPS_IGNORE_OFFLINE_MODULE);
    strcpy(TIPS_SETTING_ARMOR_ID_SUCCESS,LANG_TIPS_SETTING_ARMOR_ID_SUCCESS);
    strcpy(TIPS_SETTING_ARMOR_CONFLICT,LANG_TIPS_SETTING_ARMOR_CONFLICT);
    strcpy(TIPS_SPEED_MON_CAL_SUCCESS,LANG_TIPS_SPEED_MON_CAL_SUCCESS);
    strcpy(TIPS_SPEED_MON_CAL_FAIL,LANG_TIPS_SPEED_MON_CAL_FAIL);
    strcpy(TIPS_SPEED_MON_CAL_TIMEOUT,LANG_TIPS_SPEED_MON_CAL_TIMEOUT);
    strcpy(TIPS_SETTING_SPEED_MON_ID_SUCCESS,LANG_TIPS_SETTING_SPEED_MON_ID_SUCCESS);
    strcpy(TIPS_WIFI_CONNECT_TIMEOUT,LANG_TIPS_WIFI_CONNECT_TIMEOUT);
    strcpy(TIPS_WIFI_SCANNING,LANG_TIPS_WIFI_SCANNING);
    strcpy(TIPS_WIFI_SSID_ILLEGAL,LANG_TIPS_WIFI_SSID_ILLEGAL);
    strcpy(TIPS_WIFI_CONNECT_SUCCESS,LANG_TIPS_WIFI_CONNECT_SUCCESS);
    strcpy(TIPS_WIFI_CONNECTING,LANG_TIPS_WIFI_CONNECTING);
    strcpy(TIPS_WIFI_CONNECT_LAST,LANG_TIPS_WIFI_CONNECT_LAST);
    strcpy(TIPS_WIFI_REMEMBER_SSID_SUCCESS,LANG_TIPS_WIFI_REMEMBER_SSID_SUCCESS);
    strcpy(TIPS_WIFI_SCAN_TIMEOUT,LANG_TIPS_WIFI_SCAN_TIMEOUT);
    strcpy(TIPS_WIFI_FORGET_SUCCESS,LANG_TIPS_WIFI_FORGET_SUCCESS);
    strcpy(TIPS_NOT_EXCEPT_MODULE,LANG_TIPS_NOT_EXCEPT_MODULE);
    strcpy(TIPS_ALL_LIGHT_ON,LANG_TIPS_ALL_LIGHT_ON);
    strcpy(TIPS_ALL_LIGHT_OFF,LANG_TIPS_ALL_LIGHT_OFF);
    strcpy(TIPS_SPEED_MON_LIGHT_ON,LANG_TIPS_SPEED_MON_LIGHT_ON);
    strcpy(TIPS_SPEED_MON_LIGHT_OFF,LANG_TIPS_SPEED_MON_LIGHT_OFF);
    strcpy(TIPS_BASE_SHIELD_TURN_ON,LANG_TIPS_BASE_SHIELD_TURN_ON);
    strcpy(TIPS_BASE_SHIELD_TURN_OFF,LANG_TIPS_BASE_SHIELD_TURN_OFF);
    strcpy(TIPS_COMMAND_SENT,LANG_TIPS_COMMAND_SENT);
    strcpy(MAIN_PAGE_WIFI_CONNECTING,LANG_MAIN_PAGE_WIFI_CONNECTING);
    strcpy(MAIN_PAGE_LOGGING_IN,LANG_MAIN_PAGE_LOGGING_IN);
    strcpy(MAIN_PAGE_SINGLE_MODULE_STRFMT,LANG_MAIN_PAGE_SINGLE_MODULE_STRFMT);
    strcpy(MAIN_PAGE_MUTI_MODULE_STRFMT,LANG_MAIN_PAGE_MUTI_MODULE_STRFMT);
    strcpy(MAIN_PAGE_MODULE_FAULT,LANG_MAIN_PAGE_MODULE_FAULT);
    strcpy(MAIN_PAGE_MODULE_OFFLINE_STRFMT,LANG_MAIN_PAGE_MODULE_OFFLINE_STRFMT);
    strcpy(MAIN_PAGE_MODULE_FAULT_STRFMT,LANG_MAIN_PAGE_MODULE_FAULT_STRFMT);
    strcpy(REAL_TIME_PAGE_17MM_RS,LANG_REAL_TIME_PAGE_17MM_RS);
    strcpy(REAL_TIME_PAGE_17MM_RH,LANG_REAL_TIME_PAGE_17MM_RH);
    strcpy(REAL_TIME_PAGE_17MM_RF,LANG_REAL_TIME_PAGE_17MM_RF);
    strcpy(REAL_TIME_PAGE_RP,LANG_REAL_TIME_PAGE_RP);
    strcpy(REAL_TIME_PAGE_RPB,LANG_REAL_TIME_PAGE_RPB);
    strcpy(REAL_TIME_PAGE_RHP,LANG_REAL_TIME_PAGE_RHP);
    strcpy(REAL_TIME_PAGE_POSITION,LANG_REAL_TIME_PAGE_POSITION);
    strcpy(REAL_TIME_PAGE_42MM_RGS,LANG_REAL_TIME_PAGE_42MM_RGS);
    strcpy(REAL_TIME_PAGE_42MM_RGH,LANG_REAL_TIME_PAGE_42MM_RGH);
    strcpy(REAL_TIME_PAGE_42MM_RGF,LANG_REAL_TIME_PAGE_42MM_RGF);
    strcpy(REAL_TIME_PAGE_VERSION,LANG_REAL_TIME_PAGE_VERSION);
    strcpy(REAL_TIME_PAGE_WIFI_READY,LANG_REAL_TIME_PAGE_WIFI_READY);
    strcpy(REAL_TIME_PAGE_WIFI_GAME,LANG_REAL_TIME_PAGE_WIFI_GAME);
    strcpy(REAL_TIME_PAGE_WIFI_CUSTOMER,LANG_REAL_TIME_PAGE_WIFI_CUSTOMER);
    strcpy(REAL_TIME_PAGE_WIFI_UNKNOWN,LANG_REAL_TIME_PAGE_WIFI_UNKNOWN);
    strcpy(REAL_TIME_PAGE_OFFLINE_MODE,LANG_REAL_TIME_PAGE_OFFLINE_MODE);
    strcpy(REAL_TIME_PAGE_BUFF_INFO_FMT,LANG_REAL_TIME_PAGE_BUFF_INFO_FMT);
    strcpy(REAL_TIME_PAGE_BUFF_INFO_GETTING,LANG_REAL_TIME_PAGE_BUFF_INFO_GETTING);
    strcpy(REAL_TIME_PAGE_BUFF_INFO_NONE,LANG_REAL_TIME_PAGE_BUFF_INFO_NONE);
    strcpy(REAL_TIME_PAGE_NOT_CONNECTED,LANG_REAL_TIME_PAGE_NOT_CONNECTED);
    strcpy(REAL_TIME_PAGE_AP_CONNECTED_FMT,LANG_REAL_TIME_PAGE_AP_CONNECTED_FMT);
    strcpy(REAL_TIME_PAGE_AP_CONNECTING_FMT,LANG_REAL_TIME_PAGE_AP_CONNECTING_FMT);
    strcpy(REAL_TIME_PAGE_AP_AUTH_FAILED,LANG_REAL_TIME_PAGE_AP_AUTH_FAILED);
    strcpy(REAL_TIME_PAGE_AP_IN_AUTH,LANG_REAL_TIME_PAGE_AP_IN_AUTH);
    strcpy(REAL_TIME_PAGE_AP_IP_GET_FAILED,LANG_REAL_TIME_PAGE_AP_IP_GET_FAILED);
    strcpy(REAL_TIME_PAGE_SERVER_NOT_LOGGED,LANG_REAL_TIME_PAGE_SERVER_NOT_LOGGED);
    strcpy(REAL_TIME_PAGE_SERVER_CANT_FOUND,LANG_REAL_TIME_PAGE_SERVER_CANT_FOUND);
    strcpy(REAL_TIME_PAGE_SERVER_CONNECT_LOST,LANG_REAL_TIME_PAGE_SERVER_CONNECT_LOST);
    strcpy(REAL_TIME_PAGE_SERVER_LOGIN_DENY,LANG_REAL_TIME_PAGE_SERVER_LOGIN_DENY);
    strcpy(REAL_TIME_PAGE_SERVER_LOGIN_CONFLICT,LANG_REAL_TIME_PAGE_SERVER_LOGIN_CONFLICT);
    strcpy(REAL_TIME_PAGE_SERVER_LOGGED,LANG_REAL_TIME_PAGE_SERVER_LOGGED);
    strcpy(REAL_TIME_PAGE_BASE_SHILED,LANG_REAL_TIME_PAGE_BASE_SHILED);
    strcpy(REAL_TIME_PAGE_EXT_SPEED_MON_INFO,LANG_REAL_TIME_PAGE_EXT_SPEED_MON_INFO);
    strcpy(COMM_ROBOT_TYPE_STANDARD,LANG_COMM_ROBOT_TYPE_STANDARD);
    strcpy(COMM_ROBOT_TYPE_HERO,LANG_COMM_ROBOT_TYPE_HERO);
    strcpy(COMM_ROBOT_TYPE_ENGINEER,LANG_COMM_ROBOT_TYPE_ENGINEER);
    strcpy(COMM_ROBOT_TYPE_SENTRY,LANG_COMM_ROBOT_TYPE_SENTRY);
    strcpy(COMM_ROBOT_TYPE_AERIAL,LANG_COMM_ROBOT_TYPE_AERIAL);
    strcpy(COMM_ROBOT_TYPE_BASE,LANG_COMM_ROBOT_TYPE_BASE);
    strcpy(COMM_ROBOT_TYPE_DARTLAUNCH,LANG_COMM_ROBOT_TYPE_DARTLAUNCH);
    strcpy(COMM_ROBOT_TYPE_RADAR,LANG_COMM_ROBOT_TYPE_RADAR);
    strcpy(COMM_ROBOT_TYPE_OUTPOST,LANG_COMM_ROBOT_TYPE_OUTPOST);
    strcpy(COMM_ROBOT_TYPE_EQUIPMENT_X,LANG_COMM_ROBOT_TYPE_EQUIPMENT_X);
    strcpy(COMM_ROBOT_TYPE_EQUIPMENT_Y,LANG_COMM_ROBOT_TYPE_EQUIPMENT_Y);
    strcpy(COMM_ROBOT_TYPE_EQUIPMENT_Z,LANG_COMM_ROBOT_TYPE_EQUIPMENT_Z);
    strcpy(COMM_ROBOT_INVAILID,LANG_COMM_ROBOT_INVAILID);
    strcpy(COMM_ROBOT_ID_RED1,LANG_COMM_ROBOT_ID_RED1);
    strcpy(COMM_ROBOT_ID_RED2,LANG_COMM_ROBOT_ID_RED2);
    strcpy(COMM_ROBOT_ID_RED3,LANG_COMM_ROBOT_ID_RED3);
    strcpy(COMM_ROBOT_ID_RED4,LANG_COMM_ROBOT_ID_RED4);
    strcpy(COMM_ROBOT_ID_RED5,LANG_COMM_ROBOT_ID_RED5);
    strcpy(COMM_ROBOT_ID_RED6,LANG_COMM_ROBOT_ID_RED6);
    strcpy(COMM_ROBOT_ID_RED7,LANG_COMM_ROBOT_ID_RED7);
    strcpy(COMM_ROBOT_ID_RED8,LANG_COMM_ROBOT_ID_RED8);
    strcpy(COMM_ROBOT_ID_RED9,LANG_COMM_ROBOT_ID_RED9);
    strcpy(COMM_ROBOT_ID_RED10,LANG_COMM_ROBOT_ID_RED10);
    strcpy(COMM_ROBOT_ID_RED11,LANG_COMM_ROBOT_ID_RED11);
    strcpy(COMM_ROBOT_ID_RED12,LANG_COMM_ROBOT_ID_RED12);
    strcpy(COMM_ROBOT_ID_RED13,LANG_COMM_ROBOT_ID_RED13);
    strcpy(COMM_ROBOT_ID_RED14,LANG_COMM_ROBOT_ID_RED14);
    strcpy(COMM_ROBOT_ID_RED15,LANG_COMM_ROBOT_ID_RED15);
    strcpy(COMM_ROBOT_ID_RED16,LANG_COMM_ROBOT_ID_RED16);
    strcpy(COMM_ROBOT_ID_RED17,LANG_COMM_ROBOT_ID_RED17);
    strcpy(COMM_ROBOT_ID_BLUE1,LANG_COMM_ROBOT_ID_BLUE1);
    strcpy(COMM_ROBOT_ID_BLUE2,LANG_COMM_ROBOT_ID_BLUE2);
    strcpy(COMM_ROBOT_ID_BLUE3,LANG_COMM_ROBOT_ID_BLUE3);
    strcpy(COMM_ROBOT_ID_BLUE4,LANG_COMM_ROBOT_ID_BLUE4);
    strcpy(COMM_ROBOT_ID_BLUE5,LANG_COMM_ROBOT_ID_BLUE5);
    strcpy(COMM_ROBOT_ID_BLUE6,LANG_COMM_ROBOT_ID_BLUE6);
    strcpy(COMM_ROBOT_ID_BLUE7,LANG_COMM_ROBOT_ID_BLUE7);
    strcpy(COMM_ROBOT_ID_BLUE8,LANG_COMM_ROBOT_ID_BLUE8);
    strcpy(COMM_ROBOT_ID_BLUE9,LANG_COMM_ROBOT_ID_BLUE9);
    strcpy(COMM_ROBOT_ID_BLUE10,LANG_COMM_ROBOT_ID_BLUE10);
    strcpy(COMM_ROBOT_ID_BLUE11,LANG_COMM_ROBOT_ID_BLUE11);
    strcpy(COMM_ROBOT_ID_BLUE12,LANG_COMM_ROBOT_ID_BLUE12);
    strcpy(COMM_ROBOT_ID_BLUE13,LANG_COMM_ROBOT_ID_BLUE13);
    strcpy(COMM_ROBOT_ID_BLUE14,LANG_COMM_ROBOT_ID_BLUE14);
    strcpy(COMM_ROBOT_ID_BLUE15,LANG_COMM_ROBOT_ID_BLUE15);
    strcpy(COMM_ROBOT_ID_BLUE16,LANG_COMM_ROBOT_ID_BLUE16);
    strcpy(COMM_ROBOT_ID_BLUE17,LANG_COMM_ROBOT_ID_BLUE17);
    strcpy(COMM_ROBOT_ID_NEUTRAL1,LANG_COMM_ROBOT_ID_NEUTRAL1);
    strcpy(COMM_ROBOT_ID_NEUTRAL2,LANG_COMM_ROBOT_ID_NEUTRAL2);
    strcpy(COMM_ROBOT_ID_NEUTRAL3,LANG_COMM_ROBOT_ID_NEUTRAL3);
    strcpy(COMM_ROBOT_ID_NEUTRAL4,LANG_COMM_ROBOT_ID_NEUTRAL4);
    strcpy(COMM_ROBOT_ID_NEUTRAL5,LANG_COMM_ROBOT_ID_NEUTRAL5);
    strcpy(COMM_ROBOT_ID_NEUTRAL6,LANG_COMM_ROBOT_ID_NEUTRAL6);
    strcpy(COMM_ROBOT_ID_NEUTRAL7,LANG_COMM_ROBOT_ID_NEUTRAL7);
    strcpy(COMM_ROBOT_ID_NEUTRAL8,LANG_COMM_ROBOT_ID_NEUTRAL8);
    strcpy(COMM_ROBOT_ID_NEUTRAL9,LANG_COMM_ROBOT_ID_NEUTRAL9);
    strcpy(COMM_ROBOT_ID_NEUTRAL10,LANG_COMM_ROBOT_ID_NEUTRAL10);
    strcpy(COMM_MODULE_LIGHTIND,LANG_COMM_MODULE_LIGHTIND);
    strcpy(COMM_MODULE_ARMOR0,LANG_COMM_MODULE_ARMOR0);
    strcpy(COMM_MODULE_ARMOR1,LANG_COMM_MODULE_ARMOR1);
    strcpy(COMM_MODULE_ARMOR2,LANG_COMM_MODULE_ARMOR2);
    strcpy(COMM_MODULE_ARMOR3,LANG_COMM_MODULE_ARMOR3);
    strcpy(COMM_MODULE_ARMOR4,LANG_COMM_MODULE_ARMOR4);
    strcpy(COMM_MODULE_ARMOR5,LANG_COMM_MODULE_ARMOR5);
    strcpy(COMM_MODULE_ARMOR6,LANG_COMM_MODULE_ARMOR6);
    strcpy(COMM_MODULE_ARMOR7,LANG_COMM_MODULE_ARMOR7);
    strcpy(COMM_MODULE_ARMOR8,LANG_COMM_MODULE_ARMOR8);
    strcpy(COMM_MODULE_ARMOR9,LANG_COMM_MODULE_ARMOR9);
    strcpy(COMM_MODULE_SPEEDMON0,LANG_COMM_MODULE_SPEEDMON0);
    strcpy(COMM_MODULE_SPEEDMON1,LANG_COMM_MODULE_SPEEDMON1);
    strcpy(COMM_MODULE_SPEEDMON2,LANG_COMM_MODULE_SPEEDMON2);
    strcpy(COMM_MODULE_RFID,LANG_COMM_MODULE_RFID);
    strcpy(COMM_MODULE_CAMERA,LANG_COMM_MODULE_CAMERA);
    strcpy(COMM_MODULE_LOCATOR,LANG_COMM_MODULE_LOCATOR);
    strcpy(COMM_MODULE_POWERMGR,LANG_COMM_MODULE_POWERMGR);
    strcpy(COMM_MODULE_CAPACITANCE,LANG_COMM_MODULE_CAPACITANCE);
    strcpy(COMM_MODULE_EXT_A0,LANG_COMM_MODULE_EXT_A0);
    strcpy(COMM_MODULE_EXT_A1,LANG_COMM_MODULE_EXT_A1);
    strcpy(COMM_MODULE_EXT_A2,LANG_COMM_MODULE_EXT_A2);
    strcpy(COMM_MODULE_EXT_A3,LANG_COMM_MODULE_EXT_A3);
    strcpy(COMM_MODULE_EXT_A4,LANG_COMM_MODULE_EXT_A4);
    strcpy(COMM_MODULE_EXT_A5,LANG_COMM_MODULE_EXT_A5);
    strcpy(COMM_MODULE_EXT_A6,LANG_COMM_MODULE_EXT_A6);
    strcpy(COMM_MODULE_EXT_B0,LANG_COMM_MODULE_EXT_B0);
    strcpy(COMM_MODULE_EXT_B1,LANG_COMM_MODULE_EXT_B1);
    strcpy(COMM_MODULE_EXT_B2,LANG_COMM_MODULE_EXT_B2);
    strcpy(COMM_MODULE_EXT_C0,LANG_COMM_MODULE_EXT_C0);
    strcpy(COMM_MODULE_EXT_C1,LANG_COMM_MODULE_EXT_C1);
    strcpy(COMM_MODULE_EXT_C2,LANG_COMM_MODULE_EXT_C2);
    strcpy(COMM_MODULE_SERVER,LANG_COMM_MODULE_SERVER);
    strcpy(COMM_MODULE_,LANG_COMM_MODULE_);
    strcpy(MAIN_FACTORY_TIP,LANG_MAIN_FACTORY_TIP);
    strcpy(MODULE_STATUS_CODE_STR_0,LANG_MODULE_STATUS_CODE_STR_0);
    strcpy(MODULE_STATUS_CODE_STR_1,LANG_MODULE_STATUS_CODE_STR_1);
    strcpy(MODULE_STATUS_CODE_STR_2,LANG_MODULE_STATUS_CODE_STR_2);
    strcpy(MODULE_STATUS_CODE_STR_3,LANG_MODULE_STATUS_CODE_STR_3);
    strcpy(MODULE_STATUS_CODE_STR_50,LANG_MODULE_STATUS_CODE_STR_50);
    strcpy(MODULE_STATUS_CODE_STR_51,LANG_MODULE_STATUS_CODE_STR_51);
    strcpy(MODULE_STATUS_CODE_STR_52,LANG_MODULE_STATUS_CODE_STR_52);
    strcpy(MODULE_STATUS_CODE_STR_53,LANG_MODULE_STATUS_CODE_STR_53);
    strcpy(MODULE_STATUS_CODE_STR_60,LANG_MODULE_STATUS_CODE_STR_60);
    strcpy(MODULE_STATUS_CODE_STR_61,LANG_MODULE_STATUS_CODE_STR_61);
    strcpy(MODULE_STATUS_CODE_STR_62,LANG_MODULE_STATUS_CODE_STR_62);
    strcpy(MODULE_STATUS_CODE_STR_63,LANG_MODULE_STATUS_CODE_STR_63);
    strcpy(MODULE_STATUS_CODE_STR_64,LANG_MODULE_STATUS_CODE_STR_64);
    strcpy(MODULE_STATUS_CODE_STR_65,LANG_MODULE_STATUS_CODE_STR_65);
    strcpy(MODULE_STATUS_CODE_STR_70,LANG_MODULE_STATUS_CODE_STR_70);
    strcpy(MODULE_STATUS_CODE_STR_71,LANG_MODULE_STATUS_CODE_STR_71);
    strcpy(MODULE_STATUS_CODE_STR_90,LANG_MODULE_STATUS_CODE_STR_90);
    strcpy(MODULE_STATUS_CODE_STR_A0,LANG_MODULE_STATUS_CODE_STR_A0);
    strcpy(MODULE_STATUS_CODE_STR_A1,LANG_MODULE_STATUS_CODE_STR_A1);
    strcpy(MODULE_STATUS_CODE_STR_A2,LANG_MODULE_STATUS_CODE_STR_A2);
    strcpy(MODULE_STATUS_CODE_STR_A3,LANG_MODULE_STATUS_CODE_STR_A3);
    strcpy(MODULE_STATUS_CODE_STR_AA,LANG_MODULE_STATUS_CODE_STR_AA);
    strcpy(MODULE_STATUS_CODE_STR_B0,LANG_MODULE_STATUS_CODE_STR_B0);
    strcpy(MODULE_STATUS_CODE_STR_FF,LANG_MODULE_STATUS_CODE_STR_FF);
    strcpy(MODULE_STATUS_CODE_STR_RES,LANG_MODULE_STATUS_CODE_STR_RES);
    load_sel = k_language_english;
  }
  ui_lang_load_dynamicy_str(load_sel);
  return;
}



/* ===== UNIT END 0041ce04_language_update ===== */
/* ===== UNIT BEGIN 00421c14_ui_lang_set_dynamicy_str BYTES=1041 SHA256=072ee28a8c075afd894275c836ff3d9c7f19f3afa00594c3803940dd5edabc1b ===== */
/* 00421c14 ui_lang_set_dynamicy_str */

/* file-local dynamic-language constants */
#define k_ui_lang_dynamic_size 0x90 /* bytes of the dynamic string table */
#define k_ui_lang_param_magic 0x8712ba01 /* first word of the persisted language block */
#define k_ui_lang_param_block_size 0x94 /* magic word + string table */

void ui_lang_set_dynamicy_str(void *lang_blob_src,char persist)

{
  unsigned char __pad16[16]; unsigned char __frame[164];
#define param_block_magic (*( undefined4 * )( __frame + 0 ))
  undefined1 dyn_str_copy [152]; /* string table copied next to the magic */
  
  memcpy(dynamic_str,lang_blob_src,k_ui_lang_dynamic_size);
  if (persist != '\0') {
    if (dynamic_str_initflag == '\0') {
      ui_lang_init_dynamicy_str();
    }
    memcpy(dynamic_str,lang_blob_src,k_ui_lang_dynamic_size);
    memcpy(dyn_str_copy,dynamic_str,k_ui_lang_dynamic_size);
    param_block_magic = k_ui_lang_param_magic;
    param_write(0,0xb,&param_block_magic,k_ui_lang_param_block_size);
  }
  dynamic_str_initflag = 1;
  return;
}



/* ===== UNIT END 00421c14_ui_lang_set_dynamicy_str ===== */
/* ===== UNIT BEGIN 0042b8b0_FUN_0042b8b0 BYTES=674 SHA256=08455d7a886afb553f18214481b87ad6989b5f7ddf562b382f509bbe9e69a94e ===== */
/* 0042b8b0 ui_shoot_data_store_cb (was FUN_0042b8b0) */
void ui_shoot_data_store_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b8b0");
void ui_shoot_data_store_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: shooter_idx selects the angle table entry. */
  uint shooter_idx;
  
  shooter_idx = *(byte *)(event_msg + 9) & 0x1f;
  if (shooter_idx < 3) {
    (&g_angle_info_angle0_tab)[shooter_idx * 3] = *(undefined4 *)(event_msg + 0xf);
  }
  *(undefined4 *)(&g_angle_info_angle1_tab + shooter_idx * 0xc) = *(undefined4 *)(event_msg + 0x13);
  *(undefined4 *)(&g_angle_info_angle2_tab + shooter_idx * 0xc) = *(undefined4 *)(event_msg + 0xf);
  return;
}



/* ===== UNIT END 0042b8b0_FUN_0042b8b0 ===== */
/* ===== UNIT BEGIN 0042b90c_FUN_0042b90c BYTES=555 SHA256=ab5943cdd5399f65f24b10f04031b1ac5e0e915580416381229a7979b6c06652 ===== */
/* 0042b90c ui_port_is_valid (was FUN_0042b90c) */
bool ui_port_is_valid(int port) __asm__("FUN_0042b90c");
bool ui_port_is_valid(int port)

{
  /* wave 2: port is validated against the robot id and returns port_ok. */
  char robot_id;
  bool port_ok;
  
  robot_id = sysparam_get_robotid();
  if (((0x13 < port - 1U) && (5 < port - 0x101U)) || (port_ok = true, 0x13 < (byte)(robot_id - 1U))
     ) {
    if ((port - 0x65U < 0x14) || (port_ok = false, port - 0x165U < 6)) {
      port_ok = (byte)(robot_id + 0x9bU) < 0x14;
    }
  }
  return port_ok;
}



/* ===== UNIT END 0042b90c_FUN_0042b90c ===== */
/* ===== UNIT BEGIN 0042b98c_FUN_0042b98c BYTES=1428 SHA256=f1765b08102dc6481122dd204c313bcd1d8cacff1458ee35a6016b3dbd27a3e7 ===== */
/* 0042b98c ui_cmd_0x1800_cb (was FUN_0042b98c) */
void ui_cmd_0x1800_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b98c");
void ui_cmd_0x1800_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: port_val is the byte-swapped port checked by ui_port_is_valid. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int port_ok;
  ushort port_val;
  undefined1 sendcfg_ctx [24];
  
  if ((ushort)(*(ushort *)(event_msg + 0xf) >> 8 | *(ushort *)(event_msg + 0xf) << 8) == 0x301) {
    port_ok = ui_port_is_valid(*(ushort *)(event_msg + 0x13) >> 8 | *(ushort *)(event_msg + 0x13) << 8);
    if (port_ok == 0) {
      return;
    }
    port_ok = ui_port_is_valid(*(ushort *)(event_msg + 0x15) >> 8 | *(ushort *)(event_msg + 0x15) << 8);
    if (port_ok == 0) {
      return;
    }
    port_val = *(ushort *)(event_msg + 0x11) >> 8 | *(ushort *)(event_msg + 0x11) << 8;
    if (0x2ff < port_val) {
      return;
    }
    if (port_val < 0x200) {
      if (port_val < 0x105) {
        if (port_val < 0x100) {
          return;
        }
      }
      else if (port_val != 0x110) {
        return;
      }
    }
  }
  protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x29,event_msg + 0xf,
                (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  return;
}



/* ===== UNIT END 0042b98c_FUN_0042b98c ===== */
/* ===== UNIT BEGIN 0042bae4_FUN_0042bae4 BYTES=1456 SHA256=7151c7d235898a61f28fc5ba864a0d0100ce844dec128ee6301628b588c3e77e ===== */
/* 0042bae4 ui_time_sync_cb (was FUN_0042bae4) */
/* WARNING: Removing unreachable block (ram,0x0042bb38) */

void ui_time_sync_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042bae4");
void ui_time_sync_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: ntp_* hold the NTP timestamp written back on cmd 0x1801. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint ntp_hi;
  uint ntp_lo;
  ulonglong ntp_ts_min;
  undefined8 ntp_ts;
  undefined1 sendcfg_ctx [24];
  
  if ((ushort)(*(ushort *)(event_msg + 0xf) >> 8 | *(ushort *)(event_msg + 0xf) << 8) == 1) {
    ntp_ts_min = ntp_timestamp_ms();
    if (ntp_ts_min < 0xd5119ee8c9) {
      *(undefined4 *)(event_msg + 0x18) = 0;
      *(undefined4 *)(event_msg + 0x14) = 0;
    }
    else {
      ntp_ts = ntp_timestamp_ms();
      ntp_hi = (uint)((ulonglong)ntp_ts >> 0x20);
      ntp_lo = (uint)ntp_ts;
      *(uint *)(event_msg + 0x18) =
           ntp_hi << 0x18 | ntp_hi >> 0x18 | (ntp_hi & 0xff0000) >> 8 | (ntp_hi & 0xff00) << 8;
      *(uint *)(event_msg + 0x14) =
           ntp_lo << 0x18 | ntp_lo >> 0x18 | (ntp_lo & 0xff0000) >> 8 | (ntp_lo & 0xff00) << 8;
    }
  }
  protocol_sendcfg_receiver(sendcfg_ctx,0xf,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x1801,event_msg + 0xf,
                (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  return;
}



/* ===== UNIT END 0042bae4_FUN_0042bae4 ===== */
/* ===== UNIT BEGIN 0042bc2c_FUN_0042bc2c BYTES=861 SHA256=973231fe35216627188ca3db25d89d4ac41e9637080b72c246722269c3e6683a ===== */
/* 0042bc2c ui_send_msg_0x1801 (was FUN_0042bc2c) */
void ui_send_msg_0x1801(int msg_id,void *payload,size_t payload_len) __asm__("FUN_0042bc2c");
void ui_send_msg_0x1801(int msg_id,void *payload,size_t payload_len)

{
  /* wave 2: msg_id is sent byte-swapped as the 16-bit prefix before the payload. */
  /* wave 2: stack buffers and split packet fields renamed. */
  unsigned char __pad16[16]; unsigned char __frame[6161];
#define msg_id_be (*( ushort * )( __frame + 0 ))
  undefined1 send_buf [130];
  undefined1 sendcfg_ctx [28];
  
  msg_id_be = (ushort)((uint)msg_id >> 8) | (ushort)(msg_id << 8);
  memcpy(send_buf,payload,payload_len);
  protocol_sendcfg_receiver(sendcfg_ctx,0xf,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x1801,&msg_id_be,payload_len + 2);
  return;
}



/* ===== UNIT END 0042bc2c_FUN_0042bc2c ===== */
/* ===== UNIT BEGIN 0042bcb0_FUN_0042bcb0 BYTES=733 SHA256=e8a9ca21ce91ba07fad3b641daa9ff1dfdfe8d328e44ffabfeaadff68946c010 ===== */
/* 0042bcb0 ui_event_notify_cb (was FUN_0042bcb0) */
void ui_event_notify_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042bcb0");
void ui_event_notify_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: event_class selects the warning code sent in notify_pkt on cmd 0x206. */
  uint event_class;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define notify_pkt (*( byte (*)[12] )( __frame + 0 ))
  event_class = *(byte *)(event_msg + 0x17) & 3;
  if (event_class - 1 < 2) {
    notify_pkt[0] = 0;
  }
  else {
    if (event_class != 3) {
      return;
    }
    notify_pkt[0] = 0x50;
  }
  notify_pkt[0] = notify_pkt[0] | *(byte *)(event_msg + 9) & 0xf;
  ui_send_msg_0x1801(0x206,notify_pkt,1);
  return;
}



/* ===== UNIT END 0042bcb0_FUN_0042bcb0 ===== */
/* ===== UNIT BEGIN 0042bd34_FUN_0042bd34 BYTES=2052 SHA256=5280eebddd30623a7987c4abb953f057c4bd5992a300bda1e66c12d549b4f429 ===== */
/* 0042bd34 ui_shoot_data_report_cb (was FUN_0042bd34) */
#define k_ui_cmd_shoot_report 0x207
#define k_ui_cmd_warning 0x206
#define k_ui_warn_speed_exceeded 0x20
#define k_ui_warn_heat_exceeded 0x30
void ui_shoot_data_report_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042bd34");
void ui_shoot_data_report_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: shoot_evt_* form the cmd 0x207 shot report; warn_pkt carries cmd 0x206 warnings. */
  undefined4 float_val;
  undefined4 threshold_val;
  int cmp_ret;
  byte shooter_idx;
  char report_flag;
  unsigned char __pad16[16]; unsigned char __frame[535];
#define shoot_evt_idx (*( undefined1 * )( __frame + 0 ))
#define shoot_evt_flag (*( char * )( __frame + 1 ))
#define shoot_evt_speed (*( undefined1 * )( __frame + 2 ))
#define shoot_evt_heat (*( undefined4 * )( __frame + 3 ))
#define warn_pkt (*( undefined1 (*)[8] )( __frame + 8 ))

  shooter_idx = *(byte *)(event_msg + 9) & 0x1f;
  if ((*(byte *)(event_msg + 9) & 0x1f) == 0) {
    report_flag = '\x01';
  }
  else {
    report_flag = (shooter_idx == 1) + '\x02';
  }
  shoot_evt_idx = *(undefined1 *)(event_msg + 0xf);
  float_val = HOST_ENDIAN_FLOAT(*(undefined4 *)(event_msg + 0x14));
  shoot_evt_speed = __fixunssfsi(float_val);
  shoot_evt_heat = *(undefined4 *)(event_msg + 0x10);
  shoot_evt_flag = report_flag;
  ui_send_msg_0x1801(k_ui_cmd_shoot_report,&shoot_evt_idx,7);
  float_val = HOST_ENDIAN_FLOAT(*(undefined4 *)(event_msg + 0x10));
  threshold_val = Shooter_GetSpeedThreshold(shooter_idx);
  cmp_ret = __gtsf2(float_val,threshold_val);
  if (0 < cmp_ret) {
    warn_pkt[0] = k_ui_warn_speed_exceeded;
    ui_send_msg_0x1801(k_ui_cmd_warning,warn_pkt,1);
  }
  float_val = GameState_GetShootHeat(shooter_idx);
  threshold_val = GameState_GetShootHeatThreshold(shooter_idx);
  threshold_val = __addsf3(threshold_val,threshold_val);
  cmp_ret = __gtsf2(float_val,threshold_val);
  if (0 < cmp_ret) {
    warn_pkt[0] = k_ui_warn_heat_exceeded;
    ui_send_msg_0x1801(k_ui_cmd_warning,warn_pkt,1);
  }
  return;
}



/* ===== UNIT END 0042bd34_FUN_0042bd34 ===== */
/* ===== UNIT BEGIN 00431c40_FUN_00431c40 BYTES=2801 SHA256=37a27ef1ecae1dd7a9f1d76e664cd4893e8743692cbe19d9b45b997c0de0ea2a ===== */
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



/* ===== UNIT END 00431c40_FUN_00431c40 ===== */
/* ===== UNIT BEGIN 00431df0_key_init BYTES=244 SHA256=e9f282bac90bcd6d49586338a3657f474d6541a6b27d0e45b094856731e4f347 ===== */
/* 00431df0 key_init */

void key_init(void)

{
  gpio_export(0xe);
  gpio_export(0x10);
  gpio_export(0xb);
  gpio_export(0xc);
  gpio_direction(0xe,0);
  gpio_direction(0x10,0);
  gpio_direction(0xb,0);
  gpio_direction(0xc,0);
  return;
}



/* ===== UNIT END 00431df0_key_init ===== */
/* ===== UNIT BEGIN 00431e50_key_deinit BYTES=155 SHA256=b654a82003ad0ce4e42a9f64e409bb6fb8ffd99a1b84deb7cf6212f9abe59d46 ===== */
/* 00431e50 key_deinit */

void key_deinit(void)

{
  gpio_unexport(0xe);
  gpio_unexport(0x10);
  gpio_unexport(0xb);
  gpio_unexport(0xc);
  return;
}



/* ===== UNIT END 00431e50_key_deinit ===== */
/* ===== UNIT BEGIN 00431e80_key_read BYTES=1108 SHA256=72d51ee4abd266f5081100660c56fb745dc0112ca435118ba9aa1b4ff61497ec ===== */
/* 00431e80 key_read */

undefined4 key_read(void)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  undefined1 key0_event;
  undefined1 key1_event;
  undefined1 key2_event;
  undefined1 key3_event;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define key_result (*( undefined4 * )( __frame + 0 ))
#define key_result (*( ret_t * )( __frame + 0 ))
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  key0_event = key_scan(0,0xb); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key1_event = key_scan(1,0xc); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key2_event = key_scan(2,0xe); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key3_event = key_scan(3,0x10); { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_chg",r); }
  key_result = CONCAT13(key3_event,CONCAT12(key2_event,CONCAT11(key1_event,key0_event)));
  { unsigned r; __asm__ volatile("lw %0,100($30)":"=r"(r)); if(r!=exp_ra) dbgv("kr_ret",r); }

}



/* ===== UNIT END 00431e80_key_read ===== */
/* ===== UNIT BEGIN 00431ed8_key_read_raw BYTES=163 SHA256=ec4fb33653a36a1a921b27058e2a4c1881cb01c8cdd0ef378f7bfeb92132f33a ===== */
/* 00431ed8 key_read_raw */

undefined1 key_read_raw(undefined2 gpio_pin)

{
  undefined1 pin_level;
  
  pin_level = gpio_read(gpio_pin);
  return pin_level;
}



/* ===== UNIT END 00431ed8_key_read_raw ===== */
