/* 00440f50 sleepus */

#define k_usec_per_sec 1000000 /* microseconds per second */
#define k_errno_eintr 4 /* EINTR: retry select() */

/* WARNING: Removing unreachable block (ram,0x00440f60) */

void sleepus(uint usecs)

{
  extern int rm_quiet;
  int rc;
  int_u *p_errno;
  unsigned char __pad16[16]; unsigned char __frame[16];
extern void dbgv(const char*,unsigned);
#define sleep_ts (*( timeval * )( __frame + 0 ))
  /* select() timeout: convert microseconds into a timeval. */
  sleep_ts.tv_sec = usecs / k_usec_per_sec;
  sleep_ts.tv_usec = usecs % k_usec_per_sec;
  { unsigned rr; __asm__ volatile("lw %0,84($30)":"=r"(rr)); if (!rm_quiet || 1) dbgv("sra_in",rr); }
  do {
    rc = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&sleep_ts);
    if (-1 < rc) {
      { unsigned rr; __asm__ volatile("lw %0,84($30)":"=r"(rr)); if (!rr) dbgv("sra0",usecs); }
      return;
    }
    p_errno = __errno_location();
  } while (*p_errno == k_errno_eintr);
  return;
}


