/* 00439fbc get_country_code */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int get_country_code(void)

{
  int cmd_result;
  int country_code;
  char val_buf [68];
  
  cmd_result = get_popen_result("fw_printenv | grep country_code | awk -F = \'{print $2}\'",val_buf,
                           0x40,1);
  country_code = 0;
  if (cmd_result != 0) {
    country_code = atoi(val_buf);
  }
  return country_code;
}


