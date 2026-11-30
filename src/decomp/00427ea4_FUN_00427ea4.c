/* 00427ea4 com_forword_check_magic (was FUN_00427ea4) */
void com_forword_check_magic(char *scan_ptr,int scan_len,int_u *p_magic_pos) __asm__("FUN_00427ea4");
void com_forword_check_magic(char *scan_ptr,int scan_len,int_u *p_magic_pos)

{
  /* wave 2: scan_ptr/scan_len walk the receive buffer while p_magic_pos tracks the sync magic. */
  int next_pos;
  char *p_end;
  
  p_end = scan_ptr + scan_len;
  do {
    if (scan_ptr == p_end) {
      return;
    }
    next_pos = *p_magic_pos + 1;
    if (*scan_ptr == (&k_protocol_forward_frame_magic)[*p_magic_pos]) {
      *p_magic_pos = next_pos;
      if (next_pos == 0x10) {
        set_forword_mode(0);
        return;
      }
    }
    else {
      *p_magic_pos = 0;
    }
    scan_ptr = scan_ptr + 1;
  } while( true );
}


