/* 0043f3f0 protocol_port_get_time */
/* Renamed: local_10 -> tv */

/* WARNING: Removing unreachable block (ram,0x0043f430) */

int protocol_port_get_time(void)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define tv (*( timeval * )( __frame + 0 )) /* was local_10 */
  gettimeofday(&tv,(__timezone_ptr_t)0x0);
  return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}


