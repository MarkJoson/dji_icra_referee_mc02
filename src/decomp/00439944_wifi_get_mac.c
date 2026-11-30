/* 00439944 wifi_get_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_get_mac(void *mac_out)

{
  undefined4 status;
  int sock_fd;
  int ioctl_ret;
  char ifreq_buf [18];
  undefined1 mac_addr [14];
  
  if ((mac_out == (void *)0x0) || (sock_fd = socket(2,1,0), sock_fd < 0)) {
    status = 0xffffffff;
  }
  else {
    memset(ifreq_buf,0,0x20);
    strcpy(ifreq_buf,"wlan0");
    ioctl_ret = ioctl(sock_fd,0x8927,ifreq_buf);
    status = 0xffffffff;
    if (-1 < ioctl_ret) {
      status = 0;
      memcpy(mac_out,mac_addr,6);
    }
    close(sock_fd);
  }
  return status;
}


