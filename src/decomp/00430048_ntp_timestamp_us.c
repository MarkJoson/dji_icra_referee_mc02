/* 00430048 ntp_timestamp_us */

undefined4 ntp_timestamp_us(void)

{
  unsigned char __pad16[16]; unsigned char __frame[48];
#define now_timeval (*( timeval * )( __frame + 0 ))
  gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
  return (int)((ulonglong)((longlong)now_timeval.tv_sec * 1000000 + (longlong)now_timeval.tv_usec) >> 0x20
              );
}


