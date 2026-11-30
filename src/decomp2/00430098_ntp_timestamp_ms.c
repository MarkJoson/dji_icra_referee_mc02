/* 00430098 ntp_timestamp_ms */

/* WARNING: Removing unreachable block (ram,0x004300bc) */

undefined4 ntp_timestamp_ms(void)

{
  timeval local_10;
  
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  return (int)((ulonglong)((longlong)local_10.tv_sec * 1000 + (longlong)(local_10.tv_usec / 1000))
              >> 0x20);
}


