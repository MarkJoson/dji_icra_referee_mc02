/* 00439e98 wifi_throughput_test */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

uint wifi_throughput_test(char *server_ip)

{
  int cmd_result;
  uint mbps;
  char cmd_buf [128];
  char val_buf [132];
  
  if (server_ip == (char *)0x0) {
    return 0;
  }
  sprintf(cmd_buf,"iperf -c %s -t 1|grep Mbits|awk \'{print $8}\'",server_ip);
  memset(val_buf,0,0x80);
  cmd_result = get_popen_result(cmd_buf,val_buf,0x80,1);
  mbps = 0;
  if (0 < cmd_result) {
    mbps = atoi(val_buf);
    mbps = mbps & 0xffff;
  }
  return mbps;
}


