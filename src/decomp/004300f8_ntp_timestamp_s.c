/* 004300f8 ntp_timestamp_s */

__time_t ntp_timestamp_s(void)

{
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( timeval * )( __frame + 0 ))
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  return local_10.tv_sec;
}


