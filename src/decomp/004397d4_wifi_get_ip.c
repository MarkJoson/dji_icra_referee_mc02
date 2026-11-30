/* 004397d4 wifi_get_ip */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_get_ip(void *ip_out)

{
  undefined4 status;
  int sock_fd;
  int ioctl_ret;
  char ifreq_buf [20];
  undefined1 ip_addr [12];
  
  if ((ip_out == (void *)0x0) || (sock_fd = socket(2,1,0), sock_fd < 0)) {
    status = 0xffffffff;
  }
  else {
    memset(ifreq_buf,0,0x20);
    strcpy(ifreq_buf,"wlan0");
    ioctl_ret = ioctl(sock_fd,0x8915,ifreq_buf);
    status = 0xffffffff;
    if (-1 < ioctl_ret) {
      status = 0;
      memcpy(ip_out,ip_addr,4);
    }
    close(sock_fd);
  }
  return status;
}


