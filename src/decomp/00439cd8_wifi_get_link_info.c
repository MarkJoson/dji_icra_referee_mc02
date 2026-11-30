/* 00439cd8 wifi_get_link_info */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_get_link_info(undefined1 *link_info,char refresh)

{
  undefined4 status;
  int cmd_result;
  char val_buf [31];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define ssid_end (*( undefined1 * )( __frame + 0 ))
  char cmd_buf [132];
  
  memset(cmd_buf,0,0x80);
  memset(val_buf,0,0x80);
  status = 0xffffffff;
  if (link_info != (undefined1 *)0x0) {
    if (refresh != '\0') {
      memset(cmd_buf,0,0x80);
      strcpy(cmd_buf,"iwinfo > /tmp/wifi.info");
      fix_system(cmd_buf);
    }
    memset(cmd_buf,0,0x80);
    strcpy(cmd_buf,
           "grep -i link /tmp/wifi.info| awk \'{print $6}\' | awk -F \"\\/\" \'{print $1}\' ");
    cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
    status = 0xfffffffe;
    if (0 < cmd_result) {
      cmd_result = atoi(val_buf);
      *link_info = (char)cmd_result;
      memset(cmd_buf,0,0x80);
      strcpy(cmd_buf,"grep -i Signal /tmp/wifi.info| awk \'{print $2}\'");
      cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
      status = 0xfffffffd;
      if (0 < cmd_result) {
        cmd_result = atoi(val_buf);
        link_info[1] = (char)cmd_result;
        memset(cmd_buf,0,0x80);
        strcpy(cmd_buf,
               "grep -i ssid /tmp/wifi.info| sed -e \"s/\\\"//g\" -e \"s/wlan.*SSID: //\" ");
        cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
        if (0 < cmd_result) {
          ssid_end = 0;
          memset(link_info + 4,0,0x20);
          strcpy(link_info + 4,val_buf);
        }
        memset(cmd_buf,0,0x80);
        strcpy(cmd_buf,"grep -i \"Bit Rate\" /tmp/wifi.info| awk \'{print $3}\' ");
        cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
        if (cmd_result < 1) {
          status = 0xfffffffc;
        }
        else {
          cmd_result = atoi(val_buf);
          *(short_u *)(link_info + 2) = (short)cmd_result;
          status = 0;
        }
      }
    }
  }
  return status;
}


