/* 004398e0 wifi_set_ip_dhcp */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void wifi_set_ip_dhcp(char *hostname)

{
  char *cmd;
  char cmd_buf [128];
  
  if (hostname == (char *)0x0) {
    cmd = "udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R";
  }
  else {
    memset(cmd_buf,0,0x80);
    snprintf(cmd_buf,0x80,"udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R -H %s",hostname);
    cmd = cmd_buf;
  }
  fix_system(cmd);
  return;
}


