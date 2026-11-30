/* 00439f08 set_country_code */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int set_country_code(int country_code,char persist)

{
  int cmd_result;
  char cmd_buf [64];
  char val_buf [64];
  
  if (persist == '\0') {
    memset(cmd_buf,0,0x40);
    sprintf(cmd_buf,"echo %d > /etc/robomaster/config/country_code",country_code);
    fix_system(cmd_buf);
  }
  else {
    memset(cmd_buf,0,0x40);
    sprintf(cmd_buf,"fw_setenv country_code %d",country_code);
    fix_system(cmd_buf);
    cmd_result = get_popen_result("fw_printenv | grep country_code | awk -F = \'{print $2}\'",val_buf,
                             0x40,1);
    country_code = 0;
    if (cmd_result != 0) {
      country_code = atoi(val_buf);
    }
  }
  return country_code;
}


