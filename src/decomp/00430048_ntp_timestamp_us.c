/* 00430048 ntp_timestamp_us */

undefined4 ntp_timestamp_us(void)

{
  unsigned char __pad16[16]; unsigned char __frame[48];
#define local_10 (*( timeval * )( __frame + 0 ))
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  return (int)((ulonglong)((longlong)local_10.tv_sec * 1000000 + (longlong)local_10.tv_usec) >> 0x20
              );
}


