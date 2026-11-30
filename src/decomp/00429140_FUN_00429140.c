/* 00429140 svrsock_config_socket (was FUN_00429140) */
int svrsock_config_socket(int sock_fd) __asm__("FUN_00429140");
int svrsock_config_socket(int sock_fd)

{
  int sockopt_ret;
  unsigned char __pad16[16]; unsigned char __frame[65555];
#define opt_flag (*( undefined4 * )( __frame + 0 ))
#define opt_buf_size (*( undefined4 * )( __frame + 4 ))

  opt_buf_size = 0x100000;
  opt_flag = 1;
  fix_system("echo 3407872 > /proc/sys/net/core/rmem_default");
  fix_system("echo 3407872 > /proc/sys/net/core/wmem_default");
  fix_system("echo 3407872 > /proc/sys/net/core/rmem_max");
  fix_system("echo 3407872 > /proc/sys/net/core/wmem_max");
  fix_system("echo \"178926 238571 4194304\" > /proc/sys/net/ipv4/udp_mem");
  sockopt_ret = setsockopt(sock_fd,0xffff,0x1001,&opt_buf_size,4);
  if (((sockopt_ret == -1) || (sockopt_ret = setsockopt(sock_fd,0xffff,0x1002,&opt_buf_size,4), sockopt_ret == -1)) ||
     (sockopt_ret = setsockopt(sock_fd,0xffff,4,&opt_flag,4), sockopt_ret == -1)) {
    return -1;
  }
  sockopt_ret = setsockopt(sock_fd,0xffff,0x20,&opt_flag,4);
  return sockopt_ret;
}


