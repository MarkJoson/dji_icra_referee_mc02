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


