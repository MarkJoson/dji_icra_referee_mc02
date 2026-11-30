/* 004338f0 scroll_text_refresh */

/* WARNING: Removing unreachable block (ram,0x0043394c) */

void scroll_text_refresh(char *scroll_state)

{
  byte box_w;
  longlong now_ms64;
  size_t text_len;
  int draw_x;
  byte *p_char;
  uint ch_code;
  uint now_ms;
  int counter;
  uint offset_or_x;
  int phase_idx;
  int text_len_i;
  int scroll_off;
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_timeval (*( timeval * )( __frame + 0 ))
#define scroll_phases (*( short (*)[6] )( __frame + 8 ))

  /* Scroll state layout: text at +0, x/y/width at +0x80..0x82, step at +0x84,
     scroll counter at +0x88, alignment at +0x8c, timestamp at +0x90. */
  text_len = strlen(scroll_state);
  box_w = scroll_state[0x82];
  if (scroll_state[0x8d] != '\0') {
    gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
    now_ms64 = (longlong)now_timeval.tv_sec * 1000 + (longlong)(now_timeval.tv_usec / 1000);
    now_ms = (uint)now_ms64;
    if (((uint)((ulonglong)now_ms64 >> 0x20) != (uint)(now_ms < now_ms - *(int_u *)(scroll_state + 0x90))) ||
       (*(uint *)(scroll_state + 0x84) <= now_ms - *(int_u *)(scroll_state + 0x90))) {
      counter = ((text_len * 6 & 0xffff) - (uint)box_w) * 0x10000;
      offset_or_x = counter >> 0x10;
      oled_clear_frame(scroll_state[0x80],scroll_state[0x81],scroll_state[0x80] + scroll_state[0x82],
                       scroll_state[0x81] + '\f',0);
      text_len_i = (int)(short)text_len;
      if ((int)offset_or_x < 1) {
        if (scroll_state[0x8c] == '\x02') {
          offset_or_x = (uint)(short)((int)(offset_or_x - (counter >> 0x1f)) >> 1);
        }
        else {
          offset_or_x = offset_or_x & -(uint)(scroll_state[0x8c] == '\x01');
        }
        counter = 0;
        while (counter < text_len_i) {
          ch_code = (uint)(byte)scroll_state[counter];
          now_ms = (uint)(byte)scroll_state[0x80];
          if (ch_code - 0x20 < 0x5e) {
            oled_show_char_box(0,(now_ms - offset_or_x) + counter * 6 & 0xff,scroll_state[0x81],now_ms,
                               scroll_state[0x81],scroll_state[0x82],0xc,ch_code,0xc,0);
            counter = counter + 1;
          }
          else {
            buffer_ShowChinese1212_box
                      (0,(int)(((now_ms - offset_or_x) + counter * 6) * 0x1000000) >> 0x18,(int)scroll_state[0x81]
                       ,now_ms,scroll_state[0x81],scroll_state[0x82],0xc,0,scroll_state + counter);
            counter = counter + 2;
          }
        }
      }
      else {
        counter = *(int_u *)(scroll_state + 0x88);
        offset_or_x = (int)(short)(text_len * 6) + 6;
        if (offset_or_x == 0) {
          trap(0x1c00);
        }
        *(uint *)(scroll_state + 0x88) = counter + 1U;
        *(uint *)(scroll_state + 0x90) = now_ms;
        phase_idx = 0;
        scroll_phases[0] = (short)((counter + 1U) % offset_or_x);
        scroll_phases[1] = scroll_phases[0] - (short)offset_or_x;
        do {
          for (counter = 0; counter < text_len_i; counter = counter + 1) {
            box_w = scroll_state[0x80];
            scroll_off = (int)*(short_u *)((int)scroll_phases + phase_idx);
            draw_x = ((char)box_w - scroll_off) + counter * 6;
            now_ms = (uint)(byte)scroll_state[0x82];
            if ((int)(now_ms + 0x18) < draw_x) break;
            p_char = (byte *)(scroll_state + counter);
            if (((char)box_w + -0x18 <= draw_x) || (0x5d < (byte)(*p_char - 0x20))) {
              offset_or_x = (uint)box_w;
              if (*p_char - 0x20 < 0x5e) {
                oled_show_char_box(0,(offset_or_x - scroll_off) + counter * 6 & 0xff,scroll_state[0x81],offset_or_x,
                                   scroll_state[0x81],now_ms,0xc,(uint)*p_char,0xc,0);
              }
              else {
                draw_x = counter * 6;
                counter = counter + 1;
                buffer_ShowChinese1212_box
                          (0,(int)(((offset_or_x - scroll_off) + draw_x) * 0x1000000) >> 0x18,
                           (int)scroll_state[0x81],offset_or_x,scroll_state[0x81],now_ms,0xc,0,p_char);
              }
              if (counter == text_len_i + -1) {
                oled_show_char_box(0,((uint)(byte)scroll_state[0x80] - scroll_off) + text_len_i * 6 & 0xff,
                                   scroll_state[0x81],(uint)(byte)scroll_state[0x80],scroll_state[0x81],
                                   scroll_state[0x82],0xc,0x20,0xc,0);
              }
            }
          }
          phase_idx = phase_idx + 2;
        } while (phase_idx != 4);
      }
    }
  }
  return;
}


