/* 00441068 sleeps */

#define k_errno_eintr 4 /* EINTR: retry select() */

void sleeps(__time_t seconds)

{
  int rc;
  int_u *p_errno;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define sleep_ts (*( timeval * )( __frame + 0 ))
  sleep_ts.tv_usec = 0;
  sleep_ts.tv_sec = seconds;
  do {
    rc = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&sleep_ts);
    if (-1 < rc) {
      return;
    }
    p_errno = __errno_location();
  } while (*p_errno == k_errno_eintr);
  return;
}


