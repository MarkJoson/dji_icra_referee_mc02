/* 00433578 scroll_text */

/* WARNING: Removing unreachable block (ram,0x0043365c) */

void scroll_text(char *scroll_state,byte x_start,byte y_start,byte box_w,uint align_mode,int scroll_step,
                char *fmt,undefined4 fmt_args)

{
  int text_width_i;
  size_t text_len;
  byte *p_char;
  int char_off;
  int row_off;
  uint y_origin;
  uint text_offset;
  uint box_width;
  uint x_origin;
  char text_buf [128];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_timeval (*( timeval * )( __frame + 0 ))
  undefined1 *p_args;
  
  y_origin = (uint)y_start;
  x_origin = (uint)x_start;
  box_width = (uint)box_w;
  p_args = (undefined1 *)&fmt_args;
  vsnprintf(text_buf,0x80,fmt,p_args);
  text_width_i = strncmp(text_buf,scroll_state,0x80);
  if ((((text_width_i != 0) || (scroll_state[0x8d] == '\0')) || ((byte)scroll_state[0x8c] != align_mode)) ||
     ((((int)scroll_state[0x80] != x_origin || ((int)scroll_state[0x81] != y_origin)) ||
      (((byte)scroll_state[0x82] != box_width || (*(int_u *)(scroll_state + 0x84) != scroll_step)))))) {
    gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
    memset(scroll_state,0,0x94);
    *(int_u *)(scroll_state + 0x90) = now_timeval.tv_usec / 1000 + now_timeval.tv_sec * 1000;
    *(int_u *)(scroll_state + 0x84) = scroll_step;
    scroll_state[0x8d] = '\x01';
    scroll_state[0x80] = x_start;
    scroll_state[0x81] = y_start;
    scroll_state[0x82] = box_w;
    scroll_state[0x8c] = (char)align_mode;
    strcpy(scroll_state,text_buf);
    text_len = strlen(scroll_state);
    text_width_i = ((text_len & 0xff) * 6 - (uint)(byte)scroll_state[0x82]) * 0x10000;
    text_offset = text_width_i >> 0x10;
    if ((int)text_offset < 0) {
      if (align_mode == 2) {
        text_offset = (int)(text_offset - (text_width_i >> 0x1f)) >> 1;
      }
      else {
        text_offset = text_offset & -(uint)(align_mode == 1);
      }
    }
    else {
      text_offset = 0;
    }
    text_width_i = 0;
    oled_clear_frame(x_origin,y_origin,x_origin + box_width & 0xff,y_origin + 0xc & 0xff,0);
    do {
      p_char = (byte *)(scroll_state + text_width_i);
      if ((int)(text_len & 0xff) <= text_width_i) {
        return;
      }
      x_origin = (uint)*p_char;
      y_origin = (uint)(byte)scroll_state[0x80];
      if (x_origin - 0x20 < 0x5e) {
        oled_show_char_box(0,(y_origin - text_offset) + text_width_i * 6 & 0xff,scroll_state[0x81],y_origin,scroll_state[0x81],
                           scroll_state[0x82],0xc,x_origin,0xc,0);
        char_off = text_width_i << 1;
      }
      else {
        char_off = text_width_i * 6;
        text_width_i = text_width_i + 1;
        buffer_ShowChinese1212_box
                  (0,(int)(((y_origin - text_offset) + char_off) * 0x1000000) >> 0x18,(int)scroll_state[0x81],y_origin,
                   scroll_state[0x81],scroll_state[0x82],0xc,0,p_char);
        char_off = text_width_i * 2;
      }
      row_off = text_width_i * 8;
      text_width_i = text_width_i + 1;
    } while (row_off - char_off <= (int)(box_width + 0x18));
  }
  return;
}


