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


