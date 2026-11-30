/* 004300f8 ntp_timestamp_s */

__time_t ntp_timestamp_s(void)

{
  unsigned char __pad16[16]; unsigned char __frame[16];
#define now_timeval (*( timeval * )( __frame + 0 ))
  gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
  return now_timeval.tv_sec;
}


