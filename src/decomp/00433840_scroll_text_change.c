/* 00433840 scroll_text_change */

/* WARNING: Removing unreachable block (ram,0x004338b4) */

void scroll_text_change(char *scroll_state,char *fmt,undefined4 fmt_arg0,undefined4 fmt_arg1)

{
  size_t new_len;
  size_t state_len;
  undefined4 va_arg0;
  undefined4 va_arg1;
  char text_buf [128];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_timeval (*( timeval * )( __frame + 0 ))
  undefined4 *p_args;
  
  p_args = &va_arg0;
  va_arg0 = fmt_arg0;
  va_arg1 = fmt_arg1;
  vsnprintf(text_buf,0x80,fmt,p_args);
  strcpy(scroll_state,text_buf);
  new_len = strlen(text_buf);
  state_len = strlen(scroll_state);
  if (new_len != state_len) {
    gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
    scroll_state[0x88] = '\0';
    scroll_state[0x89] = '\0';
    scroll_state[0x8a] = '\0';
    scroll_state[0x8b] = '\0';
    *(int_u *)(scroll_state + 0x90) = now_timeval.tv_usec / 1000 + now_timeval.tv_sec * 1000;
  }
  return;
}


