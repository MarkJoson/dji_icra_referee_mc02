/* 0044116c get_systemtime_64ms */

#define k_msec_per_sec 1000 /* milliseconds per second; also microseconds per millisecond */

/* WARNING: Removing unreachable block (ram,0x0044118c) */

undefined4 get_systemtime_64ms(undefined4 clock_id)

{
  unsigned char __pad16[16]; unsigned char __frame[1020];
#define sec (*( int_u * )( __frame + 0 ))
#define usec (*( int_u * )( __frame + 4 ))

  /* Millisecond timestamp; the high 32 bits are returned (64-bit intermediate). */
  get_systemtime(clock_id,&sec);
  return (int)((ulonglong)((longlong)sec * k_msec_per_sec + (longlong)(usec / k_msec_per_sec)) >> 0x20);
}


