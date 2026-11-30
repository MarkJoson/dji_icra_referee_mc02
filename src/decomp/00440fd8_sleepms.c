/* 00440fd8 sleepms */

#define k_msec_per_sec 1000 /* milliseconds per second */
#define k_errno_eintr 4 /* EINTR: retry select() */

/* WARNING: Removing unreachable block (ram,0x00440fe4) */

void sleepms(uint msecs)

{
  int rc;
  int_u *p_errno;
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define sleep_ts (*( timeval * )( __frame + 0 ))
  /* select() timeout: convert milliseconds into a timeval. */
  sleep_ts.tv_sec = msecs / k_msec_per_sec;
  sleep_ts.tv_usec = (msecs % k_msec_per_sec) * k_msec_per_sec;
  do {
    rc = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&sleep_ts);
    if (-1 < rc) {
      return;
    }
    p_errno = __errno_location();
  } while (*p_errno == k_errno_eintr);
  return;
}


