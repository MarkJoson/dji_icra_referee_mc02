/* 00439880 wifi_set_ip */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void wifi_set_ip(char *ip_str)

{
  char *cmd;
  char cmd_buf [128];
  
  if (ip_str == (char *)0x0) {
    cmd = "udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R";
  }
  else {
    memset(cmd_buf,0,0x80);
    sprintf(cmd_buf,"ifconfig wlan0 %s",ip_str);
    cmd = cmd_buf;
  }
  fix_system(cmd);
  return;
}


