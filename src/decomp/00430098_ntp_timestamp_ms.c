/* 00430098 ntp_timestamp_ms */

/* WARNING: Removing unreachable block (ram,0x004300bc) */

undefined4 ntp_timestamp_ms(void)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define local_10 (*( timeval * )( __frame + 0 ))
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  return (int)((ulonglong)((longlong)local_10.tv_sec * 1000 + (longlong)(local_10.tv_usec / 1000))
              >> 0x20);
}


