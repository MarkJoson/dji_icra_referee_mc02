/* 004300f8 ntp_timestamp_s */

__time_t ntp_timestamp_s(void)

{
  timeval local_10;
  
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  return local_10.tv_sec;
}


