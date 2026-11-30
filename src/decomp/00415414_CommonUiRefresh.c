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


