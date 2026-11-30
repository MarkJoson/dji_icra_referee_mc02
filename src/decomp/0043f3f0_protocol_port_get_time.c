/* 0043f3f0 protocol_port_get_time */

/* WARNING: Removing unreachable block (ram,0x0043f430) */

int protocol_port_get_time(void)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define local_10 (*( timeval * )( __frame + 0 ))
  gettimeofday(&local_10,(__timezone_ptr_t)0x0);
  return local_10.tv_sec * 1000 + local_10.tv_usec / 1000;
}


