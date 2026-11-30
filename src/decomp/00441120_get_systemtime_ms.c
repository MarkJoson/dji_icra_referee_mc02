/* 00441120 get_systemtime_ms */

#define k_msec_per_sec 1000 /* milliseconds per second; also microseconds per millisecond */

/* WARNING: Removing unreachable block (ram,0x0044115c) */

int get_systemtime_ms(undefined4 clock_id)

{
  unsigned char __pad16[16]; unsigned char __frame[1020];
#define sec (*( int_u * )( __frame + 0 ))
#define usec (*( int_u * )( __frame + 4 ))

  /* Truncated 32-bit millisecond timestamp. */
  get_systemtime(clock_id,&sec);
  return sec * k_msec_per_sec + usec / k_msec_per_sec;
}


