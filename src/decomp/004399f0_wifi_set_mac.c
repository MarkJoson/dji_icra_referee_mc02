/* 004399f0 wifi_set_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int wifi_set_mac(char *mac_str,char persist)

{
  int status;
  undefined1 read_buf [128];
  char cmd_buf [132];
  
  if (mac_str != (char *)0x0) {
    memset(cmd_buf,0,0x80);
    memset(read_buf,0,0x80);
    if (persist == '\0') {
      fix_system("ifconfig wlan0 down");
      sprintf(cmd_buf,"ifconfig wlan0 hw ether %s",mac_str);
      fix_system(cmd_buf);
      fix_system("ifconfig wlan0 up");
      return 0;
    }
    memset(cmd_buf,0,0x80);
    sprintf(cmd_buf,"fw_setenv macaddr %s",mac_str);
    fix_system(cmd_buf);
    strcpy(cmd_buf,"fw_printenv|grep \'macaddr\'|awk -F \'=\' \'{print $2}\'");
    status = get_popen_result(cmd_buf,read_buf,0x80,1);
    if (-1 < status) {
      status = memcmp(read_buf,mac_str,0x11);
      return -(uint)(status != 0);
    }
  }
  return -1;
}


