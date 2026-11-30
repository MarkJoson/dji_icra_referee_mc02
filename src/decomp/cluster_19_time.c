/* Cluster: time
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00440f50_sleepus BYTES=977 SHA256=2583f98b6cdd6c764f0ffbddb0b0d5fe88e7a1b82dfae2d4efce375239ca8bb7 ===== */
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



/* ===== UNIT END 00440f50_sleepus ===== */
/* ===== UNIT BEGIN 004411c8_get_timediff_us BYTES=675 SHA256=4e51a3f485b54295bfaf7196c7e713bf19ae61c00664b7bc4617ef710d492948 ===== */
/* 004411c8 get_timediff_us */

#define k_usec_per_sec 1000000 /* microseconds per second */

int get_timediff_us(undefined4 clock_id,int_u *start_ts)

{
  unsigned char __pad16[16]; unsigned char __frame[20];
#define sec (*( int_u * )( __frame + 0 ))
#define usec (*( int_u * )( __frame + 4 ))
extern void dbgv(const char*,unsigned);

  unsigned exp_ra; __asm__ volatile("move %0,$31":"=r"(exp_ra));
  /* Elapsed microseconds since start_ts. */
  get_systemtime(clock_id,&sec);
  { unsigned s0; __asm__ volatile("lw %0,76($30)":"=r"(s0)); if(s0!=exp_ra){ dbgv("gtd_chg",s0); dbgv("gtd_exp",exp_ra);} }
  return (sec - *start_ts) * k_usec_per_sec + (usec - start_ts[1]);
}



/* ===== UNIT END 004411c8_get_timediff_us ===== */
/* ===== UNIT BEGIN 0044121c_sleepus_until BYTES=374 SHA256=d76bbe9d7a5ba457440d8048c7b5bfd57584c90ce4e1437dc95c91c5dca6f7b3 ===== */
/* 0044121c sleepus_until */

void sleepus_until(undefined4 clock_id,int_u *start_ts,int target_us)

{
  int elapsed_us;
  
  /* Sleep for the remaining time until target_us, then refresh start_ts. */
  elapsed_us = get_timediff_us(clock_id,start_ts);
  sleepus(target_us - elapsed_us & ~(target_us - elapsed_us) >> 0x1f);
  get_systemtime(clock_id,start_ts);
  return;
}



/* ===== UNIT END 0044121c_sleepus_until ===== */
